#include "StdAfx.h"

#include "FLTextCatalog.h"
#include "scanner.h"
#include "file.h"

#include <unordered_map>

// csv-parser: single threaded and without SIMD, the tables are small and loaded once at start.
#define CSV_ENABLE_THREADS 0
#define CSV_NO_SIMD
// The game headers define macros with the names of constants inside the library (ERROR_OVERFLOW ...).
#pragma push_macro( "ERROR_NAN" )
#pragma push_macro( "ERROR_OVERFLOW" )
#pragma push_macro( "ERROR_FLOAT_TO_INT" )
#pragma push_macro( "ERROR_NEG_TO_UNSIGNED" )
#undef ERROR_NAN
#undef ERROR_OVERFLOW
#undef ERROR_FLOAT_TO_INT
#undef ERROR_NEG_TO_UNSIGNED
#include "../../../ThirdParty/csv-parser/csv.hpp"
#pragma pop_macro( "ERROR_NEG_TO_UNSIGNED" )
#pragma pop_macro( "ERROR_FLOAT_TO_INT" )
#pragma pop_macro( "ERROR_OVERFLOW" )
#pragma pop_macro( "ERROR_NAN" )

namespace
{
	const char*	DEFAULT_LANGUAGE	= "English";

	bool ReadWholeFile( const std::string& strPath, std::string& rContent )
	{
		CResFile file;		// on the client this also finds files packed in the data archives (a plain CFileIO elsewhere)
		if( file.Open( strPath.c_str(), "rb" ) == FALSE )
			return false;

		const long nLength = file.GetLength();
		if( nLength < 0 )
			return false;

		rContent.assign( static_cast< size_t >( nLength ), '\0' );
		if( nLength > 0 && file.Read( &rContent[ 0 ], static_cast< size_t >( nLength ) ) != 1 )
			return false;

		return true;
	}

	// UTF-8 -> UTF-16 -> ANSI code page of the language (same conversion as CScanner::WideToMultiByte)
	std::string Utf8ToAnsi( const std::string& strUtf8, UINT uCodePage )
	{
		bool bAscii = true;
		for( size_t i = 0; i < strUtf8.size(); ++i )
		{
			if( static_cast< unsigned char >( strUtf8[ i ] ) > 127 )
			{
				bAscii = false;
				break;
			}
		}
		if( bAscii )
			return strUtf8;

		const int nWide = ::MultiByteToWideChar( CP_UTF8, 0, strUtf8.c_str(), -1, NULL, 0 );
		if( nWide <= 0 )
			return strUtf8;

		std::vector< wchar_t > vecWide( static_cast< size_t >( nWide ) );
		::MultiByteToWideChar( CP_UTF8, 0, strUtf8.c_str(), -1, &vecWide[ 0 ], nWide );

		std::vector< char > vecAnsi( static_cast< size_t >( nWide ) * 4 + 8 );
		const int nResult = WideCharToMultiByteEx( uCodePage, 0, &vecWide[ 0 ], -1, &vecAnsi[ 0 ], static_cast< int >( vecAnsi.size() ), NULL, NULL );
		if( nResult <= 0 )
			return strUtf8;

		return std::string( &vecAnsi[ 0 ], static_cast< size_t >( nResult - 1 ) );
	}

	std::string TextRoot( const char* szLanguage )
	{
		return std::string( "Text/" ) + szLanguage + "/";
	}

	typedef std::vector< FLTextCatalog::Entry >	RowVector;		// text still UTF-8 here

	bool LoadCsv( const std::string& strPath, RowVector& rRows )
	{
		std::string strContent;
		if( ReadWholeFile( strPath, strContent ) == false )
			return false;

		try
		{
			csv::CSVFormat format;
			format.delimiter( ',' ).quote( '"' ).header_row( 0 );
			csv::CSVReader reader = csv::parse( strContent, format );
			for( csv::CSVRow& row : reader )
			{
				if( row.size() < 1 )
					continue;
				FLTextCatalog::Entry entry;
				entry.key = row[ 0 ].get< std::string >();
				if( row.size() > 1 )
					entry.text = row[ 1 ].get< std::string >();
				if( row.size() > 2 )
					entry.color = row[ 2 ].get< std::string >();
				rRows.push_back( entry );
			}
		}
		catch( const std::exception& e )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TEXT CATALOG: failed to parse %s: %s ]" ), strPath.c_str(), e.what() );
			return false;
		}
		return true;
	}

	// All tables of one language visible to this program, in index order.
	bool LoadLanguage( const char* szLanguage, bool bServer, UINT uCodePage, std::vector< FLTextCatalog::Entry >& rEntries )
	{
		const std::string strRoot = TextRoot( szLanguage );

		RowVector vecIndex;		// key = file, text = scope
		if( LoadCsv( strRoot + "index.csv", vecIndex ) == false )
			return false;

		for( size_t i = 0; i < vecIndex.size(); ++i )
		{
			const std::string& strScope = vecIndex[ i ].text;
			if( strScope != "COMMON" && strScope != ( bServer ? "SERVER" : "CLIENT" ) )
				continue;

			RowVector vecRows;
			if( LoadCsv( strRoot + vecIndex[ i ].key, vecRows ) == false )
			{
				FLWARNING_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD TEXT FILE. TextFileName:(%s) ]" ), ( strRoot + vecIndex[ i ].key ).c_str() );
				continue;
			}

			for( size_t j = 0; j < vecRows.size(); ++j )
			{
				vecRows[ j ].text = Utf8ToAnsi( vecRows[ j ].text, uCodePage );
				rEntries.push_back( vecRows[ j ] );
			}
		}
		return true;
	}
}

std::string FLTextCatalog::LanguageFolder( int nLanguage )
{
	// Same folder names as the paths in Language/Languages.toml. A fixed table: this runs before the language manager is loaded on some servers.
	static const char* const FOLDERS[] =
	{
		"Korean", "English", "Japanese", "Chinese", "Thailand", "Taiwan", "German", "Spanish",
		"French", "HongKong", "Portuguese", "Vietnam", "Russian", "Philippines", "Indonesia"
	};

	if( nLanguage < 0 || nLanguage >= static_cast< int >( _countof( FOLDERS ) ) )
		return DEFAULT_LANGUAGE;
	return FOLDERS[ nLanguage ];
}

std::string FLTextCatalog::ToCodePage( const std::string& strUtf8 )
{
	return Utf8ToAnsi( strUtf8, static_cast< UINT >( g_xFlyffConfig->GetCodePage() ) );
}

bool FLTextCatalog::Load( const char* szLanguage, bool bServer, std::vector< Entry >& rEntries )
{
	const UINT uCodePage = static_cast< UINT >( g_xFlyffConfig->GetCodePage() );

	// the English catalog is the base; another language only replaces or adds texts (fallback to English)
	std::vector< Entry > vecBase;
	const bool bBaseLoaded = LoadLanguage( DEFAULT_LANGUAGE, bServer, uCodePage, vecBase );
	if( bBaseLoaded == false )
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TEXT CATALOG: no index for the default language (%s) ]" ), DEFAULT_LANGUAGE );

	if( _stricmp( szLanguage, DEFAULT_LANGUAGE ) != 0 )
	{
		std::vector< Entry > vecLang;
		if( LoadLanguage( szLanguage, bServer, uCodePage, vecLang ) == true )
		{
			std::unordered_map< std::string, Entry > mapLang;
			for( size_t i = 0; i < vecLang.size(); ++i )
				mapLang.insert( std::make_pair( vecLang[ i ].key, vecLang[ i ] ) );		// the first definition wins

			std::unordered_map< std::string, bool > mapUsed;
			for( size_t i = 0; i < vecBase.size(); ++i )
			{
				std::unordered_map< std::string, Entry >::const_iterator it = mapLang.find( vecBase[ i ].key );
				if( it != mapLang.end() )
				{
					vecBase[ i ].text = it->second.text;
					if( it->second.color.empty() == false )
						vecBase[ i ].color = it->second.color;
					mapUsed[ vecBase[ i ].key ] = true;
				}
			}
			for( size_t i = 0; i < vecLang.size(); ++i )
			{
				if( mapUsed.find( vecLang[ i ].key ) == mapUsed.end() )
					vecBase.push_back( vecLang[ i ] );
			}
		}
		else
		{
			FLWARNING_LOG( PROGRAM_NAME, _T( "[ TEXT CATALOG: language %s not found, using %s ]" ), szLanguage, DEFAULT_LANGUAGE );
		}
	}

	rEntries.swap( vecBase );
	return bBaseLoaded;
}
