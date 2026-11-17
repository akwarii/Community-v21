
#include "StdAfx.h"
#include "FLScriptFileManager.h"


FLScriptFileManager::FLScriptFileManager()
{
	m_szResourcePath[ 0 ]	= '\0';
	m_szScriptPath[ 0 ]		= '\0';

	SetScriptPath();
}

FLScriptFileManager::~FLScriptFileManager()
{

}

FLScriptFileManager* FLScriptFileManager::GetInstance()
{
	static FLScriptFileManager sScriptFileManager;

	return & sScriptFileManager;
}

void	FLScriptFileManager::SetScriptPath( /*const TCHAR* pszResourcePath*/ )
{
	::GetCurrentDirectory( _countof( m_szResourcePath ), m_szResourcePath );

	TCHAR szScriptDirName[ _MAX_PATH ]	= { 0, };

#ifdef __SERVER
	FLStrcpy( szScriptDirName, _countof( szScriptDirName ), "" );
#else // !__SERVER
	FLStrcpy( szScriptDirName, _countof( szScriptDirName ), "" );
#endif // __SERVER

	FLSPrintf( m_szScriptPath, _countof( m_szScriptPath ), "%s\\%s", m_szResourcePath, szScriptDirName );

	CreateDir( m_szResourcePath, szScriptDirName );
}

// DWORD	FLScriptFileManager::GetOrder( const TCHAR* pszKey ) const
//

bool	FLScriptFileManager::CreateDir( const TCHAR* pszPath, const TCHAR* pszDirName ) const
{
	if( pszPath == NULL || pszDirName == NULL )
	{
		return false;
	}

	TCHAR szCreateDirPath[ _MAX_PATH ]	= { 0, };
	FLStrcpy( szCreateDirPath, _countof( szCreateDirPath ), pszPath );

	// Check whether the directory to create has subfolders.
	CString strDirName	= pszDirName;

	const bool bExistSubDir	= ( strDirName.Find( "\\") < 0 && strDirName.Find( "/") < 0 ) ? false : true;
	if( bExistSubDir == true )		// A subfolder exists.
	{
		TCHAR szDirName[ _MAX_PATH ]	= { 0, };
		FLStrcpy( szDirName, _countof( szDirName ), pszDirName );

		TCHAR szSeps[]		= _T( "\\/" );
		TCHAR* pszToken		= NULL;
		TCHAR* pszNextToken	= NULL;

		pszToken	= _tcstok_s( szDirName, szSeps, &pszNextToken );

		while( pszToken != NULL )
		{
			FLSPrintf( szCreateDirPath, _countof( szCreateDirPath ), "%s\\%s", szCreateDirPath, pszToken );
			if( ::CreateDirectory( szCreateDirPath, NULL ) == FALSE && ::GetLastError() != ERROR_ALREADY_EXISTS )
			{
				return false;
			}

			pszToken	= _tcstok_s( NULL, szSeps, &pszNextToken );
		}
	}
	else							// Just a single directory..
	{
		FLSPrintf( szCreateDirPath, _countof( szCreateDirPath ), "%s\\%s", szCreateDirPath, pszDirName );
		if( ::CreateDirectory( szCreateDirPath, NULL ) == FALSE && ::GetLastError() != ERROR_ALREADY_EXISTS )
		{
			return false;
		}
	}

	return true;
}

void	FLScriptFileManager::GetScriptFileFullPath( TCHAR* pszFullPath, size_t size, const TCHAR* pszFileName ) const
{
	if( pszFullPath == NULL || pszFullPath == NULL )
	{
		FLASSERT( 0 );
		return;
	}

	FLSPrintf( pszFullPath, size, "%s\\%s", m_szScriptPath, pszFileName );
}
