#pragma once

#include <memory>
#include <string>
#include <vector>

// Typed TOML data files (toml++, ThirdParty/tomlplusplus).
//
// CSV (FLTable) is for big uniform tables. A TOML file is for a few settings, sections, per-language blocks, dates, or records with their own lists.
// The reader checks like FLTable does: a syntax error, a value of the wrong type, a number out of range, an unknown define symbol, a missing required key and a key nobody read
// (typo) are logged as `[ TOML file line N section.key: message ]`; Ok() tells the loader whether anything was wrong, so a broken file fails loudly instead of half loading.
//
//   FLToml kToml;
//   if( kToml.Load( "Guild/GuildSiege.toml" ) == false )
//       return FALSE;
//   m_nJoinPenya = kToml.Int( "join_penya" );
//   for( const FLTomlTable& kSend : kToml.Tables( "send_item" ) )
//       Add( kSend.Symbol( "item", 0, "II_" ), kSend.Int( "count" ) );
//   kToml.ReportUnused();
//   return kToml.Ok();
//
// A missing key reads as the default; Need( "key" ) logs when a required key is missing. Integers wrap up to 4294967295 like a DWORD (FLTable does the same).

class FLTomlState;

class FLTomlTable
{
public:
	FLTomlTable();

	bool Valid() const;										// the table exists
	bool Has( const char* szKey ) const;
	bool Need( const char* szKey ) const;					// Has, and logs the missing key
	int Int( const char* szKey, int nDefault = 0 ) const;
	long long Int64( const char* szKey, long long nDefault = 0 ) const;
	unsigned int UInt( const char* szKey, unsigned int uDefault = 0 ) const;
	float Float( const char* szKey, float fDefault = 0.0f ) const;
	double Double( const char* szKey, double dDefault = 0.0 ) const;		// a number in full precision (Float rounds to float)
	bool Bool( const char* szKey, bool bDefault = false ) const;
	std::string String( const char* szKey, const char* szDefault = "" ) const;
	std::string Text( const char* szKey ) const;			// a string that holds a text id (IDS_xxx): the text of the catalog, else the string itself
	int Symbol( const char* szKey, int nDefault = 0, const char* szPrefix = NULL ) const;	// a number, or a name of the define*.h headers (optionally with a required prefix)

	bool Date( const char* szKey, int& rnYear, int& rnMonth, int& rnDay ) const;		// a TOML local date (2010-10-10); false when missing (a wrong type is logged)
	bool Time( const char* szKey, int& rnHour, int& rnMinute, int& rnSecond ) const;	// a TOML local time (18:00:00)

	FLTomlTable Table( const char* szKey ) const;					// a sub table; invalid (and logged by Need) when missing
	std::vector< FLTomlTable > Tables( const char* szKey ) const;	// an array of tables ([[key]]); empty when missing
	std::vector< int > Ints( const char* szKey ) const;				// an array of integers
	std::vector< float > Floats( const char* szKey ) const;
	std::vector< int > Symbols( const char* szKey, const char* szPrefix = NULL ) const;	// an array of numbers or names of the define*.h headers
	std::vector< std::string > Strings( const char* szKey ) const;	// an array of strings
	std::vector< std::string > Keys() const;						// the keys of this table

	int Line( const char* szKey ) const;							// line of a key in the file (0 when unknown)
	void Skip() const;											// this table and all below are deliberately not read: ReportUnused leaves them alone
	void ReportUnused() const;										// logs every key of this table that no accessor read

protected:
	FLTomlTable( std::shared_ptr< FLTomlState > pState, const void* pTable, const std::string& strPath );

	const void* Node( const char* szKey ) const;				// the node of a key (marks it as used), NULL when missing
	void Fail( const void* pNode, const char* szKey, const char* szMessage ) const;	// logs a problem of the key
	bool ReadInteger( const char* szKey, long long& rValue ) const;

	std::shared_ptr< FLTomlState >	m_pState;
	const void*						m_pTable;
	std::string						m_strPath;
};

class FLToml : public FLTomlTable
{
public:
	bool Load( const char* szFile );
	bool Ok() const;										// no problem logged since Load (by Load itself or by an accessor)
};
