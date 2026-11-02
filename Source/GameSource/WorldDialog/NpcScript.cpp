#include "StdAfx.h"
#include "NpcScript.h"

// csv-parser: single threaded and without SIMD. The game headers define macros named like constants inside the library.
#define CSV_ENABLE_THREADS 0
#define CSV_NO_SIMD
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

/////////////////////////////////////////////////////////////////////////////
// extern functions
/////////////////////////////////////////////////////////////////////////////
extern		void InitFunctions();
extern		PFN GetFunction( const char* szFunction );

/////////////////////////////////////////////////////////////////////////////
// global variable
/////////////////////////////////////////////////////////////////////////////
static map< string, int >	g_mapKey;
static vector<string>		g_strings;
static int g_nLanguage;


static map< string, FLExecuter_Sequence * >		g_mapExternFunc;
static CNpcScript			g_kNPCScript;

/////////////////////////////////////////////////////////////////////////////
// global functions
/////////////////////////////////////////////////////////////////////////////
LPCTSTR						GetDialogText( DWORD dwText );
BOOL						LoadDialogText( LPCTSTR szFile );
BOOL						InitDLL( LPCTSTR szFile );
int							GetKeyIndex( const char * szKey );

bool						CompileScript( FLCStyleReader & script );
bool						FindNPCFunction( const string & func );
bool						CallNPCFunction( /*CNpcScript & kNPCScript,*/ const string & func );

CNpcScript &				GetNPCScriptInstance()
{
	return g_kNPCScript;
}

//#define SAFE_DELETE_ARRAY(p) { if(p) { delete[](p); (p)=NULL; } }

// Vietnamese handling
// Unicode to 1258: [precomposed Unicode] -> [decomposed Unicode] -> [CodePage 1258 ANSI compatible code]
// 1258 to Unicode: [CodePage 1258 ANSI compatible code] -> [decomposed Unicode] -> [precomposed Unicode]

namespace VTN
{
	wchar_t wVTNToneChar[24][6] = {

		/*--------Precomposed characters------------Various*/
		{0x00c1, 0x00c0, 0x1ea2, 0x00c3, 0x1ea0,    0x0041},
		{0x00e1, 0x00e0, 0x1ea3, 0x00e3, 0x1ea1,    0x0061},
		{0x1eae, 0x1eb0, 0x1eb2, 0x1eb4, 0x1eb6,    0x0102},
		{0x1eaf, 0x1eb1, 0x1eb3, 0x1eb5, 0x1eb7,    0x0103},
		{0x1ea4, 0x1ea6, 0x1ea8, 0x1eaa, 0x1eac,    0x00c2},
		{0x1ea5, 0x1ea7, 0x1ea9, 0x1eab, 0x1ead,    0x00e2},
		{0x00c9, 0x00c8, 0x1eba, 0x1ebc, 0x1eb8,    0x0045},
		{0x00e9, 0x00e8, 0x1ebb, 0x1ebd, 0x1eb9,    0x0065},
		{0x1ebe, 0x1ec0, 0x1ec2, 0x1ec4, 0x1ec6,    0x00ca},
		{0x1ebf, 0x1ec1, 0x1ec3, 0x1ec5, 0x1ec7,    0x00ea},
		{0x00cd, 0x00cc, 0x1ec8, 0x0128, 0x1eca,    0x0049},
		{0x00ed, 0x00ec, 0x1ec9, 0x0129, 0x1ecb,    0x0069},
		{0x00d3, 0x00d2, 0x1ece, 0x00d5, 0x1ecc,    0x004f},
		{0x00f3, 0x00f2, 0x1ecf, 0x00f5, 0x1ecd,    0x006f},
		{0x1ed0, 0x1ed2, 0x1ed4, 0x1ed6, 0x1ed8,    0x00d4},
		{0x1ed1, 0x1ed3, 0x1ed5, 0x1ed7, 0x1ed9,    0x00f4},
		{0x1eda, 0x1edc, 0x1ede, 0x1ee0, 0x1ee2,    0x01a0},
		{0x1edb, 0x1edd, 0x1edf, 0x1ee1, 0x1ee3,    0x01a1},
		{0x00da, 0x00d9, 0x1ee6, 0x0168, 0x1ee4,    0x0055},
		{0x00fa, 0x00f9, 0x1ee7, 0x0169, 0x1ee5,    0x0075},
		{0x1ee8, 0x1eea, 0x1eec, 0x1eee, 0x1ef0,    0x01af},
		{0x1ee9, 0x1eeb, 0x1eed, 0x1eef, 0x1ef1,    0x01b0},
		{0x1ef2, 0x00dd, 0x1ef6, 0x1ef8, 0x1ef4,    0x0059},
		{0x1ef3, 0x00fd, 0x1ef7, 0x1ef9, 0x1ef5,    0x0079}
	};

	wchar_t wVTNCombiningDia[5] = {0x0301, 0x0300, 0x0309, 0x0303, 0x0323};
}



int g_nKeys[] = {
	0,
	1,
	2,
	3,
	4,
	5,
	6,
	7,
	8,
	9,
	10,
	11,
	12,
	13,
	14,
	15,
	16,
	17,
	18,
	19,
	20,
	21,
	22,
	23,
	24,
	25,
	26,
	27,
	28,
	29,
	30,
	31,
	32,
	33,
	34,
	35,
	36,
	37,
	38,
	39,
	40,
	41,
	42,
	43,
	865,
	866,
};

BOOL MakeKeyIndex()
{
	int n = sizeof(g_nKeys) / sizeof(g_nKeys[0]);
	for( int i=0; i<n; ++i )
	{
		int nIndex = g_nKeys[i];
		const char* szText = GetDialogText( nIndex );

		if( szText[0] != '\0' )
			g_mapKey.insert( make_pair( szText, nIndex ) );
		else
			return FALSE;
	}
	return TRUE;
}

int GetKeyIndex( const char * szKey )
//int GetKeyIndex( const string & szKey )
{
	map< string, int >::iterator it = g_mapKey.find( szKey );
	if( it != g_mapKey.end() )
		return it->second;
	else
		return -1;
}

bool GetTone(wchar_t input, int* pnLetterLine, int* pnTone)
{
	using namespace VTN;

	for(int i=0; i<24; i++)
	{
		for(int j=0; j<5; j++)
		{
			if(wVTNToneChar[i][j] == input)
			{
				if(pnLetterLine != NULL && pnTone != NULL)
				{
					*pnLetterLine = i;
					*pnTone = j;
					return true;
				}
			}
		}
	}

	return false;
}

// Precomposed Unicode -> decomposed Unicode
void DecomposeString(wchar_t* pwSrc, wchar_t* pwDest, int nSize)
{
	using namespace VTN;

	if(pwSrc == NULL || pwDest == NULL || nSize <= 0)
		return;

	int nLetterLine;
	int nTone;

	for(int i=0; i<nSize; i++)
	{
		if(GetTone(*pwSrc, &nLetterLine, &nTone))
		{
			*pwDest = wVTNToneChar[nLetterLine][5];
			++pwDest;
			*pwDest = wVTNCombiningDia[nTone];
		}
		else
		{
			*pwDest = *pwSrc;
		}
		++pwSrc;
		++pwDest;
	}
}

int WideCharToMultiByteEx(
						  UINT     CodePage,
						  DWORD    dwFlags,
						  LPCWSTR  lpWideCharStr,
						  int      cchWideChar,
						  LPSTR    lpMultiByteStr,
						  int      cchMultiByte,
						  LPCSTR   lpDefaultChar,
						  LPBOOL   lpUsedDefaultChar)
{
	int nLength;
	if(g_nLanguage == LANG_VTN && lpMultiByteStr != NULL && cchMultiByte > 0)
	{
		int nSize = wcslen((LPCWSTR)lpWideCharStr);
		wchar_t* pwSrc = new wchar_t[nSize+1];
		wchar_t* pwDest = new wchar_t[(nSize*2)+1];
		memcpy(pwSrc, lpWideCharStr, sizeof(wchar_t)*(nSize+1));
		DecomposeString(pwSrc, pwDest, nSize+1);
		nLength = WideCharToMultiByte(CodePage, dwFlags, pwDest, cchWideChar, lpMultiByteStr, cchMultiByte, lpDefaultChar, lpUsedDefaultChar);
		SAFE_DELETE_ARRAY(pwSrc);
		SAFE_DELETE_ARRAY(pwDest);
	}
	else
		nLength = WideCharToMultiByte(CodePage, dwFlags, lpWideCharStr, cchWideChar, lpMultiByteStr, cchMultiByte, lpDefaultChar, lpUsedDefaultChar);

	return nLength;
}

//-----------------------------------------------------------------------------------------------------------------------------------//

//CNpcScript & CNpcScript::GetInstance()

//@@@@@ Not satisfied with this
int CNpcScript::CallIncomeFunc( /*CNpcScript & kNPCScript,*/ const char * szFunc, const vector< int > & args )
{
	if( ::strcmp( "GetSrcId", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetSrcId();
	}
	if( ::strcmp( "GetDstId", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetDstId();
	}
	if( ::strcmp( "NpcId", szFunc ) == 0 )
	{
		return /*kNPCScript.*/NpcId();
	}
	if( ::strcmp( "Say", szFunc ) == 0 )
	{
		/*kNPCScript.*/Say( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "Speak", szFunc ) == 0 )
	{
		/*kNPCScript.*/Speak( args.at( 0 ), args.at( 1 ) );
		return 0;
	}
	if( ::strcmp( "Random", szFunc ) == 0 )
	{
		return /*kNPCScript.*/Random( args.at( 0 ) );
	}
	if( ::strcmp( "Replace", szFunc ) == 0 )
	{
		/*kNPCScript.*/Replace( args.at( 0 ), args.at( 1 ), args.at( 2 ), args.at( 3 ) );
		return 0;
	}
	if( ::strcmp( "GetPlayerLvl", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetPlayerLvl();
	}
	if( ::strcmp( "GetPlayerJob", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetPlayerJob();
	}
	if( ::strcmp( "GetQuestState", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetQuestState( args.at( 0 ) );
	}
	if( ::strcmp( "IsSetQuest", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsSetQuest( args.at( 0 ) );
	}
	if( ::strcmp( "CreateItem", szFunc ) == 0 )
	{
		/*kNPCScript.*/CreateItem( args.at( 0 ), args.at( 1 ) );
		return 0;
	}
	if( ::strcmp( "RemoveGold", szFunc ) == 0 )
	{
		/*kNPCScript.*/RemoveGold( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "GetPlayerGold", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetPlayerGold();
	}
	if( ::strcmp( "IsGuildQuest", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsGuildQuest( args.at( 0 ) );
	}
	if( ::strcmp( "GetGuildQuestState", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetGuildQuestState( args.at( 0 ) );
	}
	if( ::strcmp( "IsWormonServer", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsWormonServer();
	}
	if( ::strcmp( "MonHuntStart", szFunc ) == 0 )
	{
		return /*kNPCScript.*/MonHuntStart( args.at( 0 ), args.at( 1 ), args.at( 2 ), args.at( 3 ) );
	}
	if( ::strcmp( "MonHuntStartParty", szFunc ) == 0 )
	{
		return /*kNPCScript.*/MonHuntStartParty( args.at( 0 ), args.at( 1 ), args.at( 2 ), args.at( 3 ) );
	}
	if( ::strcmp( "RemoveItem", szFunc ) == 0 )
	{
		/*kNPCScript.*/RemoveItem( args.at( 0 ), args.at( 1 ) );
		return 0;
	}
	if( ::strcmp( "InitStat", szFunc ) == 0 )
	{
		/*kNPCScript.*/InitStat();
		return 0;
	}
	if( ::strcmp( "GetItemNum", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetItemNum( args.at( 0 ) );
	}
	if( ::strcmp( "RemoveAllItem", szFunc ) == 0 )
	{
		/*kNPCScript.*/RemoveAllItem( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "ChangeJob", szFunc ) == 0 )
	{
		/*kNPCScript.*/ChangeJob( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "AddKey", szFunc ) == 0 )
	{
		/*kNPCScript.*/AddKey( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "RemoveKey", szFunc ) == 0 )
	{
		/*kNPCScript.*/RemoveKey( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "IsParty", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsParty();
	}
	if( ::strcmp( "IsPartyMaster", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsPartyMaster();
	}
	if( ::strcmp( "GetPartyNum", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetPartyNum();
	}
	if( ::strcmp( "IsPartyGuild", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsPartyGuild();
	}
	if( ::strcmp( "IsGuild", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsGuild();
	}
	if( ::strcmp( "IsGuildMaster", szFunc ) == 0 )
	{
		return /*kNPCScript.*/IsGuildMaster();
	}
	if( ::strcmp( "CreateGuild", szFunc ) == 0 )
	{
		/*kNPCScript.*/CreateGuild();
		return 0;
	}
	if( ::strcmp( "PlaySound", szFunc ) == 0 )
	{
		/*kNPCScript.*/PlaySound( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "SayQuest", szFunc ) == 0 )
	{
		/*kNPCScript.*/SayQuest( args.at( 0 ), args.at( 1 ) );
		return 0;
	}

	if( ::strcmp( "PrintSystemMessage", szFunc ) == 0 )
	{
		/*kNPCScript.*/PrintSystemMessage( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "AddCondKey", szFunc ) == 0 )
	{
		/*kNPCScript.*/AddCondKey( args.at( 0 ), args.at( 1 ) );
		return 0;
	}
	if( ::strcmp( "GetEmptyInventoryNum", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetEmptyInventoryNum( args.at( 0 ) );
	}
	if( ::strcmp( "LaunchQuest", szFunc ) == 0 )
	{
		/*kNPCScript.*/LaunchQuest();
		return 0;
	}
	if( ::strcmp( "Exit", szFunc ) == 0 )
	{
		/*kNPCScript.*/Exit();
		return 0;
	}
	if( ::strcmp( "GetPlayerExpPercent", szFunc ) == 0 )
	{
		return /*kNPCScript.*/GetPlayerExpPercent();
	}
	if( ::strcmp( "SetLevel", szFunc ) == 0 )
	{
		/*kNPCScript.*/SetLevel( args.at( 0 ) );
		return 0;
	}
	if( ::strcmp( "AddGPPoint", szFunc ) == 0 )
	{
		/*kNPCScript.*/AddGPPoint( args.at( 0 ) );
		return 0;
	}


	FLERROR_LOG( PROGRAM_NAME, _T("[ func(%s) : INVALID FUNCTION ]"), szFunc );
	DEBUG_BREAK;
	return 0;
}


void CNpcScript::SetLang(int nLanguage)
{
	g_nLanguage = nLanguage;
}

// The dialog texts are the table Text/<language>/dialog.csv (columns key,text; key DLG_<n>, n = the number a script gives to Say()).
// English is the base, the table of the configured language only replaces texts. Texts are UTF-8 in the file and are
// converted to the ANSI code page of the language, like the rest of the text catalog (FLTextCatalog in the servers and the client).
namespace
{
	const char* DialogLanguageFolder( int nLanguage )
	{
		static const char* const FOLDERS[] =
		{
			"Korean", "English", "Japanese", "Chinese", "Thailand", "Taiwan", "German", "Spanish",
			"French", "HongKong", "Portuguese", "Vietnam", "Russian", "Philippines", "Indonesia"
		};
		if( nLanguage < 0 || nLanguage >= (int)( sizeof( FOLDERS ) / sizeof( FOLDERS[0] ) ) )
			return "English";
		return FOLDERS[ nLanguage ];
	}

	UINT DialogCodePage( int nLanguage )
	{
		switch( nLanguage )
		{
			case LANG_KOR:	return 949;
			case LANG_JAP:	return 932;
			case LANG_CHI:	return 936;
			case LANG_THA:	return 874;
			case LANG_TWN:	return 950;
			case LANG_VTN:	return 1258;
			default:		return 1252;
		}
	}

	bool ReadDialogFile( const std::string& strFolder, const char* szFile, std::string& rContent )
	{
		// the server runs in Data/Program or Data/Resource
		static const char* const ROOTS[] = { "Text/", "../Resource/Text/" };
		for( size_t i = 0; i < sizeof( ROOTS ) / sizeof( ROOTS[0] ); ++i )
		{
			const std::string strPath = std::string( ROOTS[ i ] ) + strFolder + "/" + szFile;
			FILE* fp = NULL;
			if( fopen_s( &fp, strPath.c_str(), "rb" ) != 0 || fp == NULL )
				continue;

			char szBuffer[ 4096 ];
			size_t nRead;
			rContent.clear();
			while( ( nRead = fread( szBuffer, 1, sizeof( szBuffer ), fp ) ) > 0 )
				rContent.append( szBuffer, nRead );
			fclose( fp );
			return true;
		}
		return false;
	}

	std::string DialogToAnsi( const std::string& strUtf8, UINT uCodePage )
	{
		const int nWide = ::MultiByteToWideChar( CP_UTF8, 0, strUtf8.c_str(), -1, NULL, 0 );
		if( nWide <= 1 )
			return strUtf8;

		std::vector< wchar_t > vecWide( nWide );
		::MultiByteToWideChar( CP_UTF8, 0, strUtf8.c_str(), -1, &vecWide[ 0 ], nWide );

		std::vector< char > vecAnsi( nWide * 4 + 8 );
		const int nResult = WideCharToMultiByteEx( uCodePage, 0, &vecWide[ 0 ], -1, &vecAnsi[ 0 ], (int)vecAnsi.size(), NULL, NULL );
		if( nResult <= 1 )
			return strUtf8;
		return std::string( &vecAnsi[ 0 ], nResult - 1 );
	}

	bool LoadDialogTable( const std::string& strFolder, const char* szFile, UINT uCodePage, std::map< DWORD, std::string >& rTexts )
	{
		std::string strContent;
		if( ReadDialogFile( strFolder, szFile, strContent ) == false )
			return false;

		try
		{
			csv::CSVFormat format;
			format.delimiter( ',' ).quote( '"' ).header_row( 0 );
			csv::CSVReader reader = csv::parse( strContent, format );
			for( csv::CSVRow& row : reader )
			{
				if( row.size() < 2 )
					continue;
				const std::string strKey = row[ 0 ].get< std::string >();
				if( strKey.compare( 0, 4, "DLG_" ) != 0 )
					continue;
				rTexts[ (DWORD)strtoul( strKey.c_str() + 4, NULL, 10 ) ] = DialogToAnsi( row[ 1 ].get< std::string >(), uCodePage );
			}
		}
		catch( const std::exception& e )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ DIALOG TEXT: failed to parse %s/%s: %s ]" ), strFolder.c_str(), szFile, e.what() );
			return false;
		}
		return true;
	}
}

BOOL LoadDialogText( LPCTSTR szFile )
{
	const UINT uCodePage = DialogCodePage( g_nLanguage );

	std::map< DWORD, std::string > mapTexts;
	if( LoadDialogTable( "English", szFile, uCodePage, mapTexts ) == false )
		return FALSE;

	const std::string strLanguage = DialogLanguageFolder( g_nLanguage );
	if( strLanguage != "English" )
		LoadDialogTable( strLanguage, szFile, uCodePage, mapTexts );		// optional: missing texts stay English

	if( mapTexts.empty() == true )
		return FALSE;

	g_strings.assign( mapTexts.rbegin()->first + 1, std::string() );
	for( std::map< DWORD, std::string >::const_iterator it = mapTexts.begin(); it != mapTexts.end(); ++it )
		g_strings[ it->first ] = it->second;
	return TRUE;
}

LPCTSTR GetDialogText( DWORD dwText )
{
	LPCTSTR lpText = "";

	if( dwText < g_strings.size() )
		lpText = g_strings.at( dwText ).c_str();
	return lpText;
}

BOOL InitDLL( LPCTSTR szFile )
{

	if( g_strings.size() > 0 )		// for single initilize
		return TRUE;

	if( LoadDialogText( szFile ) == FALSE )
		return FALSE;

	if( MakeKeyIndex() == FALSE )
		return FALSE;

	InitFunctions();
	return TRUE;
}

bool CompileScript( FLCStyleReader & script )
{
	return FLCStyleScript::CompileScript( script, g_mapExternFunc );
}

bool FindNPCFunction( const string & func )
{
	map< string, FLExecuter_Sequence * >::iterator it = g_mapExternFunc.find( func );
	return ( it != g_mapExternFunc.end() ) ? true : false;
}

bool CallNPCFunction( /*CNpcScript & kNPCScript,*/ const string & func )
{
	map< string, FLExecuter_Sequence * >::iterator it = g_mapExternFunc.find( func );
	if( it == g_mapExternFunc.end() )
	{
#ifdef _DEBUG
	//@@@@@@@	DEBUG_BREAK;
#endif //_DEBUG
		return false;
	}

	FLExecuter_Sequence * p = it->second;
	p->Execute( /*kNPCScript*/ );
	return true;
}

//
//bool CompileScript( FLCStyleReader & script )
//	vector< FLCStyleReader::FLToken > v;
//
//	// read
//
//	// complie
//
//  // void function start
//
//
//		// namespace
//
//		// ::
//
//
//  // function name
//
//		// (
//		//	)
//
//
//		// {
//
//  // function body
//
//  // function end  // }
//
//		// insert
//

/////////////////////////////////////////////////////////////////////////////
// CNpcScript
/////////////////////////////////////////////////////////////////////////////

void CNpcScript::DoExec( const char* szName, const char* szKey )
{
	if( szName == NULL || szKey == NULL )
	{
		return;
	}

	int nIndex = GetKeyIndex( szKey );
	if( nIndex < 0 )
		return;

	char szFunction[64] = { 0, };
	StringCchPrintfEx( szFunction, sizeof( szFunction ) /sizeof( szFunction[0] ), NULL, NULL, 0, "%s_%d", szName, nIndex );
//		(this->*pmf)();
//#ifdef _DEBUG
//#endif

	CallNPCFunction( /**this,*/ szFunction );
}

BOOL CNpcScript::Find( const char* szName, const char* szKey )
{
	if( szName == NULL || szKey == NULL )
	{
		return FALSE;
	}

	int nIndex = GetKeyIndex( szKey );
	if( nIndex < 0 )
		return FALSE;

	char szFunction[64] = { 0, };
	StringCchPrintfEx( szFunction, sizeof( szFunction ) /sizeof( szFunction[0] ), NULL, NULL, 0, "%s_%d", szName, nIndex );

	return FindNPCFunction( szFunction );
	//FLCStyleScript


}
