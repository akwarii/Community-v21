
#ifndef __FLSCRIPTFILEMANAGER_H__
#define __FLSCRIPTFILEMANAGER_H__


class FLScriptFileManager
{
	public:
		FLScriptFileManager();
		~FLScriptFileManager();


		static FLScriptFileManager* GetInstance();


		void	SetScriptPath( /*const TCHAR* pszResourcePath*/ );

		void	GetScriptFileFullPath( TCHAR* pszFullPath, size_t size, const TCHAR* pszFileName ) const;


	private:
		bool	CreateDir( const TCHAR* pszPath, const TCHAR* pszDirName ) const;




	private:
		TCHAR	m_szResourcePath[ _MAX_PATH ];
		TCHAR	m_szScriptPath[ _MAX_PATH ];

};

#define		g_pScriptFileManager		FLScriptFileManager::GetInstance()

#endif // __FLSCRIPTFILEMANAGER_H__
