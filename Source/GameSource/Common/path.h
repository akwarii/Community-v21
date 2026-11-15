#ifndef __PATH_H
#define __PATH_H

CString MakePath( LPCTSTR lpszDirName, LPCTSTR lpszFileName );
CString MakePath( LPCTSTR lpDir, DWORD dwLan, LPCTSTR lpFile );
void MakePath( CString& strFullPath, LPCTSTR lpszDirName, LPCTSTR lpszFileName );
void MakePath( TCHAR* lpszFullPath, size_t cchFullPath, LPCTSTR lpszDirName, LPCTSTR lpszFileName );

// Downloaded asset folders (git-ignored) live in Assets\; tracked data folders are at the top of Data\Resource.
#define DIR_ASSETS       _T( "Assets\\"   )
#define DIR_AUDIO        _T( "Audio\\"   )
#define DIR_MUSIC        _T( "Assets\\Music\\"   )
#define DIR_SOUND        _T( "Assets\\Sound\\"   )
#define DIR_THEME        _T( "Assets\\Theme\\"  )
#define DIR_DEFAULT      _T( "Default\\"  )
#define DIR_TEXT         _T( "Text\\"  )
#define DIR_DIALOG       _T( "Dialog\\"  )
#define DIR_WORLD        _T( "Assets\\World\\"   )
#define DIR_WORLD_GUILDCOMBAT  _T( "Assets\\World\\WdGuildWar\\"   )
#define DIR_WORLDPLAY    _T( "Assets\\World\\Play\\"  )
#define DIR_WORLDTEX     _T( "Assets\\World\\Texture\\"  )
#define DIR_WORLDTEXMID  _T( "Assets\\World\\Texture\\"  )
#define DIR_WORLDTEXLOW  _T( "Assets\\World\\Texture\\"  )
#define DIR_WORLDTILE    _T( "Assets\\World\\Tile\\"   )
#define DIR_TEXTURE      _T( "Assets\\Texture\\" )
#define DIR_FONT         _T( "Assets\\Font\\"    )
#define DIR_MODEL        _T( "Assets\\Model\\"   )
#define DIR_ASE		     _T( "Assets\\Model\\Ase\\"   )
#define DIR_MODELTEX     _T( "Assets\\Model\\Texture\\"   )
#define DIR_MODELTEXMID  _T( "Assets\\Model\\Texture\\"   )
#define DIR_MODELTEXLOW  _T( "Assets\\Model\\Texture\\"   )
#define DIR_ICON         _T( "Assets\\Icon\\" )
#define DIR_ITEM         _T( "Assets\\Item\\" )
#define DIR_EFFECT       _T( "Assets\\Effect\\" )
#define DIR_WEATHER      _T( "Assets\\Weather\\"   )
#define DIR_INFO         _T( "Window\\Info\\"   )	// the window info texts (UTF-8 .txt, CScanner::LoadUtf8Text)
#define DIR_CLIENT       _T( "Window\\"   )	// window texts, help and guide data (the old Client folder)
#define DIR_SFX          _T( "Assets\\Sfx\\"   )
#define DIR_SFXTEX       _T( "Assets\\Sfx\\Texture\\"   )
#define DIR_LOGO         _T( "Assets\\Model\\Logo\\"   )
#ifdef __BS_EFFECT_LUA
#define DIR_SFXLUA		 _T( "Assets\\Sfx\\Scripts\\" )
#endif //__BS_EFFECT_LUA
#endif
