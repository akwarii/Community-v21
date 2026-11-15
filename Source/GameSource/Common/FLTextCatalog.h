#pragma once

#include <string>
#include <vector>

// Text catalog: every game text lives in Data/Resource/Text/<language>/<table>.csv (columns key,text; UTF-8) and the
// file Text/<language>/index.csv (columns file,scope) lists the tables in load order. scope is COMMON (client and
// servers), CLIENT or SERVER. The catalog replaces the *.strings tables listed in PreLoadText.txt and textClient.script.
// If a text is missing in the selected language the English catalog is used (fallback).
//
// The texts are converted from UTF-8 to the ANSI code page of the configured language when they are loaded, exactly like
// CScanner does for UTF-8 and UTF-16 data files.
class FLTextCatalog
{
public:
	struct Entry
	{
		std::string	key;
		std::string	text;		// ANSI (code page of the language)
		std::string	color;		// optional third column (textClient.csv: text colour of a TID_ key, e.g. 0xffff0000; empty = white)
	};

	// Loads the tables of `szLanguage` (a folder below Text/) that this program uses, in index order.
	// bServer selects the SERVER scope, otherwise the CLIENT scope. Returns false if no index could be read.
	static bool Load( const char* szLanguage, bool bServer, std::vector< Entry >& rEntries );

	// UTF-8 text in the ANSI code page of the configured language (what the game strings use).
	static std::string ToCodePage( const std::string& strUtf8 );

	// Folder name of a language (LANG_xxx value, e.g. "English"); "English" if unknown. Same names as the paths in Language/Languages.toml.
	static std::string LanguageFolder( int nLanguage );
};
