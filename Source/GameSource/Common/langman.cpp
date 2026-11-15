
#include "StdAfx.h"
#include "langman.h"
#include "FLTextCatalog.h"
#include "FLToml.h"


//---------------------------------------------------------------------------------------------
// Constructor
//---------------------------------------------------------------------------------------------
CLangMan::CLangMan()
{
}


//---------------------------------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------------------------------
CLangMan::~CLangMan()
{
	for( ItorLanguageData Itor = m_mapLanguageData.begin(); Itor != m_mapLanguageData.end(); ++Itor )
	{
		PLANG_DATA pLangData = Itor->second;
		FLERROR_ASSERT_LOG_DO( pLangData, continue, _T("[Language Manager] Language info pointer is invalid. Delete ignored") );

		SAFE_DELETE( pLangData );
	}

	m_mapLanguageData.clear();
}


//---------------------------------------------------------------------------------------------
// Load
// param	: lpszFileName ( currently : Language/Languages.toml )
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CLangMan::Load( LPCTSTR lpszFileName )
{
	FLERROR_ASSERT_LOG_RETURN( lpszFileName, FALSE, _T("[Language Manager] Cannot load file.") );

	// Language/Languages.toml: one [[language]] per LANG_ value, its fonts as [[language.font]]; strings are UTF-8 and are
	// converted to the code page of the configured language (as the scanner did)
	FLToml kToml;
	if( kToml.Load( lpszFileName ) == false )
		FLERROR_ASSERT_LOG_RETURN( lpszFileName, FALSE, _T("[Language Manager] Failed to read [ %s ]."), lpszFileName );

	const std::vector< FLTomlTable > vecLanguages = kToml.Tables( "language" );
	for( size_t nLang = 0; nLang < vecLanguages.size(); ++nLang )
	{
		const FLTomlTable& kLang = vecLanguages[ nLang ];
		if( kLang.Need( "id" ) == false )
			continue;
		const DWORD dwLang = static_cast< DWORD >( kLang.Int( "id" ) );

		PLANG_DATA	pData = new LANG_DATA();
		FLStrcpy( pData->szPath, _countof( pData->szPath ), FLTextCatalog::ToCodePage( kLang.String( "path" ) ).c_str() );
		FLStrcpy( pData->szFileName, _countof( pData->szFileName ), FLTextCatalog::ToCodePage( kLang.String( "file" ) ).c_str() );
		FLStrcpy( pData->szTitle, _countof( pData->szTitle ), FLTextCatalog::ToCodePage( kLang.String( "title" ) ).c_str() );
		FLStrcpy( pData->stFont.lfCaption.szFontFirst, _countof( pData->stFont.lfCaption.szFontFirst ), FLTextCatalog::ToCodePage( kLang.String( "font_first" ) ).c_str() );
		FLStrcpy( pData->stFont.lfCaption.szFontSecond, _countof( pData->stFont.lfCaption.szFontSecond ), FLTextCatalog::ToCodePage( kLang.String( "font_second" ) ).c_str() );
		pData->stFont.lfCaption.nDivTitle	= static_cast< CHAR >( kLang.Int( "div_title" ) );
		pData->stFont.lfCaption.nDivCaption	= static_cast< CHAR >( kLang.Int( "div_caption" ) );
		pData->stFont.fdLang.charset		= kLang.Int( "charset" );
		pData->stFont.fdLang.wCodePage		= static_cast< WORD >( kLang.Int( "code_page" ) );
		FLStrcpy( pData->stFont.fdLang.faceNT, _countof( pData->stFont.fdLang.faceNT ), FLTextCatalog::ToCodePage( kLang.String( "face_nt" ) ).c_str() );
		FLStrcpy( pData->stFont.fdLang.face9x, _countof( pData->stFont.fdLang.face9x ), FLTextCatalog::ToCodePage( kLang.String( "face_9x" ) ).c_str() );

		const std::vector< FLTomlTable > vecFonts = kLang.Tables( "font" );
		for( size_t nFont = 0; nFont < vecFonts.size(); ++nFont )
		{
			const FLTomlTable& kFont = vecFonts[ nFont ];
			FONT_INFO	stFontInfo;
			FLStrcpy( stFontInfo.szFont, _countof( stFontInfo.szFont ), FLTextCatalog::ToCodePage( kFont.String( "name" ) ).c_str() );
			stFontInfo.dwFontSize	= static_cast< DWORD >( kFont.Int( "size" ) );
			const std::vector< int > vecColor = kFont.Ints( "color" );
			const std::vector< int > vecBgColor = kFont.Ints( "bg_color" );
			if( vecColor.size() == 4 )
				stFontInfo.dwColor = D3DCOLOR_ARGB( vecColor[ 0 ], vecColor[ 1 ], vecColor[ 2 ], vecColor[ 3 ] );
			else
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s language %u font %u: color needs 4 values (A, R, G, B) ]" ), lpszFileName, dwLang, static_cast< UINT >( nFont ) );
			if( vecBgColor.size() == 4 )
				stFontInfo.dwBgColor = D3DCOLOR_ARGB( vecBgColor[ 0 ], vecBgColor[ 1 ], vecBgColor[ 2 ], vecBgColor[ 3 ] );
			else
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s language %u font %u: bg_color needs 4 values (A, R, G, B) ]" ), lpszFileName, dwLang, static_cast< UINT >( nFont ) );
			stFontInfo.nOutLine		= static_cast< DWORD >( kFont.Int( "outline" ) );
			stFontInfo.dwFlags		= static_cast< DWORD >( kFont.Int( "flags" ) );
			kFont.ReportUnused();

			pData->stFont.vecFontInfo.push_back( stFontInfo );
		}
		kLang.ReportUnused();

		m_mapLanguageData.insert(std::pair<DWORD, PLANG_DATA>( dwLang, pData ) );
	}

	return TRUE;
}


//---------------------------------------------------------------------------------------------
// Get Lang Data
// param	: dwLang
// return	: BOOL
//---------------------------------------------------------------------------------------------
LANG_DATA const * CLangMan::GetLangData( DWORD dwLang )
{
	ItorLanguageData Itor = m_mapLanguageData.find( dwLang );

	if( Itor == m_mapLanguageData.end() )
		FLERROR_ASSERT_LOG_RETURN( NULL, NULL, _T("[Language Manager] Cannot find language info - [ %u ]."),  dwLang );


	PLANG_DATA pLangData = Itor->second;
	FLERROR_ASSERT_LOG_RETURN( pLangData, NULL, _T("[Language Manager] Language info pointer is invalid - [ %u ]."),  dwLang );

	return pLangData;
}


//---------------------------------------------------------------------------------------------
// Get Instance
// param	: void
// return	: CLangMan*
//---------------------------------------------------------------------------------------------
CLangMan* CLangMan::GetInstance( void )
{
	static CLangMan	sLocal;
	return &sLocal;
}
