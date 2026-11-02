#pragma once

#include <memory>
#include <string>
#include <vector>

struct lua_State;

// Data files written in Lua (Data/Resource/**/*.lua that `return` a table), read by the game programs.
//
//   return {
//       Cool = { 105, 90, 75 },
//       Item = { [2] = { { "II_CHR_MAG_TRI_HEARTBOMB", "SEX_SEXLESS", 2, 0, 10 } } },
//   }
//
// The file runs in its own sandboxed Lua state (base, table, string and math libraries only; no io, os, dofile or require).
// A number cell can also be written as a string holding a symbol of the define*.h headers ("II_xxx", "SEX_MALE"): it is
// resolved like the old script scanner did. Errors are logged with the file name and the Lua line.
//
// FLLuaTable is a cheap read-only handle on a table inside the FLLuaData that produced it and must not outlive it.
class FLLuaData;

class FLLuaTable
{
public:
	FLLuaTable();

	bool IsValid() const;
	int Size() const;									// length of the array part
	bool Has( const char* szKey ) const;

	FLLuaTable Table( const char* szKey ) const;		// invalid if the field is missing or not a table
	FLLuaTable Table( int nIndex ) const;				// array element (1 based) or integer key

	int Int( const char* szKey, int nDefault = 0 ) const;
	int Int( int nIndex, int nDefault = 0 ) const;
	double Number( const char* szKey, double dDefault = 0.0 ) const;
	double Number( int nIndex, double dDefault = 0.0 ) const;
	std::string String( const char* szKey, const char* szDefault = "" ) const;
	std::string String( int nIndex, const char* szDefault = "" ) const;

	std::vector< int > Ints() const;					// the array part as numbers/symbols
	std::vector< int > IntKeys() const;					// the integer keys ([2] = ..., [3] = ...), ascending

private:
	friend class FLLuaData;
	struct Ref;
	FLLuaTable( lua_State* pState, std::shared_ptr< Ref > pRef, const char* szFile );

	template< typename T > T GetField( const char* szKey, T tDefault ) const;
	template< typename T > T GetIndex( int nIndex, T tDefault ) const;
	bool Push() const;

	lua_State*				m_pState;
	std::shared_ptr< Ref >	m_pRef;
	const char*				m_szFile;
};

class FLLuaData
{
public:
	FLLuaData();
	~FLLuaData();

	// Runs the file (a resource path such as "collecting.lua") and keeps the table it returns.
	bool Load( const char* szFile );
	FLLuaTable Root() const;

private:
	FLLuaData( const FLLuaData& );
	FLLuaData& operator=( const FLLuaData& );

	lua_State*				m_pState;
	std::shared_ptr< FLLuaTable::Ref >	m_pRoot;
	std::string				m_strFile;
};
