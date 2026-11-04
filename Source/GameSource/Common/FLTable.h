#pragma once

#include <initializer_list>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

// Typed CSV tables.
//
// A data table is a CSV file with a header row. The loader declares the columns it needs (name, type, required or not); the file's columns may come in any order
// and may be extra only if the table allows it. FLTable::Load checks the whole file before any row reaches the game code: missing required column, unknown column
// (typo), a cell that does not parse as its type, an unknown define symbol, a duplicate in a unique column. Every problem is logged as `file row N column: message`
// and Load returns false, so a broken table fails loudly instead of half loading.
//
// Lines starting with // or # and empty lines are comments (removed before the CSV is parsed). A cell that is empty or `=` means "not set" (the convention of the old scripts) and reads as the default.
// Symbol columns hold a number or a name from the define*.h headers ("II_xxx", "SEX_MALE"), optionally restricted to a prefix.
//
//   FLTable kTable;
//   if( kTable.Load( "ItemData/AccessoryRefineChance.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "probability", FLColumn::INT } } ) == false )
//       return FALSE;
//   for( const FLRow& kRow : kTable )
//       pProb[ kRow.Int( "level" ) ] = kRow.Int( "probability" );

// a data file as the game finds it (also inside the client data archives)
bool FLReadWholeFile( const char* szFile, std::string& rContent );

struct FLColumn
{
	enum Type { INT, INT64, UINT, FLOAT, BOOL, STRING, SYMBOL };
	enum Flags { REQUIRED = 0, NOT_REQUIRED = 1, UNIQUE = 2 };		// a column is required unless NOT_REQUIRED

	FLColumn( const char* szName, Type eType, int nFlags = REQUIRED, const char* szPrefix = NULL )
		: name( szName ), type( eType ), flags( nFlags ), prefix( szPrefix ) {}

	const char*	name;
	Type		type;
	int			flags;
	const char*	prefix;		// SYMBOL: the name must start with it (e.g. "II_"); numbers are always accepted
};

class FLTable;

class FLRow
{
public:
	bool IsSet( const char* szColumn ) const;			// the cell is neither empty nor `=`
	int Int( const char* szColumn, int nDefault = 0 ) const;
	long long Int64( const char* szColumn, long long nDefault = 0 ) const;
	unsigned int UInt( const char* szColumn, unsigned int uDefault = 0 ) const;
	float Float( const char* szColumn, float fDefault = 0.0f ) const;
	bool Bool( const char* szColumn, bool bDefault = false ) const;
	std::string String( const char* szColumn, const char* szDefault = "" ) const;
	int Symbol( const char* szColumn, int nDefault = 0 ) const;		// a SYMBOL (or INT) column as number
	std::string Text( const char* szColumn ) const;		// a STRING column that holds a text id (IDS_xxx): the text of the catalog, else the cell itself
	size_t Index() const { return m_nRow; }				// 0 based data row

private:
	friend class FLTable;
	FLRow( const FLTable* pTable, size_t nRow ) : m_pTable( pTable ), m_nRow( nRow ) {}
	const std::string* Cell( const char* szColumn ) const;

	const FLTable*	m_pTable;
	size_t			m_nRow;
};

class FLTable
{
public:
	class Iterator
	{
	public:
		Iterator( const FLTable* pTable, size_t nRow ) : m_pTable( pTable ), m_nRow( nRow ) {}
		FLRow operator*() const;
		Iterator& operator++() { ++m_nRow; return *this; }
		bool operator!=( const Iterator& rhs ) const { return m_nRow != rhs.m_nRow; }
	private:
		const FLTable*	m_pTable;
		size_t			m_nRow;
	};

	// Reads and validates the file (a resource path). allowExtraColumns: do not complain about columns the loader did not declare.
	bool Load( const char* szFile, std::initializer_list< FLColumn > columns, bool bAllowExtraColumns = false );

	// A column read as a vector indexed by a level column: the levels must run without gaps from nFirst, in file order
	// (the shape of exp tables and probability series). Reports and returns false on a gap or a repeated level.
	bool ToSeries( const char* szLevelColumn, const char* szValueColumn, int nFirst, std::vector< int >& rValues ) const;

	size_t Size() const { return m_rows.size(); }
	FLRow Row( size_t nRow ) const { return FLRow( this, nRow ); }
	Iterator begin() const { return Iterator( this, 0 ); }
	Iterator end() const { return Iterator( this, m_rows.size() ); }
	const std::string& File() const { return m_strFile; }

private:
	friend class FLRow;
	int Find( const char* szColumn ) const;
	void Report( size_t nRow, const char* szColumn, const char* szMessage ) const;

	std::string								m_strFile;
	std::vector< FLColumn >					m_columns;
	std::unordered_map< std::string, int >	m_index;
	std::vector< std::vector< std::string > >	m_rows;		// per row: the declared columns in declared order
	mutable std::unordered_map< std::string, int >	m_symbols;	// define symbols already resolved (the same few hundred names fill 14,000 rows)
};

// `key,value[,comment]` files: settings with typed getters and a default; keys nobody asked for are reported by ReportUnused().
class FLSettings
{
public:
	bool Load( const char* szFile );

	bool Has( const char* szKey ) const;
	int Int( const char* szKey, int nDefault = 0 ) const;
	unsigned int UInt( const char* szKey, unsigned int uDefault = 0 ) const;
	float Float( const char* szKey, float fDefault = 0.0f ) const;
	bool Bool( const char* szKey, bool bDefault = false ) const;
	std::string String( const char* szKey, const char* szDefault = "" ) const;
	int Symbol( const char* szKey, int nDefault = 0 ) const;
	void ReportUnused() const;

private:
	const std::string* Find( const char* szKey ) const;

	std::string								m_strFile;
	std::map< std::string, std::string >	m_values;
	mutable std::map< std::string, bool >	m_used;
};
