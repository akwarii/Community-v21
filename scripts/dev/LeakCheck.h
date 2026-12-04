// Force-included into every C++ file of the leak check build (scripts/dev/Leak.targets). Not part of the game.
// Switches on the CRT debug heap's leak report at process exit and sends it to the file named by the environment
// variable FLYFF_LEAK_FILE (default: leaks.txt in the working directory). Needs the debug CRT (/MDd) and a normal exit:
// the servers must be closed (WM_CLOSE), not killed (leakcheck.ps1 does that).
// Only C/CRT headers: windows.h here would change the include order (winsock) of the game files.
#pragma once
#if defined( __cplusplus ) && defined( _DEBUG )
#pragma warning( push )
#pragma warning( disable : 4996 )
#include <crtdbg.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>

namespace flyff_leakcheck
{
inline bool Init()
{
	const char* path = getenv( "FLYFF_LEAK_FILE" );
	FILE* f = fopen( path && *path ? path : "leaks.txt", "w" );
	if( f )
	{
		_CrtSetReportMode( _CRT_WARN, _CRTDBG_MODE_FILE );
		// the CRT closes f before the leak dump at exit: the report goes to a duplicate descriptor
		_HFILE h = (_HFILE)_get_osfhandle( _dup( _fileno( f ) ) );
		_CrtSetReportFile( _CRT_WARN, h );
		// CRT assert()/_ASSERT and CRT errors would also open a modal dialog: they go to the same file
		_CrtSetReportMode( _CRT_ASSERT, _CRTDBG_MODE_FILE );
		_CrtSetReportFile( _CRT_ASSERT, h );
		_CrtSetReportMode( _CRT_ERROR, _CRTDBG_MODE_FILE );
		_CrtSetReportFile( _CRT_ERROR, h );
	}
	_CrtSetDbgFlag( _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG ) | _CRTDBG_LEAK_CHECK_DF );
	return true;
}
// one instance for the whole module (C++17 inline variable), constructed before main/WinMain
inline const bool g_initialized = Init();

// The game's FLASSERT shows a modal MessageBox, which hangs an unattended run. It is only defined by FLAssert.h when nobody did,
// so this flavour replaces it by a logger: every failing assertion site is written once to <FLYFF_LEAK_FILE>.asserts, the run goes on.
inline void Assert( bool ok, const char* expr, const char* file, int line )
{
	if( ok )
		return;
	static const char* seenFile[512];
	static int seenLine[512];
	static int seenCount = 0;
	for( int i = 0; i < seenCount; ++i )
		if( seenLine[i] == line && seenFile[i] == file )
			return;
	if( seenCount < 512 )
	{
		seenFile[seenCount] = file;
		seenLine[seenCount++] = line;
	}
	const char* path = getenv( "FLYFF_LEAK_FILE" );
	char name[1024];
	_snprintf( name, sizeof( name ), "%s.asserts", path && *path ? path : "leaks.txt" );
	if( FILE* f = fopen( name, "a" ) )
	{
		fprintf( f, "%s(%d): assertion failed: %s\n", file, line, expr );
		fclose( f );
	}
}
}
#pragma warning( pop )

#define FLASSERT( bExp ) ::flyff_leakcheck::Assert( !!( bExp ), #bExp, __FILE__, __LINE__ )
#endif
