#include "StdAfx.h"
#include "FLToml.h"
#include "../Common/FLTable.h"
#include "project.h"
//#include "company.h"
#include <defineLanguage.h>

#include "couplehelper.h"

#include <guild.h>
extern	CGuildMng	g_GuildMng;
//extern	CCompanyMng		g_CompanyMng;

#include <Tax.h>
#include <langman.h>
#include "tlord.h"
#include <honor.h>
#include <Quiz.h>

#include "FLSpec.h"

#ifdef __GUILD_HOUSE_MIDDLE
#include <GuildHouse.h>
#endif // __GUILD_HOUSE_MIDDLE

CProject::CProject()
{
	memset( m_apszWorld, 0, sizeof(m_apszWorld) );
	m_nMoverPropSize	= 0;
	m_pPropMover	= new MoverProp[MAX_PROPMOVER];

	memset( m_aJobSkill, 0, sizeof( m_aJobSkill ) );
	memset( m_aJobSkillNum, 0, sizeof( m_aJobSkillNum ) );


	m_fItemDropRate = 1.0f;
	m_fGoldDropRate = 1.0f;
	m_fMonsterExpRate = 1.0f;
	m_fMonsterHitRate = 1.0f;
	m_fShopCost	= 1.0f;
#ifdef __S1108_BACK_END_SYSTEM
	m_fMonsterRebirthRate = 1.0f;
	m_fMonsterHitpointRate = 1.0f;
	m_fMonsterAggressiveRate = 0.2f;
	m_fMonsterRespawnRate = 1.0f;
	m_bBaseGameSetting = FALSE;
	m_nMonsterRespawnSize = 0;
	m_nMonsterPropSize = 0;
	m_nAddMonsterRespawnSize = 0;
	m_nAddMonsterPropSize = 0;
	m_nRemoveMonsterPropSize = 0;
	m_bBackEndSystem = FALSE;
	ZeroMemory( m_chBackEndSystemTime, sizeof( m_chBackEndSystemTime ) );
	ZeroMemory( m_chBackEndSystemChatTime, sizeof( m_chBackEndSystemChatTime ) );
	ZeroMemory( m_chGMChat, sizeof( m_chGMChat ) );
	ZeroMemory( m_aRemoveProp, sizeof( m_aRemoveProp ) );
#endif // __S1108_BACK_END_SYSTEM

	m_bItemUpdate = FALSE;
	m_dwConvMode = 0;
}

CProject::~CProject()
{
	for( CMapStrToPtr::iterator i	= m_mapBeginPos.begin(); i != m_mapBeginPos.end(); ++i )
		SAFE_DELETE_CONST( (BEGINPOSARR*)i->second );
	SAFE_DELETE_ARRAY( m_pPropMover );
	for( int j = 0; j < m_colorText.GetSize(); j++ )
	{
		tagColorText* lpText = m_colorText.GetAt( j );
		if( lpText && lpText->lpszData )
			free( lpText->lpszData );
	}

	m_sInvalidNames.clear();
	m_sAllowedLetter.clear();
#ifdef __VENDOR_1106
	m_sAllowedLetter2.clear();
#endif	// __VENDOR_1106
}

int SortJobSkill( const void *arg1, const void *arg2 )
{
	SkillProp* pSkillProp1 = *(SkillProp**) arg1;
	SkillProp* pSkillProp2 = *(SkillProp**) arg2;
	if( pSkillProp1->dwReqDisLV < pSkillProp2->dwReqDisLV )
		return -1;
	if( pSkillProp1->dwReqDisLV >= pSkillProp2->dwReqDisLV )
		return 1;
	return 0;
}

BOOL CProject::OpenProject( LPCTSTR lpszFileName )
{
	// Project.toml: the worlds, movers and skills tables (the other keys are the client's and the world server's)
	FLToml kProject;
	if( kProject.Load( lpszFileName ) == false )
		return FALSE;

	if( LoadPreFiles() == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "FALIED LOAD PRE FILES" ) );
		return FALSE;
	}


	//////////////////////////////////////////////////////////////////////////
	// All Spec File Load
	if( g_xSpecManager->LoadSpecAll() == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "LoadSpecAll Failed." ) );
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////


	// the old Masquerade.prj order: worlds, movers, skills, experience tables
	LoadDefOfWorld( kProject.String( "worlds" ).c_str() );
	LoadPropMover( kProject.String( "movers" ).c_str() );
	{
			LoadPropSkill( kProject.String( "skills" ).c_str(), &m_aPropSkill );
			memset( m_aJobSkillNum, 0, sizeof(m_aJobSkillNum ) );
			for( int i = 1; i < m_aPropSkill.GetSize(); i++ )
			{
				SkillProp* pSkillProp	= (SkillProp*)m_aPropSkill.GetAt( i );
				if( pSkillProp )
				{
					if( pSkillProp->dwSkillKind2 == NULL_ID )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "ItmeProp(%s) dwItemKind2 = -1" ), pSkillProp->szName );
						return FALSE;
					}

					if( pSkillProp->dwSkillKind1 == JTYPE_COMMON )
						continue;

					SkillProp** apJobSkill	= m_aJobSkill[pSkillProp->dwSkillKind2];
					apJobSkill[m_aJobSkillNum[pSkillProp->dwSkillKind2]]	= pSkillProp;
					m_aJobSkillNum[pSkillProp->dwSkillKind2]++;
				}
				else
				{
					FLTRACE_LOG( PROGRAM_NAME, _T( "PropSkill Prop NULL SkillIndex = %d now no problem" ), i );
				}
			}
			for( int i = 0; i < MAX_JOB; i++ )
			{
				SkillProp** apJobSkill	= m_aJobSkill[i];
				qsort( (void*)apJobSkill, (size_t)m_aJobSkillNum[i], sizeof(SkillProp*), SortJobSkill );
			}
	}
	LoadExpTable();

	LoadBeginPos();
	LoadJobItem();
	FLBuffGroups::GetInstance().Load( "Item/BuffGroups.csv" );	// the scroll families a saved buff is folded into

	m_ScheduledEvents.LoadScript();
	m_ScheduledEvents.CheckEventState();

	m_GuildCombat1to1.LoadScript();

	LoadInvalidName();
	LoadAllowedLetter();
#ifdef __VENDOR_1106
	LoadAllowedLetter( TRUE );
#endif	// __VENDOR_1106

	CPetProperty::GetInstance()->LoadScript();

	CTax::GetInstance()->LoadScript();

	CTitleManager::Instance()->LoadTitle("Character/Titles.csv");

	CCoupleHelper::Instance()->Initialize();

	CQuiz::GetInstance()->LoadScript();


	FLSpec::GetInstance().Load_CooperativeContributions();

#ifdef __GUILD_HOUSE_MIDDLE
	GuildHouseMng->LoadScript();
#endif // __GUILD_HOUSE_MIDDLE

	return TRUE;
}

void CProject::LoadBeginPos( void )
{
	WIN32_FIND_DATA ffdFoundData;
	HANDLE hFound;
	CHAR lpFileName[MAX_PATH];

	BOOL bDoneWithHandle	= FALSE;
	hFound	= FindFirstFile( MakePath( DIR_WORLD, "*.*" ), (LPWIN32_FIND_DATA)&ffdFoundData );

	if( (HANDLE)( -1 ) == hFound )
		bDoneWithHandle	= TRUE;

	D3DXVECTOR3 vPos;
	DWORD dwIndex;

	while( !bDoneWithHandle )
	{
		if( ( FILE_ATTRIBUTE_DIRECTORY & ffdFoundData.dwFileAttributes ) && ( 0 != strcmp( ".", ffdFoundData.cFileName ) ) && ( 0 != strcmp( "..", ffdFoundData.cFileName ) ) )
		{
			FLSPrintf( lpFileName, _countof( lpFileName ), "%s%s\\%s.rgn", DIR_WORLD, ffdFoundData.cFileName, ffdFoundData.cFileName );
			CScanner s;
			if( s.Load( lpFileName ) == TRUE )
			{
				s.GetToken();
				while( s.tok != FINISHED )
				{
					if( s.Token == _T( "region" ) ||  s.Token == _T( "region2" ) || s.Token == _T( "region3" ) )
					{
						BOOL bNewFormat = FALSE;
						BOOL bNewFormat3 = FALSE;
						if( s.Token == _T( "region2" ) )
							bNewFormat = TRUE;
						if( s.Token == _T( "region3" ) )
						{
							bNewFormat3 = TRUE;
							bNewFormat = TRUE;
						}

						s.GetNumber();	// type
						dwIndex		= s.GetNumber();
						vPos.x	= s.GetFloat();
						vPos.y	= s.GetFloat();
						vPos.z	= s.GetFloat();
						s.GetNumber();	s.GetNumber(); s.GetToken();	s.GetToken();	s.GetToken();	// attribute, id, script, music, sound
						s.GetToken();	s.GetFloat();	s.GetFloat();	s.GetFloat();	// teleport
						s.GetNumber();	s.GetNumber();	s.GetNumber();	s.GetNumber();	// rect
						s.GetToken();	s.GetNumber();	// key, target
						if( bNewFormat3 )
						{
							s.GetNumber(); s.GetNumber(); s.GetNumber(); s.GetNumber(); s.GetNumber();
							s.GetNumber(); s.GetNumber(); s.GetNumber(); s.GetNumber(); s.GetNumber();
							s.GetNumber();
						}

						if( bNewFormat == FALSE )
						{
							char cbDesc	= static_cast< char >( s.GetNumber() );	// size
							for( int i = 0; i < cbDesc; i++ )
								s.GetToken();	// desc
						}
						else
						{
							s.GetToken(); // get "title"
							BOOL bDesc = s.GetNumber();
							if( bDesc )
							{
								CString string;
								s.GetToken(); // {
								do
									s.GetToken();
								while( *s.token != '}' );
							}
							s.GetToken(); // get "desc"
							bDesc = s.GetNumber();
							if( bDesc )
							{
								CString string;
								s.GetToken(); // {
								do
									s.GetToken();
								while( *s.token != '}' );
							}
						}
						if( REGION_INDEX( 12, RI_BEGIN ) == dwIndex )
						{
							FLStrLowercase( ffdFoundData.cFileName, _countof( ffdFoundData.cFileName ) );
							AddBeginPos( ffdFoundData.cFileName, vPos );
						}
					}
					else if( s.Token == _T( "respawn" ) )
					{
						// type, index, x, y, z, cb, time, left, top, right, bottom
						s.GetNumber();	s.GetNumber();	s.GetFloat();	s.GetFloat();	s.GetFloat();	s.GetNumber();	s.GetNumber();
						s.GetNumber();	// m_nActiveAttackNum
						s.GetNumber();	s.GetNumber();	s.GetNumber();	s.GetNumber();
					}
					s.GetToken();
				}
			}
		}
		bDoneWithHandle
			= !FindNextFile( hFound, (LPWIN32_FIND_DATA)&ffdFoundData );
	}
	FindClose( hFound );
}

void CProject::AddBeginPos( const CHAR* lpszWorld, const D3DXVECTOR3 & vPos )
{
	// Find the array by map name; if there is no map name, create one and insert it, then put the coordinates in the first position array,

	CMapStrToPtr::iterator i	= m_mapBeginPos.find( lpszWorld );
	if( i == m_mapBeginPos.end() )
	{
		LPBEGINPOSARR lpBeginPosArr	= new BEGINPOSARR;
		lpBeginPosArr->uSize	= 0;
		lpBeginPosArr->avPos[lpBeginPosArr->uSize++]	= vPos;
		m_mapBeginPos[lpszWorld]	= (void*)lpBeginPosArr;
	}
	else
	{
		LPBEGINPOSARR lpBeginPosArr		= (LPBEGINPOSARR)i->second;
		lpBeginPosArr->avPos[lpBeginPosArr->uSize++]	= vPos;
	}
}

BOOL CProject::GetRandomBeginPos( DWORD dwWorldID, D3DXVECTOR3* pvOut )
{
	char* lpszWorld
		= m_apszWorld[dwWorldID];

	CMapStrToPtr::iterator i	= m_mapBeginPos.find( lpszWorld );
	if( i != m_mapBeginPos.end() )
	{
		LPBEGINPOSARR lpBeginPosArr		= (LPBEGINPOSARR)i->second;
		*pvOut	= lpBeginPosArr->avPos[xRandom( lpBeginPosArr->uSize )];
		return TRUE;
	}
	return FALSE;
}

BOOL CProject::LoadDefOfWorld( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "world", FLColumn::SYMBOL }, { "folder", FLColumn::STRING }, { "title", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "battle_bgm", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "revival_world", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "WI_" },
		{ "revival_x", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "revival_y", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "revival_z", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "teleport", FLColumn::BOOL, FLColumn::NOT_REQUIRED } } ) == false )
		return( FALSE );

	for( const FLRow& kRow : kTable )
	{
		const int i	= kRow.Symbol( "world" );
		if( i < 0 || MAX_WORLD <= i )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "LoadDefOfWorld i = %d exceeds Max" ), i );
			return FALSE;
		}

		FLStrcpy( m_apszWorld[i], _countof( m_apszWorld[i] ), kRow.String( "folder" ).c_str() );
		FLStrLowercase( m_apszWorld[i], _countof( m_apszWorld[i] ) );
		if( kRow.IsSet( "title" ) )
			FLStrcpy( m_apszWorldName[i], _countof( m_apszWorldName[i] ), kRow.Text( "title" ).c_str() );
	}

	return( TRUE );
}

BOOL CProject::LoadExpTable()
{
#ifdef __DBSERVER

	if( CGuildTable::GetInstance().Load( "Guild/GuildExp.csv" ) == FALSE )
		return FALSE;

	const std::string strFile	= "Character/Exp/Party.csv";
	FLTable kParty;
	if( kParty.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "exp", FLColumn::UINT }, { "point", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aExpParty, sizeof( m_aExpParty ) );
	for( const FLRow& kRow : kParty )
	{
		const int nIndex	= kRow.Int( "index" );
		if( nIndex < 0 || nIndex >= MAX_PARTYLEVEL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: index %d is outside 0 ... %d ]" ), strFile.c_str(), (int)kRow.Index() + 1, nIndex, MAX_PARTYLEVEL - 1 );
			return FALSE;
		}
		m_aExpParty[ nIndex ].Exp	= kRow.UInt( "exp" );
		m_aExpParty[ nIndex ].Point	= kRow.UInt( "point" );
	}
#endif	// __DBSERVER
	return TRUE;
}

DWORD	CProject::GetSkillPoint( const SkillProp* pSkillProp ) const
{
	DWORD dwPoint = 0;
	if( pSkillProp->dwSkillKind1 == JTYPE_BASE )
	{
		dwPoint = 1;
	}
	else if( pSkillProp->dwSkillKind1 == JTYPE_EXPERT )
	{
		dwPoint = 2;
	}

	else if( pSkillProp->dwSkillKind1 == JTYPE_PRO )
	{
		dwPoint = 3;
	}
	else if( pSkillProp->dwSkillKind1 == JTYPE_LEGEND_HERO )
	{
		dwPoint = 4;
	}
	else
	{
		dwPoint = 0;
	}

	return dwPoint;
}

CProject	prj;
