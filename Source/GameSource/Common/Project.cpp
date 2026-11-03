
#include "StdAfx.h"
#include "lang.h"
#include "Ship.h"
#include "guild.h"
#include "spevent.h"
#include <common/FLStdFile.h>
#include "couple.h"
#include "FLTable.h"
#include "FLToml.h"
#include "pet.h"			//sun: 9, 9th-10th pets
#include "collecting.h"		//sun: 11, collecting system
#include "SecretRoom.h"		//sun: 12, secret room
#include "Tax.h"			//sun: 12, tax
#include "CreateMonster.h"	//sun: 12, // __NEW_ITEMCREATEMON_SERVER
#include "langman.h"
#include "honor.h"			//sun: 13, Master

#include "../Common/SeasonEffect.h"

#ifdef __EVENT_MONSTER
#include "EventMonster.h"
#endif // __EVENT_MONSTER

#ifdef __AGGRO16
#include "FLAggro.h"
#endif // __AGGRO16

#ifdef __CLIENT
#include "../Neuz/couplehelper.h"
#include "../Neuz/clord.h"
#include "../Neuz/FLExchangeEvent.h"
#endif	// __CLIENT

#ifdef __WORLDSERVER
#include "InstanceDungeonParty.h"
#include "../WorldServer/couplehelper.h"
#include "../WorldServer/ItemUpgrade.h"
#include "../WorldServer/FLMonsterDropItem.h"
#include "../WorldServer/FLLevelDropItem.h"
#include "../WorldServer/FLEventDropItem.h"
#include "../WorldServer/FLDropPenalty_ByLevelDist.h"
#include "../WorldServer/rangda.h"		//sun: 12, // __RANGDA_0521
#include "worldmng.h"
#include "guildquest.h"
#include "msghdr.h"
#include "partyquest.h"
#include "../WorldServer/slord.h"
#include "RainbowRace.h"	//sun: 13, Rainbow Race
#include "Quiz.h"
#include "../WorldServer/CampusHelper.h"
#include "GuildHouse.h"
#include "../WorldServer/FLCooperativeContributions.h"
#include "../WorldServer/FLConsignmentSale.h"
#include "../WorldServer/FLExchangeEvent.h"
#include "../WorldServer/FLItemUpgradeManager.h"
#include "../WorldServer/FLItemMergeManager.h"
#include "../WorldServer/FLItemExtract.h"
#include "../WorldServer/FLBarunaUpgradeNpc.h"
#include "../WorldServer/FLMadrigalGift.h"
#include "../WorldServer/FLFlyffPieceEvent.h"
#include "../WorldServer/FLFlyffPieceDailyPayment.h"

#endif // __WORLDSERVER

extern	CWorldMng	g_WorldMng;

FLOAT	CProject::m_fItemDropRate = 1.0f;		// monster item drop rate
FLOAT	CProject::m_fGoldDropRate = 1.0f;		// monster Penya drop rate
FLOAT	CProject::m_fMonsterExpRate = 1.0f;		// monster experience rate
FLOAT	CProject::m_fMonsterHitRate = 1.0f;		// monster attack rate
FLOAT	CProject::m_fShopCost = 1.0f;			// shop price
FLOAT	CProject::m_fSkillExpRate = 1.0f;
DWORD	CProject::m_dwVagSP = 1;				// SP points needed to level up Vagrant skills
DWORD	CProject::m_dwExpertSP = 2;				// SP points needed to level up 1st-job skills
DWORD	CProject::m_dwProSP = 3;				// SP points needed to level up 2nd-job skills
DWORD	CProject::m_dwLegendSP = 4;				// SP points needed to level up 3rd-job skills


QuestGoalData::QuestGoalData( void ) :
m_dwGoalIndex( 0 ),
m_dwGoalWorldID( 0 ),
m_fGoalPositionX( 0.0F ),
m_fGoalPositionZ( 0.0F ),
m_nOwnMonster( NULL_ID ),
m_dwGoalTextID( 0 )
{
}

//---------------------------------------------------------------------------------------------
// NPC
//---------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------
tagCHARACTER::tagCHARACTER()
:	m_strName( _T("") )
,	m_vPos( 0.0f, 0.0f, 0.0f )
,	m_nEquipNum( NULL )
,	m_nStructure( -1 )
,	m_nVenderType( NULL )
,	m_bIgnorePurchaseTax( false )
,	bOutput( TRUE )
,	m_bForcedMenu( FALSE )
,	m_dwWorldId( NULL )
,	m_dwMusicId( NULL )
,	m_dwMoverIdx( NULL )
,	m_dwHairMesh( NULL )
,	m_dwHeadMesh( NULL )
,	m_dwHairColor( NULL )
,	m_dwContributionID( NULL )
{
	ZeroMemory( m_szKey,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szChar,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szDialog,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szDlgQuest,	sizeof( CHAR ) * 64 );

	for( UINT nCount = 0; nCount < 4; nCount++ )
		m_venderSlot[nCount] = _T("");

	ZeroMemory( m_adwEquip,		sizeof( DWORD ) * MAX_HUMAN_PARTS );
	ZeroMemory( m_abMoverMenu,	sizeof( BOOL ) * MAX_MOVER_MENU );
}


//---------------------------------------------------------------------------------------------
// initialization
//---------------------------------------------------------------------------------------------
void CHARACTER::Clear()
{
	m_strName = _T("");

	ZeroMemory( m_szKey,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szChar,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szDialog,		sizeof( CHAR ) * 64 );
	ZeroMemory( m_szDlgQuest,	sizeof( CHAR ) * 64 );

	for( UINT nCount = 0; nCount < 4; nCount++ )
		m_venderSlot[nCount] = _T("");

	m_vPos				= D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
	m_nEquipNum			= NULL;
	m_nStructure		= -1;
	m_nVenderType		= NULL;

	bOutput				= TRUE;
	m_bForcedMenu		= FALSE;
	m_dwWorldId			= NULL;
	m_dwMusicId			= NULL;
	m_dwMoverIdx		= NULL;
	m_dwHairMesh		= NULL;
	m_dwHeadMesh		= NULL;
	m_dwHairColor		= NULL;
	m_dwContributionID	= NULL;

	ZeroMemory( m_adwEquip,		sizeof( DWORD ) * MAX_HUMAN_PARTS );
	ZeroMemory( m_abMoverMenu,	sizeof( BOOL ) * MAX_MOVER_MENU );
	ZeroMemory( &m_randomItem,	sizeof( RANDOM_ITEM ) );

	m_awSrcQuest.RemoveAll();
	m_awDstQuest.RemoveAll();
	m_anSrcQuestItem.RemoveAll();
	m_anDstQuestItem.RemoveAll();

	for( UINT nCount = 0; nCount < 4; nCount++ )
		m_venderItemAry[nCount].RemoveAll();

	for( UINT nCount = 0; nCount < 4; nCount++ )
		m_venderItemAry2[nCount].RemoveAll();

	m_vecdwLanguage.clear();
	m_vecTeleportPos.clear();
	m_vecNPCBuffSkill.clear();
	m_mapTeleportMenu.clear();
}

bool	CHARACTER::IsTeleportMenu( const int nMMI_ID ) const
{
	std::map< DWORD, T_WORLD_POSITION >::const_iterator CItr = m_mapTeleportMenu.find( nMMI_ID );
	if( CItr != m_mapTeleportMenu.end() )
	{
		return true;
	}

	return false;
}

const T_WORLD_POSITION*	CHARACTER::GetTeleportPos( const int nMMI_ID ) const
{
	std::map< DWORD, T_WORLD_POSITION >::const_iterator CItr = m_mapTeleportMenu.find( nMMI_ID );
	if( CItr != m_mapTeleportMenu.end() )
	{
		return &CItr->second;
	}

	return NULL;
}

////////////////////////////////////////////////////////////////////////////////////
// CDropItemGenerator
////////////////////////////////////////////////////////////////////////////////////
DROPITEM* CDropItemGenerator::GetAt( int nIndex, BOOL /*bUniqueMode*/, float fProbability )
{
	FLASSERT( nIndex < (int)GetSize() );

	if( fProbability > 0.0f )
	{
		DROPITEM* lpDropItem	= &m_dropItems[ nIndex ];
		DWORD dwProbability		= lpDropItem->dwProbability;
		DWORD dwRand = xRandom( 3000000000 );
#if defined(__WORLDSERVER) // __WORLDSERVER
		dwRand = static_cast<DWORD>(dwRand / fProbability );
#endif // __WORLDSERVER
		/*
		if( lpDropItem->dwLevel && bUniqueMode && lpDropItem->dwProbability <= 10000000 )
		{
		dwRand /= 2;
		}
		// check whether there is a level (unique)
		if( lpDropItem->dwLevel != 0 )
		{
		PT_ITEM_SPEC pItemProp	= g_xSpecManager->GetSpecItem( lpDropItem->dwIndex );
		if( pItemProp && (int)pItemProp->dwItemLV > 0 )
		{
		int nValue	= dwProbability / pItemProp->dwItemLV;
		if( nValue < 21 )	nValue	= 21;
		dwProbability	= nValue - 20;
		}
		}
		*/
		return( dwRand < dwProbability? lpDropItem: NULL );
	}
	else
	{
		return &m_dropItems[ nIndex ];
	}
}

void CDropItemGenerator::AddTail( CONST DROPITEM & rDropItem, const char* /*s*/ )
{
	m_dropItems.push_back( rDropItem );
}

// CQuestItemGenerator
QUESTITEM* CQuestItemGenerator::GetAt( int nIndex )
{
	FLASSERT( nIndex < (int)( m_uSize ) );
	return &m_pQuestItem[nIndex];
}

void CQuestItemGenerator::AddTail( const QUESTITEM & rQuestItem )
{
	FLASSERT( m_uSize < MAX_QUESTITEM );
	memcpy( &m_pQuestItem[m_uSize++], &rQuestItem, sizeof(QUESTITEM) );
}

void CDropKindGenerator::AddTail( const DROPKIND & rDropKind )
{
	FLASSERT( m_nSize < MAX_DROPKIND );
	memcpy( &m_aDropKind[m_nSize++], &rDropKind, sizeof(DROPKIND) );
}

LPDROPKIND CDropKindGenerator::GetAt( int nIndex )
{
	FLASSERT( nIndex >= 0 );
	FLASSERT( nIndex < m_nSize );
	if( nIndex < 0 || nIndex >= m_nSize )
		return NULL;
	return &m_aDropKind[nIndex];
}


CProject::CProject()
#ifdef __WORLDSERVER
//sun: 12, tutorial improvement
:
m_nMaxSequence( 0 )
#endif	// __WORLDSERVER
{
	memset( m_minMaxIdxAry, 0xff, sizeof(m_minMaxIdxAry) );
	memset( m_aExpUpItem, 0, sizeof(m_aExpUpItem) );
	memset( m_aGuildAppell, 0, sizeof(m_aGuildAppell) );


#ifdef __S1108_BACK_END_SYSTEM
	m_fMonsterRebirthRate = 1.0f;
	m_fMonsterHitpointRate = 1.0f;
	m_fMonsterAggressiveRate = 0.2f;
	m_fMonsterRespawnRate = 1.0f;
	m_nAddMonsterPropSize = 0;
	m_nRemoveMonsterPropSize = 0;
	m_nMonsterPropSize = 0;
#endif // __S1108_BACK_END_SYSTEM

	memset( m_aSetItemAvail, 0, sizeof(m_aSetItemAvail) );

	m_nMoverPropSize = 0;
	m_pPropMover = new MoverProp[MAX_PROPMOVER];
#ifdef __CLIENT
	m_fShopBuyRate = 1.0f;
	m_fShopSellRate = 1.0f;
#endif // __CLIENT

#ifdef __IMPROVE_MAP_SYSTEM
#ifdef __CLIENT
	m_bMapTransparent = FALSE;
#endif // __CLIENT
#endif // __IMPROVE_MAP_SYSTEM

#ifdef __CLIENT
	m_bLoadedMoverProp  = FALSE;
#endif // __CLIENT
}

CProject::~CProject()
{
#ifdef __CLIENT
	m_mapHelp.RemoveAll();
	m_mapWordToolTip.RemoveAll();
#endif	// __CLIENT

	//sun: 10, __RULE_0615
	m_sInvalidNames.clear();
	m_sAllowedLetter.clear();
#ifdef __VENDOR_1106
	m_sAllowedLetter2.clear();
#endif	// __VENDOR_1106

	int i, j;
	POSITION pos = m_mapCharacter.GetStartPosition();
	LPCHARACTER lpCharacter;
	CString string;

	while(pos)
	{
		m_mapCharacter.GetNextAssoc(pos,string,(void*&)lpCharacter);
		for( j = 0; j < MAX_VENDOR_INVENTORY_TAB; j++ )
		{
			for( i = 0; i < lpCharacter->m_venderItemAry[ j ].GetSize(); i++)
				SAFE_DELETE_CONST( (LPVENDOR_ITEM)lpCharacter->m_venderItemAry[ j ].GetAt(i) );
		}

		//sun: 11, using shops with chips (guild war related)
		for( j = 0; j < MAX_VENDOR_INVENTORY_TAB; j++ )
		{
			for( i = 0; i < lpCharacter->m_venderItemAry2[ j ].GetSize(); i++)
				SAFE_DELETE_CONST( (LPVENDOR_ITEM)lpCharacter->m_venderItemAry2[ j ].GetAt(i) );
		}
		SAFE_DELETE( lpCharacter );
	}

	m_mapCharacter.RemoveAll();

	for( i = 0; i < m_colorText.GetSize(); i++ )
	{
		tagColorText* lpText = m_colorText.GetAt(i);
		if( lpText && lpText->lpszData )
			free( lpText->lpszData );
	}
	for( i = 0; i < m_aPropQuest.GetSize(); i++ )
	{
		QuestProp* pQuestProp = (QuestProp*)m_aPropQuest.GetAt( i );
		if( pQuestProp )
		{
#if defined( __WORLDSERVER )
			for( int nNth = 0; nNth < 32; ++nNth )
			{
				SAFE_DELETE_ARRAY( pQuestProp->m_apQuestDialog[ nNth ] );
			}
#endif // __WORLDSERVER
			for( j = 0; j < 16; j++ )
			{
				SAFE_DELETE( pQuestProp->m_questState[ j ] );
			}
			SAFE_DELETE_ARRAY( pQuestProp->m_paBeginCondItem );
			SAFE_DELETE_ARRAY( pQuestProp->m_paEndCondItem );
			SAFE_DELETE_ARRAY( pQuestProp->m_paEndRewardItem );
			SAFE_DELETE_ARRAY( pQuestProp->m_lpszEndCondMultiCharacter );
			//sun: 8, // __S8_PK
			SAFE_DELETE_ARRAY( pQuestProp->m_paBeginCondNotItem );
			SAFE_DELETE_ARRAY( pQuestProp->m_paEndCondOneItem );
		}
	}

	m_aPropQuest.RemoveAll();

	SAFE_DELETE_ARRAY( m_pPropMover );

#ifdef __CLIENT
	m_setBlockedUserID.clear();
#endif // __CLIENT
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

void CProject::LoadSkill()
{
	LoadPropSkill( "SkillData/propSkill.csv", &m_aPropSkill );
	ZeroMemory( m_aJobSkillNum, sizeof( m_aJobSkillNum ) );
	// sort each skill and put them in the array
	for( int i = 1; i < m_aPropSkill.GetSize(); i++ )
	{
		SkillProp* pSkillProp = m_aPropSkill.GetAt( i );
		if( pSkillProp )
		{
			if( pSkillProp->dwSkillKind1 != JTYPE_COMMON )
			{
				SkillProp** apJobSkill = m_aJobSkill[ pSkillProp->dwSkillKind2 ];
				apJobSkill[ m_aJobSkillNum[ pSkillProp->dwSkillKind2 ] ] = pSkillProp;
				m_aJobSkillNum[ pSkillProp->dwSkillKind2 ]++;
			}
		}
	}

	// sorting
	for( int i = 0; i < MAX_JOB; i++ )
	{
		SkillProp** apJobSkill = m_aJobSkill[ i ];
		qsort( (void *)apJobSkill, (size_t) m_aJobSkillNum[ i ], sizeof( SkillProp* ), SortJobSkill );
	}
}

//sun: 10, __EVE_MINIGAME
BOOL CProject::LoadMiniGame()
{
	if( m_MiniGame.Load_Alphabet() == FALSE )
	{
		// message handling
	}

	if( m_MiniGame.Load_KawiBawiBo() == FALSE )
	{
		// ...
	}

	if( m_MiniGame.Load_FiveSystem() == FALSE )
	{
		// ...
	}

	if( m_MiniGame.Load_Reassemble() == FALSE )
	{
		// ...
	}

	return TRUE;

}

//sun: 9th,10th refine __ULTIMATE
BOOL CProject::LoadUltimateWeapon()
{
#ifdef __WORLDSERVER
	if( m_UltimateWeapon.Load_UltimateWeapon() == FALSE )
	{
		return FALSE;
	}
#endif // __WORLDSERVER

	if( m_UltimateWeapon.Load_GemAbility() == FALSE )
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CProject::OpenProject( LPCTSTR lpszFileName )
{
	CScanner scanner;
	if(scanner.Load( lpszFileName )==FALSE)
		return FALSE;

#if !defined(__CLIENT)
	if( LoadPreFiles() == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "FALIED LOAD PRE FILES" ) );
		return FALSE;
	}
#endif

#if defined __WORLDSERVER && defined __ENCHANT_BARUNA16
	CItemUpgrade::GetInstance();		//preloading: read ahead to validate data.
#endif //__ENCHANT_BARUNA16

#if defined __WORLDSERVER && defined __AGGRO16
	if( AGGRO_PROP().Load() == FALSE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAIL - LOAD AGGROPROP ]" ) );
		return FALSE;
	}
#endif //__AGGRO16

	//////////////////////////////////////////////////////////////////////////
	// All Spec File Load
	if( g_xSpecManager->LoadSpecAll() == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "LoadSpecAll Failed." ) );
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	g_pSeasonEffect->load();

#ifdef __WORLDSERVER

	g_pItemUpgradeManager->Load();

#endif // __WORLDSERVER


	do
	{
		scanner.GetToken();
		if( scanner.Token == "propTroupeSkill" )
		{
			scanner.GetToken();
			LoadPropSkill( "SkillData/propTroupeSkill.csv", &m_aPartySkill );
		}
		else if( scanner.Token == "propSkillAdd" )
		{
			scanner.GetToken();
			LoadPropAddSkill( scanner.token );
		}
		else if( scanner.Token == "propQuest" )
		{
			scanner.GetToken();
			LoadPropQuest( scanner.token, FALSE );
		}
		else if( scanner.Token == "expTable" )
		{
			scanner.GetToken();
			LoadExpTable();
		}
		else if( scanner.Token == "MotionProp" )
		{
			scanner.GetToken();
			LoadMotionProp( scanner.token );
		}
		else if( scanner.Token == "propJob" )
		{
			scanner.GetToken();
			LoadPropJob( "Character/propJob.csv" );
		}
		else if( scanner.Token == "propSkill" )
		{
			scanner.GetToken();
			LoadSkill();
		}
		else if( scanner.Token == "model" )
		{
			scanner.GetToken();
			m_modelMng.LoadScript( scanner.token );
		}
		else if( scanner.Token == "propMover" )
		{
			scanner.GetToken();
			if( !LoadPropMover( "Mover/propMover.csv" ) )
				return FALSE;
		}
		else if( scanner.Token == "propCtrl" )
		{
			scanner.GetToken();
			LoadPropCtrl( "Mover/propCtrl.csv", &m_aPropCtrl );
		}
		else if( scanner.Token == "propItem" )
		{
			scanner.GetToken();
			OnAfterLoadPropItem();
		}
		else if( scanner.Token == "character" )
		{
			scanner.GetToken();
			LoadCharacter( scanner.token );
		}
		else if( scanner.Token == "world" )
		{
			scanner.GetToken();
			g_WorldMng.LoadScript( scanner.token );
		}
		else if( scanner.Token == "terrain" )
		{
			scanner.GetToken();
#ifdef __CLIENT
#ifdef __FLYFF_INITPAGE_EXT
			if(!CWndBase::m_Theme.m_bLoadTerrainScript)
				m_terrainMng.LoadScript( scanner.token );
#else //__FLYFF_INITPAGE_EXT
			m_terrainMng.LoadScript( scanner.token );
#endif //__FLYFF_INITPAGE_EXT
#endif
		}
		else if( scanner.Token == "help" )
		{
			scanner.GetToken();
#ifdef __CLIENT
			LoadHelp( scanner.token );
#endif
		}
	} while(scanner.tok!=FINISHED);

	LoadPropQuestTexts();



	LoadMotionProp( "Character/propMotion.csv" );
	LoadPropMoverEx( "Mover/propMoverEx.csv" );
	LoadJobItem();
	LoadEtc();

	//sun: refine effect improvement version
	LoadPropEnchant( "ItemData/EnchantLimit.csv" );

#ifdef __WORLDSERVER



	LoadConstant( "Constant.toml" );
	LoadPropGuildQuest( "Quest/propGuildQuest.script" );
	LoadPropPartyQuest( "Quest/propPartyQuest.script" );

	if( _GetContentState( CT_DROP_ITEM_REFORM ) != CS_VER1 )
		LoadDropEvent( "DropItem/propDropEvent.script" );

	LoadGiftbox( "ItemData/propGiftbox.csv" );
	LoadPackItem( "ItemData/propPackItem.csv" );

	LoadScriptDiePenalty( "Character/DiePenalty.csv" );	//sun: 8,

#endif // __WORLDSERVER

	LoadScriptPK( "Character/PKSetting.csv" );			//sun: 8, // __S8_PK
	LoadPiercingAvail( "ItemData/PiercingAvail.csv" );
	LoadSetItem( "ItemData/SetItem.toml" );
	LoadRandomOptItem( "ItemData/RandomOptItem.toml" );

#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	Load_GemAbility();
#endif

#ifdef __EVENT_0117
#ifdef __WORLDSERVER
	CEventGeneric::GetInstance()->LoadScript( "Event/propEvent.toml" );
#endif	// __WORLDSERVER
#endif	// __EVENT_0117

#ifdef __CLIENT	// load on client only
	CEventGeneric::GetInstance()->LoadScript( "Event/propEvent.toml" );
	LoadFilter( GetLangFileName( g_xFlyffConfig->GetMainLanguage(), FILE_FILTER ) );
#endif	// __CLIENT

	//sun: 10, __RULE_0615
	LoadInvalidName();
	LoadAllowedLetter();
#ifdef __VENDOR_1106
	LoadAllowedLetter( TRUE );
#endif	// __VENDOR_1106

	CPetProperty::GetInstance()->LoadScript();		//sun: 9, 9th-10th pets

	//sun: 11, collecting system
	CCollectingProperty::GetInstance()->Load();
	CAccessoryProperty::GetInstance()->LoadScript( "ItemData/accessory.toml" );

	m_aPropQuest.Optimize();

	//sun: 10, __EVE_MINIGAME
#ifdef __WORLDSERVER
	LoadMiniGame();
#endif // __WORLDSERVER

	LoadUltimateWeapon();		//sun: 9th,10th refine __ULTIMATE

	if( g_pExchangeEvent->LoadScript() == false )
	{
		return FALSE;
	}

#if defined(__WORLDSERVER) // __WORLDSERVER
	prj.m_EventLua.LoadScript();
#endif // __WORLDSERVER

	//sun: 11, one-on-one guild war
#ifdef __WORLDSERVER
	g_GuildCombat1to1Mng.LoadScript();
#endif // __WORLDSERVER

#ifdef __WORLDSERVER
	LoadServerProbability();
#endif	// __WORLDSERVER

#ifdef __EVENT_MONSTER
	CEventMonster::GetInstance()->LoadScript();
#endif // __EVENT_MONSTER

#ifdef __WORLDSERVER
	CSecretRoomMng::GetInstance()->LoadScript();		//sun: 12, secret room
	CMonsterSkill::GetInstance()->LoadScript();			//sun: 12, // __MONSTER_SKILL
	CCreateMonster::GetInstance()->LoadScript();		//sun: 12, // __NEW_ITEMCREATEMON_SERVER

	CQuiz::GetInstance()->LoadScript();

	CCampusHelper::GetInstance()->LoadScript();

	GuildHouseMng->LoadScript();

	g_xBarunaUpgradeNpc->LoadScript();
	g_xItemExtract->LoadScript();
	g_xItemMergeManager->LoadScript();

#endif // __WORLDSERVER

	ProtectPropMover();

#ifdef __PERF_0226
	CPartsItem::GetInstance()->Init();
#endif	// __PERF_0226

	//sun: 12, Lord
#ifdef __WORLDSERVER
	CSLord::Instance()->CreateColleagues();
#else	// __WORLDSERVER
	CCLord::Instance()->CreateColleagues();
#endif	// __WORLDSERVER

#ifdef __WORLDSERVER
	//sun: 12, // __RANGDA_0521
	CRangdaController::Instance()->LoadScript();
	CTransformItemProperty::Instance()->LoadScript();
#endif // __WORLDSERVER

#ifdef __WORLDSERVER
	LoadGuideMaxSeq();	//sun: 12, tutorial improvement

	CRainbowRaceMng::GetInstance()->Load();

#endif	// __WORLDSERVER

	//	CCoupleTestCase ctc;

	//sun: 13, couple system
#ifdef __WORLDSERVER
	CCoupleHelper::Instance()->Initialize( &g_dpDBClient, &g_DPSrvr );
#else	// __WORLDSERVER
	CCoupleHelper::Instance()->Initialize();
#endif	// __WORLDSERVER

	//sun: 13, Master
	CTitleManager::Instance()->LoadTitle("Character/honorList.csv");

#if defined( __CLIENT )
#endif // defined( __CLIENT )

#ifdef __IMPROVE_MAP_SYSTEM
#ifdef __CLIENT
//gmpbigsun( 20120703 ) : when LoadMapInformationData is called, an anomaly occurs on the character model. Load it right before the final world entry
//						  let's find out why later..
#endif // __CLIENT
#endif // __IMPROVE_MAP_SYSTEM

#ifdef __WORLDSERVER
	CONSIGNMENT_SALE_SPEC().Load();

	switch( _GetContentState( CT_DROP_ITEM_REFORM ) )
	{
	case CS_VER1:
		{
			GOLD_ICONSET().Load();
			DROPPENALTY_BYLEVELDIST().Load();

			MONSTERDROPITEM_MNG().Load();
			LEVELDROPITEM_MNG().Load();
		}
		break;
	default:
		FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID VERSION (%d) ]" ), _GetContentState( CT_DROP_ITEM_REFORM ) );
		break;
	}

	g_pMadrigalGift->LoadScript();

	g_pFlyffPieceEvent->LoadScript();

	using namespace nsFlyffPieceDailyPayment;
	g_pFlyffPieceDailyPayment->Load();

	CInstanceDungeonParty::GetInstance()->LoadScript("Lua/PartyDungeon.lua");
#endif //__WORLDSERVER

	return TRUE;
}

#ifdef __WORLDSERVER
void CProject::SetGlobal( UINT type, float fValue )
{
	switch( type )
	{
	case GAME_RATE_ITEMDROP:
		if( fValue > 20.0f )
			fValue = 20.0f;
		else if( fValue < 0.1f )
			fValue = 0.1f;
		m_fItemDropRate = fValue;
		break;
	case GAME_RATE_MONSTEREXP:
		if( fValue > 5.0f )
			fValue = 5.0f;
		else if( fValue < 0.1f )
			fValue = 0.1f;
		m_fMonsterExpRate = fValue;
		break;
	case GAME_RATE_MONSTERHIT:
		if( fValue > 5.0f )
			fValue = 5.0f;
		else if( fValue < 0.1f )
			fValue = 0.1f;
		m_fMonsterHitRate = fValue;
		break;
	case GAME_RATE_GOLDDROP:
		if( fValue > 5.0f )
			fValue = 5.0f;
		else if( fValue < 0.1f )
			fValue = 0.1f;
		m_fGoldDropRate = fValue;
		break;
	default:
		FLASSERT( 0 );
	}
}

void CProject::ReadConstant( const FLTomlTable& kFormula )
{
	if( kFormula.Has( "item_drop_rate" ) )
		SetGlobal( GAME_RATE_ITEMDROP, kFormula.Float( "item_drop_rate" ) );
	if( kFormula.Has( "monster_exp_rate" ) )
		SetGlobal( GAME_RATE_MONSTEREXP, kFormula.Float( "monster_exp_rate" ) );
	if( kFormula.Has( "monster_hit_rate" ) )
		SetGlobal( GAME_RATE_MONSTERHIT, kFormula.Float( "monster_hit_rate" ) );
	if( kFormula.Has( "gold_drop_rate" ) )
		SetGlobal( GAME_RATE_GOLDDROP, kFormula.Float( "gold_drop_rate" ) );
	if( kFormula.Has( "vagrant_sp" ) )
		m_dwVagSP	= kFormula.Int( "vagrant_sp" );
	if( kFormula.Has( "expert_sp" ) )
		m_dwExpertSP	= kFormula.Int( "expert_sp" );
	if( kFormula.Has( "pro_sp" ) )
		m_dwProSP	= kFormula.Int( "pro_sp" );
}

BOOL CProject::LoadConstant( LPCTSTR lpszFileName )
{
	FLToml kToml;
	if( kToml.Load( lpszFileName ) == false )
		return FALSE;

	// only the formula table of the main language counts; the other languages and the test tables are not read
	for( const FLTomlTable& kLang : kToml.Tables( "lang" ) )
	{
		if( kLang.Need( "id" ) == false || kLang.Symbol( "id", 0, "LANG_" ) != g_xFlyffConfig->GetMainLanguage() )
		{
			kLang.Skip();
			continue;
		}
		kLang.Table( "test" ).Skip();
		ReadConstant( kLang.Table( "formula" ) );
	}
	kToml.ReportUnused();


	return kToml.Ok() ? TRUE : FALSE;
}
#endif //__WORLDSERVER

AddSkillProp* CProject::GetAddSkillProp( DWORD dwSubDefine, DWORD dwLevel )
{
	if( dwLevel < 1 )
		dwLevel = 1;

	int nskillIndex = dwSubDefine + dwLevel - 1;

	if( nskillIndex < 5)
		nskillIndex += 5;

	if( nskillIndex < 0 || nskillIndex >= m_aPropAddSkill.GetSize() )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Out of range access. %d" ), nskillIndex );
		return 0;
	}

	return m_aPropAddSkill.GetAt( nskillIndex );
}

AddSkillProp* CProject::GetAddSkillProp( DWORD dwSubDefine )
{
	return GetAddSkillProp( dwSubDefine, 1 );
}

// Character/JobTree.csv, WorldData/StructureType.csv and Guild/GuildRank.csv: display names of jobs, structure types and guild ranks
BOOL CProject::LoadEtc()
{
	FLTable kJobs;
	if( kJobs.Load( "Character/JobTree.csv", { { "job", FLColumn::SYMBOL, FLColumn::REQUIRED, "JOB_" }, { "name", FLColumn::STRING },
		{ "base", FLColumn::SYMBOL, FLColumn::REQUIRED, "JOB_" }, { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "JTYPE_" } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kJobs )
	{
		const int id	= kRow.Symbol( "job" );
		if( id < 0 || id >= MAX_JOB )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Character/JobTree.csv row %d: job %d is outside 0 ... %d ]" ), (int)kRow.Index() + 1, id, MAX_JOB - 1 );
			return FALSE;
		}
		FLStrcpy( m_aJob[ id ].szName, _countof( m_aJob[ id ].szName ), kRow.Text( "name" ).c_str() );
		m_aJob[ id ].dwJobBase	= kRow.Symbol( "base" );
		m_aJob[ id ].dwJobType	= kRow.Symbol( "type" );
	}

	FLTable kStructures;
	if( kStructures.Load( "WorldData/StructureType.csv", { { "id", FLColumn::SYMBOL, FLColumn::REQUIRED, "SRT_" }, { "name", FLColumn::STRING } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kStructures )
	{
		const int id	= kRow.Symbol( "id" );
		if( id < 0 || id >= MAX_STRUCTURE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE WorldData/StructureType.csv row %d: id %d is outside 0 ... %d ]" ), (int)kRow.Index() + 1, id, MAX_STRUCTURE - 1 );
			return FALSE;
		}
		FLStrcpy( m_aStructure[ id ].szName, _countof( m_aStructure[ id ].szName ), kRow.Text( "name" ).c_str() );
	}

	FLTable kRanks;
	if( kRanks.Load( "Guild/GuildRank.csv", { { "id", FLColumn::SYMBOL, FLColumn::REQUIRED, "GUD_" }, { "name", FLColumn::STRING } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kRanks )
	{
		const int id	= kRow.Symbol( "id" );
		if( id < 0 || id >= MAX_GUILDAPPELL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Guild/GuildRank.csv row %d: id %d is outside 0 ... %d ]" ), (int)kRow.Index() + 1, id, MAX_GUILDAPPELL - 1 );
			return FALSE;
		}
		FLStrcpy( m_aGuildAppell[ id ].szName, _countof( m_aGuildAppell[ id ].szName ), kRow.Text( "name" ).c_str() );
	}


	return TRUE;
}

BOOL CProject::LoadMotionProp( LPCTSTR lpszFileName )
{
	// version  motion id  motion  icon  play  displayed word  description
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "version", FLColumn::INT }, { "id", FLColumn::SYMBOL, FLColumn::REQUIRED, "MOT_" }, { "motion", FLColumn::SYMBOL }, { "icon", FLColumn::STRING },
		{ "play", FLColumn::INT }, { "name", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "desc", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	MotionProp MotionProp;
	ZeroMemory( &MotionProp, sizeof( MotionProp ) );

	for( const FLRow& kRow : kTable )
	{
		DWORD dwID = kRow.Symbol( "id" );	// MOT_
		if( dwID <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "%s ID:%d last_read(ID:%d name:%s)" ), lpszFileName, dwID, MotionProp.dwID, MotionProp.szName);
			return FALSE;
		}

		MotionProp.dwID = dwID;
		MotionProp.dwMotion = kRow.Symbol( "motion" );
		const std::string strIcon	= kRow.String( "icon" );
		if( strIcon.size() >= sizeof(MotionProp.szIconName) )
			FLERROR_LOG( PROGRAM_NAME, _T( "Memory overrun. %s buffer size (%d), string length (%d)" ), strIcon.c_str(), sizeof(MotionProp.szIconName), strIcon.size() );

		FLStrcpy( MotionProp.szIconName, _countof( MotionProp.szIconName ), strIcon.c_str() );
		MotionProp.dwPlay = (DWORD)kRow.Int( "play" );
		FLStrcpy( MotionProp.szName, _countof( MotionProp.szName ), kRow.Text( "name" ).c_str() );
		FLStrcpy( MotionProp.szDesc, _countof( MotionProp.szDesc ), kRow.Text( "desc" ).c_str() );
		if( kRow.Int( "version" ) <= __VER )	// the 8th update manages which motions are included by version
		{
			m_aPropMotion.SetAt( MotionProp.dwID, &MotionProp);
		}
	}


	m_aPropMotion.Optimize();
	return TRUE;

}

#ifdef __WORLDSERVER
//sun: 12, tutorial improvement
BOOL CProject::LoadGuideMaxSeq()
{

	CScript script;
	if( script.Load(MakePath(DIR_CLIENT, "Guide.inc")) == FALSE )
		return FALSE;

	script.tok = 0;
	m_nMaxSequence = 0;

	while( script.tok != FINISHED )
	{
		script.GetNumber();

		script.GetToken(); // {
		if( *script.token  == '{' )
		{
			script.GetToken(); // BEGINNER
			script.GetNumber();
			script.GetToken(); // SHOWLEVEL
			script.GetNumber();
			script.GetToken(); // FLAG
			script.GetNumber();
			script.GetToken(); // KEY
			script.GetNumber();
			script.GetToken();

			script.GetToken();
			if( _strcmpi( script.token, "SEQUENCE" ) == 0 )
			{
				script.GetNumber();
				script.GetToken();
			}
			if( _strcmpi( script.token, "LEVEL" ) == 0 )
			{
				int	nCurSeq = script.GetNumber();
				if(m_nMaxSequence < nCurSeq) m_nMaxSequence = nCurSeq;
				script.GetToken();
			}
			if( _strcmpi( script.token, "CONDITION" ) == 0 )
			{
				script.GetNumber();
				script.GetToken();
			}
			if( _strcmpi( script.token, "INPUTCHAR" ) == 0 )
			{
				script.GetNumber();
				script.GetToken();
			}
			if( _strcmpi( script.token, "INPUTSTR" ) == 0 )
			{
				script.GetToken();
				script.GetToken();	// }
				while(*script.token  != '}')
				{
					script.GetToken();	// }
				}
			}

		}
		else
			script.GetToken();
	}

	return TRUE;
}

#endif	// __WORLDSERVER

#ifdef __CLIENT
BOOL CProject::LoadHelp( LPCTSTR lpszFileName )
{
	CScript s;
	if( s.Load( lpszFileName ) == FALSE )
		return FALSE;
	CString strKeyword;
	s.GetToken();
	while( s.tok != FINISHED )
	{
		strKeyword	= s.token;
		s.GetToken();	// {
		s.GetToken();
		CString string = "   ";
		while( *s.token != '}' )
		{
			string		+= s.Token;
			string		+= "\n\n   ";
			s.GetToken();
		}
		m_mapHelp.SetAt( strKeyword, string );
		s.GetToken();
	}
	return TRUE;
}
CString CProject::GetHelp( LPCTSTR lpStr )
{
	CString string;
	m_mapHelp.Lookup( lpStr, string );
	return string;
}
CString CProject::GetWordToolTip( LPCTSTR lpStr )
{
	CString string;
	m_mapWordToolTip.Lookup( lpStr, string );
	return string;
}
BOOL CProject::LoadFilter( LPCTSTR lpszFileName )
{
	CScanner scanner;
	if( scanner.Load( lpszFileName, FALSE ) == FALSE )
		return FALSE;
	FILTER filter;
	scanner.GetToken();

	while( scanner.tok != FINISHED )
	{
		//sun: 10, __FILTER_0705
		BOOL bAlpha		= TRUE;
		int nLen	= lstrlen( scanner.token );

		int	nIsAlpha	= 0;

		for( int i = 0; i < nLen; i++ )
		{
			nIsAlpha = _ismbcalpha( scanner.token[i] );
			if( nIsAlpha == 0 )
			{
				bAlpha	= FALSE;
				break;
			}
		}
		if( bAlpha )
			scanner.Token.MakeLower();

		FLStrcpy( filter.m_szSrc, _countof( filter.m_szSrc ), scanner.Token );
		scanner.GetToken();
		FLStrcpy( filter.m_szDst, _countof( filter.m_szDst ), scanner.Token );
		//sun: 10, __FILTER_0705
		if( bAlpha )
			m_mapAlphaFilter.insert( std::map<std::string, std::string>::value_type( filter.m_szSrc, filter.m_szDst ) );
		else
			m_mapNonalphaFilter.insert( std::map<std::string, std::string>::value_type( filter.m_szSrc, filter.m_szDst ) );

		scanner.GetToken();
	}

	return TRUE;
}
BOOL CProject::LoadWordToolTip( LPCTSTR lpszFileName )
{
	CScanner scanner;
	if(scanner.Load(lpszFileName)==FALSE)
		return FALSE;
	CString strWord;
	CString strToolTip;
	scanner.GetToken();
	while( scanner.tok != FINISHED )
	{
		strWord = scanner.Token;
		scanner.GetToken();
		m_mapWordToolTip.SetAt( strWord, scanner.token );
		scanner.GetToken();
	}
	return TRUE;
}
#endif

BOOL CProject::LoadPropGuildQuest( LPCTSTR lpszFilename )
{
#ifdef __WORLDSERVER
	CGuildQuestProcessor* pProcessor	= CGuildQuestProcessor::GetInstance();
#endif	// __WORLDSERVER
	CScript s;
	if( s.Load( lpszFilename ) == FALSE )
		return FALSE;
	GUILDQUESTPROP prop;

	int nQuestId	= s.GetNumber();	// id

	while( s.tok != FINISHED )
	{
		ZeroMemory( &prop, sizeof(prop) );

		s.GetToken();
		while( s.Token[0] != '}' )
		{
			if( s.Token == "Title" )
			{
				s.GetToken();	// =
				s.GetToken();
				FLStrcpy( prop.szTitle, _countof( prop.szTitle ), s.Token );
			}
			else if( s.Token == "Level" )
			{
				s.GetToken();	// =
				prop.nLevel		= s.GetNumber();
			}
			else if( s.Token == "Wormon" )
			{
				s.GetToken();	// =
				prop.dwWormon	= s.GetNumber();
			}
			else if( s.Token == "World" )
			{
				s.GetToken();	// =
				prop.dwWorldId	= s.GetNumber();
			}
			else if( s.Token == "Position" )
			{
				s.GetToken();	// =
				prop.vPos.x		= s.GetFloat();
				s.GetToken();	// ,
				prop.vPos.y		= s.GetFloat();
				s.GetToken();	// ,
				prop.vPos.z		= s.GetFloat();
			}
			else if( s.Token == "Region" )
			{
				s.GetToken();	// =
				prop.x1	= s.GetNumber();
				s.GetToken();	// ,
				prop.y1	= s.GetNumber();
				s.GetToken();	// ,
				prop.x2	= s.GetNumber();
				s.GetToken();	// ,
				prop.y2	= s.GetNumber();
#ifdef __WORLDSERVER
				pProcessor->AddQuestRect( nQuestId, prop.x1, prop.y1, prop.x2, prop.y2 );
#endif	// __WORLDSERVER
			}
			else if( s.Token == "State" )
			{
				int nState	= s.GetNumber();
				s.GetToken();	// key or anything
				while( s.Token[0] != '}' )
				{
					if( s.Token == "desc" )
					{
						s.GetToken();	// =
						s.GetToken();
						FLStrcpy( prop.szDesc[nState], _countof( prop.szDesc[nState] ), s.Token );
					}
					s.GetToken();	// key or anything
				}
			}
			s.GetToken();
		}
		m_aPropGuildQuest.SetAt( nQuestId, &prop );
		nQuestId	= s.GetNumber();	// id
	}
	m_aPropGuildQuest.Optimize();
	return TRUE;
}

BOOL CProject::LoadPropPartyQuest( LPCTSTR lpszFilename )
{
#ifdef __WORLDSERVER
	CPartyQuestProcessor* pProcessor	= CPartyQuestProcessor::GetInstance();
#endif	// __WORLDSERVER
	CScript s;
	if( s.Load( lpszFilename ) == FALSE )
		return FALSE;
	//	PARTYQUESTPROP prop;

	int nQuestId	= s.GetNumber();	// id

	while( s.tok != FINISHED )
	{
		PARTYQUESTPROP prop;

		s.GetToken();
		while( s.Token[0] != '}' )
		{
			if( s.Token == "Title" )
			{
				s.GetToken();	// =
				s.GetToken();
				FLStrcpy( prop.szTitle, _countof( prop.szTitle ), s.Token );
			}
			else if( s.Token == "Level" )
			{
				s.GetToken();	// =
				prop.nLevel		= s.GetNumber();
			}
			else if( s.Token == "Wormon" )
			{
				prop.vecWormon.clear();
				int nErrCnt = 0;
				//
				s.GetToken();
				while( s.Token[0] != '}' )
				{
					WORMON WorMon = { 0 };
					nErrCnt++;

					WorMon.dwWormon = s.GetNumber();
					s.GetToken();	// ,
					WorMon.vPos.x   = s.GetFloat();
					s.GetToken();	// ,
					WorMon.vPos.y   = s.GetFloat();
					s.GetToken();	// ,
					WorMon.vPos.z   = s.GetFloat();
					s.GetToken();	// ,

					prop.vecWormon.push_back( WorMon );

					if( nErrCnt > 1000 )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "Quest/propPartyQuest.script = %s Error" ), prop.szTitle );
						return FALSE;
					}
				}
			}
			else if( s.Token == "World" )
			{
				s.GetToken();	// =
				prop.dwWorldId	= s.GetNumber();
			}
			else if( s.Token == "WorldKey" )
			{
				s.GetToken();	// =
				s.GetToken();
				FLStrcpy( prop.szWorldKey, _countof( prop.szWorldKey ), s.Token );
			}
			else if( s.Token == "Region" )
			{
				s.GetToken();	// =
				prop.x1	= s.GetNumber();
				s.GetToken();	// ,
				prop.y1	= s.GetNumber();
				s.GetToken();	// ,
				prop.x2	= s.GetNumber();
				s.GetToken();	// ,
				prop.y2	= s.GetNumber();
#ifdef __WORLDSERVER
				pProcessor->AddQuestRect( nQuestId, prop.dwWorldId, prop.x1, prop.y1, prop.x2, prop.y2 );
#endif	// __WORLDSERVER
			}
			else if( s.Token == "State" )
			{
				int nState	= s.GetNumber();
				s.GetToken();	// key or anything
				while( s.Token[0] != '}' )
				{
					if( s.Token == "desc" )
					{
						s.GetToken();	// =
						s.GetToken();
						FLStrcpy( prop.szDesc[nState], _countof( prop.szDesc[nState] ), s.Token );
					}
					s.GetToken();	// key or anything
				}
			}
			s.GetToken();
		}
		bool bResult = m_propPartyQuest.insert( std::map<int, PARTYQUESTPROP>::value_type( nQuestId, prop) ).second;
		UNREFERENCED_PARAMETER( bResult );
		nQuestId	= s.GetNumber();	// id
	}
	return TRUE;
}


static bool IsMovedQuestCall( const CString& strToken )
{
	static const char* const aMoved[] = {
		"SetQuestType", "SetRepeat", "SetRemove", "SetBeginCondSex",
		"SetBeginCondSkillLvl", "SetBeginCondPKValue", "SetBeginCondLevel", "SetBeginCondParty",
		"SetBeginCondGuild", "SetBeginCondDisguise", "SetBeginSetDisguise", "SetBeginSetAddGold",
		"SetBeginCondPetExp", "SetBeginCondPetLevel", "SetBeginCondTutorialState", "SetBeginCondTSP",
		"SetEndCondParty", "SetEndCondGuild", "SetEndCondState", "SetEndCondSkillLvl",
		"SetEndCondLevel", "SetEndCondExpPercent", "SetEndCondGold", "SetEndCondLimitTime",
		"SetEndCondPetLevel", "SetEndCondPetExp", "SetEndCondDisguise", "SetEndCondTSP",
		"SetEndCondGuildWarWin", "SetBeginCondGuildWarWin", "SetEndRewardGold", "SetEndRewardExp",
		"SetEndRewardSkillPoint", "SetEndRewardPKValue", "SetEndRewardHide", "SetEndRewardTSP",
		"SetEndRemoveGold", "SetEndRemoveTSP", "SetCheckBuff", "SetRewardBuff",
		"SetEndRewardTeleport", "SetTitle", "SetHeadQuest", "SetEndRewardPetLevelup",
	};
	for( size_t i = 0; i < _countof( aMoved ); ++i )
	{
		if( strToken == aMoved[ i ] )
			return true;
	}
	return false;
}

BOOL CProject::LoadPropQuest( LPCTSTR lpszFileName, BOOL bOptimize )
{
	CScript script;
	if( script.Load( lpszFileName ) == FALSE )
		return FALSE;
	QuestProp propQuest;
	TCHAR szLinkChar[ 10 ][ 64 ];
	int szLinkCharNum = 0;
	int szEndCondCharNum = 0;
	int nQuest = script.GetNumber();  // id
	if( nQuest > MAX_QUEST_INDEX )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ QUEST INDEX OVERFLOW. INDEX : %d, MAX : %d ]" ), nQuest, MAX_QUEST_INDEX );
		return FALSE;
	}
	static DWORD dwGoalIndex = 0;

	while( script.tok != FINISHED )
	{
		ZeroMemory( &propQuest, sizeof( propQuest ) );

		BOOL bEndCondCharacter = FALSE;
		propQuest.m_nBeginCondSex = -1;
		propQuest.m_wId = static_cast< WORD >( nQuest );

		QuestPropItem aEndRewardItem[ MAX_QUESTCONDITEM ];
		int nEndRewardItemNum = 0;
		ZeroMemory( aEndRewardItem, sizeof( aEndRewardItem ) );

		QuestPropItem aBeginCondItem[ MAX_QUESTCONDITEM ];
		int nBeginCondItemNum = 0;
		ZeroMemory( aBeginCondItem, sizeof( aBeginCondItem ) );

		//sun: 8, // __S8_PK
		QuestPropItem aBeginCondNotItem[ MAX_QUESTCONDITEM ];
		int nBeginCondNotItemNum = 0;
		ZeroMemory( aBeginCondNotItem, sizeof( aBeginCondNotItem ) );

		QuestPropItem aEndCondOneItem[ MAX_QUESTCONDITEM ];
		int nEndCondOneItemNum = 0;
		ZeroMemory( aEndCondOneItem, sizeof( aEndCondOneItem ) );

		QuestPropItem aEndCondItem[ MAX_QUESTCONDITEM ];
		int nEndCondItemNum = 0;
		ZeroMemory( aEndCondItem, sizeof( aEndCondItem ) );

		ZeroMemory( szLinkChar, sizeof( szLinkChar ) );
		szLinkCharNum = 0;
		szEndCondCharNum = 0;

#if defined( __WORLDSERVER )
		ZeroMemory( propQuest.m_apQuestDialog, sizeof( propQuest.m_apQuestDialog ) );
#endif

		//sun: 9, 9th-10th pets
		propQuest.m_nBeginCondPetLevel	= -1;	// PL_EGG is 0, so the default value is -1
		propQuest.m_nEndCondPetLevel	= -1;	// PL_EGG is 0, so the default value is -1

		propQuest.m_nBeginCondTutorialState		= -1;		//sun: 12, tutorial improvement

		script.GetToken();
		int nBlock = 1;
		while( nBlock && script.tok != FINISHED )
		{
			script.GetToken();
			if( script.Token == "{" )
				nBlock++;
			else if( script.Token == "}" )
				nBlock--;
			
			else if( script.Token == "m_szTitle" )
			{
				script.GetToken(); // (
				script.GetToken();
				FLStrcpy( propQuest.m_szTitle, _countof( propQuest.m_szTitle ), script.Token );
			}
			else if( script.Token == "SetNPCName" )
			{
				script.GetToken(); // (
				FLStrcpy( propQuest.m_szNpcName, _countof( propQuest.m_szNpcName ), GetLangScript( script ) );
			}
			else if( script.Token == "m_szNPC" )
			{
				script.GetToken();
				script.GetToken();
			}
			else if( script.Token == "SetCharacter" )
			{
				script.GetToken(); // (
				script.GetToken(); // key
				//sun: 13, // chipi_090702 : added country code
				char szKey[512] = {0,};
				FLStrcpy( szKey, _countof( szKey ), script.token );
				FLStrcpy( propQuest.m_szCharacterKey, _countof( propQuest.m_szCharacterKey ), script.token );

				script.GetToken(); // , or )
				if( script.Token ==  "," )
				{
					int nLang = script.GetNumber();
					script.GetToken(); // ,
					int nSubLang = 0;
					if( script.Token == "," )
						nSubLang = script.GetNumber();
					if( nLang != g_xFlyffConfig->GetMainLanguage() )
						continue;
				}
				szLinkCharNum = 0;
				FLStrcpy( szLinkChar[ szLinkCharNum ], _countof( szLinkChar[ szLinkCharNum ] ), szKey );

				LPCHARACTER lpCharacter = GetCharacter( szLinkChar[ szLinkCharNum++ ] );
				if( lpCharacter )
				{
					lpCharacter->m_awSrcQuest.Add( static_cast< WORD >( nQuest ) );
					lpCharacter->m_anSrcQuestItem.Add( 0 );
				}
			}
			else if( script.Token == "SetMultiCharacter" )
			{
				script.GetToken(); // (
				szLinkCharNum = 0;
				do
				{
					script.GetToken(); // key
					FLStrcpy( szLinkChar[ szLinkCharNum ], _countof( szLinkChar[ szLinkCharNum ] ), script.token );
					script.GetToken(); // ,
					int nItem = script.GetNumber();
					LPCHARACTER lpCharacter = GetCharacter( szLinkChar[ szLinkCharNum ] );
					if( lpCharacter )
					{
						lpCharacter->m_awSrcQuest.Add( static_cast< WORD >( nQuest ) );
						lpCharacter->m_anSrcQuestItem.Add( nItem );
					}
					else
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : %s does not exist" ), lpszFileName, script.GetLineNum(), szLinkChar[ szLinkCharNum ] );
					}
					szLinkCharNum++;
					script.GetToken(); // , or )
				} while( *script.token != ')' && szLinkCharNum < 10 );
			}
			else
				// start - conditions
				if( IsMovedQuestCall( script.Token ) )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) %s is not read here any more: the single-valued settings are in Quest/quest.csv" ), lpszFileName, script.GetLineNum(), (const char*)script.Token );
				}
				
				//sun: 8, // __S8_PK
				
				else if( script.Token == "SetBeginCondNotItem" )
				{
					script.GetToken(); // (
					int nSex = script.GetNumber();
					script.GetToken(); // ,
					int nType = script.GetNumber();
					script.GetToken(); // ,
					int nJobOrItem = script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_QUESTCONDITEM )
					{
						nJobOrItem = -1;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetBeginCondNotItem out of range (0~%d)" ), lpszFileName, script.GetLineNum(), MAX_QUESTCONDITEM );
					}
					script.GetToken(); // ,
					aBeginCondNotItem[ nBeginCondNotItemNum ].m_nSex = static_cast< char >( nSex );
					aBeginCondNotItem[ nBeginCondNotItemNum ].m_nType = static_cast< char >( nType );
					aBeginCondNotItem[ nBeginCondNotItemNum ].m_nJobOrItem =  nJobOrItem;
					aBeginCondNotItem[ nBeginCondNotItemNum ].m_nItemIdx = script.GetNumber();
					script.GetToken(); // ,
					aBeginCondNotItem[ nBeginCondNotItemNum ].m_nItemNum = script.GetNumber();

					if( ++nBeginCondNotItemNum >= MAX_QUESTCONDITEM )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ BEGIN COND NOT ITEM COUNT OVERFLOW. Max(%d) ]" ), MAX_QUESTCONDITEM );
						return FALSE;
					}
				}
				
				
				
				else if( script.Token == "SetBeginCondJob" )
				{
					script.GetToken(); // (
					do
					{
						propQuest.m_nBeginCondJob[ propQuest.m_nBeginCondJobNum++ ] = static_cast< char >( script.GetNumber() );
						script.GetToken(); // , or )
					} while( *script.token != ')' && propQuest.m_nBeginCondJobNum < MAX_JOB );
				}
				else if( script.Token == "SetBeginCondPreviousQuest" )
				{
					script.GetToken(); // (
					propQuest.m_nBeginCondPreviousQuestType = static_cast< char >( script.GetNumber() ); // 0 in progress, 1 previous quest completed
					script.GetToken(); // ,
					int nCnt = 0;
					do
					{
						propQuest.m_anBeginCondPreviousQuest[ nCnt++ ] = static_cast< WORD >( script.GetNumber() );
						script.GetToken(); // , or )
					} while( *script.token != ')' && nCnt < 6 );
				}
				else if( script.Token == "SetBeginCondExclusiveQuest" )
				{
					script.GetToken(); // (
					int nCnt = 0;
					do
					{
						propQuest.m_anBeginCondExclusiveQuest[ nCnt++ ] = static_cast< WORD >(script.GetNumber() );
						script.GetToken(); // , or )
					} while( *script.token != ')' && nCnt < 6 );
				}
				else if( script.Token == "SetBeginCondItem" )
				{
					script.GetToken(); // (
					int nSex = script.GetNumber();
					script.GetToken(); // ,
					int nType = script.GetNumber();
					script.GetToken(); // ,
					int nJobOrItem = script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_QUESTCONDITEM )
					{
						nJobOrItem = -1;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetBeginCondItem out of range (0~%d)" ), lpszFileName, script.GetLineNum(), MAX_QUESTCONDITEM );
					}
					script.GetToken(); // ,
					aBeginCondItem[ nBeginCondItemNum ].m_nSex = static_cast< char >( nSex );
					aBeginCondItem[ nBeginCondItemNum ].m_nType = static_cast< char >( nType );
					aBeginCondItem[ nBeginCondItemNum ].m_nJobOrItem =  nJobOrItem;
					aBeginCondItem[ nBeginCondItemNum ].m_nItemIdx = script.GetNumber();
					script.GetToken(); // ,
					aBeginCondItem[ nBeginCondItemNum ].m_nItemNum = script.GetNumber();

					if( ++nBeginCondItemNum >= MAX_QUESTCONDITEM )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ BEGIN COND ITEM COUNT OVERFLOW. Max(%d) ]" ), MAX_QUESTCONDITEM );
						return FALSE;
					}
				}
				

				//////////////////////////////////////////////////////////////////
				// start - additions and changes
				//////////////////////////////////////////////////////////////////
				
				
				else if( script.Token == "SetBeginSetAddItem" )
				{
					script.GetToken(); // (
					int nIdx = script.GetNumber();
					if( nIdx < 0 || nIdx > 3 )
					{
						nIdx = 0;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetBeginSetAddItem Idx value out of range (0~3)" ), lpszFileName, script.GetLineNum() );
					}
					script.GetToken(); // ,
					propQuest.m_nBeginSetAddItemIdx[nIdx] = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_nBeginSetAddItemNum[nIdx] = script.GetNumber();
				}
				//sun: 9, 9th-10th pets
				
				

				//sun: 12, tutorial improvement
				
				

				////////////////////////// end - conditions
				
				
				
				else if( script.Token == "SetEndCondCompleteQuest" )
				{
					script.GetToken(); // (
					propQuest.m_nEndCondCompleteQuestOper = static_cast< BYTE >( script.GetNumber() );
					script.GetToken(); // ,
					int nIdx = 0;
					while( *script.token != ')' )
					{
						propQuest.m_nEndCondCompleteQuest[ nIdx++ ] = static_cast< WORD >( script.GetNumber() );
						script.GetToken(); // ,
					}
				}
				
				//sun: 8, // __S8_PK
				
				//sun: 10th Succession system	Neuz, World, Trans
				
				
				else if( script.Token == "SetEndCondOneItem" )
				{
					script.GetToken(); // (
					int nSex = script.GetNumber();
					script.GetToken(); // ,
					int nType = script.GetNumber();
					script.GetToken(); // ,
					int nJobOrItem = script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_QUESTCONDITEM )
					{
						nJobOrItem = -1;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetEndCondOneItem out of range (0~%d)" ), lpszFileName, script.GetLineNum(), MAX_QUESTCONDITEM );
					}
					script.GetToken(); // ,

					aEndCondOneItem[ nEndCondOneItemNum ].m_nSex = static_cast< char >( nSex );
					aEndCondOneItem[ nEndCondOneItemNum ].m_nType = static_cast< char >( nType );
					aEndCondOneItem[ nEndCondOneItemNum ].m_nJobOrItem =  nJobOrItem;
					aEndCondOneItem[ nEndCondOneItemNum ].m_nItemIdx = script.GetNumber();
					script.GetToken(); // ,
					aEndCondOneItem[ nEndCondOneItemNum ].m_nItemNum = script.GetNumber();

					if( ++nEndCondOneItemNum >= MAX_QUESTCONDITEM )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ END COND ONE ITEM COUNT OVERFLOW. Max(%d) ]" ), MAX_QUESTCONDITEM );
						return FALSE;
					}
				}
				
				else if( script.Token == "SetEndCondItem" )
				{
					script.GetToken(); // (
					int nSex = script.GetNumber();
					script.GetToken(); // ,
					int nType = script.GetNumber();
					script.GetToken(); // ,
					int nJobOrItem = script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_QUESTCONDITEM )
					{
						nJobOrItem = -1;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetEndCondItem out of range (0~%d)" ), lpszFileName, script.GetLineNum(), MAX_QUESTCONDITEM );
					}
					script.GetToken(); // ,

					aEndCondItem[ nEndCondItemNum ].m_nSex = static_cast< char >( nSex );
					aEndCondItem[ nEndCondItemNum ].m_nType = static_cast< char >( nType );
					aEndCondItem[ nEndCondItemNum ].m_nJobOrItem =  nJobOrItem;
					aEndCondItem[ nEndCondItemNum ].m_nItemIdx = script.GetNumber();
					script.GetToken(); // ,
					aEndCondItem[ nEndCondItemNum ].m_nItemNum = script.GetNumber();
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						aEndCondItem[ nEndCondItemNum ].m_ItemGoalData.m_dwGoalIndex = ++dwGoalIndex;
						aEndCondItem[ nEndCondItemNum ].m_ItemGoalData.m_fGoalPositionX = script.GetFloat();
						script.GetToken(); // ,
						aEndCondItem[ nEndCondItemNum ].m_ItemGoalData.m_fGoalPositionZ = script.GetFloat();
						script.GetToken(); // ,
						script.GetToken_NoDef(); // szGoalTextID
						aEndCondItem[ nEndCondItemNum ].m_ItemGoalData.m_dwGoalTextID = atoi( script.Token.Right( 4 ) );
						script.GetToken(); // , or )
						if( script.Token == "," )
							aEndCondItem[ nEndCondItemNum ].m_ItemGoalData.m_nOwnMonster = script.GetNumber();	// item-owning monster Index
					}

					if( ++nEndCondItemNum >= MAX_QUESTCONDITEM )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ END COND ITEM COUNT OVERFLOW. Max(%d) ]" ), MAX_QUESTCONDITEM );
						return FALSE;
					}
				}
				else if( script.Token == "SetEndCondKillNPC" )
				{
					script.GetToken(); // (
					int nIdx = script.GetNumber();
					if( nIdx < 0 || nIdx >= MAX_QUEST_KILL_NPC_COUNT )
					{
						nIdx = 0;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) Idx value out of range in SetEndCondKillNPC:[%d], MAX:[%d]" )
							, lpszFileName, script.GetLineNum(), nIdx, MAX_QUEST_KILL_NPC_COUNT );
					}
					script.GetToken(); // ,
					propQuest.m_nEndCondKillNPCIdx[nIdx] = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_nEndCondKillNPCNum[nIdx] = script.GetNumber();
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						propQuest.m_KillNPCGoalData[ nIdx ].m_dwGoalIndex = ++dwGoalIndex;
						propQuest.m_KillNPCGoalData[ nIdx ].m_fGoalPositionX = script.GetFloat();
						script.GetToken(); // ,
						propQuest.m_KillNPCGoalData[ nIdx ].m_fGoalPositionZ = script.GetFloat();
						script.GetToken(); // ,
						script.GetToken_NoDef(); // szGoalTextID
						propQuest.m_KillNPCGoalData[ nIdx ].m_dwGoalTextID = atoi( script.Token.Right( 4 ) );
						propQuest.m_KillNPCGoalData[ nIdx ].m_nOwnMonster = propQuest.m_nEndCondKillNPCIdx[nIdx];
					}
				}
				else if( script.Token == "SetEndCondPatrolZone" )
				{
					script.GetToken(); // (
					propQuest.m_dwEndCondPatrolWorld = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_rectEndCondPatrol.left = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_rectEndCondPatrol.top = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_rectEndCondPatrol.right = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_rectEndCondPatrol.bottom = script.GetNumber();
					propQuest.m_rectEndCondPatrol.NormalizeRect();
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						script.GetToken_NoDef();
						propQuest.m_dwPatrolDestinationID = atoi( script.Token.Right( 4 ) );
						script.GetToken(); // ,
						propQuest.m_PatrolWorldGoalData.m_dwGoalIndex = ++dwGoalIndex;
						propQuest.m_PatrolWorldGoalData.m_fGoalPositionX = script.GetFloat();
						script.GetToken(); // ,
						propQuest.m_PatrolWorldGoalData.m_fGoalPositionZ = script.GetFloat();
						script.GetToken(); // ,
						script.GetToken_NoDef(); // szGoalTextID
						propQuest.m_PatrolWorldGoalData.m_dwGoalTextID = atoi( script.Token.Right( 4 ) );
					}
				}
				else if( script.Token == "SetBeginCondCharacter" )		//gmpbigsun(20110413) : added
				{
					script.GetToken(); // (
					script.GetToken(); // "key"	-> unused, already saved in SetCharacter above.
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						propQuest.m_kBeginNpcData.m_dwGoalWorldID	= script.GetNumber();
						if( propQuest.m_kBeginNpcData.m_dwGoalWorldID < WI_WORLD_NONE || propQuest.m_kBeginNpcData.m_dwGoalWorldID > WI_WORLD_GUILDWAR1TO1_L )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "%s QuestID: %d(%s) SetBeginCondCharacter WorldID Error" ), lpszFileName, propQuest.m_wId, propQuest.m_szTitle );
						}
						script.GetToken(); // ,
						propQuest.m_kBeginNpcData.m_fGoalPositionX	= script.GetFloat();
						script.GetToken(); // ,
						propQuest.m_kBeginNpcData.m_fGoalPositionZ	= script.GetFloat();
						script.GetToken(); // ')'
					}
				}
				else if( script.Token == "SetEndCondCharacter" )
				{
					script.GetToken(); // (
					script.GetToken(); // "key"
					// if there is no string, substitute what is set in szLinkChar. i.e. itself.
					if( strlen( script.token ) == 0 )
						FLStrcpy( propQuest.m_szEndCondCharacter, _countof( propQuest.m_szEndCondCharacter ), szLinkChar[ 0 ] );
					else
						FLStrcpy( propQuest.m_szEndCondCharacter, _countof( propQuest.m_szEndCondCharacter ), script.token );
					LPCHARACTER lpCharacter = GetCharacter( propQuest.m_szEndCondCharacter );
					if( lpCharacter )
					{
						lpCharacter->m_awDstQuest.Add( static_cast< WORD >( nQuest ) );
						lpCharacter->m_anDstQuestItem.Add( 0 );
					}
					bEndCondCharacter = TRUE;
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						propQuest.m_MeetCharacterGoalData.m_dwGoalIndex = ++dwGoalIndex;
						propQuest.m_kBeginNpcData.m_dwGoalWorldID	= script.GetNumber();
						script.GetToken(); // ,

						if( propQuest.m_kBeginNpcData.m_dwGoalWorldID < WI_WORLD_NONE || propQuest.m_kBeginNpcData.m_dwGoalWorldID > WI_WORLD_GUILDWAR1TO1_L )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "%s QuestID: %d(%s) SetEndCondCharacter WorldID Error" ), lpszFileName, propQuest.m_wId, propQuest.m_szTitle );
						}
						propQuest.m_MeetCharacterGoalData.m_fGoalPositionX = script.GetFloat();
						script.GetToken(); // ,
						propQuest.m_MeetCharacterGoalData.m_fGoalPositionZ = script.GetFloat();
						script.GetToken(); // ,
						script.GetToken_NoDef(); // szGoalTextID
						propQuest.m_MeetCharacterGoalData.m_dwGoalTextID = atoi( script.Token.Right( 4 ) );
					}
				}
				else if( script.Token == "SetEndCondMultiCharacter" )
				{
					script.GetToken(); // (
					szEndCondCharNum = 0;
					propQuest.m_lpszEndCondMultiCharacter = new CHAR[ 64 * 10 ];
					ZeroMemory( propQuest.m_lpszEndCondMultiCharacter, 64 * 10 );
					do
					{
						script.GetToken(); // key
						FLStrcpy( &propQuest.m_lpszEndCondMultiCharacter[ szEndCondCharNum * 64 ], 64, script.token );

						script.GetToken(); // ,
						int nItem = script.GetNumber();

						LPCHARACTER lpCharacter = GetCharacter( &propQuest.m_lpszEndCondMultiCharacter[ szEndCondCharNum * 64 ] );
						if( lpCharacter )
						{
							lpCharacter->m_awDstQuest.Add( static_cast< WORD >( nQuest ) );
							lpCharacter->m_anDstQuestItem.Add( nItem );
						}
						else
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : %s does not exist" ), lpszFileName, script.GetLineNum(), szLinkChar[ szLinkCharNum ] );
						}
						szEndCondCharNum++;
						script.GetToken(); // , or )
					} while( *script.token != ')' && szEndCondCharNum < 10 );
					bEndCondCharacter = TRUE;
				}
				else if( script.Token == "SetEndCondDialog" )
				{
					script.GetToken(); // (
					script.GetToken();
					FLStrcpy( propQuest.m_szEndCondDlgCharKey, _countof( propQuest.m_szEndCondDlgCharKey ), script.token );
					script.GetToken(); // ,
					script.GetToken();
					FLStrcpy( propQuest.m_szEndCondDlgAddKey, _countof( propQuest.m_szEndCondDlgAddKey ), script.token );
					script.GetToken(); // , or )
					if( script.Token ==  "," )
					{
						propQuest.m_DialogCharacterGoalData.m_dwGoalIndex = ++dwGoalIndex;
						propQuest.m_DialogCharacterGoalData.m_fGoalPositionX = script.GetFloat();
						script.GetToken(); // ,
						propQuest.m_DialogCharacterGoalData.m_fGoalPositionZ = script.GetFloat();
						script.GetToken(); // ,
						script.GetToken_NoDef(); // szGoalTextID
						propQuest.m_DialogCharacterGoalData.m_dwGoalTextID = atoi( script.Token.Right( 4 ) );
					}
				}
				//sun: 9, 9th-10th pets
				
				
				
				else if( script.Token == "SetParam" )
				{
					script.GetToken(); // (
					int nIdx = script.GetNumber();
					if( nIdx < 0 || nIdx > 3 )
					{
						nIdx = 0;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetParam Idx value out of range (0~3)" ), lpszFileName, script.GetLineNum() );
					}
					script.GetToken(); // ,
					propQuest.m_nParam[ nIdx ] = script.GetNumber();
				}
				


				////////////////////////// dialogue - reward
				else if( script.Token == "SetDlgRewardItem" )
				{
					script.GetToken(); // (
					int nIdx = script.GetNumber();
					if( nIdx < 0 || nIdx > 3 )
					{
						nIdx = 0;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetDlgRewardItem Idx value out of range (0~3)" ), lpszFileName, script.GetLineNum() );
					}
					script.GetToken(); // ,
					propQuest.m_nDlgRewardItemIdx[ nIdx ] = script.GetNumber();
					script.GetToken(); // ,
					propQuest.m_nDlgRewardItemNum[ nIdx ] = script.GetNumber();
				}
				else if( script.Token == "SetEndRewardItem" )
				{
					script.GetToken(); // (

					int nSex = script.GetNumber();
					script.GetToken(); // ,

					int nType = script.GetNumber();
					script.GetToken(); // ,
					int nJobOrItem = script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_JOB )	// this is a Job check, so why was it checked with MAX_QUESTCONDITEM..
					{
						TCHAR szErrorMsg[128] = { 0, };
						FLSPrintf( szErrorMsg, _countof( szErrorMsg ), "[FileName:%s][Line:%d] Job Invalid:[%d]", lpszFileName, script.GetLineNum(), nJobOrItem );
						AfxMessageBox( szErrorMsg, MB_OK );
					}
					else if( nType == 1 )
					{
						PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( nJobOrItem );
						if( pItemProp == NULL )
						{
							TCHAR szErrorMsg[128] = { 0, };
							FLSPrintf( szErrorMsg, _countof( szErrorMsg ), "[FileName:%s][Line:%d] ItemId Invalid:[%d]", lpszFileName, script.GetLineNum(), nJobOrItem );
							AfxMessageBox( szErrorMsg, MB_OK );
						}
					}
					script.GetToken(); // ,

					aEndRewardItem[ nEndRewardItemNum ].m_nSex = static_cast< char >( nSex );
					aEndRewardItem[ nEndRewardItemNum ].m_nType = static_cast< char >( nType );
					aEndRewardItem[ nEndRewardItemNum ].m_nJobOrItem =  nJobOrItem;
					aEndRewardItem[ nEndRewardItemNum ].m_nItemIdx = script.GetNumber();
					script.GetToken(); // ,
					aEndRewardItem[ nEndRewardItemNum ].m_nItemNum = script.GetNumber();
					//sun: 13, __CHIPI_QUESTITEM_FLAG
					script.GetToken();
					if( script.Token == "," )	// , (binding setting)
						aEndRewardItem[ nEndRewardItemNum ].m_byFlag = static_cast<BYTE>( script.GetNumber() );

					if( ++nEndRewardItemNum >= MAX_QUESTCONDITEM )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ END REWARD ITEM COUNT OVERFLOW. Max(%d) ]" ), MAX_QUESTCONDITEM );
						return FALSE;
					}
				}
				else if( script.Token == "SetEndRewardItemWithAbilityOption" )
				{
					script.GetToken();	// (
					int nSex	= script.GetNumber();
					script.GetToken();	// ,
					int nType	= script.GetNumber();
					script.GetToken();	// ,
					int nJobOrItem	= script.GetNumber();
					if( nType == 0 && nJobOrItem >= MAX_JOB )	// this is a Job check, so why was it checked with MAX_QUESTCONDITEM..
					{
						TCHAR szErrorMsg[128] = { 0, };
						FLSPrintf( szErrorMsg, _countof( szErrorMsg ), "%s(%d) Job Invalid:[%d]", lpszFileName, script.GetLineNum(), nJobOrItem );
						AfxMessageBox( szErrorMsg, MB_OK );
					}
					else if( nType == 1 )
					{
						PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( nJobOrItem );
						if( pItemProp == NULL )
						{
							TCHAR szErrorMsg[128] = { 0, };
							FLSPrintf( szErrorMsg, _countof( szErrorMsg ), "%s(%d) ItemId Invalid:[%d]", lpszFileName, script.GetLineNum(), nJobOrItem );
							AfxMessageBox( szErrorMsg, MB_OK );
						}
					}
					script.GetToken();	// ,
					aEndRewardItem[nEndRewardItemNum].m_nSex	= static_cast< char >( nSex );
					aEndRewardItem[nEndRewardItemNum].m_nType	= static_cast< char >( nType );
					aEndRewardItem[nEndRewardItemNum].m_nJobOrItem	=  nJobOrItem;
					aEndRewardItem[nEndRewardItemNum].m_nItemIdx	= script.GetNumber();
					script.GetToken();	// ,
					aEndRewardItem[nEndRewardItemNum].m_nItemNum	= script.GetNumber();
					script.GetToken();	// ,
					aEndRewardItem[nEndRewardItemNum].m_nAbilityOption	= script.GetNumber();
					//sun: 13, __CHIPI_QUESTITEM_FLAG
					script.GetToken();
					if( script.Token == "," )	// , (binding setting)
						aEndRewardItem[ nEndRewardItemNum ].m_byFlag = static_cast<BYTE>( script.GetNumber() );

					nEndRewardItemNum++;
				}
				
				//sun: 9, 9th-10th pets
				
				
				
				//sun: 8, // __S8_PK
				
				//sun: 9th additions
				
				
				else if( script.Token == "SetEndRewardSkillBuff" )
				{
					script.GetToken(); // (
					const int Nth = script.GetNumber();
					if( Nth < 0 || Nth >= MAX_QUEST_REWARD_BUFF )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID REWARD SKILL BUFF INDEX. INDEX:(%d), MAX:(%d) ]" )
							, Nth, MAX_QUEST_REWARD_BUFF );
						FLASSERT( 0 );
						return FALSE;
					}
					script.GetToken(); // ,
					propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillID		= script.GetNumber();

					SkillProp* pSkillProp		= GetSkillProp( propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillID );
					if( pSkillProp == NULL )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID REWARD SKILL ID. SKILL_ID:(%d) ]" )
							, propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillID );
						FLASSERT( 0 );
						return FALSE;
					}

					script.GetToken(); // ,
					propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillLevel		= script.GetNumber();

					AddSkillProp* pAddSkillProp	= GetAddSkillProp( pSkillProp->dwSubDefine, propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillLevel );
					if( pAddSkillProp == NULL )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID REWARD SKILL LEVEL. SKILL_ID:(%d), LEVEL(%d) ]" )
							, propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillID, propQuest.m_kEndRewardSkillBuff[ Nth ].dwSkillLevel );
						FLASSERT( 0 );
						return FALSE;
					}
				}
				// remove end quest
				else if( script.Token == "SetEndRemoveQuest" )
				{
					script.GetToken(); // (
					int nRemoveQuestIdx = 0;
					do
					{
						propQuest.m_anEndRemoveQuest[ nRemoveQuestIdx++ ] = script.GetNumber();;
						script.GetToken(); // , or )
					} while( *script.token != ')' && nRemoveQuestIdx < MAX_QUESTREMOVE );
				}
				// remove end item
				else if( script.Token == "SetEndRemoveItem" )
				{
					script.GetToken(); // (
					int nIdx = script.GetNumber();
					if( nIdx < 0 || nIdx > 7 )
					{
						nIdx = 0;
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetEndRemoveItem Idx value out of range (0~3)" ), lpszFileName, script.GetLineNum() );
					}
					script.GetToken(); // ,
					propQuest.m_dwEndRemoveItemIdx[ nIdx ] = static_cast< DWORD >( script.GetNumber() );
					script.GetToken(); // ,
					propQuest.m_nEndRemoveItemNum[ nIdx ] = script.GetNumber();
				}
				
				
				else if( script.Token == "QuestItem" )
				{
					QUESTITEM qi;
					script.GetToken();	// (
					DWORD dwMoverIdx = script.GetNumber();
					qi.dwQuest	= nQuest;//script.GetNumber();
					qi.dwState	= 0;//script.GetNumber();
					script.GetToken();	// ,
					qi.dwIndex	= script.GetNumber();
					FLASSERT( qi.dwIndex );
					script.GetToken();	// ,
					qi.dwProbability	= script.GetNumber();	//
					script.GetToken();	// ,
					qi.dwNumber	= script.GetNumber();	//
					script.GetToken();	// )


					if( _GetContentState( CT_DROP_ITEM_REFORM ) != CS_VER1 )
					{
						MoverProp* pMoverProp = GetMoverProp( dwMoverIdx );
						pMoverProp->m_QuestItemGenerator.AddTail( qi );	// copy
					}
				}
				
				
				//////////////////////////
				else if( script.Token == "SetDialog" )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetDialog is not read here any more: the lines are in Quest/questDialog.csv" ), lpszFileName, script.GetLineNum() );
				}
				if( script.Token == "SetPatrolZoneName" )
				{
					script.GetToken(); // (
					CString string = GetLangScript( script );
					if( string.GetLength() < 64 )
						FLStrcpy( propQuest.m_szPatrolZoneName, _countof( propQuest.m_szPatrolZoneName ), string );
					else
						FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) SetPatrolZoneName string exceeds 64 bytes" ), lpszFileName, script.GetLineNum() );
				}
				
				
				
				else if( script.Token == "state" )
				{
					int nState = script.GetNumber();

					QuestState* pQuestState = new QuestState;
					propQuest.m_questState[ nState ] = pQuestState;
					pQuestState->m_szDesc[ 0 ] = 0;
					script.GetToken(); // key or anything

					int temp=0;


					while( script.Token[0] != '}' )
					{
						temp++;


						if( script.Token == "QuestItem" )
						{
							QUESTITEM qi;
							script.GetToken();	// (
							DWORD dwMoverIdx = script.GetNumber();
							qi.dwQuest	= nQuest;//script.GetNumber();
							qi.dwState	= nState;//script.GetNumber();
							script.GetToken();	// ,
							qi.dwIndex	= script.GetNumber();
							script.GetToken();	// ,
							qi.dwProbability	= script.GetNumber();	//
							script.GetToken();	// ,
							qi.dwNumber	= script.GetNumber();	//
							script.GetToken();	// )

							if( _GetContentState( CT_DROP_ITEM_REFORM ) != CS_VER1 )
							{
								MoverProp* pMoverProp = GetMoverProp( dwMoverIdx );
								pMoverProp->m_QuestItemGenerator.AddTail( qi );	// copy
							}
						}
						else if( script.Token == "SetDesc" || script.Token == "SetCond" || script.Token == "SetStatus" )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) %s is not read here any more: the state texts are in Quest/questState.csv" ), lpszFileName, script.GetLineNum(), (const char*)script.Token );
						}
						script.GetToken(); // key or anything
					}
				}
		}
		// if EndCondCharacter is not set, substitute LinkChar.
		if( bEndCondCharacter == FALSE )
		{
			// if there is no string, substitute what is set in szLinkChar. i.e. itself.
			if( szLinkCharNum == 1 )
			{
				LPCHARACTER lpCharacter = GetCharacter( szLinkChar[ 0 ] );
				if( lpCharacter )
				{
					lpCharacter->m_awDstQuest.Add( static_cast< WORD >( nQuest ) );
					lpCharacter->m_anDstQuestItem.Add( lpCharacter->m_anSrcQuestItem.GetAt( 0 ) );
				}
				FLStrcpy( propQuest.m_szEndCondCharacter, _countof( propQuest.m_szEndCondCharacter ), szLinkChar[ 0 ] );
			}
			else if( szLinkCharNum > 1 )
				{
					propQuest.m_lpszEndCondMultiCharacter = new CHAR[ 64 * 10 ];
					ZeroMemory( propQuest.m_lpszEndCondMultiCharacter, 64 * 10 );
					for( int i = 0; i < szLinkCharNum; i++ )
					{
						FLStrcpy( &propQuest.m_lpszEndCondMultiCharacter[ i * 64 ], 64, szLinkChar[ 0 ] );
						LPCHARACTER lpCharacter = GetCharacter( szLinkChar[ i ] );
						if( lpCharacter )
						{
							lpCharacter->m_awDstQuest.Add( static_cast< WORD >( nQuest ) );
							lpCharacter->m_anDstQuestItem.Add( lpCharacter->m_anSrcQuestItem.GetAt( i ) );
						}
					}
				}
		}
		if( nBeginCondItemNum )
		{
			propQuest.m_paBeginCondItem = new QuestPropItem[ nBeginCondItemNum ];
			memcpy( propQuest.m_paBeginCondItem, aBeginCondItem, sizeof( QuestPropItem ) * nBeginCondItemNum );
			propQuest.m_nBeginCondItemNum = static_cast< char >( nBeginCondItemNum );
		}
		//sun: 8, // __S8_PK
		if( nBeginCondNotItemNum )
		{
			propQuest.m_paBeginCondNotItem = new QuestPropItem[ nBeginCondNotItemNum ];
			memcpy( propQuest.m_paBeginCondNotItem, aBeginCondNotItem, sizeof( QuestPropItem ) * nBeginCondNotItemNum );
			propQuest.m_nBeginCondNotItemNum = static_cast< char >( nBeginCondNotItemNum );
		}

		if( nEndCondOneItemNum )
		{
			propQuest.m_paEndCondOneItem = new QuestPropItem[ nEndCondOneItemNum ];
			memcpy( propQuest.m_paEndCondOneItem, aEndCondOneItem, sizeof( QuestPropItem ) * nEndCondOneItemNum );
			propQuest.m_nEndCondOneItemNum = static_cast< char >( nEndCondOneItemNum );
		}

		if( nEndCondItemNum )
		{
			propQuest.m_paEndCondItem = new QuestPropItem[ nEndCondItemNum ];
			memcpy( propQuest.m_paEndCondItem, aEndCondItem, sizeof( QuestPropItem ) * nEndCondItemNum );
			propQuest.m_nEndCondItemNum = static_cast< char >( nEndCondItemNum );
		}
		if( nEndRewardItemNum )
		{
			propQuest.m_paEndRewardItem = new QuestPropItem[ nEndRewardItemNum ];
			memcpy( propQuest.m_paEndRewardItem, aEndRewardItem, sizeof( QuestPropItem ) * nEndRewardItemNum );
			propQuest.m_nEndRewardItemNum = nEndRewardItemNum;
		}

		BOOL bAdd	= TRUE;
		// the rock-paper-scissors quest is for Taiwan only	// delete quest
		if( //g_xFlyffConfig->GetMainLanguage() != LANG_TWN &&
			nQuest == QUEST_INDEX( 5015, QUEST_KAWIBAWIBO01 ) )
			bAdd	= FALSE;
		if( bAdd )
		{
			if( nQuest >= 0 )
			{
				m_aPropQuest.SetAt( nQuest, &propQuest );
			}
			else
			{
#ifdef __WORLDSERVER
				for( int nNth = 0; nNth < 32; ++nNth )
				{
					SAFE_DELETE_ARRAY( propQuest.m_apQuestDialog[ nNth ] );
				}
#endif // __WORLDSERVER
			}
		}
		else
		{
#ifdef __WORLDSERVER
			for( int nNth = 0; nNth < 32; ++nNth )
			{
				SAFE_DELETE_ARRAY( propQuest.m_apQuestDialog[ nNth ] );
			}
#endif // __WORLDSERVER			}
		}

		nQuest = script.GetNumber();  // id
	}
	if( bOptimize )
		m_aPropQuest.Optimize();

	return TRUE;
}

// Dialog lines (world server only) and state descriptions of every quest; the quests themselves come from the propQuest scripts.
BOOL CProject::LoadPropQuestTexts()
{
#ifdef __WORLDSERVER
	FLTable kDialog;
	if( kDialog.Load( "Quest/questDialog.csv", { { "quest", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "slot", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "text", FLColumn::STRING, FLColumn::REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kDialog )
	{
		QuestProp* pQuest	= m_aPropQuest.GetAt( kRow.Symbol( "quest" ) );
		if( pQuest == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Quest/questDialog.csv row %d: the quest %s does not exist ]" ), (int)kRow.Index() + 1, kRow.String( "quest" ).c_str() );
			continue;
		}
		const int nNum	= kRow.Symbol( "slot" );
		CString string	= kRow.Text( "text" ).c_str();
		if( string.IsEmpty() )
			string	= " ";
		if( nNum >= 0 && nNum < 32 )
		{
			if( pQuest->m_apQuestDialog[ nNum ] != NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ DUPLICATE QUEST DIALOG NUMBER (%s)(%s)(%d) ]" ), pQuest->m_szTitle, pQuest->m_apQuestDialog[ nNum ], nNum );
				SAFE_DELETE_ARRAY( pQuest->m_apQuestDialog[ nNum ] );
			}
			pQuest->m_apQuestDialog[ nNum ]	= new CHAR[ string.GetLength() + 1 ];
			FLStrcpy( pQuest->m_apQuestDialog[ nNum ], string.GetLength() + 1, string );
		}
	}
#endif	// __WORLDSERVER

	FLTable kState;
	if( kState.Load( "Quest/questState.csv", { { "quest", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "state", FLColumn::INT, FLColumn::REQUIRED }, { "desc", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kState )
	{
		QuestProp* pQuest	= m_aPropQuest.GetAt( kRow.Symbol( "quest" ) );
		if( pQuest == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Quest/questState.csv row %d: the quest %s does not exist ]" ), (int)kRow.Index() + 1, kRow.String( "quest" ).c_str() );
			continue;
		}
		const int nState	= kRow.Int( "state" );
		if( nState < 0 || nState >= _countof( pQuest->m_questState ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Quest/questState.csv row %d: state %d is out of range (0~%d) ]" ), (int)kRow.Index() + 1, nState, (int)_countof( pQuest->m_questState ) - 1 );
			continue;
		}
		if( pQuest->m_questState[ nState ] == NULL )
		{
			pQuest->m_questState[ nState ]	= new QuestState;
			pQuest->m_questState[ nState ]->m_szDesc[ 0 ]	= 0;
		}
		if( kRow.IsSet( "desc" ) )
		{
			CString string	= kRow.Text( "desc" ).c_str();
			if( string.IsEmpty() )
				string	= " ";
			if( string.GetLength() < 512 )
				FLStrcpy( pQuest->m_questState[ nState ]->m_szDesc, _countof( pQuest->m_questState[ nState ]->m_szDesc ), string );
			else
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Quest/questState.csv row %d: the text is too long (SetDesc length exceeded) ]" ), (int)kRow.Index() + 1 );
		}
	}

	FLTable kQuest;
	if( kQuest.Load( "Quest/quest.csv", {
		{ "quest", FLColumn::SYMBOL, FLColumn::UNIQUE }, { "title", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "head", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "pet_levelup", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "quest_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "repeat", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "no_remove", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_sex", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_skill_idx", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_skill_lvl", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_pkvalue", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_level_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_level_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_party", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_party_num_comp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_party_num", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_party_leader", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_guild", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_guild_num_comp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_guild_num", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_guild_leader", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_disguise_mover_index", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_set_disguise_mover_index", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_set_add_gold", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_pet_exp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_pet_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_tutorial_state", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "begin_cond_tsp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_party", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_party_num_comp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_party_num", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_party_leader", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_guild", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_guild_num_comp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_guild_num", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_guild_leader", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_state", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_skill_idx", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_skill_lvl", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_level_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_level_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_exp_percent_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_exp_percent_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_gold", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_limit_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_pet_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_pet_exp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_disguise_mover_index", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_cond_tsp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_cond_guild_war_win", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "begin_cond_guild_war_win", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_reward_gold_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_gold_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_exp_min", FLColumn::INT64, FLColumn::NOT_REQUIRED },
		{ "end_reward_exp_max", FLColumn::INT64, FLColumn::NOT_REQUIRED }, { "end_reward_skill_point", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_pkvalue_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_reward_pkvalue_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_hide", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_tsp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_remove_gold", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_remove_tsp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "check_buff_index", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "reward_buff_index", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "reward_buff_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "end_reward_teleport", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "end_reward_teleport_pos_x", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "end_reward_teleport_pos_y", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "end_reward_teleport_pos_z", FLColumn::FLOAT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kQuest )
	{
		QuestProp* pQuest	= m_aPropQuest.GetAt( kRow.Symbol( "quest" ) );
		if( pQuest == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Quest/quest.csv row %d: the quest %s does not exist ]" ), (int)kRow.Index() + 1, kRow.String( "quest" ).c_str() );
			continue;
		}
		if( kRow.IsSet( "title" ) )
		{
			CString string	= kRow.Text( "title" ).c_str();
			if( string.IsEmpty() )
				string	= " ";
			FLStrcpy( pQuest->m_szTitle, _countof( pQuest->m_szTitle ), string );
		}
		if( kRow.IsSet( "head" ) )
		{
			pQuest->m_nHeadQuest	= static_cast< WORD >( kRow.Symbol( "head" ) );
			if( pQuest->m_nHeadQuest >= 1800 && pQuest->m_nHeadQuest <= 1999 )
			{
				switch( pQuest->m_nHeadQuest )
				{
				case 1992:
					pQuest->m_nHeadQuest	= QUEST_KIND_EVENT;
					break;
				case 1993:
				case 1994:
				case 1995:
				case 1997:
				case 1998:
					pQuest->m_nHeadQuest	= QUEST_KIND_NORMAL;
					break;
				case 1996:
					pQuest->m_nHeadQuest	= QUEST_KIND_SCENARIO;
					break;
				case 1999:
					pQuest->m_nHeadQuest	= QUEST_KIND_REQUEST;
					break;
				default:
					pQuest->m_nHeadQuest	= QUEST_KIND_SCENARIO;
				}
			}
		}
		if( kRow.Bool( "pet_levelup", false ) )
			pQuest->m_bEndRewardPetLevelup	= TRUE;
		if( kRow.IsSet( "quest_type" ) )
			pQuest->m_nQuestType	= static_cast< CHAR >( kRow.Symbol( "quest_type" ) );
		if( kRow.IsSet( "repeat" ) )
			pQuest->m_bRepeat	= ( kRow.Symbol( "repeat" ) != 0 );
		if( kRow.IsSet( "no_remove" ) )
			pQuest->m_bNoRemove	= !kRow.Symbol( "no_remove" );
		if( kRow.IsSet( "begin_cond_sex" ) )
			pQuest->m_nBeginCondSex	= static_cast< char >( kRow.Symbol( "begin_cond_sex" ) );
		if( kRow.IsSet( "begin_cond_skill_idx" ) )
			pQuest->m_nBeginCondSkillIdx	= kRow.Symbol( "begin_cond_skill_idx" );
		if( kRow.IsSet( "begin_cond_skill_lvl" ) )
			pQuest->m_nBeginCondSkillLvl	= static_cast< char >( kRow.Symbol( "begin_cond_skill_lvl" ) );
		if( kRow.IsSet( "begin_cond_pkvalue" ) )
			pQuest->m_nBeginCondPKValue	= kRow.Symbol( "begin_cond_pkvalue" );
		if( kRow.IsSet( "begin_cond_level_min" ) )
			pQuest->m_nBeginCondLevelMin	= static_cast< BYTE >( kRow.Symbol( "begin_cond_level_min" ) );
		if( kRow.IsSet( "begin_cond_level_max" ) )
			pQuest->m_nBeginCondLevelMax	= static_cast< BYTE >( kRow.Symbol( "begin_cond_level_max" ) );
		if( kRow.IsSet( "begin_cond_party" ) )
			pQuest->m_nBeginCondParty	= static_cast< char >( kRow.Symbol( "begin_cond_party" ) );
		if( kRow.IsSet( "begin_cond_party_num_comp" ) )
			pQuest->m_nBeginCondPartyNumComp	= static_cast< char >( kRow.Symbol( "begin_cond_party_num_comp" ) );
		if( kRow.IsSet( "begin_cond_party_num" ) )
			pQuest->m_nBeginCondPartyNum	= static_cast< char >( kRow.Symbol( "begin_cond_party_num" ) );
		if( kRow.IsSet( "begin_cond_party_leader" ) )
			pQuest->m_nBeginCondPartyLeader	= static_cast< char >( kRow.Symbol( "begin_cond_party_leader" ) );
		if( kRow.IsSet( "begin_cond_guild" ) )
			pQuest->m_nBeginCondGuild	= static_cast< char >( kRow.Symbol( "begin_cond_guild" ) );
		if( kRow.IsSet( "begin_cond_guild_num_comp" ) )
			pQuest->m_nBeginCondGuildNumComp	= static_cast< char >( kRow.Symbol( "begin_cond_guild_num_comp" ) );
		if( kRow.IsSet( "begin_cond_guild_num" ) )
			pQuest->m_nBeginCondGuildNum	= static_cast< WORD >( kRow.Symbol( "begin_cond_guild_num" ) );
		if( kRow.IsSet( "begin_cond_guild_leader" ) )
			pQuest->m_nBeginCondGuildLeader	= static_cast< char >( kRow.Symbol( "begin_cond_guild_leader" ) );
		if( kRow.IsSet( "begin_cond_disguise_mover_index" ) )
			pQuest->m_nBeginCondDisguiseMoverIndex	= kRow.Symbol( "begin_cond_disguise_mover_index" );
		if( kRow.IsSet( "begin_set_disguise_mover_index" ) )
			pQuest->m_nBeginSetDisguiseMoverIndex	= kRow.Symbol( "begin_set_disguise_mover_index" );
		if( kRow.IsSet( "begin_set_add_gold" ) )
			pQuest->m_nBeginSetAddGold	= kRow.Symbol( "begin_set_add_gold" );
		if( kRow.IsSet( "begin_cond_pet_exp" ) )
			pQuest->m_nBeginCondPetExp	= kRow.Symbol( "begin_cond_pet_exp" );
		if( kRow.IsSet( "begin_cond_pet_level" ) )
			pQuest->m_nBeginCondPetLevel	= kRow.Symbol( "begin_cond_pet_level" );
		if( kRow.IsSet( "begin_cond_tutorial_state" ) )
			pQuest->m_nBeginCondTutorialState	= kRow.Symbol( "begin_cond_tutorial_state" );
		if( kRow.IsSet( "begin_cond_tsp" ) )
			pQuest->m_nBeginCondTSP	= kRow.Symbol( "begin_cond_tsp" );
		if( kRow.IsSet( "end_cond_party" ) )
			pQuest->m_nEndCondParty	= static_cast< char >( kRow.Symbol( "end_cond_party" ) );
		if( kRow.IsSet( "end_cond_party_num_comp" ) )
			pQuest->m_nEndCondPartyNumComp	= static_cast< char >( kRow.Symbol( "end_cond_party_num_comp" ) );
		if( kRow.IsSet( "end_cond_party_num" ) )
			pQuest->m_nEndCondPartyNum	= static_cast< WORD >( kRow.Symbol( "end_cond_party_num" ) );
		if( kRow.IsSet( "end_cond_party_leader" ) )
			pQuest->m_nEndCondPartyLeader	= static_cast< char >( kRow.Symbol( "end_cond_party_leader" ) );
		if( kRow.IsSet( "end_cond_guild" ) )
			pQuest->m_nEndCondGuild	= static_cast< char >( kRow.Symbol( "end_cond_guild" ) );
		if( kRow.IsSet( "end_cond_guild_num_comp" ) )
			pQuest->m_nEndCondGuildNumComp	= static_cast< char >( kRow.Symbol( "end_cond_guild_num_comp" ) );
		if( kRow.IsSet( "end_cond_guild_num" ) )
			pQuest->m_nEndCondGuildNum	= static_cast< WORD >( kRow.Symbol( "end_cond_guild_num" ) );
		if( kRow.IsSet( "end_cond_guild_leader" ) )
			pQuest->m_nEndCondGuildLeader	= static_cast< char >( kRow.Symbol( "end_cond_guild_leader" ) );
		if( kRow.IsSet( "end_cond_state" ) )
			pQuest->m_nEndCondState	= static_cast< BYTE >( kRow.Symbol( "end_cond_state" ) );
		if( kRow.IsSet( "end_cond_skill_idx" ) )
			pQuest->m_nEndCondSkillIdx	= kRow.Symbol( "end_cond_skill_idx" );
		if( kRow.IsSet( "end_cond_skill_lvl" ) )
			pQuest->m_nEndCondSkillLvl	= static_cast< char >( kRow.Symbol( "end_cond_skill_lvl" ) );
		if( kRow.IsSet( "end_cond_level_min" ) )
			pQuest->m_nEndCondLevelMin	= static_cast< BYTE >( kRow.Symbol( "end_cond_level_min" ) );
		if( kRow.IsSet( "end_cond_level_max" ) )
			pQuest->m_nEndCondLevelMax	= static_cast< BYTE >( kRow.Symbol( "end_cond_level_max" ) );
		if( kRow.IsSet( "end_cond_exp_percent_min" ) )
			pQuest->m_nEndCondExpPercentMin	= kRow.Symbol( "end_cond_exp_percent_min" );
		if( kRow.IsSet( "end_cond_exp_percent_max" ) )
			pQuest->m_nEndCondExpPercentMax	= kRow.Symbol( "end_cond_exp_percent_max" );
		if( kRow.IsSet( "end_cond_gold" ) )
			pQuest->m_nEndCondGold	= kRow.Symbol( "end_cond_gold" );
		if( kRow.IsSet( "end_cond_limit_time" ) )
			pQuest->m_nEndCondLimitTime	= kRow.Symbol( "end_cond_limit_time" );
		if( kRow.IsSet( "end_cond_pet_level" ) )
			pQuest->m_nEndCondPetLevel	= kRow.Symbol( "end_cond_pet_level" );
		if( kRow.IsSet( "end_cond_pet_exp" ) )
			pQuest->m_nEndCondPetExp	= kRow.Symbol( "end_cond_pet_exp" );
		if( kRow.IsSet( "end_cond_disguise_mover_index" ) )
			pQuest->m_nEndCondDisguiseMoverIndex	= kRow.Symbol( "end_cond_disguise_mover_index" );
		if( kRow.IsSet( "end_cond_tsp" ) )
			pQuest->m_nEndCondTSP	= kRow.Symbol( "end_cond_tsp" );
#ifdef __GUILD_HOUSE_MIDDLE
		if( kRow.IsSet( "end_cond_guild_war_win" ) )
			pQuest->m_nEndCondGuildWarWin	= kRow.Symbol( "end_cond_guild_war_win" );
#endif	// __GUILD_HOUSE_MIDDLE
#ifdef __GUILD_HOUSE_MIDDLE
		if( kRow.IsSet( "begin_cond_guild_war_win" ) )
			pQuest->m_nBeginCondGuildWarWin	= kRow.Symbol( "begin_cond_guild_war_win" );
#endif	// __GUILD_HOUSE_MIDDLE
		if( kRow.IsSet( "end_reward_gold_min" ) )
			pQuest->m_nEndRewardGoldMin	= kRow.Symbol( "end_reward_gold_min" );
		if( kRow.IsSet( "end_reward_gold_max" ) )
			pQuest->m_nEndRewardGoldMax	= kRow.Symbol( "end_reward_gold_max" );
		if( kRow.IsSet( "end_reward_exp_min" ) )
			pQuest->m_n64EndRewardExpMin	= kRow.Int64( "end_reward_exp_min" );
		if( kRow.IsSet( "end_reward_exp_max" ) )
			pQuest->m_n64EndRewardExpMax	= kRow.Int64( "end_reward_exp_max" );
		if( kRow.IsSet( "end_reward_skill_point" ) )
			pQuest->m_nEndRewardSkillPoint	= kRow.Symbol( "end_reward_skill_point" );
		if( kRow.IsSet( "end_reward_pkvalue_min" ) )
			pQuest->m_nEndRewardPKValueMin	= kRow.Symbol( "end_reward_pkvalue_min" );
		if( kRow.IsSet( "end_reward_pkvalue_max" ) )
			pQuest->m_nEndRewardPKValueMax	= kRow.Symbol( "end_reward_pkvalue_max" );
		if( kRow.IsSet( "end_reward_hide" ) )
			pQuest->m_bEndRewardHide	= ( kRow.Symbol( "end_reward_hide" ) != 0 );
		if( kRow.IsSet( "end_reward_tsp" ) )
			pQuest->m_nEndRewardTSP	= kRow.Symbol( "end_reward_tsp" );
		if( kRow.IsSet( "end_remove_gold" ) )
			pQuest->m_nEndRemoveGold	= kRow.Symbol( "end_remove_gold" );
		if( kRow.IsSet( "end_remove_tsp" ) )
			pQuest->m_nEndRemoveTSP	= kRow.Symbol( "end_remove_tsp" );
#ifdef DAILY_QUEST
		if( kRow.IsSet( "check_buff_index" ) )
			pQuest->m_nCheckBuffIndex	= kRow.Symbol( "check_buff_index" );
#endif	// DAILY_QUEST
#ifdef DAILY_QUEST
		if( kRow.IsSet( "reward_buff_index" ) )
			pQuest->m_nRewardBuffIndex	= kRow.Symbol( "reward_buff_index" );
		if( kRow.IsSet( "reward_buff_time" ) )
			pQuest->m_nRewardBuffTime	= kRow.Symbol( "reward_buff_time" );
#endif	// DAILY_QUEST
		if( kRow.IsSet( "end_reward_teleport" ) )
			pQuest->m_nEndRewardTeleport	= kRow.Symbol( "end_reward_teleport" );
		if( kRow.IsSet( "end_reward_teleport_pos_x" ) )
			pQuest->m_nEndRewardTeleportPos.x	= kRow.Float( "end_reward_teleport_pos_x" );
		if( kRow.IsSet( "end_reward_teleport_pos_y" ) )
			pQuest->m_nEndRewardTeleportPos.y	= kRow.Float( "end_reward_teleport_pos_y" );
		if( kRow.IsSet( "end_reward_teleport_pos_z" ) )
			pQuest->m_nEndRewardTeleportPos.z	= kRow.Float( "end_reward_teleport_pos_z" );
	}
	return TRUE;
}

const DWORD	dwDefault	= (DWORD)0xFFFFFFFF;
// must be done after loading SkillData/propSkill.csv.
BOOL CProject::LoadPropAddSkill( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, {
		{ "dwID", FLColumn::SYMBOL }, { "dwSkillPropID", FLColumn::SYMBOL }, { "dwSkillLvl", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMin", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwAbilityMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMinPVP", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMaxPVP", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAttackSpeed", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwDmgShift", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwProbability", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwProbabilityPVP", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwTaunt", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwDestParam1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAdjParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAdjParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwChgParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "destData1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "destData2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "destData3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillRatePVP", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nReqMp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nReqFp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCooldown", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCastingTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSkillRange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCircleTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwPainTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nSkillCount", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillExp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwComboSkillTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	// an unset cell (`=`) is NULL_ID: the PvP columns and the cooldown test for it below
	const int nUnset	= static_cast<int>( dwDefault );

	AddSkillProp pAddSkillProp;
	for( const FLRow& kRow : kTable )
	{
		const int i = kRow.Symbol( "dwID" );
		if( i == 0 )			// without this, even blanks at the end of the file were read one after another
			break;

		pAddSkillProp.dwID = i;
		pAddSkillProp.dwSkillPropID = static_cast<DWORD>( kRow.Symbol( "dwSkillPropID", nUnset ) );
		pAddSkillProp.dwSkillLvl = static_cast<DWORD>( kRow.Symbol( "dwSkillLvl", nUnset ) );
		pAddSkillProp.dwAbilityMin = static_cast<DWORD>( kRow.Symbol( "dwAbilityMin", nUnset ) );
		pAddSkillProp.dwAbilityMax = static_cast<DWORD>( kRow.Symbol( "dwAbilityMax", nUnset ) );

		pAddSkillProp.dwAbilityMinPVP	= static_cast<DWORD>( kRow.Symbol( "dwAbilityMinPVP", nUnset ) );		// PvP effect minimum
		pAddSkillProp.dwAbilityMaxPVP	= static_cast<DWORD>( kRow.Symbol( "dwAbilityMaxPVP", nUnset ) );		// PvP effect maximum

		pAddSkillProp.dwAttackSpeed_ = static_cast<DWORD>( kRow.Symbol( "dwAttackSpeed", nUnset ) );
		pAddSkillProp.dwDmgShift = static_cast<DWORD>( kRow.Symbol( "dwDmgShift", nUnset ) );
		pAddSkillProp.dwProbability = static_cast<DWORD>( kRow.Symbol( "dwProbability", nUnset ) );

		pAddSkillProp.dwProbabilityPVP	= static_cast<DWORD>( kRow.Symbol( "dwProbabilityPVP", nUnset ) );

		pAddSkillProp.dwTaunt_ = static_cast<DWORD>( kRow.Symbol( "dwTaunt", nUnset ) );
		pAddSkillProp.dwDestParam[0] = static_cast<DWORD>( kRow.Symbol( "dwDestParam1", nUnset ) );
		pAddSkillProp.dwDestParam[1] = static_cast<DWORD>( kRow.Symbol( "dwDestParam2", nUnset ) );
		pAddSkillProp.dwAdjParamVal[0] = static_cast<DWORD>( kRow.Symbol( "dwAdjParamVal1", nUnset ) );
		pAddSkillProp.dwAdjParamVal[1] = static_cast<DWORD>( kRow.Symbol( "dwAdjParamVal2", nUnset ) );
		pAddSkillProp.dwChgParamVal[0] = static_cast<DWORD>( kRow.Symbol( "dwChgParamVal1", nUnset ) );
		pAddSkillProp.dwChgParamVal[1] = static_cast<DWORD>( kRow.Symbol( "dwChgParamVal2", nUnset ) );
		pAddSkillProp.arrAddSkillDestNumData1[0] = kRow.Symbol( "destData1", nUnset );
		pAddSkillProp.arrAddSkillDestNumData1[1] = kRow.Symbol( "destData2", nUnset );
		pAddSkillProp.arrAddSkillDestNumData1[2] = kRow.Symbol( "destData3", nUnset );
		pAddSkillProp.dwActiveSkill = static_cast<DWORD>( kRow.Symbol( "dwActiveSkill", nUnset ) );
		pAddSkillProp.dwActiveSkillRate = static_cast<DWORD>( kRow.Symbol( "dwActiveSkillRate", nUnset ) );

		pAddSkillProp.dwActiveSkillRatePVP	= static_cast<DWORD>( kRow.Symbol( "dwActiveSkillRatePVP", nUnset ) );

		pAddSkillProp.nReqMp = kRow.Symbol( "nReqMp", nUnset );
		pAddSkillProp.nReqFp = kRow.Symbol( "nReqFp", nUnset );

		pAddSkillProp.dwCooldown		= static_cast<DWORD>( kRow.Symbol( "dwCooldown", nUnset ) );
		pAddSkillProp.dwCastingTime	= static_cast<DWORD>( kRow.Symbol( "dwCastingTime", nUnset ) );

		pAddSkillProp.dwSkillRange = static_cast<DWORD>( kRow.Symbol( "dwSkillRange", nUnset ) );
		pAddSkillProp.dwCircleTime = static_cast<DWORD>( kRow.Symbol( "dwCircleTime", nUnset ) );
		pAddSkillProp.dwPainTime  = static_cast<DWORD>( kRow.Symbol( "dwPainTime", nUnset ) );
		pAddSkillProp.dwSkillTime = static_cast<DWORD>( kRow.Symbol( "dwSkillTime", nUnset ) );
		pAddSkillProp.nSkillCount = kRow.Symbol( "nSkillCount", nUnset );
		pAddSkillProp.dwSkillExp_ = static_cast<DWORD>( kRow.Symbol( "dwSkillExp", nUnset ) );

		pAddSkillProp.dwExp__ = static_cast<DWORD>( kRow.Symbol( "dwExp", nUnset ) );
		pAddSkillProp.dwComboSkillTime_ = static_cast<DWORD>( kRow.Symbol( "dwComboSkillTime", nUnset ) );

		//////////////////////////////////////////////////////////////////////////
		if( pAddSkillProp.dwAbilityMinPVP == dwDefault )
			pAddSkillProp.dwAbilityMinPVP	= pAddSkillProp.dwAbilityMin;
		if( pAddSkillProp.dwAbilityMaxPVP == dwDefault )
			pAddSkillProp.dwAbilityMaxPVP	= pAddSkillProp.dwAbilityMax;

		if( pAddSkillProp.dwProbabilityPVP == dwDefault )
			pAddSkillProp.dwProbabilityPVP	= pAddSkillProp.dwProbability;
		if( pAddSkillProp.dwActiveSkillRatePVP == dwDefault )
			pAddSkillProp.dwActiveSkillRatePVP	= pAddSkillProp.dwActiveSkillRate;

		SkillProp* pSkillProp	= GetSkillProp( pAddSkillProp.dwSkillPropID );
		if( pSkillProp )
		{
			if( pAddSkillProp.dwCooldown == dwDefault )
			{
				pAddSkillProp.dwCooldown	= pSkillProp->dwSkillReady;

				if( pSkillProp->nVer < 9 && pAddSkillProp.dwCastingTime != dwDefault )
				{
					pAddSkillProp.dwCastingTime	/= 4;
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////

		m_aPropAddSkill.SetAt( i, &pAddSkillProp );
	}

	m_aPropAddSkill.Optimize();
	return TRUE;
}

// Mover/propMoverEx.csv has a row per monster; <name>Helper.csv, Summon and Drop list what a monster calls, summons and drops.
BOOL CProject::LoadPropMoverEx( LPCTSTR szFileName )
{
	const std::string strFileName	= szFileName;
	if( strFileName.size() < 5 || strFileName.compare( strFileName.size() - 4, 4, ".csv" ) != 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ LoadPropMoverEx: %s is not a .csv file ]" ), szFileName );
		return FALSE;
	}

	FLTable kTable;
	if( kTable.Load( szFileName, { { "id", FLColumn::SYMBOL, FLColumn::UNIQUE, "MI_" }, { "attack_first_range", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_move_delay", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "runaway_delay", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "evasion_hp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "evasion_sec", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "runaway_hp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "change_target_rand", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item_near", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item_far", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item_sec", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "magic_reflection", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "immortality", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "blow", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "scan_job", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "scan_quest", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "scan_item", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "scan_chao", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "melee_attack", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "level_cond", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hp_cond", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "recovery_cond", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "recovery_me", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "recovery_how", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "recovery_mp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "recovery_who", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "range_attack", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "range_keep", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "summon_prob", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "summon_num", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "summon_id", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "helper_freq", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "helper_range_mul", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "helper_who", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "berserk_hp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "berserk_dmg_mul", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "loot", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "loot_prob", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "drop_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "drop_ownership_off", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "level_drop_penalty_off", FLColumn::BOOL, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	for( const FLRow& kRow : kTable )
	{
		MoverProp* pProp	= GetMoverProp( kRow.Symbol( "id" ) );
		if( pProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the monster %s is not in propMover.csv ]" ), szFileName, (int)kRow.Index() + 1, kRow.String( "id" ).c_str() );
			return FALSE;
		}

		pProp->m_nCallHP	= -1;
		pProp->m_nCallHelperMax	= 0;
		ZeroMemory( pProp->m_nCallHelperIdx, sizeof( pProp->m_nCallHelperIdx ) );
		ZeroMemory( pProp->m_nCallHelperNum, sizeof( pProp->m_nCallHelperNum ) );
		ZeroMemory( pProp->m_bCallHelperParty, sizeof( pProp->m_bCallHelperParty ) );
		pProp->m_bPartyAttack	= 0;

		pProp->m_nAttackFirstRange	= static_cast< short >( kRow.Symbol( "attack_first_range", 10 ) );
		pProp->m_dwAttackMoveDelay	= static_cast< short >( kRow.Symbol( "attack_move_delay", 0 ) );
		pProp->m_dwRunawayDelay	= static_cast< short >( kRow.Symbol( "runaway_delay", SEC( 1 ) ) );
		pProp->m_nEvasionHP	= static_cast< short >( kRow.Symbol( "evasion_hp", 0 ) );
		pProp->m_nEvasionSec	= static_cast< short >( kRow.Symbol( "evasion_sec", 0 ) );
		pProp->m_nRunawayHP	= static_cast< short >( kRow.Symbol( "runaway_hp", -1 ) );
		pProp->m_nChangeTargetRand	= static_cast< short >( kRow.Symbol( "change_target_rand", 10 ) );
		if( kRow.IsSet( "attack_item_near" ) )
			pProp->m_nAttackItemNear	= static_cast< short >( kRow.Symbol( "attack_item_near" ) );
		if( kRow.IsSet( "attack_item_far" ) )
			pProp->m_nAttackItemFar	= static_cast< short >( kRow.Symbol( "attack_item_far" ) );
		if( kRow.IsSet( "attack_item1" ) )
			pProp->m_nAttackItem1	= static_cast< short >( kRow.Symbol( "attack_item1" ) );
		if( kRow.IsSet( "attack_item2" ) )
			pProp->m_nAttackItem2	= static_cast< short >( kRow.Symbol( "attack_item2" ) );
		if( kRow.IsSet( "attack_item3" ) )
			pProp->m_nAttackItem3	= static_cast< short >( kRow.Symbol( "attack_item3" ) );
		if( kRow.IsSet( "attack_item4" ) )
			pProp->m_nAttackItem4	= static_cast< short >( kRow.Symbol( "attack_item4" ) );
		if( kRow.IsSet( "attack_item_sec" ) )
			pProp->m_nAttackItemSec	= static_cast< short >( kRow.Symbol( "attack_item_sec" ) );
		if( kRow.IsSet( "magic_reflection" ) )
			pProp->m_nMagicReflection	= static_cast< short >( kRow.Symbol( "magic_reflection" ) );
		if( kRow.IsSet( "immortality" ) )
			pProp->m_nImmortality	= static_cast< short >( kRow.Symbol( "immortality" ) );
		if( kRow.IsSet( "blow" ) )
			pProp->m_bBlow	= static_cast< BOOL >( kRow.Symbol( "blow" ) );
		if( kRow.IsSet( "scan_job" ) )
			pProp->m_nScanJob	= static_cast< int >( kRow.Symbol( "scan_job" ) );
		if( kRow.IsSet( "scan_quest" ) )
			pProp->m_dwScanQuestId	= static_cast< DWORD >( kRow.Symbol( "scan_quest" ) );
		if( kRow.IsSet( "scan_item" ) )
			pProp->m_dwScanItemIdx	= static_cast< DWORD >( kRow.Symbol( "scan_item" ) );
		if( kRow.IsSet( "scan_chao" ) )
			pProp->m_nScanChao	= static_cast< int >( kRow.Symbol( "scan_chao" ) );
		if( kRow.IsSet( "melee_attack" ) )
			pProp->m_bMeleeAttack	= static_cast< BYTE >( kRow.Symbol( "melee_attack" ) );
		if( kRow.IsSet( "level_cond" ) )
			pProp->m_nLvCond	= static_cast< int >( kRow.Symbol( "level_cond" ) );
		if( kRow.IsSet( "hp_cond" ) )
			pProp->m_nHPCond	= static_cast< int >( kRow.Symbol( "hp_cond" ) );
		if( kRow.IsSet( "recovery_cond" ) )
			pProp->m_bRecvCond	= static_cast< BYTE >( kRow.Symbol( "recovery_cond" ) );
		if( kRow.IsSet( "recovery_me" ) )
			pProp->m_nRecvCondMe	= static_cast< int >( kRow.Symbol( "recovery_me" ) );
		if( kRow.IsSet( "recovery_how" ) )
			pProp->m_nRecvCondHow	= static_cast< int >( kRow.Symbol( "recovery_how" ) );
		if( kRow.IsSet( "recovery_mp" ) )
			pProp->m_nRecvCondMP	= static_cast< int >( kRow.Symbol( "recovery_mp" ) );
		if( kRow.IsSet( "recovery_who" ) )
			pProp->m_bRecvCondWho	= static_cast< BYTE >( kRow.Symbol( "recovery_who" ) );
		if( kRow.IsSet( "summon_prob" ) )
			pProp->m_nSummProb	= static_cast< int >( kRow.Symbol( "summon_prob" ) );
		if( kRow.IsSet( "summon_id" ) )
			pProp->m_nSummID	= static_cast< int >( kRow.Symbol( "summon_id" ) );
		if( kRow.IsSet( "helper_freq" ) )
			pProp->m_tmUnitHelp	= static_cast< DWORD >( kRow.Symbol( "helper_freq" ) );
		if( kRow.IsSet( "helper_range_mul" ) )
			pProp->m_nHelpRangeMul	= static_cast< int >( kRow.Symbol( "helper_range_mul" ) );
		if( kRow.IsSet( "helper_who" ) )
			pProp->m_bHelpWho	= static_cast< BYTE >( kRow.Symbol( "helper_who" ) );
		if( kRow.IsSet( "berserk_hp" ) )
			pProp->m_nBerserkHP	= static_cast< int >( kRow.Symbol( "berserk_hp" ) );
		if( kRow.IsSet( "loot" ) )
			pProp->m_nLoot	= static_cast< int >( kRow.Symbol( "loot" ) );
		if( kRow.IsSet( "loot_prob" ) )
			pProp->m_nLootProb	= static_cast< int >( kRow.Symbol( "loot_prob" ) );
		if( kRow.IsSet( "attack_first_range" ) && ( pProp->m_nAttackFirstRange > 100 || pProp->m_nAttackFirstRange <= 0 ) )
			FLERROR_LOG( PROGRAM_NAME, _T( "LoadPropMoverEx::m_nAttackFirstRange exceeded:%d" ), pProp->m_nAttackFirstRange );

		if( kRow.IsSet( "range_attack" ) )		// the same distance for every job; the top bit keeps the distance
			memset( pProp->m_bRangeAttack, kRow.Symbol( "range_attack" ) | ( kRow.Bool( "range_keep", false ) ? 0x80 : 0 ), sizeof( pProp->m_bRangeAttack ) );

		if( kRow.IsSet( "summon_num" ) )
		{
			pProp->m_nSummNum	= kRow.Symbol( "summon_num" );
			if( pProp->m_nSummNum > MAX_SUMMON )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: too many summonable ]" ), szFileName, (int)kRow.Index() + 1 );
				pProp->m_nSummNum	= MAX_SUMMON;		//sun: 12, monster summon rule change
			}
		}
		if( kRow.IsSet( "summon_id" ) && GetMoverProp( pProp->m_nSummID ) == NULL )
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the summoned monster is not in the property ]" ), szFileName, (int)kRow.Index() + 1 );

		if( kRow.IsSet( "berserk_dmg_mul" ) )
		{
			pProp->m_fBerserkDmgMul	= kRow.Float( "berserk_dmg_mul" );
			if( pProp->m_fBerserkDmgMul <= 0 || pProp->m_fBerserkDmgMul >= 20.0f )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the damage multiplier range of berserk seems wrong? %f ]" ), szFileName, (int)kRow.Index() + 1, pProp->m_fBerserkDmgMul );
		}

		if( kRow.IsSet( "drop_max" ) )
			pProp->m_DropItemGenerator.m_dwMax	= static_cast< DWORD >( kRow.Symbol( "drop_max" ) );

#ifdef __WORLDSERVER
		if( _GetContentState( CT_DROP_ITEM_REFORM ) == CS_VER1 )
		{
			if( kRow.Bool( "drop_ownership_off", false ) )
				pProp->m_kDropItemAttr.bDropOwnerShipOff	= TRUE;
			if( kRow.Bool( "level_drop_penalty_off", false ) )
				pProp->m_kDropItemAttr.bLevelDropPanaltyOff	= TRUE;
		}
#endif //__WORLDSERVER
	}

	std::string strFile;

	strFile	= "Mover/propMoverExHelper.csv";
	FLTable kHelper;
	if( kHelper.Load( strFile.c_str(), { { "mover", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "hp", FLColumn::SYMBOL }, { "helper", FLColumn::SYMBOL }, { "count", FLColumn::SYMBOL }, { "party", FLColumn::SYMBOL } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kHelper )
	{
		MoverProp* pProp	= GetMoverProp( kRow.Symbol( "mover" ) );
		if( pProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the monster %s is not in propMover.csv ]" ), strFile.c_str(), (int)kRow.Index() + 1, kRow.String( "mover" ).c_str() );
			return FALSE;
		}
		if( (int)pProp->m_nCallHelperMax >= (int)_countof( pProp->m_nCallHelperIdx ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: ID = %d: helper too many ]" ), strFile.c_str(), (int)kRow.Index() + 1, pProp->dwID );
			return FALSE;
		}
		pProp->m_nCallHP	= static_cast< short >( kRow.Symbol( "hp" ) );
		pProp->m_nCallHelperIdx[ pProp->m_nCallHelperMax ]	= static_cast< short >( kRow.Symbol( "helper" ) );
		pProp->m_nCallHelperNum[ pProp->m_nCallHelperMax ]	= static_cast< short >( kRow.Symbol( "count" ) );
		pProp->m_bCallHelperParty[ pProp->m_nCallHelperMax ]	= static_cast< short >( kRow.Symbol( "party" ) );
		pProp->m_nCallHelperMax++;
	}

	strFile	= "Mover/propMoverExSummon.csv";
	FLTable kSummon;
	if( kSummon.Load( strFile.c_str(), { { "mover", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "summon", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" } } ) == false )
		return FALSE;
	std::map< DWORD, DWORD > mapSequence;		// per leader: how many sub monsters it has so far
	for( const FLRow& kRow : kSummon )
	{
		const DWORD dwLeader	= static_cast< DWORD >( kRow.Symbol( "mover" ) );
		MoverProp* pProp	= GetMoverProp( dwLeader );
		const DWORD dwMoverIndex	= static_cast< DWORD >( kRow.Symbol( "summon" ) );
		const MoverProp* pSubProp	= GetMoverProp( dwMoverIndex );
		if( pProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the monster %s is not in propMover.csv ]" ), strFile.c_str(), (int)kRow.Index() + 1, kRow.String( "mover" ).c_str() );
			return FALSE;
		}

		//verification.
		if( pProp->dwAI != AII_PARTY_AGGRO_LEADER )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID LEADER AI : NOT AII_PARTY_AGGRO_LEADER ][ MI(%u) Sub_MI(%u) ]" ), dwLeader, dwMoverIndex );
			return FALSE;
		}
		if( pSubProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ NOT EXIST SUB MONSTER : AddSubMonster ][ MI(%u) Sub_MI(%u) ]" ), dwLeader, dwMoverIndex );
			return FALSE;
		}
		if( pSubProp->dwAI != AII_PARTY_AGGRO_SUB )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID AI ( NOT AII_PARTY_AGGRO_SUB ) : AddSubMonster ][ MI(%u) Sub_MI(%u) ]" ), dwLeader, dwMoverIndex );
			return FALSE;
		}
		if( pSubProp->m_mapSummonMonsters.size() != 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ SUB MONSTER HAS SUMMON MONSTER LIST : AddSubMonster ][ MI(%u) Sub_MI(%u) ]" ), dwLeader, dwMoverIndex );	//recursive
			return FALSE;
		}

		MoverProp::FLMonsterKey key;
		key.dwMoverID	= dwMoverIndex;
		key.dwSequence	= mapSequence[ dwLeader ]++;
		pProp->m_mapSummonMonsters.insert( MoverProp::SummonMonstersMap::value_type( key, dwMoverIndex ) );		//@ must be verified later.
	}

	strFile	= "Mover/propMoverExDrop.csv";
	FLTable kDrop;
	if( kDrop.Load( strFile.c_str(), { { "mover", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "probability", FLColumn::UINT }, { "level", FLColumn::UINT }, { "number", FLColumn::UINT }, { "number2", FLColumn::UINT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kDrop )
	{
		MoverProp* pProp	= GetMoverProp( kRow.Symbol( "mover" ) );
		if( pProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: the monster %s is not in propMover.csv ]" ), strFile.c_str(), (int)kRow.Index() + 1, kRow.String( "mover" ).c_str() );
			return FALSE;
		}
		DROPITEM di = { static_cast< DROPTYPE >( 0 ) };
		di.dtType	= DROPTYPE_NORMAL;
		di.dwIndex	= static_cast< DWORD >( kRow.Symbol( "item" ) );		// specific item index
		if( di.dwIndex == 0 )
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: %s is not defined in defineItem.h ]" ), strFile.c_str(), (int)kRow.Index() + 1, kRow.String( "item" ).c_str() );
		di.dwProbability	= kRow.UInt( "probability" );
		di.dwLevel	= kRow.UInt( "level" );
		di.dwNumber	= kRow.UInt( "number" );
		di.dwNumber2	= kRow.UInt( "number2" );
#ifdef __WORLDSERVER
		pProp->m_DropItemGenerator.AddTail( di, pProp->szName );	// copy
#else
		UNREFERENCED_PARAMETER( pProp );
#endif
	}

	return TRUE;
}

namespace
{
	typedef std::map< std::string, LPCHARACTER >	NpcByKey;

	// the rows of the tables next to character.csv name their NPC by key
	LPCHARACTER FindNpc( const NpcByKey& rNpcs, const FLRow& rRow, const char* szFile )
	{
		const NpcByKey::const_iterator it	= rNpcs.find( rRow.String( "npc" ) );
		if( it != rNpcs.end() )
			return it->second;
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d column npc: unknown NPC (%s) ]" ), szFile, (int)rRow.Index() + 1, rRow.String( "npc" ).c_str() );
		return NULL;
	}

	// a lang column: empty = every language, else only that language
	bool ForThisLanguage( const FLRow& rRow )
	{
		return rRow.IsSet( "lang" ) == false || rRow.Symbol( "lang" ) == g_xFlyffConfig->GetMainLanguage();
	}

	bool SlotInRange( const FLRow& rRow, const char* szFile )
	{
		const int nSlot	= rRow.Int( "slot" );
		if( nSlot >= 0 && nSlot < 4 )
			return true;
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d column slot: %d is outside 0 ... 3 ]" ), szFile, (int)rRow.Index() + 1, nSlot );
		return false;
	}

	// a text id column, read like the old scripts read it: the text, and a blank for an empty one
	CString LangText( const FLRow& rRow, const char* szColumn )
	{
		CString str	= rRow.Text( szColumn ).c_str();
		if( rRow.IsSet( szColumn ) && str.IsEmpty() )
			str	= _T( " " );
		return str;
	}
}

// Character/character.csv is one row per NPC; <name>Equip.csv, Menu, Lang, Teleport, VendorSlot, VendorItem, VendorFixed and Buff list what an NPC has.
BOOL CProject::LoadCharacter( LPCTSTR szFileName )
{
	const std::string strFileName	= szFileName;
	if( strFileName.size() < 5 || strFileName.compare( strFileName.size() - 4, 4, ".csv" ) != 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ LoadCharacter: %s is not a .csv file ]" ), szFileName );
		return FALSE;
	}
	std::string strFile;

	FLTable kNpc;
	if( kNpc.Load( szFileName, { { "key", FLColumn::STRING, FLColumn::UNIQUE }, { "name", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "image", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dialog", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dlg_quest", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "structure", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "music", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "mover", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hair_mesh", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "hair_color", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "head_mesh", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "output", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "forced_menu", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "ignore_purchase_tax", FLColumn::BOOL, FLColumn::NOT_REQUIRED }, { "vendor_type", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	NpcByKey mapNpc;
	for( const FLRow& kRow : kNpc )
	{
		LPCHARACTER lpCharacter	= new CHARACTER;
		const std::string strKey	= kRow.String( "key" );
		// What is added to the map is lowercase. However, if the unique key string is added to the map as lowercase,
		// the original itself gets damaged, and the list also becomes all lowercase when extracted, so the original is
		// kept in m_szKey.
		FLStrcpy( lpCharacter->m_szKey, _countof( lpCharacter->m_szKey ), strKey.c_str() );
		CString strLower	= strKey.c_str();
		strLower.MakeLower();

		lpCharacter->bOutput	= kRow.Bool( "output", true ) ? TRUE : FALSE;
		lpCharacter->m_bForcedMenu	= kRow.Bool( "forced_menu", false ) ? TRUE : FALSE;
		lpCharacter->m_bIgnorePurchaseTax	= kRow.Bool( "ignore_purchase_tax", false );
		lpCharacter->m_nVenderType	= kRow.Int( "vendor_type", VENDOR_TYPE_PENYA );		//sun: 11, using shops with chips (guild war related)
		if( lpCharacter->m_nVenderType != VENDOR_TYPE_PENYA && lpCharacter->m_nVenderType != VENDOR_TYPE_CHIP )
			lpCharacter->m_nVenderType	= VENDOR_TYPE_PENYA;

		lpCharacter->m_strName	= LangText( kRow, "name" );
		FLStrcpy( lpCharacter->m_szChar, _countof( lpCharacter->m_szChar ), LangText( kRow, "image" ).GetString() );
		FLStrcpy( lpCharacter->m_szDialog, _countof( lpCharacter->m_szDialog ), kRow.String( "dialog" ).c_str() );
		FLStrcpy( lpCharacter->m_szDlgQuest, _countof( lpCharacter->m_szDlgQuest ), kRow.String( "dlg_quest" ).c_str() );
		lpCharacter->m_nStructure	= kRow.Symbol( "structure", -1 );
		lpCharacter->m_dwMusicId	= static_cast< DWORD >( kRow.Symbol( "music" ) );
		lpCharacter->m_dwMoverIdx	= static_cast< DWORD >( kRow.Symbol( "mover" ) );
		lpCharacter->m_dwHairMesh	= kRow.UInt( "hair_mesh" );
		lpCharacter->m_dwHairColor	= kRow.UInt( "hair_color" );
		lpCharacter->m_dwHeadMesh	= kRow.UInt( "head_mesh" );

		m_mapCharacter.SetAt( strLower, lpCharacter );
		mapNpc[ strKey ]	= lpCharacter;
	}

	const int nMainLanguage	= g_xFlyffConfig->GetMainLanguage();

	strFile	= "Character/characterEquip.csv";
	FLTable kEquip;
	if( kEquip.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kEquip )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL )
			return FALSE;
		if( lpCharacter->m_nEquipNum < MAX_HUMAN_PARTS )
			lpCharacter->m_adwEquip[ lpCharacter->m_nEquipNum++ ]	= static_cast< DWORD >( kRow.Symbol( "item" ) );
	}

	strFile	= "Character/characterMenu.csv";
	FLTable kMenu;
	if( kMenu.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "menu", FLColumn::SYMBOL, FLColumn::REQUIRED, "MMI_" }, { "lang", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "world", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "x", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "z", FLColumn::FLOAT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kMenu )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL )
			return FALSE;

		const int nMMI	= kRow.Symbol( "menu" );
		if( nMMI < 0 || nMMI >= MAX_MOVER_MENU )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ MENU INDEX INVALID. Setting(%d), Max(%d) ]" ), nMMI, MAX_MOVER_MENU );
			return FALSE;
		}

		if( kRow.IsSet( "lang" ) )		// AddMenuLang: only for that language
		{
			if( kRow.IsSet( "world" ) )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: a menu with a language can not teleport ]" ), strFile.c_str(), (int)kRow.Index() + 1 );
				return FALSE;
			}
			if( kRow.Symbol( "lang" ) == nMainLanguage )
				lpCharacter->m_abMoverMenu[ nMMI ]	= TRUE;
			continue;
		}

		// sun: 8th hair shop related fixes and added plastic surgery feature.
		if( ( nMainLanguage == LANG_TWN || nMainLanguage == LANG_HK ) && ( nMMI == MMI_BEAUTYSHOP || nMMI == MMI_BEAUTYSHOP_SKIN ) )
			continue;

		lpCharacter->m_abMoverMenu[ nMMI ]	= TRUE;
		if( kRow.IsSet( "world" ) )		// AddMenu_Teleport
		{
			T_WORLD_POSITION kPos;
			kPos.dwWorldID	= static_cast< DWORD >( kRow.Symbol( "world" ) );
			kPos.tPos.x	= kRow.Float( "x" );
			kPos.tPos.z	= kRow.Float( "z" );
			const bool bResult	= lpCharacter->m_mapTeleportMenu.insert( std::map< DWORD, T_WORLD_POSITION >::value_type( nMMI, kPos ) ).second;
			if( bResult == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ EXIST MENU INDEX. NPC(%s), MMI_ID(%d) ]" ), lpCharacter->m_szKey, nMMI );
				return FALSE;
			}
		}
	}

	strFile	= "Character/characterLang.csv";
	FLTable kLang;
	if( kLang.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "lang", FLColumn::SYMBOL }, { "sub_lang", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kLang )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL )
			return FALSE;
		lpCharacter->m_vecdwLanguage.push_back( MAKELONG( kRow.Int( "sub_lang" ), kRow.Symbol( "lang" ) ) );
	}

	strFile	= "Character/characterTeleport.csv";
	FLTable kTeleport;
	if( kTeleport.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "x", FLColumn::FLOAT }, { "z", FLColumn::FLOAT }, { "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kTeleport )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL )
			return FALSE;
		lpCharacter->m_vecTeleportPos.push_back( D3DXVECTOR3( kRow.Float( "x" ), 0.0f, kRow.Float( "z" ) ) );
	}

	strFile	= "Character/characterVendorSlot.csv";
	FLTable kVendorSlot;
	if( kVendorSlot.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "lang", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "slot", FLColumn::INT }, { "name", FLColumn::STRING } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kVendorSlot )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL || SlotInRange( kRow, strFile.c_str() ) == false )
			return FALSE;
		if( ForThisLanguage( kRow ) )
			lpCharacter->m_venderSlot[ kRow.Int( "slot" ) ]	= LangText( kRow, "name" );
	}

	strFile	= "Character/characterVendorItem.csv";
	FLTable kVendorItem;
	if( kVendorItem.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "lang", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "slot", FLColumn::INT }, { "kind3", FLColumn::SYMBOL }, { "job", FLColumn::SYMBOL }, { "unique_min", FLColumn::INT }, { "unique_max", FLColumn::INT }, { "total", FLColumn::INT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kVendorItem )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL || SlotInRange( kRow, strFile.c_str() ) == false )
			return FALSE;
		if( ForThisLanguage( kRow ) == false )
			continue;
		LPVENDOR_ITEM pVendorItem	= new VENDOR_ITEM;
		pVendorItem->m_nItemkind3	= kRow.Symbol( "kind3" );
		pVendorItem->m_nItemJob		= kRow.Symbol( "job" );
		pVendorItem->m_nUniqueMin	= kRow.Int( "unique_min" );
		pVendorItem->m_nUniqueMax	= kRow.Int( "unique_max" );
		pVendorItem->m_nTotalNum	= kRow.Int( "total" );
		lpCharacter->m_venderItemAry[ kRow.Int( "slot" ) ].Add( pVendorItem );
	}

	strFile	= "Character/characterVendorFixed.csv";
	FLTable kVendorFixed;
	if( kVendorFixed.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "slot", FLColumn::INT }, { "item", FLColumn::SYMBOL } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kVendorFixed )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL || SlotInRange( kRow, strFile.c_str() ) == false )
			return FALSE;
		LPVENDOR_ITEM pVendorItem	= new VENDOR_ITEM;
		pVendorItem->m_dwItemId	= static_cast< DWORD >( kRow.Symbol( "item" ) );
		lpCharacter->m_venderItemAry2[ kRow.Int( "slot" ) ].Add( pVendorItem );
	}

	strFile	= "Character/characterBuff.csv";
	FLTable kBuff;
	if( kBuff.Load( strFile.c_str(), { { "npc", FLColumn::STRING }, { "skill", FLColumn::SYMBOL }, { "level", FLColumn::UINT }, { "min_player_level", FLColumn::INT }, { "max_player_level", FLColumn::INT }, { "time", FLColumn::UINT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kBuff )
	{
		LPCHARACTER lpCharacter	= FindNpc( mapNpc, kRow, strFile.c_str() );
		if( lpCharacter == NULL )
			return FALSE;
		NPC_BUFF_SKILL kBuffSkill;
		kBuffSkill.dwSkillID	= static_cast< DWORD >( kRow.Symbol( "skill" ) );
		kBuffSkill.dwSkillLV	= kRow.UInt( "level" );
		kBuffSkill.nMinPlayerLV	= kRow.Int( "min_player_level" );
		kBuffSkill.nMaxPlayerLV	= kRow.Int( "max_player_level" );
		kBuffSkill.dwSkillTime	= kRow.UInt( "time" );
		lpCharacter->m_vecNPCBuffSkill.push_back( kBuffSkill );
	}

	return TRUE;
}

void CProject::InterpretRandomItem(LPRANDOM_ITEM /*pRandomItem*/,CScript& script)
{
	script.GetToken(); // {
	script.GetToken();
	while(*script.token != '}')
	{
		if(script.Token == ";")
		{
			script.GetToken();
			continue;
		}
		script.GetToken();
	}
}

namespace
{
	// 0 ... nMax - 1: where the row goes (the file names the index so a row can not move by accident)
	bool IndexInRange( const FLRow& rRow, const char* szFile, int nMax )
	{
		const int nIndex	= rRow.Int( "index" );
		if( nIndex >= 0 && nIndex < nMax )
			return true;
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: index %d is outside 0 ... %d ]" ), szFile, (int)rRow.Index() + 1, nIndex, nMax - 1 );
		return false;
	}
}

// the experience tables (Character/Exp/*.csv)
BOOL CProject::LoadExpTable()
{
	std::string strFile;

	strFile	= "Character/Exp/expCharacter.csv";
	FLTable kCharacter;
	if( kCharacter.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "exp1", FLColumn::INT64 }, { "exp2", FLColumn::INT64 }, { "lpPoint", FLColumn::UINT }, { "limitExp", FLColumn::INT64 } } ) == false )
		return FALSE;
	ZeroMemory( m_aExpCharacter, sizeof( m_aExpCharacter ) );
	for( const FLRow& kRow : kCharacter )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_EXPCHARACTER ) == false )
			return FALSE;
		EXPCHARACTER& rExp	= m_aExpCharacter[ kRow.Int( "index" ) ];
		rExp.nExp1		= kRow.Int64( "exp1" );
		rExp.nExp2		= kRow.Int64( "exp2" );
		rExp.dwLPPoint	= kRow.UInt( "lpPoint" );
		rExp.nLimitExp	= kRow.Int64( "limitExp" );
	}

	strFile	= "Character/Exp/expFlight.csv";
	FLTable kFlight;
	if( kFlight.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "fxp", FLColumn::UINT }, { "fxp2", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aFxpCharacter, sizeof( m_aFxpCharacter ) );
	for( const FLRow& kRow : kFlight )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_FXPCHARACTER ) == false )
			return FALSE;
		m_aFxpCharacter[ kRow.Int( "index" ) ].dwFxp	= kRow.UInt( "fxp" );
		m_aFxpCharacter[ kRow.Int( "index" ) ].dwFxp2	= kRow.UInt( "fxp2" );
	}

	strFile	= "Character/Exp/expLPPoint.csv";
	FLTable kLP;
	if( kLP.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "lp", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aExpLPPoint, sizeof( m_aExpLPPoint ) );
	for( const FLRow& kRow : kLP )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_EXPLPPOINT ) == false )
			return FALSE;
		m_aExpLPPoint[ kRow.Int( "index" ) ]	= kRow.UInt( "lp" );
	}

	strFile	= "Character/Exp/expSkill.csv";
	FLTable kSkill;
	if( kSkill.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "exp", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aExpSkill, sizeof( m_aExpSkill ) );
	for( const FLRow& kRow : kSkill )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_EXPSKILL ) == false )
			return FALSE;
		m_aExpSkill[ kRow.Int( "index" ) ]	= kRow.UInt( "exp" );
	}

	strFile	= "Character/Exp/expParty.csv";
	FLTable kParty;
	if( kParty.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "exp", FLColumn::UINT }, { "point", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aExpParty, sizeof( m_aExpParty ) );
	for( const FLRow& kRow : kParty )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_PARTYLEVEL ) == false )
			return FALSE;
		m_aExpParty[ kRow.Int( "index" ) ].Exp	= kRow.UInt( "exp" );
		m_aExpParty[ kRow.Int( "index" ) ].Point	= kRow.UInt( "point" );
	}

	strFile	= "Character/Exp/expPartySkill.csv";
	FLTable kPartySkill;
	if( kPartySkill.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "exp", FLColumn::UINT }, { "level", FLColumn::UINT } } ) == false )
		return FALSE;
	ZeroMemory( m_aAddExpParty, sizeof( m_aAddExpParty ) );
	for( const FLRow& kRow : kPartySkill )
	{
		if( IndexInRange( kRow, strFile.c_str(), MAX_ADDEXPPARTY ) == false )
			return FALSE;
		m_aAddExpParty[ kRow.Int( "index" ) ].Exp	= kRow.UInt( "exp" );
		m_aAddExpParty[ kRow.Int( "index" ) ].Level	= kRow.UInt( "level" );
	}

	if( CGuildTable::GetInstance().Load( "Character/Exp/expGuild.csv" ) == FALSE )
		return FALSE;

	strFile	= "Character/Exp/expDropLuck.csv";
	FLTable kLuck;
	if( kLuck.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "luck0", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck1", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck2", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck3", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck4", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck5", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck6", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck7", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck8", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck9", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "luck10", FLColumn::UINT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	static const char* s_aszLuck[ 11 ]	= { "luck0", "luck1", "luck2", "luck3", "luck4", "luck5", "luck6", "luck7", "luck8", "luck9", "luck10" };
	memset( m_adwExpDropLuck, 0, sizeof( m_adwExpDropLuck ) );
	for( const FLRow& kRow : kLuck )
	{
		if( IndexInRange( kRow, strFile.c_str(), 122 ) == false )
			return FALSE;
		for( int i = 0; i < 11; ++i )
			m_adwExpDropLuck[ kRow.Int( "index" ) ][ i ]	= kRow.UInt( s_aszLuck[ i ] );
	}

	strFile	= "Character/Exp/setItemAvail.csv";
	FLTable kSetItem;
	if( kSetItem.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "hitRate", FLColumn::INT }, { "block", FLColumn::INT }, { "maxHitPointRate", FLColumn::INT }, { "addMagic", FLColumn::INT }, { "added", FLColumn::INT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kSetItem )
	{
		if( IndexInRange( kRow, strFile.c_str(), 11 ) == false )
			return FALSE;
		SETITEMAVAIL& rAvail	= m_aSetItemAvail[ kRow.Int( "index" ) ];
		rAvail.nHitRate			= kRow.Int( "hitRate" );
		rAvail.nBlock			= kRow.Int( "block" );
		rAvail.nMaxHitPointRate	= kRow.Int( "maxHitPointRate" );
		rAvail.nAddMagic		= kRow.Int( "addMagic" );
		rAvail.nAdded			= kRow.Int( "added" );
	}

	strFile	= "Character/Exp/expUpItem.csv";
	FLTable kUpItem;
	if( kUpItem.Load( strFile.c_str(), { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "weapon", FLColumn::INT }, { "helmet", FLColumn::INT }, { "suit", FLColumn::INT },
		{ "gauntlet", FLColumn::INT }, { "boots", FLColumn::INT }, { "shield", FLColumn::INT }, { "gem", FLColumn::INT } } ) == false )
		return FALSE;
	static const char* s_aszUpItem[ 7 ]	= { "weapon", "helmet", "suit", "gauntlet", "boots", "shield", "gem" };
	ZeroMemory( m_aExpUpItem, sizeof( m_aExpUpItem ) );
	for( const FLRow& kRow : kUpItem )
	{
		if( IndexInRange( kRow, strFile.c_str(), _MAX_ENCHANT_LEVEL + 1 ) == false )
			return FALSE;
		for( int j = 0; j < 7; ++j )
			m_aExpUpItem[ j ][ kRow.Int( "index" ) ]	= kRow.Int( s_aszUpItem[ j ] );
	}
	if( kUpItem.Size() != _MAX_ENCHANT_LEVEL + 1 )
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: %d rows, expected %d ]" ), strFile.c_str(), (int)kUpItem.Size(), _MAX_ENCHANT_LEVEL + 1 );

	strFile	= "Character/Exp/restExpFactor.csv";
	FLTable kRest;
	if( kRest.Load( strFile.c_str(), { { "minLevel", FLColumn::INT }, { "maxLevel", FLColumn::INT }, { "factor", FLColumn::FLOAT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kRest )
	{
		const int nMinLevel		= kRow.Int( "minLevel" );
		const int nMaxLevel		= kRow.Int( "maxLevel" );
		const float fFactor		= kRow.Float( "factor" );
#ifdef __WORLDSERVER
		GuildHouseMng->AddRestExpFactorTable( nMinLevel, nMaxLevel, fFactor );
#endif // __WORLDSERVER
	}

	return TRUE;
}

CCtrl* CProject::GetCtrl( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return pCtrl;
	return NULL;
}

#ifdef __CLIENT
CSfx* CProject::GetSfx( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return ( pCtrl->GetType() == OT_SFX ? (CSfx*)pCtrl : NULL );
	return NULL;
}
#endif

CItem* CProject::GetItem( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return ( pCtrl->GetType() == OT_ITEM ? (CItem*)pCtrl : NULL );
	return NULL;
}

CMover* CProject::GetMover( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return ( pCtrl->GetType() == OT_MOVER ? (CMover*)pCtrl : NULL );
	return NULL;
}

CShip* CProject::GetShip( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return ( pCtrl->GetType() == OT_SHIP ? (CShip*)pCtrl : NULL );
	return NULL;
}


#ifdef __WORLDSERVER

FLWSUser* CProject::GetUser( OBJID objid )
{
	CCtrl* pCtrl;
	if( m_objmap.Lookup( objid, pCtrl ) )
		return ( ( pCtrl->GetType() == OT_MOVER && ( (CMover*)pCtrl )->IsPlayer() ) ? (FLWSUser*)pCtrl : NULL );
	return NULL;
}
#endif

ObjProp* CProject::GetProp( int nType, int nIndex )
{
	switch( nType )
	{
	case OT_CTRL: return m_aPropCtrl.GetAt( nIndex );
	case OT_MOVER: return GetMoverProp( nIndex );
	}
	return NULL;
}

// change the property memory to read-only.
void CProject::ProtectPropMover()
{
	// blocked for the backend system.
}

#ifdef __S1108_BACK_END_SYSTEM
void CProject::AddMonsterProp( MONSTER_PROP MonsterProp )
{
	FLStrcpy( m_aMonsterProp[ m_nMonsterPropSize ].szMonsterName, _countof( m_aMonsterProp[ m_nMonsterPropSize ].szMonsterName ), MonsterProp.szMonsterName );
	m_aMonsterProp[ m_nMonsterPropSize ].nHitPoint = MonsterProp.nHitPoint;
	m_aMonsterProp[ m_nMonsterPropSize ].nAttackPower = MonsterProp.nAttackPower;
	m_aMonsterProp[ m_nMonsterPropSize ].nDefence = MonsterProp.nDefence;
	m_aMonsterProp[ m_nMonsterPropSize ].nExp = MonsterProp.nExp;
	m_aMonsterProp[ m_nMonsterPropSize ].nItemDrop = MonsterProp.nItemDrop;
	m_aMonsterProp[ m_nMonsterPropSize ].nPenya = MonsterProp.nPenya;
	m_aAddProp[ m_nAddMonsterPropSize ] = m_aMonsterProp[ m_nMonsterPropSize ];
	++m_nMonsterPropSize;
	++m_nAddMonsterPropSize;
}

void CProject::RemoveMonsterProp( char* lpszMonsterName )
{
	BOOL bFind = FALSE;
	int nFindIndex = 0;
	for( int i = 0 ; i < m_nMonsterPropSize ; ++i )
	{
		if( strcmp( m_aMonsterProp[ i ].szMonsterName, lpszMonsterName ) == 0 )
		{
			nFindIndex = i;
			bFind = TRUE;
			break;
		}
	}

	if( bFind )
	{
		for( int i = 0 ; i < m_nMonsterPropSize - 1; ++ i )
		{
			m_aMonsterProp[i] = m_aMonsterProp[i + 1];
		}
		FLStrcpy( m_aRemoveProp[m_nRemoveMonsterPropSize], _countof( m_aRemoveProp[m_nRemoveMonsterPropSize] ), lpszMonsterName );
		++m_nRemoveMonsterPropSize;
		--m_nMonsterPropSize;
	}
}
#endif // __S1108_BACK_END_SYSTEM

#ifdef __WORLDSERVER
BOOL CProject::LoadDropEvent( LPCTSTR lpszFileName )
{
	CScript s;
	if( s.Load( lpszFileName ) == FALSE )
		return FALSE;

	do {
		s.GetToken();
		if( s.Token == "DropItem" )
		{
			DROPITEM di = { static_cast< DROPTYPE >( 0 ) };
			DWORD dwMinLevel, dwMaxLevel;
			di.dtType = DROPTYPE_NORMAL;
			s.GetToken();	// (
			di.dwIndex	= s.GetNumber();	// specific item index
			s.GetToken();	// ,
			di.dwProbability	= s.GetNumber();	// probability
			s.GetToken();	// ,
			di.dwLevel	= s.GetNumber();	// level
			s.GetToken();	// ,
			di.dwNumber	= s.GetNumber();	// number
			s.GetToken();	// ,
			dwMinLevel	= s.GetNumber();	// min
			s.GetToken();	// ,
			dwMaxLevel	= s.GetNumber();	// max
			s.GetToken();	// )

			set<DWORD>::iterator i2	= m_setExcept.find( di.dwIndex );
			if( i2 != m_setExcept.end() )
				continue;
			if( g_xFlyffConfig->GetMainLanguage() != LANG_KOR )
			{
				if( di.dwIndex == ITEM_INDEX( 4100, II_GEN_SKILL_BUFFBREAKER ) )
					di.dwProbability	= (DWORD)( di.dwProbability	* 0.5 );
			}

			for( int i = 0; i < m_nMoverPropSize; i++ )
			{
				MoverProp* pProp	= m_pPropMover + i;
				if( pProp->dwID && pProp->dwLevel >= dwMinLevel && pProp->dwLevel <= dwMaxLevel	)
					pProp->m_DropItemGenerator.AddTail( di, pProp->szName );	// copy
			}
		}
	} while( s.tok != FINISHED );

	return TRUE;
}

BOOL CProject::SortDropItem( void )
{
	// Sort DROPITEM by dwProbability in descending order
	for( int i = 0; i < m_nMoverPropSize; i++ )
	{
		MoverProp* pProp	= m_pPropMover + i;
		int nDropItemCount = pProp->m_DropItemGenerator.GetSize();

		DROPITEM *pDropItem0, *pDropItem1, *pDropItemTemp;
		for( int i = 0 ; i < nDropItemCount - 1 ; ++i )
		{
			pDropItem0 = pProp->m_DropItemGenerator.GetAt( i, FALSE, 0.0f );
			for( int j = i + 1 ; j < nDropItemCount ; ++j )
			{
				pDropItem1 = pProp->m_DropItemGenerator.GetAt( j, FALSE, 0.0f );
				if( pDropItem0->dwProbability > pDropItem1->dwProbability )
				{
					pDropItemTemp = pDropItem0;
					pDropItem0 = pDropItem1;
					pDropItem1 = pDropItemTemp;
				}
			}
		}
	}
	return TRUE;
}
#endif	// __WORLDSERVER


#ifdef __WORLDSERVER
CGiftboxMan::CGiftboxMan()
{
	return;
}

CGiftboxMan* CGiftboxMan::GetInstance( void )
{
	static CGiftboxMan sGiftboxMan;
	return &sGiftboxMan;
}

BOOL CGiftboxMan::AddItem( DWORD dwGiftbox, DWORD dwItem, DWORD dwProbability, int nNum, BYTE nFlag, int nSpan, int nAbilityOption )
{
	PT_ITEM_SPEC pGiftBoxProp = g_xSpecManager->GetSpecItem( dwGiftbox );
	PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( dwItem );
	if( pGiftBoxProp == NULL || pItemProp == NULL )
	{
		return FALSE;
	}

	std::map<DWORD, int>::iterator i	= m_mapIdx.find( dwGiftbox );
	int nIdx1	= 0;
	if( i != m_mapIdx.end() )
	{
		nIdx1	= i->second;
	}
	else
	{
		nIdx1	= m_vGiftBox.size();
		GIFTBOX giftBox = { 0 };
		m_vGiftBox.push_back( giftBox );
		m_mapIdx.insert( std::map<DWORD, int>::value_type( dwGiftbox, nIdx1 ) );
	}

	m_vGiftBox[nIdx1].dwGiftbox	= dwGiftbox;
	int nIdx2	= m_vGiftBox[nIdx1].nSize++;
	m_vGiftBox[nIdx1].adwItem[nIdx2]	= dwItem;
	m_vGiftBox[nIdx1].anNum[nIdx2]	= nNum;
	m_vGiftBox[nIdx1].anFlag[nIdx2]	= nFlag;
	m_vGiftBox[nIdx1].anSpan[nIdx2]	= nSpan;
	m_vGiftBox[nIdx1].anAbilityOption[nIdx2]		= nAbilityOption;

	m_vGiftBox[nIdx1].nSum	+= dwProbability;
	m_vGiftBox[nIdx1].adwProbability[nIdx2]	= m_vGiftBox[nIdx1].nSum;
	return TRUE;
}

BOOL CGiftboxMan::IsEnoughEmptySpace( FLWSUser* pUser, DWORD dwGiftBoxId )
{
	if( IsValidObj( pUser ) == FALSE )
	{
		return FALSE;
	}

	std::map<DWORD, int>::iterator it = m_mapIdx.find( dwGiftBoxId );
	if( it == m_mapIdx.end() )
	{
		return FALSE;
	}

	int nIdx		= it->second;
	PGIFTBOX pBox	= &m_vGiftBox[nIdx];
	if( pBox == NULL )
	{
		return FALSE;
	}

	for( int i = 0; i < pBox->nSize; ++i )
	{
		DWORD dwItemId	= pBox->adwItem[ i ];
		int nItemNum	= pBox->anNum[ i ];

		PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( dwItemId );
		if( pItemProp == NULL )
		{
			return FALSE;
		}

		int nRequireSpace = nItemNum / pItemProp->dwPackMax;
		if( nItemNum % pItemProp->dwPackMax > 0 )
		{
			if( ++nRequireSpace <= 0 )
			{
				return FALSE;
			}
		}

		if( pUser->m_Inventory.GetEmptyCountByItemId( dwItemId ) < nRequireSpace )
		{
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CGiftboxMan::Open( DWORD dwGiftbox, PGIFTBOXRESULT pGiftboxResult )
{
	DWORD dwRand	= xRandom( 1000000 );
	std::map<DWORD, int>::iterator i		= m_mapIdx.find( dwGiftbox );
	if( i == m_mapIdx.end() )
	{
		return FALSE;
	}
	int nIdx	= i->second;
	PGIFTBOX pBox	= &m_vGiftBox[nIdx];

	int low	= 0;
	for( int j = 0; j < pBox->nSize; j++ )
	{
		if( dwRand >= (DWORD)( low ) && dwRand < pBox->adwProbability[j] )
		{
			pGiftboxResult->dwItem	= pBox->adwItem[j];
			pGiftboxResult->nNum	= pBox->anNum[j];
			pGiftboxResult->nFlag	= pBox->anFlag[j];
			pGiftboxResult->nSpan	= pBox->anSpan[j];
			pGiftboxResult->nAbilityOption	= pBox->anAbilityOption[j];
			return TRUE;
		}
	}
	return FALSE;
}

void CGiftboxMan::Verify( void )
{
	for( DWORD i = 0; i < m_vGiftBox.size(); i++ )
	{
		FLTRACE_LOG( PROGRAM_NAME, _T( "GIFTBOX : %d, %d" ), m_vGiftBox[i].dwGiftbox, m_vGiftBox[i].nSum );
		m_vGiftBox[i].adwProbability[m_vGiftBox[i].nSize-1]	+= ( 1000000 - m_vGiftBox[i].nSum );
	}
}

BOOL CProject::LoadGiftbox( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "box", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "probability", FLColumn::UINT },
		{ "count", FLColumn::INT }, { "flag", FLColumn::INT }, { "period", FLColumn::INT }, { "ability", FLColumn::INT }, { "note", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	// probability is out of 1000000 (the old script variants scaled it by 100, 10 or 1)
	for( const FLRow& kRow : kTable )
	{
		const DWORD dwGiftbox = static_cast< DWORD >( kRow.Symbol( "box" ) );
		const DWORD dwItem = static_cast< DWORD >( kRow.Symbol( "item" ) );
		const DWORD dwProbability = kRow.UInt( "probability" );
		const int nNum = kRow.Int( "count" );
		const BYTE nFlag = static_cast< BYTE >( kRow.Int( "flag" ) );
		const int nSpan = kRow.Int( "period" );
		const int nAbilityOption = kRow.Int( "ability" );
		if( !CGiftboxMan::GetInstance()->AddItem( dwGiftbox, dwItem, dwProbability, nNum, nFlag, nSpan, nAbilityOption ) )
			return FALSE;
	}
	CGiftboxMan::GetInstance()->Verify();
	return TRUE;
}

#endif	// __WORLDSERVER

//CPackItem::CPackItem()
//
//CPackItem* CPackItem::GetInstance( void )
//
//BOOL CPackItem::AddItem( DWORD dwPackItem, DWORD dwItem, int nAbilityOption, int nNum )
//
//	//if( m_nSize >= MAX_PACKITEM )
//	//{
//	//	FLTRACE_LOG( PROGRAM_NAME, _T( "TOO MANY PACKITEM" ) );
//	//	return FALSE;
//	//}
//
//	//if( m_packitem[nIdx1].nSize == MAX_ITEM_PER_PACK )
//	//{
//	//	FLTRACE_LOG( PROGRAM_NAME, _T( "TOO MANY ITEM PER PACK" ) );
//	//	return FALSE;
//	//}
//
//
//PPACKITEMELEM CPackItem::Open( DWORD dwPackItem )
//
////-----------------------------------


FLPackItemProp::FLPackItemProp()
{
}

FLPackItemProp::~FLPackItemProp()
{
	for( PackItemMap::iterator it = m_mapPackItem.begin(); it != m_mapPackItem.end(); ++it )
	{
		delete it->second;
	}
}


FLPackItemProp & FLPackItemProp::GetInstance()
{
	static FLPackItemProp s_PackItem;
	return s_PackItem;
}

BOOL FLPackItemProp::AddItem( const DWORD dwPackItemID, const DWORD dwItemID, const int nAbilityOption, const int nNum )
{
	_T_ELEM * pElem			= NULL;

	PackItemMap::iterator it= m_mapPackItem.find( dwPackItemID );
	if( it == m_mapPackItem.end() )
	{
		pElem				= new _T_ELEM();
		if( m_mapPackItem.insert( PackItemMap::value_type( dwPackItemID, pElem ) ).second == false )
		{
			FLERROR_LOG( PROGRAM_NAME, "[ FLPackItemPropProp::AddItem ][ fail - insert(%u) ]", dwPackItemID );
			SAFE_DELETE( pElem );
			return FALSE;
		}
	}
	else
	{
		pElem				= it->second;
	}

	pElem->dwPackItemID		= dwPackItemID;
	pElem->vecItemInfo.push_back( _T_ITEM_INFO( dwItemID, nAbilityOption, nNum ) );
	return TRUE;
}

FLPackItemProp::_T_ELEM * FLPackItemProp::Find( const DWORD dwPackItemID )
{
	PackItemMap::iterator it= m_mapPackItem.find( dwPackItemID );
	return ( it == m_mapPackItem.end() ) ? NULL : it->second;
}

//---------------------------------------------------------------------------//



BOOL CProject::LoadPackItem( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "pack", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "period", FLColumn::INT }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" },
		{ "ability", FLColumn::INT }, { "count", FLColumn::INT }, { "note", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	FLTRACE_LOG( PROGRAM_NAME, _T( "packItem" ) );
	FLTRACE_LOG( PROGRAM_NAME, _T( "----------------------------------------" ) );
	for( const FLRow& kRow : kTable )
	{
		const DWORD dwPackItem = static_cast< DWORD >( kRow.Symbol( "pack" ) );
		const int nSpan = kRow.Int( "period" );
		const DWORD dwItem = static_cast< DWORD >( kRow.Symbol( "item" ) );
		const int nAbilityOption = kRow.Int( "ability" );
		const int nNum = kRow.Int( "count" );
		if( PACK_ITEM_PROP().AddItem( dwPackItem, dwItem, nAbilityOption, nNum ) == FALSE )
			return FALSE;

		FLPackItemProp::_T_ELEM * pPackItemElem = PACK_ITEM_PROP().Find( dwPackItem );
		if( pPackItemElem )
			pPackItemElem->nSpan = nSpan;
	}
	FLTRACE_LOG( PROGRAM_NAME, _T( "----------------------------------------" ) );
	return TRUE;
}

PSETITEMAVAIL CProject::GetSetItemAvail( int nAbilityOption )
{
	if( nAbilityOption < 1 )
	{
		return NULL;
	}

	if( nAbilityOption > 10 )
	{
		nAbilityOption = 10;
	}

	return &m_aSetItemAvail[nAbilityOption-1];
}

// A piercing card: the bonus it gives when pierced into an item (one row per bonus, item = the card).
BOOL CProject::LoadPiercingAvail( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "dst", FLColumn::SYMBOL, FLColumn::REQUIRED, "DST_" }, { "adj", FLColumn::INT } } ) == false )
		return FALSE;

	for( const FLRow& kRow : kTable )
	{
		const DWORD dwItemId = static_cast< DWORD >( kRow.Symbol( "item" ) );
		const int nDstParam = kRow.Symbol( "dst" );
		const int nAdjParam = kRow.Int( "adj" );
		if( !CPiercingAvail::GetInstance()->AddPiercingAvail( dwItemId, nDstParam, nAdjParam ) )
			return FALSE;
	}
	return TRUE;
}

// a text id of the text catalog gives its text, anything else stays as it is (what CScript::GetToken did for the names of the old tables)
static std::string FindCatalogText( const std::string& strId )
{
	std::map< std::string, std::string >::const_iterator it = CScript::m_mapString.find( strId );
	return it != CScript::m_mapString.end() ? it->second : strId;
}

BOOL CProject::LoadSetItem( LPCTSTR lpszFileName )
{
	FLToml kToml;
	if( kToml.Load( lpszFileName ) == false )
		return FALSE;

	for( const FLTomlTable& kSet : kToml.Tables( "set_item" ) )
	{
		kSet.Need( "id" );
		kSet.Need( "name" );
		const int nId = kSet.Int( "id" );
		char pszString[MAX_SETITEM_STRING];
		FLStrcpy( pszString, _countof( pszString ), FindCatalogText( kSet.String( "name" ) ).c_str() );

		CSetItem* pSetItem = new CSetItem( nId, pszString );

		for( const FLTomlTable& kElem : kSet.Tables( "elements" ) )
		{
			const DWORD dwItemId = static_cast< DWORD >( kElem.Symbol( "item", 0, "II_" ) );
			kElem.Symbol( "part", 0, "PARTS_" );    // informative: the old reader read it and ignored it (checked here)
			pSetItem->AddSetItemElem( dwItemId );
		}

		for( const FLTomlTable& kAvail : kSet.Tables( "avail" ) )
		{
			const int nDstParam = kAvail.Symbol( "dst", 0, "DST_" );
			const int nAdjParam = kAvail.Int( "adj" );
			const int nEquiped = kAvail.Int( "pieces" );
			pSetItem->AddItemAvail( nDstParam, nAdjParam, nEquiped );
		}
		pSetItem->SortItemAvail();
		CSetItemFinder::GetInstance()->AddSetItem( pSetItem );
	}
	kToml.ReportUnused();
	return kToml.Ok();
}

BOOL CProject::LoadRandomOptItem( LPCTSTR lpszFileName )
{
	FLToml kToml;
	if( kToml.Load( lpszFileName ) == false )
	{
		CRandomOptItemGen::GetInstance()->Arrange();    // the level index must exist even when the table is missing
		return FALSE;
	}

	for( const FLTomlTable& kOption : kToml.Tables( "random_option" ) )
	{
		kOption.Need( "id" );
		kOption.Need( "name" );
		RANDOMOPTITEM randomOptItem;
		randomOptItem.nId = kOption.Int( "id" );
		FLStrcpy( randomOptItem.pszString, _countof( randomOptItem.pszString ), FindCatalogText( kOption.String( "name" ) ).c_str() );
		randomOptItem.nLevel = kOption.Int( "level" );
		randomOptItem.dwProbability = kOption.UInt( "probability" );
		for( const FLTomlTable& kEffect : kOption.Tables( "effects" ) )
		{
			if( randomOptItem.ia.nSize >= MAX_ITEMAVAIL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ random option %d: more than %d effects ]" ), randomOptItem.nId, MAX_ITEMAVAIL );
				break;
			}
			randomOptItem.ia.anDstParam[randomOptItem.ia.nSize] = kEffect.Symbol( "dst", 0, "DST_" );
			randomOptItem.ia.anAdjParam[randomOptItem.ia.nSize] = kEffect.Int( "adj" );
			randomOptItem.ia.nSize++;
		}
		CRandomOptItemGen::GetInstance()->AddRandomOption( &randomOptItem );
	}
	kToml.ReportUnused();
	CRandomOptItemGen::GetInstance()->Arrange();
	return kToml.Ok();
}

CPiercingAvail::CPiercingAvail()
{
	m_nSize		= 0;
	memset( m_pPiercingAvail, 0, sizeof(m_pPiercingAvail) );
}

CPiercingAvail::~CPiercingAvail()
{
}

CPiercingAvail* CPiercingAvail::GetInstance( void )
{
	static CPiercingAvail sPiercingAvail;
	return &sPiercingAvail;
}

BOOL CPiercingAvail::AddPiercingAvail( DWORD dwItemId, int nDstParam, int nAdjParam )
{
	std::map<DWORD, int>::iterator i	= m_mapIdx.find( dwItemId );
	int nIdx1	= 0;
	if( i != m_mapIdx.end() )
	{
		nIdx1	= i->second;
	}
	else
	{
		nIdx1	= m_nSize++;
		m_mapIdx.insert( std::map<DWORD, int>::value_type( dwItemId, nIdx1 ) );
	}

	if( m_nSize >= MAX_PIERCING_MATERIAL )
		return FALSE;

	if( m_pPiercingAvail[nIdx1].nSize == MAX_PIERCING_DSTPARAM )
		return FALSE;

	m_pPiercingAvail[nIdx1].dwItemId	= dwItemId;
	int nIdx2	= m_pPiercingAvail[nIdx1].nSize++;
	m_pPiercingAvail[nIdx1].anDstParam[nIdx2]	= nDstParam;
	m_pPiercingAvail[nIdx1].anAdjParam[nIdx2]	= nAdjParam;

	return TRUE;
}

PPIERCINGAVAIL CPiercingAvail::GetPiercingAvail( DWORD dwItemId  )
{
	std::map<DWORD, int>::iterator i	= m_mapIdx.find( dwItemId );
	if( i != m_mapIdx.end() )
		return &m_pPiercingAvail[i->second];
	return NULL;
}

#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
BOOL CProject::Load_GemAbility()
{
	FLTable kTable;
	if( kTable.Load( "ItemData/Costume_GemAbility.csv", { { "ability", FLColumn::SYMBOL, FLColumn::REQUIRED, "DST_" }, { "level1", FLColumn::INT }, { "level2", FLColumn::INT },
		{ "level3", FLColumn::INT }, { "level4", FLColumn::INT } } ) == false )
		return FALSE;

	for( const FLRow& kRow : kTable )
	{
		__GEMABILITYKIND GemAbilityKind;
		GemAbilityKind.nAbility	= kRow.Symbol( "ability" );
		GemAbilityKind.vecAbility.push_back( kRow.Int( "level1" ) );
		GemAbilityKind.vecAbility.push_back( kRow.Int( "level2" ) );
		GemAbilityKind.vecAbility.push_back( kRow.Int( "level3" ) );
		GemAbilityKind.vecAbility.push_back( kRow.Int( "level4" ) );
		CSetGem::GetInstance()->AddGemAvail( GemAbilityKind );
	}
	return TRUE;
}

CSetGem::CSetGem()
{
}

CSetGem::~CSetGem()
{
}

CSetGem* CSetGem::GetInstance( void )
{
	static CSetGem sSetGem;
	return &sSetGem;
}

void	CSetGem::AddGemAvail( __GEMABILITYKIND gembilitykind )
{
	m_vecGemAbilityKind.push_back( gembilitykind );

}

int	CSetGem::GetGemAvail( int nAblity, int nNum )
{
	int nValue = 0;
	for( int i = 0; i < m_vecGemAbilityKind.size(); i++ )
	{
		if( m_vecGemAbilityKind[i].nAbility == nAblity )
		{
			nValue = m_vecGemAbilityKind[i].vecAbility[nNum];
		}
	}

	return nValue;
}
#endif

CSetItem::CSetItem( int nId, const char* pszString )
{
	m_nId	= nId;
	FLStrcpy( m_pszString, _countof( m_pszString ), pszString );
	m_nElemSize		= 0;
}

BOOL CSetItem::AddSetItemElem( DWORD dwItemId )
{
	if( m_nElemSize == MAX_SETITEM_ELEM )
	{
		FLTRACE_LOG( PROGRAM_NAME, _T( "too many setitem elements" ) );
		return FALSE;
	}
	for( int i = 0; i < m_nElemSize; ++i )	{
		if( m_adwItemId[i] == dwItemId )	{
			++m_anEquipCount[i];
			return TRUE;
		}
	}

	m_adwItemId[m_nElemSize]	= dwItemId;
	m_anEquipCount[m_nElemSize]	= 1;
	m_nElemSize++;
	return TRUE;
}

BOOL CSetItem::AddItemAvail( int nDstParam, int nAdjParam, int nEquiped )
{
	if( m_avail.nSize == MAX_ITEMAVAIL )
	{
		FLTRACE_LOG( PROGRAM_NAME, _T( "too many setitem avail" ) );
		return FALSE;
	}
	m_avail.anDstParam[m_avail.nSize]	= nDstParam;
	m_avail.anAdjParam[m_avail.nSize]	= nAdjParam;
	m_avail.anEquiped[m_avail.nSize]	= nEquiped;
	m_avail.nSize++;
	return TRUE;
}

void CSetItem::SortItemAvail( void )
{
	for( int i = 0; i < m_avail.nSize-1; i++ )
	{
		for( int j = i+1; j < m_avail.nSize; j++ )
		{
			if( m_avail.anEquiped[i] > m_avail.anEquiped[j] )
			{
				int nDstParam, nAdjParam, nEquiped;

				nDstParam	= m_avail.anDstParam[i];
				nAdjParam	= m_avail.anAdjParam[i];
				nEquiped	= m_avail.anEquiped[i];
				m_avail.anDstParam[i]	= m_avail.anDstParam[j];
				m_avail.anAdjParam[i]	= m_avail.anAdjParam[j];
				m_avail.anEquiped[i]	= m_avail.anEquiped[j];
				m_avail.anDstParam[j]	= nDstParam;
				m_avail.anAdjParam[j]	= nAdjParam;
				m_avail.anEquiped[j]	= nEquiped;
			}
		}
	}
}

void CSetItem::GetItemAvail( PITEMAVAIL pItemAvail, int nEquiped, BOOL bAll )
{
	for( int i = 0; i < m_avail.nSize; i++ )
	{
		if( m_avail.anEquiped[i] > nEquiped )
			return;

		if( !bAll && m_avail.anEquiped[i] != nEquiped )
			continue;

		int nFind	= -1;
		for( int j = 0; j < pItemAvail->nSize; j++ )
		{
			if( pItemAvail->anDstParam[j] == m_avail.anDstParam[i] )
			{
				nFind	= j;
				break;
			}
		}
		if( nFind < 0 )
			nFind	= pItemAvail->nSize++;
		pItemAvail->anDstParam[nFind]	= m_avail.anDstParam[i];
		pItemAvail->anAdjParam[nFind]	+= m_avail.anAdjParam[i];
	}
}

void CSetItemFinder::Free()
{
	for( std::map<int, CSetItem*>::iterator i	= m_mapSetId.begin(); i != m_mapSetId.end(); ++i )
	{
		CSetItem* pSetItem	= i->second;
		SAFE_DELETE( pSetItem );
	}
	m_mapSetId.clear();
	m_mapItemId.clear();
}

CSetItemFinder*	CSetItemFinder::GetInstance( void )
{
	static	CSetItemFinder	sSetItemFinder;
	return &sSetItemFinder;
}

void CSetItemFinder::AddSetItem( CSetItem* pSetItem )
{
	bool	bResult	= m_mapSetId.insert( std::map<int, CSetItem*>::value_type( pSetItem->m_nId, pSetItem ) ).second;
	if( !bResult )
	{
		FLTRACE_LOG( PROGRAM_NAME, _T( "[Set Item] Failed to register set item. Duplicate ID - [%u]" ), pSetItem->m_nId );
		SAFE_DELETE( pSetItem );
		return;
	}
	for( int i = 0; i < pSetItem->m_nElemSize; i++ )
	{
		bResult	= m_mapItemId.insert( std::map<DWORD, CSetItem*>::value_type( pSetItem->m_adwItemId[i], pSetItem ) ).second;
		if( !bResult )
			FLTRACE_LOG( PROGRAM_NAME, _T( "[Set Item] Failed to register set item (part). An item is already registered. ID - [%u], Set name - [%s]" ), pSetItem->m_adwItemId[i], pSetItem->m_pszString );
	}
}

CSetItem* CSetItemFinder::GetSetItem( int nSetItemId )
{
	std::map<int, CSetItem*>::iterator i	= m_mapSetId.find( nSetItemId );
	if( i != m_mapSetId.end() )
		return i->second;
	return NULL;
}

CSetItem* CSetItemFinder::GetSetItemByItemId( DWORD dwItemId )
{
	std::map<DWORD, CSetItem*>::iterator i	= m_mapItemId.find( dwItemId );
	if( i != m_mapItemId.end() )
		return i->second;
	return NULL;
}

CRandomOptItemGen::CRandomOptItemGen()
{
	memset( m_aRandomOptItem, 0, sizeof(m_aRandomOptItem) );
	memset( m_anIndex, 0, sizeof(m_anIndex) );
}

void CRandomOptItemGen::Free( void )
{
	m_mapid.clear();
}

BOOL CRandomOptItemGen::AddRandomOption( PRANDOMOPTITEM pRandomOptItem )
{
	if( m_nSize >= MAX_RANDOMOPTITEM )
	{
		FLTRACE_LOG( PROGRAM_NAME, _T( "adding randomoptitem\t// 1" ) );
		return FALSE;
	}
	memcpy( &m_aRandomOptItem[m_nSize], pRandomOptItem, sizeof(RANDOMOPTITEM) );
	m_nSize++;
	return TRUE;
}

CRandomOptItemGen* CRandomOptItemGen::GetInstance( void )
{
	static	CRandomOptItemGen sRandomOptItemGen;
	return &sRandomOptItemGen;
}

void CRandomOptItemGen::Arrange( void )
{
	// sort
	for( int i = 0; i < m_nSize-1; i++ )
	{
		for( int j = i + 1; j < m_nSize; j++ )
		{
			if( m_aRandomOptItem[i].nLevel > m_aRandomOptItem[j].nLevel )
			{
				RANDOMOPTITEM tmp;
				memcpy( &tmp, &m_aRandomOptItem[i], sizeof(RANDOMOPTITEM) );
				memcpy( &m_aRandomOptItem[i], &m_aRandomOptItem[j], sizeof(RANDOMOPTITEM) );
				memcpy( &m_aRandomOptItem[j], &tmp, sizeof(RANDOMOPTITEM) );
			}
		}
	}
	// make index & make lv index
	int nLevel	= 1, nPrevious	= -1;
	for( int i = 0; i  < m_nSize; i++ )
	{
		bool bResult	= m_mapid.insert( std::map<int, int>::value_type( m_aRandomOptItem[i].nId, i ) ).second;
		if( !bResult )
		{
			FLTRACE_LOG( PROGRAM_NAME, _T( "adding randomoptitem failed\t// 0" ) );
		}

		if( m_aRandomOptItem[i].nLevel > nLevel )
		{
			for( int j = nLevel; j < m_aRandomOptItem[i].nLevel; j++ )
				m_anIndex[j-1]	= nPrevious;
			nLevel	= m_aRandomOptItem[i].nLevel;
		}
		nPrevious	= i;
	}

	//sun: 10th Succession system	Neuz, World, Trans
	// 15th Hero level expansion
	for( int i = nLevel; i <= MAX_MONSTER_LEVEL; i++ )
		m_anIndex[i-1]	= nPrevious;

}

int CRandomOptItemGen::GenRandomOptItem( int nLevel, FLOAT fPenalty, PT_ITEM_SPEC pItemProp, DWORD dwClass )
{
	if( !pItemProp )
		return 0;

	if( pItemProp->dwItemKind1 != IK1_WEAPON && pItemProp->dwItemKind1 != IK1_ARMOR )
		return 0;

	if( nLevel >= MAX_MONSTER_LEVEL )
		nLevel = MAX_MONSTER_LEVEL - 1 ;

	int i	= m_anIndex[nLevel];

	if( i != -1 )
	{
		int nIndex	= xRandom( i + 1 );
		DWORD dwRandom	= xRandom( 3000000000 );
		if( dwClass == RANK_MIDBOSS )
			dwRandom	/= 5;	// semi-boss monster random option probability 500%
		DWORD dwProbability	= (DWORD)(m_aRandomOptItem[nIndex].dwProbability * fPenalty);
		if( dwRandom < dwProbability )
			return m_aRandomOptItem[nIndex].nId;
	}
	return 0;
}

PRANDOMOPTITEM CRandomOptItemGen::GetRandomOptItem( int nId )
{
	std::map<int, int>::iterator i	= m_mapid.find( nId );
	if( i != m_mapid.end() )
		return &m_aRandomOptItem[i->second];
	return NULL;
}

const char* CRandomOptItemGen::GetRandomOptItemString( int nId )
{
	PRANDOMOPTITEM pRandomOptItem	= GetRandomOptItem( nId );
	if( pRandomOptItem )
		return pRandomOptItem->pszString;
	return NULL;
}

BOOL CProject::IsGuildQuestRegion( DWORD dwWorldID, const D3DXVECTOR3 & vPos )
{
	CRect rect;
	POINT point;
	for( int i = 0; i < m_aPropGuildQuest.GetSize(); i++ )
	{
		GUILDQUESTPROP* pProp	= m_aPropGuildQuest.GetAt( i );
		if( pProp == NULL )
		{
			continue;
		}

		if( dwWorldID == pProp->dwWorldId )
		{
			rect.SetRect( pProp->x1, pProp->y2, pProp->x2, pProp->y1 );
			point.x = (int)vPos.x;
			point.y = (int)vPos.z;
			if( rect.PtInRect( point ) )
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}


//LoadPropItemis called and post-processing is done.
void CProject::OnAfterLoadPropItem()
{
	for( SpecItemIdItr it = g_xSpecManager->m_SpecItemIdMap.begin(); it != g_xSpecManager->m_SpecItemIdMap.end(); ++it )
	{
		PT_ITEM_SPEC ptItemSpec = &it->second;
		if( ptItemSpec->dwItemKind3 != NULL_ID )
		{
			m_itemKindAry[ ptItemSpec->dwItemKind3 ].Add( ptItemSpec );

			switch( ptItemSpec->dwItemKind3 )
			{
				// let's remove it from the script...
			case IK3_EVENTMAIN:
			case IK3_BINDS:
				ptItemSpec->nBindCondition = BIND_CONDITION_GET;
				break;
			}
		}
	}


	PT_ITEM_SPEC ptmp;
	for( int i = 0; i < MAX_ITEM_KIND3; i++ )
	{
		// sort
		for( int j = 0; j < m_itemKindAry[i].GetSize() - 1; j++ )
		{
			for( int k = j + 1; k < m_itemKindAry[i].GetSize(); k++ )
			{
				if( ( (PT_ITEM_SPEC)m_itemKindAry[i].GetAt( k ) )->dwItemRare < ( (PT_ITEM_SPEC)m_itemKindAry[i].GetAt( j ) )->dwItemRare )
				{
					ptmp	= (PT_ITEM_SPEC)m_itemKindAry[i].GetAt( j );
					m_itemKindAry[i].SetAt( j, (void*)m_itemKindAry[i].GetAt( k ) );
					m_itemKindAry[i].SetAt( k, (void*)ptmp );
				}
			}
		}
		//
		DWORD dwItemRare	= NULL_ID;
		for( int j = 0; j < m_itemKindAry[i].GetSize(); j++ )
		{
			if( dwItemRare != ( (PT_ITEM_SPEC)m_itemKindAry[i].GetAt( j ) )->dwItemRare )
			{
				dwItemRare	= ( (PT_ITEM_SPEC)m_itemKindAry[i].GetAt( j ) )->dwItemRare;
				if( dwItemRare != NULL_ID )
				{
					m_minMaxIdxAry[i][dwItemRare].cx	= j;
					m_minMaxIdxAry[i][dwItemRare].cy	= j;
				}
			}
			else
			{
				if( dwItemRare != NULL_ID )
					m_minMaxIdxAry[i][dwItemRare].cy	= j;
			}
		}
	}

	LoadExcept( "ItemData/except.csv" );
}


BOOL CProject::LoadExcept( LPCTSTR lpszFilename )
{
	FLTable kTable;
	if( kTable.Load( lpszFilename, { { "language", FLColumn::SYMBOL, FLColumn::REQUIRED, "LANG_" }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" },
		{ "flight_speed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "shop_able", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "circle_time", FLColumn::INT, FLColumn::NOT_REQUIRED },
		{ "flag", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "min_limit_level", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "skill_ready_type", FLColumn::INT, FLColumn::NOT_REQUIRED },
		{ "world_drop", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	for( const FLRow& kRow : kTable )
	{
		if( kRow.Symbol( "language" ) != g_xFlyffConfig->GetMainLanguage() )
			continue;

		const DWORD dwID	= kRow.Symbol( "item" );
		if( kRow.IsSet( "world_drop" ) && !kRow.Int( "world_drop" ) )
			m_setExcept.insert( dwID );

		PT_ITEM_SPEC pItemProp	= g_xSpecManager->GetSpecItem( dwID );
		if( pItemProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %u: ITEM NOT IN THE ITEM SPEC (%u) ]" ), lpszFilename, (unsigned)kRow.Index() + 1, dwID );
			continue;
		}

		if( kRow.IsSet( "flight_speed" ) )
			pItemProp->fFlightSpeed	= kRow.Float( "flight_speed" );
		if( kRow.IsSet( "shop_able" ) )
			pItemProp->dwShopAble	= kRow.Int( "shop_able" );
		if( kRow.IsSet( "circle_time" ) )
			pItemProp->dwCircleTime	= kRow.Int( "circle_time" );
		if( kRow.IsSet( "flag" ) )
			pItemProp->dwFlag	= kRow.Int( "flag" );
		if( kRow.IsSet( "min_limit_level" ) )
			pItemProp->nMinLimitLevel	= kRow.Int( "min_limit_level" );
		if( kRow.IsSet( "skill_ready_type" ) )
			pItemProp->dwSkillReadyType	= kRow.Int( "skill_ready_type" );
	}


	return TRUE;
}

JobProp* CProject::GetJobProp( int nIndex )
{
	if( nIndex < 0 || nIndex >= MAX_JOB )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Out of range access. %d" ), nIndex );
		return NULL;
	}
	return &m_aPropJob[nIndex];
}

//sun:9, refine effect improvement version
BOOL CProject::LoadPropEnchant( LPCTSTR lpszFileName )
{
	// the file name is the limit table (NORMAL / AL / NONE); the scale factors are in EnchantScale.csv next to it
	FLSettings kLimit;
	FLTable kScale;
	if( kLimit.Load( lpszFileName ) == false
		|| kScale.Load( "ItemData/EnchantScale.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "normal", FLColumn::FLOAT }, { "all", FLColumn::FLOAT } } ) == false )
	{
#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "Failed to read property : Enchant", "Flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read property : Enchant" ) );
#endif //__CLIENT
		return FALSE;
	}

	m_nEnchantLimitLevel[0]	= kLimit.Int( "NORMAL", m_nEnchantLimitLevel[0] );
	m_nEnchantLimitLevel[1]	= kLimit.Int( "AL", m_nEnchantLimitLevel[1] );
	m_nEnchantLimitLevel[2]	= kLimit.Int( "NONE", m_nEnchantLimitLevel[2] );
	kLimit.ReportUnused();

	for( const FLRow& kRow : kScale )
	{
		const int nLevel	= kRow.Int( "level" );
		if( nLevel < 0 || nLevel >= 10 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE ItemData/EnchantScale.csv row %d: level %d is outside 0 ... 9 ]" ), (int)kRow.Index() + 1, nLevel );
			return FALSE;
		}
		m_fEnchantLevelScal[0][nLevel]	= kRow.Float( "normal" );
		m_fEnchantLevelScal[1][nLevel]	= kRow.Float( "all" );
	}


	return TRUE;
}

// propJob.incis loaded.
BOOL CProject::LoadPropJob( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "job", FLColumn::SYMBOL, FLColumn::REQUIRED, "JOB_" }, { "attack_speed", FLColumn::FLOAT }, { "max_hp", FLColumn::FLOAT }, { "max_mp", FLColumn::FLOAT },
		{ "max_fp", FLColumn::FLOAT }, { "defense", FLColumn::FLOAT }, { "hp_recovery", FLColumn::FLOAT }, { "mp_recovery", FLColumn::FLOAT }, { "fp_recovery", FLColumn::FLOAT },
		{ "melee_swd", FLColumn::FLOAT }, { "melee_axe", FLColumn::FLOAT }, { "melee_staff", FLColumn::FLOAT }, { "melee_stick", FLColumn::FLOAT }, { "melee_knuckle", FLColumn::FLOAT },
		{ "magic_wand", FLColumn::FLOAT }, { "blocking", FLColumn::FLOAT }, { "melee_yoyo", FLColumn::FLOAT }, { "critical", FLColumn::FLOAT }, { "mark", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
	{
#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "Failed to read property : Job", "Flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read property : Job" ) );
#endif //__CLIENT
		return FALSE;
	}

	for( const FLRow& kRow : kTable )
	{
		const int nJob = kRow.Symbol( "job" );
		if( nJob < 0 || nJob >= MAX_JOB )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: job %d is outside 0 ... %d ]" ), lpszFileName, (int)kRow.Index() + 1, nJob, MAX_JOB - 1 );
			return FALSE;
		}

		JobProp* pProperty = &m_aPropJob[nJob];
		pProperty->fAttackSpeed      = kRow.Float( "attack_speed" );
		pProperty->fFactorMaxHP      = kRow.Float( "max_hp" );
		pProperty->fFactorMaxMP      = kRow.Float( "max_mp" );
		pProperty->fFactorMaxFP      = kRow.Float( "max_fp" );
		pProperty->fFactorDef        = kRow.Float( "defense" );
		pProperty->fFactorHPRecovery = kRow.Float( "hp_recovery" );
		pProperty->fFactorMPRecovery = kRow.Float( "mp_recovery" );
		pProperty->fFactorFPRecovery = kRow.Float( "fp_recovery" );
		pProperty->fMeleeSWD		 = kRow.Float( "melee_swd" );
		pProperty->fMeleeAXE		 = kRow.Float( "melee_axe" );
		pProperty->fMeleeSTAFF		 = kRow.Float( "melee_staff" );
		pProperty->fMeleeSTICK		 = kRow.Float( "melee_stick" );
		pProperty->fMeleeKNUCKLE	 = kRow.Float( "melee_knuckle" );
		pProperty->fMagicWAND		 = kRow.Float( "magic_wand" );
		pProperty->fBlocking		 = kRow.Float( "blocking" );
		pProperty->fMeleeYOYO        = kRow.Float( "melee_yoyo" );
		pProperty->fCritical         = kRow.Float( "critical" );

		//gmpbigsun( 20111223 ) : class mark file name added.
		FLStrcpy( pProperty->szMarkFileName, _countof( pProperty->szMarkFileName ), kRow.String( "mark", "=" ).c_str() );	// "=" means no class mark (WndField2 tests for it)
	}


	return TRUE;
}

BOOL CProject::LoadPropCtrl( LPCTSTR lpszFileName, CIndexArray<CtrlProp>*	apObjProp)
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "id", FLColumn::SYMBOL, FLColumn::REQUIRED, "CI_" }, { "name", FLColumn::STRING },
		{ "kind1", FLColumn::SYMBOL, FLColumn::REQUIRED, "CK1_" }, { "kind2", FLColumn::SYMBOL, FLColumn::REQUIRED, "CK2_" }, { "kind3", FLColumn::SYMBOL, FLColumn::REQUIRED, "CK3_" },
		{ "sfx", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "damage_sound", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
	{
#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "Failed to read property : Ctrl", "Flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read property : Ctrl" ) );
#endif //__CLIENT
		return FALSE;
	}

	CtrlProp ctrlProp;

	for( const FLRow& kRow : kTable )
	{
		const int i	= kRow.Symbol( "id" );
		ctrlProp.dwID = i;
		if( i <= 0 )
			FLERROR_LOG( PROGRAM_NAME, _T( "While reading %s, ID %d appeared (row %d)" ), lpszFileName, i, (int)kRow.Index() + 1 );
		FLStrcpy( ctrlProp.szName, _countof( ctrlProp.szName ), kRow.Text( "name" ).c_str() );
		m_mapCtrl.insert( std::map<std::string, DWORD>::value_type( ctrlProp.szName, ctrlProp.dwID ) );
		ctrlProp.dwCtrlKind1 = kRow.Symbol( "kind1" );
		ctrlProp.dwCtrlKind2 = kRow.Symbol( "kind2" );
		ctrlProp.dwCtrlKind3 = kRow.Symbol( "kind3" );
		ctrlProp.dwSfxCtrl = kRow.Symbol( "sfx", NULL_ID );
		ctrlProp.dwSndDamage = kRow.Symbol( "damage_sound", NULL_ID );

		apObjProp->SetAt( i, &ctrlProp);
	}


	apObjProp->Optimize();
	return TRUE;
}

//sun: 8,
BOOL CProject::LoadScriptDiePenalty( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "kind", FLColumn::STRING }, { "level", FLColumn::INT }, { "value", FLColumn::INT } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s not loaded" ), lpszFileName );
		return FALSE;
	}
	m_vecRevivalPenalty.clear();
	m_vecDecExpPenalty.clear();
	m_vecLevelDownPenalty.clear();

	// kind: REVIVAL (HP recovered), DECEXP (EXP lost), LEVEL_DOWN (1 = may lose a level); a row applies up to its level
	for( const FLRow& kRow : kTable )
	{
		DIE_PENALTY DiePenalty;
		DiePenalty.nLevel	= kRow.Int( "level" );
		DiePenalty.nValue	= kRow.Int( "value" );

		const std::string strKind	= kRow.String( "kind" );
		if( strKind == "REVIVAL" )
			m_vecRevivalPenalty.push_back( DiePenalty );
		else if( strKind == "DECEXP" )
			m_vecDecExpPenalty.push_back( DiePenalty );
		else if( strKind == "LEVEL_DOWN" )
			m_vecLevelDownPenalty.push_back( DiePenalty );
		else
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s row %d: unknown kind %s ]" ), lpszFileName, (int)kRow.Index() + 1, strKind.c_str() );
			return FALSE;
		}
	}


	return TRUE;
}


//sun: 8, // __S8_PK
BOOL CProject::LoadScriptPK( LPCTSTR lpszFileName )
{
	// the file name is the settings table; the penalties and the EXP table sit next to it
	FLSettings kSettings;
	if( kSettings.Load( lpszFileName ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s not loaded" ), lpszFileName );
		return FALSE;
	}
	m_PKSetting.dwGeneralColor		= kSettings.UInt( "GENERAL_COLOR", m_PKSetting.dwGeneralColor );
	m_PKSetting.dwReadyColor		= kSettings.UInt( "READY_COLOR", m_PKSetting.dwReadyColor );
	m_PKSetting.dwChaoColor			= kSettings.UInt( "CHAO_COLOR", m_PKSetting.dwChaoColor );
	m_PKSetting.nGeneralAttack		= kSettings.Int( "GENERAL_ATTACK_TIME", m_PKSetting.nGeneralAttack );
	m_PKSetting.nReadyAttack		= kSettings.Int( "READY_ATTACK_TIME", m_PKSetting.nReadyAttack );
	m_PKSetting.nLimitLevel			= kSettings.Int( "LIMITE_LEVEL", m_PKSetting.nLimitLevel );
	m_PKSetting.nDiePropensityMin	= kSettings.Int( "DIE_PROPENSITY_MIN", m_PKSetting.nDiePropensityMin );
	m_PKSetting.nDiePropensityMax	= kSettings.Int( "DIE_PROPENSITY_MAX", m_PKSetting.nDiePropensityMax );
	kSettings.ReportUnused();

	FLTable kPropensity;
	if( kPropensity.Load( "Character/PKPropensity.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "min", FLColumn::UINT }, { "max", FLColumn::UINT },
		{ "equip_drop_min", FLColumn::INT }, { "equip_drop_max", FLColumn::INT }, { "inventory_drop_min", FLColumn::INT }, { "inventory_drop_max", FLColumn::INT },
		{ "shop", FLColumn::INT }, { "bank", FLColumn::INT }, { "fly", FLColumn::INT }, { "guard_attack", FLColumn::INT }, { "vendor", FLColumn::INT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kPropensity )
	{
		CHAO_PROPENSITY bufPropensity;
		bufPropensity.dwPropensityMin	= kRow.UInt( "min" );
		bufPropensity.dwPropensityMax	= kRow.UInt( "max" );
		bufPropensity.nEquipDorpMin		= kRow.Int( "equip_drop_min" );
		bufPropensity.nEquipDorpMax		= kRow.Int( "equip_drop_max" );
		bufPropensity.nInvenDorpMin		= kRow.Int( "inventory_drop_min" );
		bufPropensity.nInvenDorpMax		= kRow.Int( "inventory_drop_max" );
		bufPropensity.nShop				= kRow.Int( "shop" );
		bufPropensity.nBank				= kRow.Int( "bank" );
		bufPropensity.nFly				= kRow.Int( "fly" );
		bufPropensity.nGuardAttack		= kRow.Int( "guard_attack" );
		bufPropensity.nVendor			= kRow.Int( "vendor" );
		m_PKSetting.mapPropensityPenalty.insert( std::map<int,CHAO_PROPENSITY>::value_type( kRow.Int( "level" ), bufPropensity ) );
	}

	FLTable kLevelExp;
	if( kLevelExp.Load( "Character/PKLevelExp.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "exp", FLColumn::UINT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kLevelExp )
		m_PKSetting.mapLevelExp.insert( std::map<int,DWORD>::value_type( kRow.Int( "level" ), kRow.UInt( "exp" ) ) );


	return TRUE;
}


int	CProject::GetMinIdx( int nItemKind3, DWORD dwItemRare )
{
	if( dwItemRare >= MAX_UNIQUE_SIZE )
		return -1;
	return m_minMaxIdxAry[nItemKind3][dwItemRare].cx;
}

int CProject::GetMaxIdx( int nItemKind3, DWORD dwItemRare )
{
	if( dwItemRare >= MAX_UNIQUE_SIZE )
		return -1;
	return m_minMaxIdxAry[nItemKind3][dwItemRare].cy;
}

GUILDQUESTPROP*	CProject::GetGuildQuestProp( int nQuestId )
{
	VERIFY_RANGE( nQuestId, 0, m_aPropGuildQuest.GetSize(), "GetGuildQuestProp range_error", NULL );
	return m_aPropGuildQuest.GetAt( nQuestId );
}

PARTYQUESTPROP*	CProject::GetPartyQuestProp( int nQuestId )
{
	std::map<int, PARTYQUESTPROP>::iterator i = m_propPartyQuest.find( nQuestId );
	if( i != m_propPartyQuest.end() )
		return &i->second;
	return NULL;
}

DWORD CProject::GetSkillPoint( const SkillProp* pSkillProp ) const
{
	DWORD dwPoint = 0;
	if( pSkillProp->dwSkillKind1 == JTYPE_BASE )
	{
		dwPoint = m_dwVagSP;
	}
	else if( pSkillProp->dwSkillKind1 == JTYPE_EXPERT )
	{
		dwPoint = m_dwExpertSP;
	}

	else if( pSkillProp->dwSkillKind1 == JTYPE_PRO )
	{
		dwPoint = m_dwProSP;
	}
	else if( pSkillProp->dwSkillKind1 == JTYPE_LEGEND_HERO )
	{
		dwPoint = m_dwLegendSP;
	}
	else
	{
		dwPoint = 0;
	}

	return dwPoint;
}

LPCTSTR CProject::GetGuildAppell( int nAppell )
{
	VERIFY_RANGE( nAppell, 0, MAX_GUILDAPPELL, "GetGuildAppell range_error", "error" );
	return m_aGuildAppell[ nAppell ].szName;
}


int CProject::GetExpUpItem( FLItemElem* pItemElem, int nOption )
{
	if( nOption <= 0 )
	{
		return 0;
	}

	if( pItemElem == NULL )
	{
		return 0;
	}

	PT_ITEM_SPEC pItemProp = pItemElem->GetProp();
	if( pItemProp == NULL )
	{
		return 0;
	}

	if( pItemProp->IsBaruna() == TRUE )
	{
		if( nOption > _MAX_ENCHANT_LEVEL_BARUNA )
		{
			return 0;
		}
	}
	else if( pItemElem->IsCollector() == TRUE )
	{
		if( nOption > _MAX_ENCHANT_LEVEL_COLLECTOR )
		{
			return 0;
		}
	}
	else if( pItemElem->IsAccessory() == TRUE || pItemProp->IsAccessory() == TRUE )
	{
		return 0;
	}
	else
	{
		if( nOption > _MAX_ENCHANT_LEVEL_GENERAL )
		{
			return 0;
		}
	}


	switch( pItemProp->dwItemKind3 )
	{
	case IK3_SWD:
	case IK3_CHEERSTICK:
	case IK3_WAND:
	case IK3_AXE:
	case IK3_KNUCKLEHAMMER:
	case IK3_STAFF:
	case IK3_YOYO:
	case IK3_BOW:
	case IK3_COLLECTER:	//sun: 11, collecting system

#ifdef __ADDWEAPON_CROSSBOW16
	case IK3_CROSSBOW:
#endif //__ADDWEAPON_CROSSBOW16
		return m_aExpUpItem[0][ nOption ];
	case IK3_HELMET:
		return m_aExpUpItem[1][ nOption ];
	case IK3_SUIT:
		return m_aExpUpItem[2][ nOption ];
	case IK3_GAUNTLET:
		return m_aExpUpItem[3][ nOption ];
	case IK3_BOOTS:
		return m_aExpUpItem[4][ nOption ];
	case IK3_SHIELD:
	case IK3_SHILDBARUNA:
	case IK3_MAGICBARUNA:
	case IK3_ZEMBARUNA:
		return m_aExpUpItem[5][ nOption ];
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	case IK3_MASK:
	case IK3_HAT:
	case IK3_CLOTH:
	case IK3_GLOVE:
	case IK3_SHOES:
		return m_aExpUpItem[6][ nOption ];
#endif
	}

	FLERROR_LOG( PROGRAM_NAME, _T( "itemkind error %d, %d" ), pItemProp->dwItemKind3, nOption );
	return 0;
}


#ifdef __WORLDSERVER
// Probability/*.csv: accessory upgrade, collector refine and items, pet level up and lifespan potion
static BOOL AddCollectingItems( const char* szFile, std::vector<COLLECTING_ITEM>* ptr )
{
	FLTable kTable;
	if( kTable.Load( szFile, { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "weight", FLColumn::UINT } } ) == false )
		return FALSE;

	// the weights are summed in file order
	DWORD dwTotal	= 0;
	for( const FLRow& kRow : kTable )
	{
		COLLECTING_ITEM item;
		item.dwItemId	= kRow.Symbol( "item" );
		dwTotal		+= kRow.UInt( "weight" );
		item.dwProb	= dwTotal;
		ptr->push_back( item );
	}
	return TRUE;
}

BOOL	CProject::LoadServerProbability()
{
	BOOL bResult	= TRUE;

	// item awakening: probability of the upgrade from `level`, based on 1 / 10000
	{
		FLTable kTable;
		std::vector< int > anProbability;
		if( kTable.Load( "Probability/AccessoryUpgrade.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "probability", FLColumn::INT } } ) == false
			|| kTable.ToSeries( "level", "probability", 0, anProbability ) == false )
			bResult	= FALSE;
		else
		{
			LPDWORD ptr	= CAccessoryProperty::GetInstance()->GetProbabilityPtr();
			for( size_t i = 0; i < anProbability.size() && i < _MAX_ENCHANT_LEVEL_ACCESSORY; ++i )
				ptr[i]	= anProbability[i];
		}
	}

	// collector: refine probability, 1 / 1000
	{
		FLTable kTable;
		std::vector< int > anProbability;
		if( kTable.Load( "Probability/CollectingEnchant.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "probability", FLColumn::INT } } ) == false
			|| kTable.ToSeries( "level", "probability", 0, anProbability ) == false )
			bResult	= FALSE;
		else
		{
			std::vector<int>* ptr	= CCollectingProperty::GetInstance()->GetEnchantProbabilityPtr();
			ptr->insert( ptr->end(), anProbability.begin(), anProbability.end() );
		}
	}

	// collector: gathered items, weights out of 1000000000
	if( AddCollectingItems( "Probability/CollectingItem.csv", CCollectingProperty::GetInstance()->GetItemPtr() ) == FALSE )
		bResult	= FALSE;
#ifdef BATTERY_PREMIUM
	if( AddCollectingItems( "Probability/CollectingPremiumItem.csv", CCollectingProperty::GetInstance()->GetPremiumItemPtr() ) == FALSE )
		bResult	= FALSE;
#endif

	// pet: probability of each stat increase (p1 ... p9) by pet level 1 = D ... 5 = S
	{
		FLTable kTable;
		if( kTable.Load( "Probability/PetLevelup.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "p1", FLColumn::INT }, { "p2", FLColumn::INT }, { "p3", FLColumn::INT },
			{ "p4", FLColumn::INT }, { "p5", FLColumn::INT }, { "p6", FLColumn::INT }, { "p7", FLColumn::INT }, { "p8", FLColumn::INT }, { "p9", FLColumn::INT } } ) == false )
			bResult	= FALSE;
		else
		{
			static const char* const COLUMNS[ MAX_PET_AVAIL_LEVEL ] = { "p1", "p2", "p3", "p4", "p5", "p6", "p7", "p8", "p9" };
			CPetProperty* pProperty		= CPetProperty::GetInstance();
			LPDWORD ptr1	= pProperty->GetLevelupAvailLevelProbabilityPtr();
			LPBYTE ptr2		= pProperty->GetLevelupAvailLevelMaxPtr();
			for( const FLRow& kRow : kTable )
			{
				const int nLevel	= kRow.Int( "level" );
				if( nLevel < (int)PL_D || nLevel >= (int)PL_MAX )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Probability/PetLevelup.csv row %d: level %d is not a pet level (1 ... %d) ]" ), (int)kRow.Index() + 1, nLevel, (int)PL_MAX - 1 );
					bResult	= FALSE;
					continue;
				}
				ptr1[nLevel*MAX_PET_AVAIL_LEVEL]	= kRow.Int( COLUMNS[ 0 ] );
				for( BYTE i = 1; i < MAX_PET_AVAIL_LEVEL; i++ )
				{
					ptr1[nLevel*MAX_PET_AVAIL_LEVEL+i]	= kRow.Int( COLUMNS[ i ] );
					if( ptr1[nLevel*MAX_PET_AVAIL_LEVEL+i] > 0 )
						ptr2[nLevel]	= i;
				}
			}
		}
	}

	// pet: lifespan recovery potion, probability (%) of +1, +2 ...; extend so that the sum is 100
	{
		FLTable kTable;
		std::vector< int > anProbability;
		if( kTable.Load( "Probability/PetAddLife.csv", { { "plus", FLColumn::INT, FLColumn::UNIQUE }, { "probability", FLColumn::INT } } ) == false
			|| kTable.ToSeries( "plus", "probability", 1, anProbability ) == false )
			bResult	= FALSE;
		else
		{
			std::vector<WORD>* ptr	= CPetProperty::GetInstance()->GetAddLifeProbabilityPtr();
			for( size_t i = 0; i < anProbability.size(); ++i )
				ptr->push_back( static_cast< WORD >( anProbability[i] ) );
		}
	}

	return bResult;
}
#endif	// __WORLDSERVER

#ifdef __PERF_0226
CPartsItem::CPartsItem()
{
}

CPartsItem::~CPartsItem()
{
	for( int i = 0; i < 3; i++ )
	{
		for( int j = 0; j < MAX_HUMAN_PARTS; j++ )
			m_items[i][j].clear();
	}
}

void	CPartsItem::Init()
{
	for( SpecItemIdItr it = g_xSpecManager->m_SpecItemIdMap.begin(); it != g_xSpecManager->m_SpecItemIdMap.end(); ++it )
	{
		PT_ITEM_SPEC pItemProp = &it->second;
		if( pItemProp && pItemProp->dwParts >= 0 && pItemProp->dwParts < MAX_HUMAN_PARTS )
		{
			int nSex	= pItemProp->dwItemSex;
			if( nSex < 0 )
				nSex	= SEX_SEXLESS;
			m_items[nSex][pItemProp->dwParts].push_back( pItemProp );
		}
	}
}

PT_ITEM_SPEC	CPartsItem::GetItemProp( int nSex, int nParts )
{
	int nIndex	= xRandom( m_items[nSex][nParts].size() );
	return	m_items[nSex][nParts][nIndex];
}

CPartsItem*	CPartsItem::GetInstance( void )
{
	static	CPartsItem	sPartsItem;
	return &sPartsItem;
}
#endif	// __PERF_0226

void CProject::OutputDropItem( void )
{
	CString sLog[100];
	int nCount	= 0;
	int nWrite	= 0;
	for( int i = 0; i < m_nMoverPropSize; i++ )
	{

		if( (++nCount % 10) == 0 )
		{
			FILE* fp = FLStdFileOpen("drop.txt","a");
			if(!(fp) )
			{
				fp = FLStdFileOpen("drop.txt" ,"wt");
				if(!(fp))
					return;
			}
			fprintf(fp,"%s",sLog[nWrite++]);
			fclose(fp);
		}
		CString s;
		MoverProp* pMoverProp	= prj.GetMoverProp( i );
		if( pMoverProp && pMoverProp->dwID > 0 && pMoverProp->dwID < MAX_PROPMOVER && pMoverProp->dwBelligerence != BELLI_PEACEFUL && pMoverProp->dwBelligerence != BELLI_ALLIANCE )
		{
			FLTRACE_LOG( PROGRAM_NAME, _T( "%d" ), i );
			s.Format( "\n%s\t%d", pMoverProp->szName, pMoverProp->m_DropItemGenerator.m_dwMax );
			// dropitem
			{
				int cbDropItem	= pMoverProp->m_DropItemGenerator.GetSize();

				for( int i = 0; i < cbDropItem; i++ )
				{
					DROPITEM* lpDropItem = pMoverProp->m_DropItemGenerator.GetAt( i, FALSE, 0.0f );
					if( lpDropItem )
					{
						if( lpDropItem->dtType == DROPTYPE_NORMAL )
						{
							DWORD dwProbability		= lpDropItem->dwProbability;
							PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( lpDropItem->dwIndex );
							if( lpDropItem->dwLevel != 0 )
							{
								if( pItemProp && (int)pItemProp->dwItemLV > 0 )
								{
									int nValue	= dwProbability / pItemProp->dwItemLV;
									if( nValue < 21 )	nValue	= 21;
									dwProbability	= nValue - 20;
								}
							}
							if( pItemProp )
							{
								CString str;
								str.Format( "\n \t%s\t%f%%\t%d\t%d", pItemProp->szName, (double)dwProbability / (double)30000000, lpDropItem->dwNumber, lpDropItem->dwLevel );
								s	+= str;
							}
						}
						else if( lpDropItem->dtType == DROPTYPE_SEED )
						{
							CString str;
							str.Format(" \tPENYA %d-%d", lpDropItem->dwNumber, lpDropItem->dwNumber2 );
							s	+= str;
						}
					}
				}
				sLog[nWrite]	+= s;
			}
			// dropkind
			{
				int nSize	= pMoverProp->m_DropKindGenerator.GetSize();
				DROPKIND* pDropKind;
				CPtrArray* pItemKindAry;
				for( int i = 0; i < nSize; i++ )
				{
					pDropKind	= pMoverProp->m_DropKindGenerator.GetAt( i );
					pItemKindAry	= prj.GetItemKindAry( pDropKind->dwIK3 );
					int nMinIdx	= -1,	nMaxIdx		= -1;
					for( int j = pDropKind->nMinUniq; j <= pDropKind->nMaxUniq; j++ )
					{
						nMinIdx		= prj.GetMinIdx( pDropKind->dwIK3, j );
						if( nMinIdx != -1 )
							break;
					}
					for( int j = pDropKind->nMaxUniq; j >= pDropKind->nMinUniq; j-- )
					{
						nMaxIdx		= prj.GetMaxIdx( pDropKind->dwIK3, j );
						if( nMaxIdx != -1 )
							break;
					}
					if( nMinIdx < 0 || nMaxIdx < 0 )
						continue;

					for( int a = nMinIdx; a <= nMaxIdx; a++ )
					{
						PT_ITEM_SPEC pItemProp		= (PT_ITEM_SPEC)pItemKindAry->GetAt( a );
						if( !pItemProp )
							continue;

						CString s1;
						s1.Format( "\n \t%s", pItemProp->szName );
						for( int k = 10; k >= 0; k-- )
						{
							DWORD dwPrabability		= (DWORD)( prj.m_adwExpDropLuck[( pItemProp->dwItemLV > 120? 119: pItemProp->dwItemLV-1 )][k] * ( (float)pMoverProp->dwCorrectionValue / 100.0f ) );
							CString s2;
							s2.Format( "\t%d=%f%%", k, (double)dwPrabability / (double)30000000 );
							s1	+= s2;
						}
						sLog[nWrite]	+= s1;
					}
				}
			}
		}
	}

	FILE* fp = FLStdFileOpen("drop.txt","a");
	if(!(fp))
	{
		fp = FLStdFileOpen("drop.txt" ,"wt");
		if(!(fp))
			return;
	}
	fprintf(fp,"%s",sLog[nWrite]);
	fclose(fp);
}

#if defined( __CLIENT )
// Quest and scouting destination texts are catalog entries (Text/<language>/questDestination.csv, patrolDestination.csv).
static const CString& GetCatalogText( const char* szFormat, DWORD dwKey )
{
	static CString strText;
	char szKey[ 64 ];
	_snprintf_s( szKey, _countof( szKey ), _TRUNCATE, szFormat, dwKey );
	std::map< std::string, std::string >::const_iterator it = CScript::m_mapString.find( szKey );
	strText = ( it != CScript::m_mapString.end() ) ? it->second.c_str() : "";
	return strText;
}

const CString& CProject::GetQuestDestination( DWORD dwKey ) const
{
	return GetCatalogText( "QUEST_DESTINATION_ID_%04u", dwKey );
}

const CString& CProject::GetPatrolDestination( DWORD dwKey ) const
{
	return GetCatalogText( "PATROL_DESTINATION_ID_%04u", dwKey );
}
#endif // defined( __CLIENT )
