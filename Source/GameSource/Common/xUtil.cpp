#include "stdafx.h"
#include <direct.h>
#include "xUtil.h"
#include <lang.h>

#include "..\CommonDefine\FLFileEncryption.h"
////////////////////////////////////////////////////////////////////////////////////
// global variable
////////////////////////////////////////////////////////////////////////////////////

int				g_nMaxTri = 0;
static BOOL		g_bShowMsgBox	= TRUE;
LARGE_INTEGER	g_llFreq;
DWORD			g_next;
char			g_szWorkDir[256];		// Working folder
char			g_szExeDir[256];		// Executable path
OSTYPE			g_osVersion = WINDOWS_UNKNOWN;

static BOOL		g_b2ndPassWord = FALSE;

////////////////////////////////////////////////////////////////////////////////////
// global functions
////////////////////////////////////////////////////////////////////////////////////

DWORD xRandom( DWORD min, DWORD max /* max : max -1 */ )
{
	if( max > min )
		return min + xRandom( max - min );
	else
		return min;
}


float xRandomF( float num )
{
	return ((float)rand() / (float)RAND_MAX) * (float)num;
}

void	xSRand( DWORD seed )
{
   g_next = seed;
}

void	GetFileName( LPCTSTR szSrc, LPTSTR szFileName, size_t cchFileName )
{
	int	len, i;
	// Extract only the file name.
	i	= len	= strlen( szSrc );		// Read the full name length
	while( i-- )
	{	// Scan the string from the end to find where \ appears.
		if( szSrc[i] == '\\' )
		{
			FLStrcpy( szFileName, cchFileName, szSrc + i + 1 );	// Use from the cell after \ as the file name
			break;
		}
		if( i == 0 )		// If \ did not appear even after searching to the end, use it as is
			FLStrcpy( szFileName, cchFileName, szSrc );
	}
}

void	GetFileTitle( LPCTSTR szSrc, LPTSTR szFileTitle, size_t cchFileTitle )
{
	int		len, i;
	GetFileName( szSrc, szFileTitle, cchFileTitle );		// Separate the path

	// Extract the file name.
	len	= strlen( szFileTitle );	// Read the full name length
	for( i = 0; i < len; i ++ )
	{
		if( szFileTitle[i] == '.' )
			break;
	}
	szFileTitle[i]	= '\0';
}


void	GetFileExt( LPCTSTR szSrc, LPTSTR szFileExt, size_t cchFileExt )
{
	int		len, i;
	len	= strlen( szSrc );		// Read the full name length
	i	= len;
	while( i-- )
	{	// Scan the string from the end to find where . appears.
		if( szSrc[i] == '.' )
		{
			FLStrcpy( szFileExt, cchFileExt, szSrc + i + 1 );	// Use from the cell after . as the extension
			break;
		}
	}
}

void	GetFilePath( LPCTSTR szSrc, LPTSTR szFilePath, size_t cchFilePath )
{
	int len	= strlen( szSrc );	// Get the full name length
	// Found the last \ (backslash)
	int i = len-1;
	for( ; i >= 0; i -- )
	{
		if( szSrc[i] == '\\' )
			break;
	}
	FLStrncpy( szFilePath, cchFilePath, szSrc, i+1 );		// Copy only the path part
}


//Display CPU information.
#ifdef __CLIENT
static	char	_szTempBuff[256];
LPCTSTR GetCPUInfo( void ) 
{
	CRegKey rg;
	DWORD dwCount;

	memset( _szTempBuff, 0, sizeof(_szTempBuff ) );
	
/*	if( rg.Open( HKEY_LOCAL_MACHINE, "Hardware\\Description\\System\\CentralProcessor\\0" ) == ERROR_SUCCESS ) 
	{
		if( rg.QueryValue( _szTempBuff, "ProcessorNameString", &dwCount ) != ERROR_SUCCESS )
			if( rg.QueryValue( _szTempBuff, "Identifier", &dwCount ) != ERROR_SUCCESS )
				strcpy( _szTempBuff, "unknown" );
	} else
	{
		strcpy( _szTempBuff, "unknown" );
	}
		
	rg.Close();
*/
	HKEY hKey;
	if( RegOpenKeyEx( HKEY_LOCAL_MACHINE, "Hardware\\Description\\System\\CentralProcessor\\0", 0, KEY_READ, &hKey ) == ERROR_SUCCESS )
	{
		dwCount = sizeof( _szTempBuff );
		if ( RegQueryValueEx( hKey, "ProcessorNameString", NULL, NULL, (LPBYTE)_szTempBuff, &dwCount ) != ERROR_SUCCESS )
			if ( RegQueryValueEx( hKey, "Identifier", NULL, NULL, (LPBYTE)_szTempBuff, &dwCount ) != ERROR_SUCCESS )
				FLStrcpy( _szTempBuff, _countof( _szTempBuff ), "unknown" );
	}
	else
		FLStrcpy( _szTempBuff, _countof( _szTempBuff ), "unknown" );

	RegCloseKey( hKey );

	OSVERSIONINFO versionInformation;
	versionInformation.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	
	BOOL b = GetVersionEx( &versionInformation );
	if( b )
	{
		FLStrcat( _szTempBuff, _countof( _szTempBuff ), " " );
		switch( versionInformation.dwMajorVersion ) 
		{
		case 3:
			FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows NT 3.51 " );
			g_osVersion = WINDOWS_NT351;
			break;
		case 4:
			switch( versionInformation.dwMinorVersion )
			{
			case 0:		
				if( versionInformation.dwPlatformId == VER_PLATFORM_WIN32_NT )
				{
					FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows NT 4.0 " );
					g_osVersion = WINDOWS_NT;
				}
				else
				{
					FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows 95 " );	
					g_osVersion = WINDOWS_95;
				}
				break;
			case 10:	FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows 98 " );	g_osVersion = WINDOWS_98;	break;
			case 90:	FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows Me " );	g_osVersion = WINDOWS_ME;	break;
			}
			break;
		case 5:
			switch( versionInformation.dwMinorVersion )
			{
			case 0:		FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows 2000 " );	g_osVersion = WINDOWS_2000;	break;
			case 1:		FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows XP " );	g_osVersion = WINDOWS_XP;	break;
			case 2:		FLStrcat( _szTempBuff, _countof( _szTempBuff ), "Windows Server 2003 family " );	g_osVersion = WINDOWS_SERVER_2003;	break;
				
			}
			break;
		}
		if( versionInformation.szCSDVersion[0] )
			FLStrcat( _szTempBuff, _countof( _szTempBuff ), versionInformation.szCSDVersion );

	}
	return _szTempBuff;
}
#endif // client

//int StringFind( const char* string, int c )
//{
//	const char* pdest = strchr( string, c );
//	return ( pdest ) ? pdest - string : -1;
//}

void StringTrimRight( char* szString )
{
	// find beginning of trailing spaces by starting at beginning (DBCS aware)
	LPTSTR lpsz = szString;
	LPTSTR lpszLast = NULL;

	while (*lpsz != '\0')
	{
		if (_istspace(*lpsz))
		{
			if (lpszLast == NULL)
				lpszLast = lpsz;
		}
		else
			lpszLast = NULL;
		lpsz = _tcsinc(lpsz);
	}

	if (lpszLast != NULL)
	{
		// truncate at trailing space start
		*lpszLast = '\0';
	}
}

CString GetNumberFormatEx( LPCTSTR szNumber )
{
	FLASSERT( szNumber );

	CString str = _T( "" );

	if( szNumber != NULL )
	{
		int nLength = lstrlen( szNumber );	
		for( int i=nLength-1; i>=0; --i)
		{
			str.Insert(0, szNumber[i]);
			if( ((nLength-i) % 3) == 0 && i != 0 )
				str.Insert(0, ',' );
		}
	}
	
	return str;
}

void MakeEven( long& x )
{
	x ++;
	x &= (~0x01);
}

//int			VMessageBox( const UINT nType, const TCHAR * fmt, ... )
//{
//	//va_list args;
//	//va_start( args, fmt );
//
//	//TCHAR szOut[ 1024 ] = { 0 };
//	//FLVSPrintf( szOut, _countof( szOut ), fmt, args );
//	//va_end(args);
//
//	//return ::AfxMessageBox( szOut, nType );
//	return 0;
//}
