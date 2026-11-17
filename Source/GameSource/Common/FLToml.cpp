#include "StdAfx.h"

#include "FLToml.h"
#include "FLTable.h"
#include "Script.h"

#include <memory>
#include <set>

// toml++: header only, without exceptions (a syntax error comes back as a result we log)
#define TOML_EXCEPTIONS 0
#include "../../../ThirdParty/tomlplusplus/toml.hpp"

class FLTomlState
{
public:
	FLTomlState() : errors( 0 ) {}

	std::string					file;
	int							errors;
	std::set< std::string >		used;		// "section.key" of every key an accessor read
	std::unique_ptr< toml::table >	root;
};

namespace
{
	std::string KeyPath( const std::string& strPath, const char* szKey )
	{
		return strPath.empty() ? std::string( szKey ) : strPath + "." + szKey;
	}

	int LineOf( const toml::node* pNode )
	{
		return pNode != NULL ? static_cast< int >( pNode->source().begin.line ) : 0;
	}

	const toml::table& Tbl( const void* pTable )
	{
		return *static_cast< const toml::table* >( pTable );
	}

	void ReportTable( FLTomlState& rState, const toml::table& rTable, const std::string& strPath )
	{
		for( const auto& rEntry : rTable )
		{
			const std::string strKey( rEntry.first.str() );
			const std::string strFull = strPath.empty() ? strKey : strPath + "." + strKey;
			const toml::node& rNode = rEntry.second;
			if( rState.used.find( strFull ) == rState.used.end() )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s line %d %s: unknown key (typo?) ]" ), rState.file.c_str(), LineOf( &rNode ), strFull.c_str() );
				++rState.errors;
				continue;
			}
			if( const toml::table* pSub = rNode.as_table() )
				ReportTable( rState, *pSub, strFull );
			else if( const toml::array* pArray = rNode.as_array() )
			{
				int i = 0;
				for( const toml::node& rItem : *pArray )
				{
					if( const toml::table* pItem = rItem.as_table() )
						ReportTable( rState, *pItem, strFull + "[" + std::to_string( i ) + "]" );
					++i;
				}
			}
		}
	}
}

FLTomlTable::FLTomlTable() : m_pTable( NULL )
{
}

FLTomlTable::FLTomlTable( std::shared_ptr< FLTomlState > pState, const void* pTable, const std::string& strPath )
	: m_pState( pState ), m_pTable( pTable ), m_strPath( strPath )
{
}

bool FLTomlTable::Valid() const
{
	return m_pTable != NULL;
}

const void* FLTomlTable::Node( const char* szKey ) const
{
	if( m_pTable == NULL )
		return NULL;
	const toml::node* pNode = Tbl( m_pTable ).get( szKey );
	if( pNode != NULL )
		m_pState->used.insert( KeyPath( m_strPath, szKey ) );
	return pNode;
}

void FLTomlTable::Fail( const void* pNode, const char* szKey, const char* szMessage ) const
{
	if( m_pState == NULL )
		return;
	FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s line %d %s: %s ]" ), m_pState->file.c_str(), LineOf( static_cast< const toml::node* >( pNode ) ), KeyPath( m_strPath, szKey ).c_str(), szMessage );
	++m_pState->errors;
}

bool FLTomlTable::Has( const char* szKey ) const
{
	return Node( szKey ) != NULL;
}

bool FLTomlTable::Need( const char* szKey ) const
{
	if( Node( szKey ) != NULL )
		return true;
	Fail( NULL, szKey, "missing key" );
	return false;
}

// false: the key is missing or not an integer (the latter is logged)
bool FLTomlTable::ReadInteger( const char* szKey, long long& rValue ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return false;
	const toml::value< int64_t >* pValue = pNode->as_integer();
	if( pValue == NULL )
	{
		Fail( pNode, szKey, "not an integer" );
		return false;
	}
	rValue = pValue->get();
	return true;
}

int FLTomlTable::Int( const char* szKey, int nDefault ) const
{
	long long nValue = 0;
	if( ReadInteger( szKey, nValue ) == false )
		return nDefault;
	if( nValue < -2147483647LL - 1 || nValue > 4294967295LL )
	{
		Fail( Node( szKey ), szKey, "integer out of range" );
		return nDefault;
	}
	return static_cast< int >( nValue );
}

long long FLTomlTable::Int64( const char* szKey, long long nDefault ) const
{
	long long nValue = 0;
	return ReadInteger( szKey, nValue ) ? nValue : nDefault;
}

unsigned int FLTomlTable::UInt( const char* szKey, unsigned int uDefault ) const
{
	long long nValue = 0;
	if( ReadInteger( szKey, nValue ) == false )
		return uDefault;
	if( nValue < 0 || nValue > 4294967295LL )
	{
		Fail( Node( szKey ), szKey, "integer out of range" );
		return uDefault;
	}
	return static_cast< unsigned int >( nValue );
}

float FLTomlTable::Float( const char* szKey, float fDefault ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return fDefault;
	if( const toml::value< double >* pFloat = pNode->as_floating_point() )
		return static_cast< float >( pFloat->get() );
	if( const toml::value< int64_t >* pInt = pNode->as_integer() )
		return static_cast< float >( pInt->get() );
	Fail( pNode, szKey, "not a number" );
	return fDefault;
}

double FLTomlTable::Double( const char* szKey, double dDefault ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return dDefault;
	if( const toml::value< double >* pFloat = pNode->as_floating_point() )
		return pFloat->get();
	if( const toml::value< int64_t >* pInt = pNode->as_integer() )
		return static_cast< double >( pInt->get() );
	Fail( pNode, szKey, "not a number" );
	return dDefault;
}

bool FLTomlTable::Bool( const char* szKey, bool bDefault ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return bDefault;
	if( const toml::value< bool >* pBool = pNode->as_boolean() )
		return pBool->get();
	Fail( pNode, szKey, "not true or false" );
	return bDefault;
}

std::string FLTomlTable::String( const char* szKey, const char* szDefault ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return szDefault;
	if( const toml::value< std::string >* pString = pNode->as_string() )
		return pString->get();
	Fail( pNode, szKey, "not a string" );
	return szDefault;
}

std::string FLTomlTable::Text( const char* szKey ) const
{
	const std::string strId = String( szKey );
	std::map< std::string, std::string >::const_iterator it = CScript::m_mapString.find( strId );
	return it != CScript::m_mapString.end() ? it->second : strId;
}

int FLTomlTable::Symbol( const char* szKey, int nDefault, const char* szPrefix ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return nDefault;
	if( const toml::value< int64_t >* pInt = pNode->as_integer() )
	{
		const long long nValue = pInt->get();
		if( nValue < -2147483647LL - 1 || nValue > 4294967295LL )
		{
			Fail( pNode, szKey, "integer out of range" );
			return nDefault;
		}
		return static_cast< int >( nValue );
	}
	if( const toml::value< std::string >* pString = pNode->as_string() )
	{
		const std::string& strName = pString->get();
		if( szPrefix != NULL && strName.compare( 0, strlen( szPrefix ), szPrefix ) != 0 )
		{
			Fail( pNode, szKey, ( std::string( "name must start with " ) + szPrefix ).c_str() );
			return nDefault;
		}
		int nValue = 0;
		if( CScript::LookupDefine( strName.c_str(), nValue ) == FALSE )
		{
			Fail( pNode, szKey, ( std::string( "unknown symbol " ) + strName ).c_str() );
			return nDefault;
		}
		return nValue;
	}
	Fail( pNode, szKey, "not a number or a name" );
	return nDefault;
}

bool FLTomlTable::Date( const char* szKey, int& rnYear, int& rnMonth, int& rnDay ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return false;
	const toml::value< toml::date >* pDate = pNode->as_date();
	if( pDate == NULL )
	{
		Fail( pNode, szKey, "not a date (yyyy-mm-dd)" );
		return false;
	}
	rnYear	= pDate->get().year;
	rnMonth	= pDate->get().month;
	rnDay	= pDate->get().day;
	return true;
}

bool FLTomlTable::Time( const char* szKey, int& rnHour, int& rnMinute, int& rnSecond ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return false;
	const toml::value< toml::time >* pTime = pNode->as_time();
	if( pTime == NULL )
	{
		Fail( pNode, szKey, "not a time (hh:mm:ss)" );
		return false;
	}
	rnHour		= pTime->get().hour;
	rnMinute	= pTime->get().minute;
	rnSecond	= pTime->get().second;
	return true;
}

FLTomlTable FLTomlTable::Table( const char* szKey ) const
{
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return FLTomlTable();
	if( const toml::table* pTable = pNode->as_table() )
		return FLTomlTable( m_pState, pTable, KeyPath( m_strPath, szKey ) );
	Fail( pNode, szKey, "not a table" );
	return FLTomlTable();
}

std::vector< FLTomlTable > FLTomlTable::Tables( const char* szKey ) const
{
	std::vector< FLTomlTable > vTables;
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return vTables;
	const toml::array* pArray = pNode->as_array();
	if( pArray == NULL )
	{
		Fail( pNode, szKey, "not an array of tables ([[...]])" );
		return vTables;
	}
	int i = 0;
	for( const toml::node& rItem : *pArray )
	{
		if( const toml::table* pItem = rItem.as_table() )
			vTables.push_back( FLTomlTable( m_pState, pItem, KeyPath( m_strPath, szKey ) + "[" + std::to_string( i ) + "]" ) );
		else
			Fail( &rItem, szKey, "an item of the array is not a table" );
		++i;
	}
	return vTables;
}

std::vector< int > FLTomlTable::Ints( const char* szKey ) const
{
	std::vector< int > vValues;
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return vValues;
	const toml::array* pArray = pNode->as_array();
	if( pArray == NULL )
	{
		Fail( pNode, szKey, "not an array" );
		return vValues;
	}
	for( const toml::node& rItem : *pArray )
	{
		const toml::value< int64_t >* pInt = rItem.as_integer();
		if( pInt == NULL || pInt->get() < -2147483647LL - 1 || pInt->get() > 4294967295LL )
		{
			Fail( &rItem, szKey, "an item of the array is not an integer in range" );
			continue;
		}
		vValues.push_back( static_cast< int >( pInt->get() ) );
	}
	return vValues;
}

std::vector< float > FLTomlTable::Floats( const char* szKey ) const
{
	std::vector< float > vValues;
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return vValues;
	const toml::array* pArray = pNode->as_array();
	if( pArray == NULL )
	{
		Fail( pNode, szKey, "not an array" );
		return vValues;
	}
	for( const toml::node& rItem : *pArray )
	{
		if( const toml::value< double >* pFloat = rItem.as_floating_point() )
			vValues.push_back( static_cast< float >( pFloat->get() ) );
		else if( const toml::value< int64_t >* pInt = rItem.as_integer() )
			vValues.push_back( static_cast< float >( pInt->get() ) );
		else
			Fail( &rItem, szKey, "an item of the array is not a number" );
	}
	return vValues;
}

std::vector< int > FLTomlTable::Symbols( const char* szKey, const char* szPrefix ) const
{
	std::vector< int > vValues;
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return vValues;
	const toml::array* pArray = pNode->as_array();
	if( pArray == NULL )
	{
		Fail( pNode, szKey, "not an array" );
		return vValues;
	}
	for( const toml::node& rItem : *pArray )
	{
		if( const toml::value< int64_t >* pInt = rItem.as_integer() )
		{
			vValues.push_back( static_cast< int >( pInt->get() ) );
			continue;
		}
		const toml::value< std::string >* pString = rItem.as_string();
		int nValue = 0;
		if( pString == NULL )
			Fail( &rItem, szKey, "an item of the array is not a number or a name" );
		else if( szPrefix != NULL && pString->get().compare( 0, strlen( szPrefix ), szPrefix ) != 0 )
			Fail( &rItem, szKey, ( std::string( "name must start with " ) + szPrefix ).c_str() );
		else if( CScript::LookupDefine( pString->get().c_str(), nValue ) == FALSE )
			Fail( &rItem, szKey, ( std::string( "unknown symbol " ) + pString->get() ).c_str() );
		else
			vValues.push_back( nValue );
	}
	return vValues;
}

std::vector< std::string > FLTomlTable::Strings( const char* szKey ) const
{
	std::vector< std::string > vValues;
	const toml::node* pNode = static_cast< const toml::node* >( Node( szKey ) );
	if( pNode == NULL )
		return vValues;
	const toml::array* pArray = pNode->as_array();
	if( pArray == NULL )
	{
		Fail( pNode, szKey, "not an array" );
		return vValues;
	}
	for( const toml::node& rItem : *pArray )
	{
		if( const toml::value< std::string >* pString = rItem.as_string() )
			vValues.push_back( pString->get() );
		else
			Fail( &rItem, szKey, "an item of the array is not a string" );
	}
	return vValues;
}

std::vector< std::string > FLTomlTable::Keys() const
{
	std::vector< std::string > vKeys;
	if( m_pTable == NULL )
		return vKeys;
	for( const auto& rEntry : Tbl( m_pTable ) )
		vKeys.push_back( std::string( rEntry.first.str() ) );
	return vKeys;
}

int FLTomlTable::Line( const char* szKey ) const
{
	if( m_pTable == NULL )
		return 0;
	return LineOf( Tbl( m_pTable ).get( szKey ) );
}

namespace
{
	void MarkUsed( FLTomlState& rState, const toml::table& rTable, const std::string& strPath )
	{
		for( const auto& rEntry : rTable )
		{
			const std::string strKey( rEntry.first.str() );
			const std::string strFull = strPath.empty() ? strKey : strPath + "." + strKey;
			rState.used.insert( strFull );
			if( const toml::table* pSub = rEntry.second.as_table() )
				MarkUsed( rState, *pSub, strFull );
			else if( const toml::array* pArray = rEntry.second.as_array() )
			{
				int i = 0;
				for( const toml::node& rItem : *pArray )
				{
					if( const toml::table* pItem = rItem.as_table() )
						MarkUsed( rState, *pItem, strFull + "[" + std::to_string( i ) + "]" );
					++i;
				}
			}
		}
	}
}

void FLTomlTable::Skip() const
{
	if( m_pTable != NULL )
		MarkUsed( *m_pState, Tbl( m_pTable ), m_strPath );
}

void FLTomlTable::ReportUnused() const
{
	if( m_pTable != NULL )
		ReportTable( *m_pState, Tbl( m_pTable ), m_strPath );
}

bool FLToml::Load( const char* szFile )
{
	const DWORD dwBegin = ::GetTickCount();

	std::string strContent;
	if( FLReadWholeFile( szFile, strContent ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML: cannot read (%s) ]" ), szFile );
		return false;
	}

	toml::parse_result kResult = toml::parse( strContent, std::string_view( szFile ) );
	if( !kResult )
	{
		const toml::parse_error& rError = kResult.error();
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s line %d column %d: %s ]" ), szFile, static_cast< int >( rError.source().begin.line ), static_cast< int >( rError.source().begin.column ),
			std::string( rError.description() ).c_str() );
		return false;
	}

	std::shared_ptr< FLTomlState > pState = std::make_shared< FLTomlState >();
	pState->file	= szFile;
	pState->root.reset( new toml::table( std::move( kResult ).table() ) );
	m_pState		= pState;
	m_pTable		= pState->root.get();
	m_strPath.clear();
	FLINFO_LOG( PROGRAM_NAME, _T( "[ TOML %s: %d keys in %u ms ]" ), szFile, (int)pState->root->size(), ::GetTickCount() - dwBegin );
	return true;
}

bool FLToml::Ok() const
{
	return m_pState != NULL && m_pState->errors == 0;
}
