#ifndef _QUERY_H_
#define _QUERY_H_

#include <sql.h>
#include <sqlext.h>

struct QUERY_BINDINFO
{
	SQLSMALLINT targetType;
	SQLPOINTER	targetValue;
	SQLINTEGER	bufferLength;
	SQLINTEGER*	strLen_or_Ind;
};

class CQuery
{
public:
//	char *DBName, *DBId, *DBPass;	
	char DBName[256];
	char DBId[256];
	char DBPass[256];
#ifdef __DbStuff
	enum class SqlDatabase { ACCOUNT, CHARACTER, RANKING, LOGGING, BACKEND, ITEM, SITE, WORLD };
	SqlDatabase m_dbType;
#endif 

	// Max number of columns, BLOB I/O unit, NULL field value
	enum { MAXCOL=256, MAX_COLNAME = 128, BLOBBATCH=10000, CQUERYNULL=-100, CQUERYEOF=-101, 
		CQUERYNOCOL=-102, CQUERYERROR=-103
		, MAXTBL = MAX_PATH
		, MAX_FULL_COL = MAXTBL+1+MAXCOL};			//1 is for '.'
private:
	SQLHENV hEnv;							// Environment handle
	SQLHDBC hDbc;							// Connection handle
	char*	Col[MAXCOL];					// Column info to be bound

	int FindCol(char *name);				// Finds the number from the column name.


	char					szTable[ MAXTBL ];

	SQLUSMALLINT	ParameterNumber;
	SQLINTEGER		ValueLength;

//public:
//	void					SetTable( const char * szTableName );

public:
	SQLHSTMT hStmt;							// Command handle. Defined as public since it may be used directly
	SQLSMALLINT nCol;						// Number of columns
	SQLCHAR ColName[MAXCOL][MAX_COLNAME];			// Column names
	SQLINTEGER lCol[MAXCOL];				// Column length/status info

	CQuery();								// Constructor
	~CQuery();								// Destructor: releases the connection handle.

	void PrintDiag( LPCTSTR szSQL, SQLSMALLINT type = SQL_HANDLE_DBC );						// Print diagnostic info

#ifdef __DbStuff
	bool Connect(SqlDatabase dbType);
#else
	BOOL Connect(int Type, char *ConStr, char *UID=NULL, const char *PWD=NULL);	// Connect to the data source.
#endif
	void DisConnect();						// Disconnect from the data source
	BOOL Exec(LPCTSTR szSQL);				// Execute the SQL statement.
	BOOL PrepareFetch();

	BOOL	PrepareQuery( const TCHAR * szQuery );

	BOOL	Execute( LPCTSTR lpszFormat, ... );

	int ExecGetInt(LPCTSTR szSQL);			// Execute the SQL statement and read the first column as an integer
	void ExecGetStr(LPCTSTR szSQL, char *buf);		// Execute the SQL statement and read the first column as a string
	BOOL Fetch();						// Fetch one row
	void Clear();							// Release cursor and unbind
	void ClearParam();						// Initialize parameters



	bool					IsValidColumn( char *szName );


	int						GetInt(int nCol);					// Read integer column
	int						GetInt(char *sCol);					// Read integer column

	__int64					GetInt64( int nCol );
	__int64					GetInt64( char* sCol );

	EXPINTEGER				GetExpInteger( int nCol );
	EXPINTEGER				GetExpInteger(	char* sCol );
	SERIALNUMBER			GetSerialNumber( int nCol );
	SERIALNUMBER			GetSerialNumber( char* sCol );

	float					GetFloat(int nCol);					// Read real-number column
	float					GetFloat(char *sCol);				// Read real-number column
	char					GetChar(int nCol);					// Read real-number column
	char					GetChar(char *sCol);				// Read real-number column
	void					GetStr(int nCol, char *buf, size_t cchBuf);		// Read string column
	void					GetStr(char *sCol, char *buf, size_t cchBuf);		// Read string column

	//---------------------------------------------------------------------------------------------
	void					makeFullColName( char * szFullColName, const size_t uCCh, const char * szCol );
		

	int						GetIntFromTbl(char *sCol);					// Read integer column
	__int64					GetInt64FromTbl( char* sCol );
	EXPINTEGER				GetExpIntegerFromTbl( char* sCol );
	SERIALNUMBER			GetSerialNumberFromTbl( char* sCol );
	float					GetFloatFromTbl(char *sCol);				// Read real-number column
	char					GetCharFromTbl(char *sCol);				// Read real-number column
	void					GetStrFromTbl(char *sCol, char *buf, size_t cchBuf);	// Read string column


	int ReadBlob(LPCTSTR szSQL, void *buf);
	void WriteBlob(LPCTSTR szSQL, void *buf, int size);

	BOOL	BindParameterByte( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );

	BOOL	BindParameterShort( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );
	BOOL	BindParameterUShort( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );

	BOOL	BindParameterInt( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );
	BOOL	BindParameterUInt( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );

	BOOL	BindParameterInt64( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );
	BOOL	BindParameterUInt64( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );

	BOOL	BindParameterFloat( SQLSMALLINT ParamType, SQLPOINTER ParameterValuePtr );

	BOOL	BindParameterChar( SQLSMALLINT ParamType, SQLUINTEGER ColumnSize, SQLPOINTER ParameterValuePtr );
	BOOL	BindParameterVarChar( SQLSMALLINT ParamType, SQLUINTEGER ColumnSize, SQLPOINTER ParameterValuePtr );


// 	BOOL BindParameter(SQLUSMALLINT parameterNumber,
//                            SQLSMALLINT inputOutputType,
//                            SQLSMALLINT valueType,
//                            SQLSMALLINT parameterType,
//                            SQLUINTEGER columnSize,
//                            SQLSMALLINT decimalDigits,
//                            SQLPOINTER  parameterValuePtr,
//                            SQLINTEGER bufferLength,
//                            SQLINTEGER *strLen_or_IndPtr);
	
	BOOL MoreResults( void );

	void WriteLogFile(const char *strLog,...);
	static BOOL EnableConnectionPooling();


public:

	struct FLColumnInfo
	{
		enum				{		DB_STR_MAX = 31, 	};
		//const size_t		

		char				szCatalog[ DB_STR_MAX ];		
		char				szSchema[ DB_STR_MAX ];			
		char				szTableName[ DB_STR_MAX ];		
		char				szColumnName[ DB_STR_MAX ];		
		SQLSMALLINT			shDataType;				
		char				szDataTypeName[ DB_STR_MAX ];	
		SQLINTEGER			nColSize;					
		SQLINTEGER			nBufferLen;				
		SQLSMALLINT			shDecimalDigits;			
		SQLSMALLINT			shNumPrecRadix;			
		SQLSMALLINT			shNullAble;				
		char				szRemark[ DB_STR_MAX ];			
		char				szColumnDefault[ DB_STR_MAX ];	
		SQLSMALLINT			shSqlDataType;			
		SQLSMALLINT			shSqlDataTypeSub;		
		SQLSMALLINT			shCharOctetLen;			
		SQLSMALLINT			shOrdinalPosition;		
		char				szIsNullAble[ DB_STR_MAX ];		
	};


	typedef					std::vector< FLColumnInfo >		ColumnInfoVec;
	BOOL					GetColumns( SQLCHAR * szTable, ColumnInfoVec & o_vecColumnInfo );
};
// TODO: Separate the module 
// Decrypt the encrypted token to get the password.
// Example: token - 3A08DB22
extern BOOL GetPWDFromToken( const char* szToken, char* szPWD );
#endif