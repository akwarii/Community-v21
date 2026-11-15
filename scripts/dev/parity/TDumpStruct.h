#pragma once
// Parity hook (scripts/dev/parity/README.md): include it in a loader with its full path, call TDumpStruct( "fmt", ... ) once per
// parsed record, compare the before/after dumps, then remove the include and the calls again (never commit them).
// Appends one line to $FLYFF_TABLE_DUMP_struct_<exe>.txt; does nothing when FLYFF_TABLE_DUMP is not set.
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <windows.h>

inline void TDumpStruct( const char* szFormat, ... )
{
	const char* szBase = getenv( "FLYFF_TABLE_DUMP" );
	if( szBase == NULL )
		return;
	char szExe[ MAX_PATH ] = { 0 };
	::GetModuleFileNameA( NULL, szExe, MAX_PATH );
	const char* szName = strrchr( szExe, '\\' );
	const std::string strPath = std::string( szBase ) + "_struct_" + ( szName ? szName + 1 : szExe ) + ".txt";
	FILE* pFile = fopen( strPath.c_str(), "a" );
	if( pFile == NULL )
		return;
	va_list args;
	va_start( args, szFormat );
	vfprintf( pFile, szFormat, args );
	va_end( args );
	fputc( '\n', pFile );
	fclose( pFile );
}
