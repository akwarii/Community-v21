#include "StdAfx.h"

#include "FLLuaData.h"
#include "scanner.h"
#include "file.h"
#include "Script.h"

#include <Lua/Include/lua.hpp>
#include <algorithm>

#pragma comment( lib, "lua53.lib" )

struct FLLuaTable::Ref
{
	Ref( lua_State* pState, int nRef ) : m_pState( pState ), m_nRef( nRef ) {}
	~Ref()
	{
		if( m_pState != NULL )
			luaL_unref( m_pState, LUA_REGISTRYINDEX, m_nRef );
	}

	lua_State*	m_pState;
	int			m_nRef;
};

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

	// number, or a symbol of the define*.h headers
	bool ToInt( lua_State* pState, int nIndex, const char* szFile, int& rValue )
	{
		if( lua_type( pState, nIndex ) == LUA_TNUMBER )
		{
			rValue = static_cast< int >( lua_tonumber( pState, nIndex ) );
			return true;
		}
		if( lua_type( pState, nIndex ) == LUA_TSTRING )
		{
			const char* szSymbol = lua_tostring( pState, nIndex );
			int nValue = 0;
			if( CScript::LookupDefine( szSymbol, nValue ) == FALSE )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ LUA DATA %s: unknown symbol (%s) ]" ), szFile, szSymbol );
				return false;
			}
			rValue = nValue;
			return true;
		}
		return false;
	}

	template< typename T > bool Convert( lua_State* pState, int nIndex, const char* szFile, T& rValue );

	template<> bool Convert< int >( lua_State* pState, int nIndex, const char* szFile, int& rValue )
	{
		return ToInt( pState, nIndex, szFile, rValue );
	}

	template<> bool Convert< double >( lua_State* pState, int nIndex, const char*, double& rValue )
	{
		if( lua_type( pState, nIndex ) != LUA_TNUMBER )
			return false;
		rValue = lua_tonumber( pState, nIndex );
		return true;
	}

	template<> bool Convert< std::string >( lua_State* pState, int nIndex, const char*, std::string& rValue )
	{
		if( lua_type( pState, nIndex ) != LUA_TSTRING )
			return false;
		rValue = lua_tostring( pState, nIndex );
		return true;
	}
}

FLLuaTable::FLLuaTable()
	: m_pState( NULL ), m_szFile( "" )
{
}

FLLuaTable::FLLuaTable( lua_State* pState, std::shared_ptr< Ref > pRef, const char* szFile )
	: m_pState( pState ), m_pRef( pRef ), m_szFile( szFile )
{
}

bool FLLuaTable::IsValid() const
{
	return m_pRef.get() != NULL;
}

bool FLLuaTable::Push() const
{
	if( IsValid() == false )
		return false;
	lua_rawgeti( m_pState, LUA_REGISTRYINDEX, m_pRef->m_nRef );
	return true;
}

int FLLuaTable::Size() const
{
	if( Push() == false )
		return 0;
	const int nSize = static_cast< int >( lua_rawlen( m_pState, -1 ) );
	lua_pop( m_pState, 1 );
	return nSize;
}

bool FLLuaTable::Has( const char* szKey ) const
{
	if( Push() == false )
		return false;
	lua_getfield( m_pState, -1, szKey );
	const bool bHas = lua_isnil( m_pState, -1 ) == 0;
	lua_pop( m_pState, 2 );
	return bHas;
}

FLLuaTable FLLuaTable::Table( const char* szKey ) const
{
	if( Push() == false )
		return FLLuaTable();
	lua_getfield( m_pState, -1, szKey );
	FLLuaTable kResult;
	if( lua_istable( m_pState, -1 ) )
	{
		lua_pushvalue( m_pState, -1 );
		kResult = FLLuaTable( m_pState, std::make_shared< Ref >( m_pState, luaL_ref( m_pState, LUA_REGISTRYINDEX ) ), m_szFile );
	}
	lua_pop( m_pState, 2 );
	return kResult;
}

FLLuaTable FLLuaTable::Table( int nIndex ) const
{
	if( Push() == false )
		return FLLuaTable();
	lua_rawgeti( m_pState, -1, nIndex );
	FLLuaTable kResult;
	if( lua_istable( m_pState, -1 ) )
	{
		lua_pushvalue( m_pState, -1 );
		kResult = FLLuaTable( m_pState, std::make_shared< Ref >( m_pState, luaL_ref( m_pState, LUA_REGISTRYINDEX ) ), m_szFile );
	}
	lua_pop( m_pState, 2 );
	return kResult;
}

template< typename T > T FLLuaTable::GetField( const char* szKey, T tDefault ) const
{
	if( Push() == false )
		return tDefault;
	lua_getfield( m_pState, -1, szKey );
	T tValue = tDefault;
	if( Convert< T >( m_pState, -1, m_szFile, tValue ) == false )
		tValue = tDefault;
	lua_pop( m_pState, 2 );
	return tValue;
}

template< typename T > T FLLuaTable::GetIndex( int nIndex, T tDefault ) const
{
	if( Push() == false )
		return tDefault;
	lua_rawgeti( m_pState, -1, nIndex );
	T tValue = tDefault;
	if( Convert< T >( m_pState, -1, m_szFile, tValue ) == false )
		tValue = tDefault;
	lua_pop( m_pState, 2 );
	return tValue;
}

int FLLuaTable::Int( const char* szKey, int nDefault ) const { return GetField< int >( szKey, nDefault ); }
int FLLuaTable::Int( int nIndex, int nDefault ) const { return GetIndex< int >( nIndex, nDefault ); }
double FLLuaTable::Number( const char* szKey, double dDefault ) const { return GetField< double >( szKey, dDefault ); }
double FLLuaTable::Number( int nIndex, double dDefault ) const { return GetIndex< double >( nIndex, dDefault ); }
std::string FLLuaTable::String( const char* szKey, const char* szDefault ) const { return GetField< std::string >( szKey, std::string( szDefault ) ); }
std::string FLLuaTable::String( int nIndex, const char* szDefault ) const { return GetIndex< std::string >( nIndex, std::string( szDefault ) ); }

std::vector< int > FLLuaTable::Ints() const
{
	std::vector< int > vecResult;
	const int nSize = Size();
	for( int i = 1; i <= nSize; ++i )
		vecResult.push_back( Int( i ) );
	return vecResult;
}

std::vector< int > FLLuaTable::IntKeys() const
{
	std::vector< int > vecKeys;
	if( Push() == false )
		return vecKeys;

	lua_pushnil( m_pState );
	while( lua_next( m_pState, -2 ) != 0 )
	{
		if( lua_type( m_pState, -2 ) == LUA_TNUMBER )
			vecKeys.push_back( static_cast< int >( lua_tonumber( m_pState, -2 ) ) );
		lua_pop( m_pState, 1 );		// value, keep the key for lua_next
	}
	lua_pop( m_pState, 1 );
	std::sort( vecKeys.begin(), vecKeys.end() );
	return vecKeys;
}

FLLuaData::FLLuaData()
	: m_pState( luaL_newstate() )
{
	// base, table, string and math only: a data file must not touch the disk or the system
	luaL_requiref( m_pState, "_G", luaopen_base, 1 );
	luaL_requiref( m_pState, "table", luaopen_table, 1 );
	luaL_requiref( m_pState, "string", luaopen_string, 1 );
	luaL_requiref( m_pState, "math", luaopen_math, 1 );
	lua_pop( m_pState, 4 );

	static const char* const FORBIDDEN[] = { "dofile", "loadfile", "load", "loadstring", "collectgarbage" };
	for( size_t i = 0; i < sizeof( FORBIDDEN ) / sizeof( FORBIDDEN[ 0 ] ); ++i )
	{
		lua_pushnil( m_pState );
		lua_setglobal( m_pState, FORBIDDEN[ i ] );
	}
}

FLLuaData::~FLLuaData()
{
	m_pRoot.reset();		// release the registry reference before the state goes away
	lua_close( m_pState );
}

bool FLLuaData::Load( const char* szFile )
{
	m_strFile = szFile;

	std::string strContent;
	if( ReadWholeFile( szFile, strContent ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ LUA DATA: cannot read (%s) ]" ), szFile );
		return false;
	}
	if( strContent.compare( 0, 3, "\xEF\xBB\xBF" ) == 0 )
		strContent.erase( 0, 3 );

	const std::string strChunk = std::string( "@" ) + szFile;
	if( luaL_loadbuffer( m_pState, strContent.c_str(), strContent.size(), strChunk.c_str() ) != 0 ||
		lua_pcall( m_pState, 0, 1, 0 ) != 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ LUA DATA: %s ]" ), lua_tostring( m_pState, -1 ) );
		lua_pop( m_pState, 1 );
		return false;
	}

	if( lua_istable( m_pState, -1 ) == 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ LUA DATA: (%s) must return a table ]" ), szFile );
		lua_pop( m_pState, 1 );
		return false;
	}

	m_pRoot = std::make_shared< FLLuaTable::Ref >( m_pState, luaL_ref( m_pState, LUA_REGISTRYINDEX ) );
	return true;
}

FLLuaTable FLLuaData::Root() const
{
	return FLLuaTable( m_pState, m_pRoot, m_strFile.c_str() );
}
