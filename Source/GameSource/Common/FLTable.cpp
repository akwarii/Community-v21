#include "StdAfx.h"

#include "FLTable.h"
#include "scanner.h"
#include "file.h"
#include "Script.h"

#include <algorithm>
#include <set>

// csv-parser: single threaded and without SIMD. The game headers define macros named like constants inside the library.
#define CSV_ENABLE_THREADS 0
#define CSV_NO_SIMD
#pragma push_macro( "ERROR_NAN" )
#pragma push_macro( "ERROR_OVERFLOW" )
#pragma push_macro( "ERROR_FLOAT_TO_INT" )
#pragma push_macro( "ERROR_NEG_TO_UNSIGNED" )
#undef ERROR_NAN
#undef ERROR_OVERFLOW
#undef ERROR_FLOAT_TO_INT
#undef ERROR_NEG_TO_UNSIGNED
#include "../../../ThirdParty/csv-parser/csv.hpp"
#pragma pop_macro( "ERROR_NEG_TO_UNSIGNED" )
#pragma pop_macro( "ERROR_FLOAT_TO_INT" )
#pragma pop_macro( "ERROR_OVERFLOW" )
#pragma pop_macro( "ERROR_NAN" )

namespace
{
	bool ReadWholeFile( const char* szFile, std::string& rContent )
	{
		CResFile file;		// also finds files packed in the client data archives
		if( file.Open( szFile, "rb" ) == FALSE )
			return false;

		const long nLength = file.GetLength();
		if( nLength < 0 )
			return false;

		rContent.assign( static_cast< size_t >( nLength ), '\0' );
		if( nLength > 0 && file.Read( &rContent[ 0 ], static_cast< size_t >( nLength ) ) != 1 )
			return false;
		return true;
	}

	std::string Trim( const std::string& str )
	{
		const size_t nBegin = str.find_first_not_of( " \t\r\n" );
		if( nBegin == std::string::npos )
			return std::string();
		const size_t nEnd = str.find_last_not_of( " \t\r\n" );
		return str.substr( nBegin, nEnd - nBegin + 1 );
	}

	bool IsUnset( const std::string& str )
	{
		return str.empty() || str == "=";
	}

	// 32 bit integer; a value up to 4294967295 wraps like a DWORD does (the tables hold NULL_ID and flag masks as unsigned numbers)
	bool ParseInt64( const std::string& str, long long& rValue );

	bool ParseInt( const std::string& str, long& rValue )
	{
		long long nValue = 0;
		if( ParseInt64( str, nValue ) == false || nValue < -2147483647LL - 1 || nValue > 4294967295LL )
			return false;
		rValue = static_cast< long >( static_cast< int >( nValue ) );
		return true;
	}

	bool ParseInt64( const std::string& str, long long& rValue )
	{
		if( str.empty() )
			return false;
		char* pEnd = NULL;
		const bool bHex = str.size() > 2 && str[ 0 ] == '0' && ( str[ 1 ] == 'x' || str[ 1 ] == 'X' );
		rValue = _strtoi64( str.c_str(), &pEnd, bHex ? 16 : 10 );
		return *pEnd == '\0';
	}

	bool ParseUInt( const std::string& str, unsigned long& rValue )
	{
		if( str.empty() || str[ 0 ] == '-' )
			return false;
		char* pEnd = NULL;
		const bool bHex = str.size() > 2 && str[ 0 ] == '0' && ( str[ 1 ] == 'x' || str[ 1 ] == 'X' );
		rValue = strtoul( str.c_str(), &pEnd, bHex ? 16 : 10 );
		return *pEnd == '\0';
	}

	bool ParseFloat( const std::string& str, double& rValue )
	{
		if( str.empty() )
			return false;
		char* pEnd = NULL;
		rValue = strtod( str.c_str(), &pEnd );
		return *pEnd == '\0';
	}

	bool ParseBool( const std::string& str, bool& rValue )
	{
		if( _stricmp( str.c_str(), "TRUE" ) == 0 || str == "1" )
		{
			rValue = true;
			return true;
		}
		if( _stricmp( str.c_str(), "FALSE" ) == 0 || str == "0" )
		{
			rValue = false;
			return true;
		}
		return false;
	}

	// a number, or a name of the define*.h headers
	bool ParseSymbol( const std::string& str, const char* szPrefix, int& rValue, std::unordered_map< std::string, int >* pCache = NULL )
	{
		long nNumber = 0;
		if( ParseInt( str, nNumber ) )
		{
			rValue = static_cast< int >( nNumber );
			return true;
		}
		if( szPrefix != NULL && str.compare( 0, strlen( szPrefix ), szPrefix ) != 0 )
			return false;
		int nValue = 0;
		if( pCache != NULL )
		{
			std::unordered_map< std::string, int >::const_iterator it = pCache->find( str );
			if( it != pCache->end() )
			{
				rValue = it->second;
				return true;
			}
		}
		if( CScript::LookupDefine( str.c_str(), nValue ) == FALSE )
			return false;
		if( pCache != NULL )
			( *pCache )[ str ] = nValue;
		rValue = nValue;
		return true;
	}

	// message for a cell that does not match its column type, or NULL when it is fine
	const char* Validate( const FLColumn& rColumn, const std::string& str, std::unordered_map< std::string, int >& rSymbols )
	{
		long nLong = 0;
		long long nLong64 = 0;
		unsigned long uLong = 0;
		double dDouble = 0;
		bool bBool = false;
		int nSymbol = 0;
		switch( rColumn.type )
		{
			case FLColumn::INT:		return ParseInt( str, nLong ) ? NULL : "not an integer";
			case FLColumn::INT64:	return ParseInt64( str, nLong64 ) ? NULL : "not an integer";
			case FLColumn::UINT:	return ParseUInt( str, uLong ) ? NULL : "not an unsigned integer";
			case FLColumn::FLOAT:	return ParseFloat( str, dDouble ) ? NULL : "not a number";
			case FLColumn::BOOL:	return ParseBool( str, bBool ) ? NULL : "not TRUE/FALSE/1/0";
			case FLColumn::SYMBOL:	return ParseSymbol( str, rColumn.prefix, nSymbol, &rSymbols ) ? NULL : "unknown symbol (or wrong prefix)";
			default:				return NULL;
		}
	}
}

FLRow FLTable::Iterator::operator*() const
{
	return FLRow( m_pTable, m_nRow );
}

void FLTable::Report( size_t nRow, const char* szColumn, const char* szMessage ) const
{
	if( nRow == (size_t)-1 )
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s column %s: %s ]" ), m_strFile.c_str(), szColumn, szMessage );
	else
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d column %s: %s ]" ), m_strFile.c_str(), (int)( nRow + 1 ), szColumn, szMessage );
}

int FLTable::Find( const char* szColumn ) const
{
	std::unordered_map< std::string, int >::const_iterator it = m_index.find( szColumn );
	return it == m_index.end() ? -1 : it->second;
}

bool FLTable::Load( const char* szFile, std::initializer_list< FLColumn > columns, bool bAllowExtraColumns )
{
	const DWORD dwBegin = ::GetTickCount();
	m_strFile = szFile;
	m_columns.assign( columns.begin(), columns.end() );
	m_index.clear();
	m_rows.clear();
	for( size_t i = 0; i < m_columns.size(); ++i )
		m_index[ m_columns[ i ].name ] = static_cast< int >( i );

	std::string strContent;
	if( ReadWholeFile( szFile, strContent ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE: cannot read (%s) ]" ), szFile );
		return false;
	}
	if( strContent.compare( 0, 3, "\xEF\xBB\xBF" ) == 0 )
		strContent.erase( 0, 3 );

	// comment and blank lines are dropped
	{
		std::string strClean;
		strClean.reserve( strContent.size() );
		size_t nPos = 0;
		while( nPos < strContent.size() )
		{
			size_t nEnd = strContent.find( '\n', nPos );
			const size_t nNext = ( nEnd == std::string::npos ) ? strContent.size() : nEnd + 1;
			const size_t nFirst = strContent.find_first_not_of( " \t", nPos );
			const bool bBlank = nFirst == std::string::npos || nFirst >= nNext || strContent[ nFirst ] == '\r' || strContent[ nFirst ] == '\n';
			const bool bComment = bBlank == false && ( strContent[ nFirst ] == '#' || strContent.compare( nFirst, 2, "//" ) == 0 );
			if( bBlank == false && bComment == false )
				strClean.append( strContent, nPos, nNext - nPos );
			nPos = nNext;
		}
		strContent.swap( strClean );
	}

	int nErrors = 0;
	try
	{
		csv::CSVFormat format;
		format.delimiter( ',' ).quote( '"' ).header_row( 0 );
		csv::CSVReader reader = csv::parse( strContent, format );

		const std::vector< std::string > header = reader.get_col_names();
		std::vector< int > fileColumn( m_columns.size(), -1 );		// declared column -> column in the file
		for( size_t h = 0; h < header.size(); ++h )
		{
			const std::string strName = Trim( header[ h ] );
			const int nDeclared = Find( strName.c_str() );
			if( nDeclared >= 0 )
			{
				if( fileColumn[ nDeclared ] >= 0 )
				{
					Report( (size_t)-1, strName.c_str(), "column appears twice" );
					++nErrors;
				}
				fileColumn[ nDeclared ] = static_cast< int >( h );
			}
			else if( bAllowExtraColumns == false )
			{
				Report( (size_t)-1, strName.c_str(), "unknown column (typo?)" );
				++nErrors;
			}
		}
		for( size_t c = 0; c < m_columns.size(); ++c )
		{
			if( fileColumn[ c ] < 0 && ( m_columns[ c ].flags & FLColumn::NOT_REQUIRED ) == 0 )
			{
				Report( (size_t)-1, m_columns[ c ].name, "required column is missing" );
				++nErrors;
			}
		}

		std::vector< std::set< std::string > > unique( m_columns.size() );
		size_t nRow = 0;
		for( csv::CSVRow& row : reader )
		{
			if( row.size() != header.size() )
			{
				Report( nRow, "-", "number of cells differs from the header" );
				++nErrors;
				++nRow;
				continue;
			}

			std::vector< std::string > cells( m_columns.size() );
			for( size_t c = 0; c < m_columns.size(); ++c )
			{
				if( fileColumn[ c ] < 0 )
					continue;
				// look at the cell as a view first: most cells are empty or `=` and need no string at all
				const csv::string_view sv = row[ fileColumn[ c ] ].get_sv();
				size_t nFirst = 0;
				size_t nLast = sv.size();
				while( nFirst < nLast && ( sv[ nFirst ] == ' ' || sv[ nFirst ] == '\t' || sv[ nFirst ] == '\r' || sv[ nFirst ] == '\n' ) )
					++nFirst;
				while( nLast > nFirst && ( sv[ nLast - 1 ] == ' ' || sv[ nLast - 1 ] == '\t' || sv[ nLast - 1 ] == '\r' || sv[ nLast - 1 ] == '\n' ) )
					--nLast;
				if( nFirst == nLast || ( nLast - nFirst == 1 && sv[ nFirst ] == '=' ) )
				{
					if( ( m_columns[ c ].flags & FLColumn::NOT_REQUIRED ) == 0 )
					{
						Report( nRow, m_columns[ c ].name, "required value is empty" );
						++nErrors;
					}
					continue;
				}
				cells[ c ].assign( sv.data() + nFirst, nLast - nFirst );
				if( const char* szProblem = Validate( m_columns[ c ], cells[ c ], m_symbols ) )
				{
					Report( nRow, m_columns[ c ].name, szProblem );
					++nErrors;
				}
				if( m_columns[ c ].flags & FLColumn::UNIQUE )
				{
					if( unique[ c ].insert( cells[ c ] ).second == false )
					{
						Report( nRow, m_columns[ c ].name, "duplicate value in a unique column" );
						++nErrors;
					}
				}
			}
			m_rows.push_back( cells );
			++nRow;
		}
	}
	catch( const std::exception& e )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: %s ]" ), szFile, e.what() );
		++nErrors;
	}

	if( nErrors > 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: %d problem(s), table not loaded ]" ), szFile, nErrors );
		m_rows.clear();
		return false;
	}
	FLINFO_LOG( PROGRAM_NAME, _T( "[ TABLE %s: %d rows in %u ms ]" ), szFile, (int)m_rows.size(), ::GetTickCount() - dwBegin );
	return true;
}

bool FLTable::ToSeries( const char* szLevelColumn, const char* szValueColumn, int nFirst, std::vector< int >& rValues ) const
{
	rValues.clear();
	for( size_t i = 0; i < m_rows.size(); ++i )
	{
		const FLRow kRow = Row( i );
		if( kRow.Symbol( szLevelColumn, -1 ) != nFirst + static_cast< int >( i ) )
		{
			Report( i, szLevelColumn, "levels must follow each other without gaps" );
			rValues.clear();
			return false;
		}
		rValues.push_back( kRow.Symbol( szValueColumn ) );
	}
	return true;
}

const std::string* FLRow::Cell( const char* szColumn ) const
{
	const int nColumn = m_pTable->Find( szColumn );
	if( nColumn < 0 )
	{
		m_pTable->Report( m_nRow, szColumn, "column was not declared by the loader" );
		return NULL;
	}
	return &m_pTable->m_rows[ m_nRow ][ nColumn ];
}

bool FLRow::IsSet( const char* szColumn ) const
{
	const std::string* pCell = Cell( szColumn );
	return pCell != NULL && pCell->empty() == false;
}

int FLRow::Int( const char* szColumn, int nDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	long nValue = 0;
	return ( pCell != NULL && ParseInt( *pCell, nValue ) ) ? static_cast< int >( nValue ) : nDefault;
}

long long FLRow::Int64( const char* szColumn, long long nDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	long long nValue = 0;
	return ( pCell != NULL && ParseInt64( *pCell, nValue ) ) ? nValue : nDefault;
}

unsigned int FLRow::UInt( const char* szColumn, unsigned int uDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	unsigned long uValue = 0;
	return ( pCell != NULL && ParseUInt( *pCell, uValue ) ) ? static_cast< unsigned int >( uValue ) : uDefault;
}

float FLRow::Float( const char* szColumn, float fDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	double dValue = 0;
	return ( pCell != NULL && ParseFloat( *pCell, dValue ) ) ? static_cast< float >( dValue ) : fDefault;
}

bool FLRow::Bool( const char* szColumn, bool bDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	bool bValue = false;
	return ( pCell != NULL && ParseBool( *pCell, bValue ) ) ? bValue : bDefault;
}

std::string FLRow::String( const char* szColumn, const char* szDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	return ( pCell != NULL && pCell->empty() == false ) ? *pCell : std::string( szDefault );
}

int FLRow::Symbol( const char* szColumn, int nDefault ) const
{
	const std::string* pCell = Cell( szColumn );
	int nValue = 0;
	return ( pCell != NULL && ParseSymbol( *pCell, NULL, nValue, &m_pTable->m_symbols ) ) ? nValue : nDefault;
}

std::string FLRow::Text( const char* szColumn ) const
{
	const std::string strCell = String( szColumn );
	std::map< std::string, std::string >::const_iterator it = CScript::m_mapString.find( strCell );
	return it != CScript::m_mapString.end() ? it->second : strCell;
}

bool FLSettings::Load( const char* szFile )
{
	m_strFile = szFile;
	m_values.clear();
	m_used.clear();

	FLTable kTable;
	if( kTable.Load( szFile, { { "key", FLColumn::STRING, FLColumn::UNIQUE }, { "value", FLColumn::STRING }, { "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return false;

	for( const FLRow& kRow : kTable )
		m_values[ kRow.String( "key" ) ] = kRow.String( "value" );
	return true;
}

const std::string* FLSettings::Find( const char* szKey ) const
{
	std::map< std::string, std::string >::const_iterator it = m_values.find( szKey );
	if( it == m_values.end() )
		return NULL;
	m_used[ szKey ] = true;
	return &it->second;
}

bool FLSettings::Has( const char* szKey ) const
{
	return Find( szKey ) != NULL;
}

int FLSettings::Int( const char* szKey, int nDefault ) const
{
	const std::string* pValue = Find( szKey );
	long nValue = 0;
	if( pValue == NULL )
		return nDefault;
	if( ParseInt( *pValue, nValue ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s key %s: %s is not an integer ]" ), m_strFile.c_str(), szKey, pValue->c_str() );
		return nDefault;
	}
	return static_cast< int >( nValue );
}

unsigned int FLSettings::UInt( const char* szKey, unsigned int uDefault ) const
{
	const std::string* pValue = Find( szKey );
	unsigned long uValue = 0;
	if( pValue == NULL )
		return uDefault;
	if( ParseUInt( *pValue, uValue ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s key %s: %s is not an unsigned integer ]" ), m_strFile.c_str(), szKey, pValue->c_str() );
		return uDefault;
	}
	return static_cast< unsigned int >( uValue );
}

float FLSettings::Float( const char* szKey, float fDefault ) const
{
	const std::string* pValue = Find( szKey );
	double dValue = 0;
	if( pValue == NULL )
		return fDefault;
	if( ParseFloat( *pValue, dValue ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s key %s: %s is not a number ]" ), m_strFile.c_str(), szKey, pValue->c_str() );
		return fDefault;
	}
	return static_cast< float >( dValue );
}

bool FLSettings::Bool( const char* szKey, bool bDefault ) const
{
	const std::string* pValue = Find( szKey );
	bool bValue = false;
	if( pValue == NULL )
		return bDefault;
	if( ParseBool( *pValue, bValue ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s key %s: %s is not TRUE/FALSE/1/0 ]" ), m_strFile.c_str(), szKey, pValue->c_str() );
		return bDefault;
	}
	return bValue;
}

std::string FLSettings::String( const char* szKey, const char* szDefault ) const
{
	const std::string* pValue = Find( szKey );
	return pValue != NULL ? *pValue : std::string( szDefault );
}

int FLSettings::Symbol( const char* szKey, int nDefault ) const
{
	const std::string* pValue = Find( szKey );
	int nValue = 0;
	if( pValue == NULL )
		return nDefault;
	if( ParseSymbol( *pValue, NULL, nValue ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s key %s: unknown symbol %s ]" ), m_strFile.c_str(), szKey, pValue->c_str() );
		return nDefault;
	}
	return nValue;
}

void FLSettings::ReportUnused() const
{
	for( std::map< std::string, std::string >::const_iterator it = m_values.begin(); it != m_values.end(); ++it )
	{
		if( m_used.find( it->first ) == m_used.end() )
			FLWARNING_LOG( PROGRAM_NAME, _T( "[ SETTINGS %s: key %s is not used by the game ]" ), m_strFile.c_str(), it->first.c_str() );
	}
}

// a data file as the game finds it (also inside the client data archives)
bool FLReadWholeFile( const char* szFile, std::string& rContent )
{
	return ReadWholeFile( szFile, rContent );
}
