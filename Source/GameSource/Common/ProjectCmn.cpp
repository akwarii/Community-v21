#include "StdAfx.h"
#include "lang.h"
#include "langman.h"
#include "FLTextCatalog.h"
#include "FLTable.h"

#if !( defined(__DBSERVER) )
	#include "Project.h"
#endif	// __DBSERVER

CString GetLangFileName( int nLang, int nType )
{
	char* file[] =
		{ "Filter", "InvalidName", "Notice", "GuildCombatTEXT_1", "GuildCombatTEXT_2", "GuildCombatTEXT_3", "GuildCombatTEXT_4", "GuildCombatTEXT_5", "GuildCombatTEXT_6"
			,"Letter"	//sun: 10, __RULE_0615

//sun: 11, one-on-one guild battle
			,"GuildCombat1to1_TEXT1", "GuildCombat1to1_TEXT2", "GuildCombat1to1_TEXT3", "GuildCombat1to1_TEXT4", "GuildCombat1to1_TEXT5"

#ifdef __VENDOR_1106
			, "Letter1"
#endif	// __VENDOR_1106
		};

	CString fileName = CString( "Language/" ) + file[nType];

	CString strLanguageFile	= fileName + CLangMan::GetInstance()->GetLangData( nLang )->szFileName;

	// a language without its own file uses the English one (same fallback as the text catalog)
	CResFile kProbe;
	if( kProbe.Open( strLanguageFile, "rb" ) == FALSE )
		return fileName + CLangMan::GetInstance()->GetLangData( LANG_USA )->szFileName;

	kProbe.Close();
	return strLanguageFile;
}

BOOL CProject::LoadJobItem( LPCTSTR lpszFileName )
{
	CScript script;
	if( script.Load( lpszFileName ) == FALSE )
		return FALSE;
	script.GetToken();
	int nJob, nSex, i, j, nItem;
	memset( m_jobItem, 0xff, sizeof( m_jobItem ) );
	while( script.tok != FINISHED )
	{
		if( script.Token == _T( "job" ) )
		{
			nJob = script.GetNumber();
			script.GetToken(); // {
			script.GetToken(); // sex
			j = 0;
			while( script.Token != _T( "}" ) )
			{
				if( script.Token == _T( "sex" ) )
				{
					nSex = script.GetNumber();
					script.GetToken(); // {
					i = 0; nItem = script.GetNumber();
					while( script.Token != _T( "}" ) )
					{
						m_jobItem[ nJob ].adwMale[ i ][ nSex ] = nItem;
						nItem = script.GetNumber();
						i++;
					}
				}
				if( script.Token == _T( "item" ) )
				{
					m_jobItem[ nJob ].beginItem[ j ].dwItemType = script.GetNumber();
					m_jobItem[ nJob ].beginItem[ j ].dwItemId   = script.GetNumber();
					m_jobItem[ nJob ].beginItem[ j ].dwNum      = script.GetNumber();
					j++;
				}
				script.GetToken();
			}
		}
		script.GetToken();
	}
	return TRUE;
}

BOOL CProject::LoadPropMover( LPCTSTR lpszFileName )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, {
		{ "id", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "name", FLColumn::STRING },
		{ "dwAI", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwStr", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSta", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDex", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwInt", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHR", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwER", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwRace", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwBelligerence", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwGender", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwLevel", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFlightLevel", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSize", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwClass", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bIfParts", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nChaotic", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwUseable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActionRadius", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtkMin", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtkMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwAtk1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtk2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtk3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtk4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "fFrame", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "dwOrthograde", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwThrustRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChestRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwHeadRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwArmRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwLegRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAttackSpeed", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReAttackDelay", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAddHp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAddMp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwNaturalArmor", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAbrasion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nHardness", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAdjAtkDelay", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "eElementType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "wElementAtk", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHideLevel", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "fSpeed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "dwShelter", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwFlying", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwJumpIng", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAirJump", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bTaming", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwResisMgic", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nResistElecricity", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nResistFire", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nResistWind", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "nResistWater", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nResistEarth", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "dwCash", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSourceMaterial", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwMaterialAmount", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCohesion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHoldingTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCorrectionValue", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nExpValue", FLColumn::INT64, FLColumn::NOT_REQUIRED }, { "nFxpValue", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nBodyState", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAddAbility", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bKillable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwVirtItem0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwVirtItem1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwVirtItem2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bVirtType0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bVirtType1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bVirtType2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndAtk1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSndAtk2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDie1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDie2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDmg1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSndDmg2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDmg3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndIdle1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndIdle2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dwAreaColor", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "szMarkFileName", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "nMadrigalGiftPoint", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "Failed to read property : Mover", "Flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read property : Mover" ) );
#endif //__CLIENT
		return FALSE;
	}

	std::set<int> checker;

	TCHAR szLastName[256] = { 0 };

	int i = 0;
	int old;
	for( const FLRow& kRow : kTable )
	{
		old = i;
		i = kRow.Symbol( "id" );		// id

		if( i == 0 )
			continue;

		if( i<0 || i>=MAX_PROPMOVER )		// Range check
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "too many mover property or invalid id:%d FILE:%s" ), i, lpszFileName );
			return FALSE;
		}

		if( !checker.insert( i ).second )	// ID duplicate check
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Last read:%s, ID:%d is duplicated. This error also occurs if columns are shifted. FILE:%s" ), szLastName, i, lpszFileName );
			return FALSE;
		}

		MoverProp* pProperty = &m_pPropMover[i];
		pProperty->dwID	= i;

		const std::string strName = kRow.Text( "name" );
		FLStrcpy( szLastName, _countof( szLastName ), strName.c_str() );
		FLStrcpy( pProperty->szName, _countof( pProperty->szName ), strName.c_str() );

#if !defined(__DBSERVER)
		m_mapMVI.insert( std::map<std::string, DWORD>::value_type( pProperty->szName, pProperty->dwID ) );
#endif	// __DBSERVER

		pProperty->dwAI					= kRow.Symbol( "dwAI", NULL_ID );
		pProperty->dwStr				= kRow.Symbol( "dwStr", NULL_ID );
		pProperty->dwSta				= kRow.Symbol( "dwSta", NULL_ID );
		pProperty->dwDex				= kRow.Symbol( "dwDex", NULL_ID );
		pProperty->dwInt				= kRow.Symbol( "dwInt", NULL_ID );
		pProperty->dwHR					= kRow.Symbol( "dwHR", NULL_ID );
		pProperty->dwER					= kRow.Symbol( "dwER", NULL_ID );
		pProperty->dwRace				= kRow.Symbol( "dwRace", NULL_ID );
		pProperty->dwBelligerence		= kRow.Symbol( "dwBelligerence", NULL_ID );
		pProperty->dwGender				= kRow.Symbol( "dwGender", NULL_ID );
		pProperty->dwLevel				= kRow.Symbol( "dwLevel", NULL_ID );
		pProperty->dwFlightLevel		= kRow.Symbol( "dwFlightLevel", NULL_ID );
		pProperty->dwSize				= kRow.Symbol( "dwSize", NULL_ID );
		pProperty->dwClass				= kRow.Symbol( "dwClass", NULL_ID );
		pProperty->bIfParts				= kRow.Symbol( "bIfParts", NULL_ID );

		if( pProperty->bIfParts == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "-1 must not be put in bIfParts. %s Columns may be shifted or the working folder may be wrong" ), pProperty->szName );

		pProperty->nChaotic				= kRow.Symbol( "nChaotic", NULL_ID );
#ifdef __S1108_BACK_END_SYSTEM
		pProperty->dwUseable			= kRow.Symbol( "dwUseable", NULL_ID );
#else // __S1108_BACK_END_SYSTEM
		pProperty->dwDefExtent			= kRow.Symbol( "dwDefExtent", NULL_ID );
#endif // __S1108_BACK_END_SYSTEM
		pProperty->dwActionRadius		= kRow.Symbol( "dwActionRadius", NULL_ID );
		pProperty->dwAtkMin				= kRow.Symbol( "dwAtkMin", NULL_ID );
		pProperty->dwAtkMax				= kRow.Symbol( "dwAtkMax", NULL_ID );
		pProperty->dwAtk1				= kRow.Symbol( "dwAtk1", NULL_ID );
		pProperty->dwAtk2				= kRow.Symbol( "dwAtk2", NULL_ID );
		pProperty->dwAtk3				= kRow.Symbol( "dwAtk3", NULL_ID );
		pProperty->dwAtk4				= kRow.Symbol( "dwAtk4", NULL_ID );
//sun: 9,	//__AI_0509
		pProperty->fFrame	= kRow.Float( "fFrame", -1.0f );	// If -1, no weight effect. Default value is 1.0
		if( abs( -1.0F  - pProperty->fFrame ) < 0.000001F )
			pProperty->fFrame	= 1.0F;
		pProperty->dwOrthograde	= kRow.Symbol( "dwOrthograde", NULL_ID );
		pProperty->dwThrustRate			= kRow.Symbol( "dwThrustRate", NULL_ID );

		pProperty->dwChestRate			= kRow.Symbol( "dwChestRate", NULL_ID );
		pProperty->dwHeadRate			= kRow.Symbol( "dwHeadRate", NULL_ID );
		pProperty->dwArmRate			= kRow.Symbol( "dwArmRate", NULL_ID );
		pProperty->dwLegRate			= kRow.Symbol( "dwLegRate", NULL_ID );

		pProperty->dwAttackSpeed		= kRow.Symbol( "dwAttackSpeed", NULL_ID );
		pProperty->dwReAttackDelay		= kRow.Symbol( "dwReAttackDelay", NULL_ID );
		pProperty->dwAddHp				= kRow.Symbol( "dwAddHp", NULL_ID );
		pProperty->dwAddMp				= kRow.Symbol( "dwAddMp", NULL_ID );
		pProperty->dwNaturalArmor		= kRow.Symbol( "dwNaturalArmor", NULL_ID );
		pProperty->nAbrasion			= kRow.Symbol( "nAbrasion", NULL_ID );
		pProperty->nHardness			= kRow.Symbol( "nHardness", NULL_ID );
		pProperty->dwAdjAtkDelay		= kRow.Symbol( "dwAdjAtkDelay", NULL_ID );

		pProperty->eElementType			= static_cast<SAI79::ePropType>(kRow.Symbol( "eElementType", NULL_ID ));	// Integer type and enum type differ, so type conversion is allowed.
		pProperty->wElementAtk			= static_cast<short>(kRow.Symbol( "wElementAtk", NULL_ID ));				// Integer type and short type differ, so type conversion is allowed.

		pProperty->dwHideLevel			= kRow.Symbol( "dwHideLevel", NULL_ID );
		pProperty->fSpeed				= kRow.Float( "fSpeed", -1.0f );
		if ( pProperty->dwID == OBJECT_INDEX( 12, MI_FEMALE ) || pProperty->dwID == OBJECT_INDEX( 11, MI_MALE ) )
			pProperty->fSpeed = 0.1f;
		pProperty->dwShelter			= kRow.Symbol( "dwShelter", NULL_ID );
		pProperty->dwFlying				= kRow.Symbol( "dwFlying", NULL_ID );
		pProperty->dwJumpIng			= kRow.Symbol( "dwJumpIng", NULL_ID );
		pProperty->dwAirJump			= kRow.Symbol( "dwAirJump", NULL_ID );
		pProperty->bTaming				= kRow.Symbol( "bTaming", NULL_ID );
		pProperty->dwResisMgic			= kRow.Symbol( "dwResisMgic", NULL_ID );

		pProperty->nResistElecricity	= (int)(kRow.Float( "nResistElecricity", -1.0f ) * 100.0f);
		pProperty->nResistFire			= (int)(kRow.Float( "nResistFire", -1.0f ) * 100.0f);
		pProperty->nResistWind			= (int)(kRow.Float( "nResistWind", -1.0f ) * 100.0f);
		pProperty->nResistWater			= (int)(kRow.Float( "nResistWater", -1.0f ) * 100.0f);
		pProperty->nResistEarth			= (int)(kRow.Float( "nResistEarth", -1.0f ) * 100.0f);

		pProperty->dwCash				= kRow.Symbol( "dwCash", NULL_ID );
		pProperty->dwSourceMaterial		= kRow.Symbol( "dwSourceMaterial", NULL_ID );
		pProperty->dwMaterialAmount		= kRow.Symbol( "dwMaterialAmount", NULL_ID );
		pProperty->dwCohesion			= kRow.Symbol( "dwCohesion", NULL_ID );
		pProperty->dwHoldingTime		= kRow.Symbol( "dwHoldingTime", NULL_ID );
		pProperty->dwCorrectionValue	= kRow.Symbol( "dwCorrectionValue", NULL_ID );
		pProperty->nExpValue			= kRow.Int64( "nExpValue", NULL_ID );
		pProperty->nFxpValue			= kRow.Symbol( "nFxpValue", NULL_ID );
		pProperty->nBodyState			= kRow.Symbol( "nBodyState", NULL_ID );
		pProperty->dwAddAbility			= kRow.Symbol( "dwAddAbility", NULL_ID );
		pProperty->bKillable			= kRow.Symbol( "bKillable", NULL_ID );

		pProperty->dwVirtItem[0]		= kRow.Symbol( "dwVirtItem0", NULL_ID );
		pProperty->dwVirtItem[1]		= kRow.Symbol( "dwVirtItem1", NULL_ID );
		pProperty->dwVirtItem[2]		= kRow.Symbol( "dwVirtItem2", NULL_ID );
		pProperty->bVirtType[0]			= kRow.Symbol( "bVirtType0", NULL_ID );
		pProperty->bVirtType[1]			= kRow.Symbol( "bVirtType1", NULL_ID );
		pProperty->bVirtType[2]			= kRow.Symbol( "bVirtType2", NULL_ID );

		pProperty->dwSndAtk1			= kRow.Symbol( "dwSndAtk1", NULL_ID );
		pProperty->dwSndAtk2 			= kRow.Symbol( "dwSndAtk2", NULL_ID );

		pProperty->dwSndDie1 			= kRow.Symbol( "dwSndDie1", NULL_ID );
		pProperty->dwSndDie2 			= kRow.Symbol( "dwSndDie2", NULL_ID );

		pProperty->dwSndDmg1 			= kRow.Symbol( "dwSndDmg1", NULL_ID );
		pProperty->dwSndDmg2 			= kRow.Symbol( "dwSndDmg2", NULL_ID );
		pProperty->dwSndDmg3 			= kRow.Symbol( "dwSndDmg3", NULL_ID );

		pProperty->dwSndIdle1 			= kRow.Symbol( "dwSndIdle1", NULL_ID );
		pProperty->dwSndIdle2 			= kRow.Symbol( "dwSndIdle2", NULL_ID );

		pProperty->dwAreaColor			= kRow.Symbol( "dwAreaColor", NULL_ID );


		FLStrcpy( pProperty->szMarkFileName, _countof( pProperty->szMarkFileName ), kRow.String( "szMarkFileName", "=" ).c_str() );

		pProperty->nMadrigalGiftPoint	= kRow.Symbol( "nMadrigalGiftPoint", NULL_ID );

#ifdef __S1108_BACK_END_SYSTEM
		pProperty->m_fHitPoint_Rate = 1.0f;
		pProperty->m_fAttackPower_Rate = 1.0f;
		pProperty->m_fDefence_Rate = 1.0f;
		pProperty->m_fExp_Rate = 1.0f;
		pProperty->m_fItemDrop_Rate = 1.0f;
		pProperty->m_fPenya_Rate = 1.0f;
		pProperty->m_bRate = FALSE;
#endif // __S1108_BACK_END_SYSTEM
	}

	if( checker.size() > 0 )
		m_nMoverPropSize = *(checker.rbegin()) + 1;

	/*
	#ifdef __INTERNALSERVER
	{
		int nIndex = 20; // MI_AIBATT1
		MoverProp* pProperty = &m_pPropMover[ nIndex ];
		pProperty->dwAI = AII_VER2_TYPE0;
	}
	#endif
	*/



#ifdef __CLIENT
	m_bLoadedMoverProp = TRUE;
#endif // __CLIENT

	return TRUE;
}

BOOL CProject::LoadPropSkill( LPCTSTR lpszFileName, CIndexArray< SkillProp >* apObjProp )
{
	CScript scanner;
	if( scanner.Load( lpszFileName, FALSE ) == FALSE )
	{
	#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "LoadPropSkill", "flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "file open error" ) );
	#endif //__CLIENT
		return FALSE;
	}

	SkillProp prop;
	ZeroMemory( &prop, sizeof(prop) );

	int nVer = scanner.GetNumber();	// version
	while( scanner.tok != FINISHED )
	{
		DWORD dwID = scanner.GetNumber();	// IID_
		if( dwID <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "%s ID:%d last_read(ID:%d name:%s)" ), lpszFileName, dwID, prop.dwID, prop.szName);
			return FALSE;
		}

//#ifdef __CLIENT
		prop.nVer	= nVer;
//#endif	// __CLIENT
		prop.dwID = dwID;
		scanner.GetToken();
		scanner.Token.TrimRight();
		FLStrcpy( prop.szName, _countof( prop.szName ), (LPCSTR)scanner.Token );

 		prop.dwNum_				= scanner.GetNumber();
		prop.dwPackMax_			= scanner.GetNumber();
		prop.dwSkillKind1		= scanner.GetNumber();
		prop.dwSkillKind2		= scanner.GetNumber();
		prop.dwSkillKind3_		= scanner.GetNumber();
		prop.dwSkillJob_			= scanner.GetNumber();
		prop.bPermanence_		= scanner.GetNumber();
		prop.dwUseable_			= scanner.GetNumber();
		prop.dwItemSex_			= scanner.GetNumber();
		prop.dwCost_				= scanner.GetNumber();
		prop.dwEndurance_		= scanner.GetNumber();
		prop.nAbrasion_			= scanner.GetNumber();
		prop.nMaxRepair_			= scanner.GetNumber();
		prop.dwNeedItemHanded			= scanner.GetNumber();
		prop.dwFlag_				= scanner.GetNumber();
		prop.dwParts_			= scanner.GetNumber();
		prop.dwPartsub_			= scanner.GetNumber();
		prop.bPartsFile_			= scanner.GetNumber();
		prop.dwExclusive_		= scanner.GetNumber();
		prop.dwBasePartsIgnore_	= scanner.GetNumber();
		prop.dwItemLV_			= scanner.GetNumber();
		prop.dwSkillRare_			= scanner.GetNumber();
		prop.dwShopAble_			= scanner.GetNumber();
		prop.nSkillLog_				= scanner.GetNumber();
		prop.bCharged_			= scanner.GetNumber();
		prop.bCharged_	= ( prop.bCharged_ != 1? 0: 1 );
		prop.dwNeedItemBulletKind2	= scanner.GetNumber();
		prop.dwNeedItemKind3			= scanner.GetNumber();
		prop.dwAbilityMin		= scanner.GetNumber();
		prop.dwAbilityMax		= scanner.GetNumber();
		prop.eSkillType			= static_cast<SAI79::ePropType>(scanner.GetNumber());
		prop.wItemEatk_			= static_cast<short>(scanner.GetNumber());
		prop.dwParry_			= scanner.GetNumber();
		prop.dwblockRating_		= scanner.GetNumber();
		prop.nAddSkillMin_		= scanner.GetNumber();
		prop.nAddSkillMax_		= scanner.GetNumber();
		prop.dwAtkStyle			= scanner.GetNumber();
		prop.dwWeaponType_		= scanner.GetNumber();
		prop.dwItemAtkOrder1_	= scanner.GetNumber();
		prop.dwItemAtkOrder2_	= scanner.GetNumber();
		prop.dwItemAtkOrder3_	= scanner.GetNumber();
		prop.dwItemAtkOrder4_	= scanner.GetNumber();
		prop.tmContinuousPain	= scanner.GetNumber();
		prop.nShellQuantity_		= scanner.GetNumber();
		prop.dwRecoil_			= scanner.GetNumber();
		prop.dwLoadingTime_		= scanner.GetNumber();
		prop.nAdjHitRate_		= scanner.GetNumber();
		prop.fAttackSpeed_		= scanner.GetFloat();
		prop.dwDmgShift			= scanner.GetNumber();
		prop.dwAttackRange		= scanner.GetNumber();
		prop.nProbability		= scanner.GetNumber();
		prop.dwDestParam[0]		= scanner.GetNumber();
		prop.dwDestParam[1]		= scanner.GetNumber();
		prop.dwDestParam[2]		= scanner.GetNumber();

		prop.nAdjParamVal[0]	= scanner.GetNumber();
		prop.nAdjParamVal[1]	= scanner.GetNumber();
		prop.nAdjParamVal[2]	= scanner.GetNumber();

		prop.dwChgParamVal[0]	= scanner.GetNumber();
		prop.dwChgParamVal[1]	= scanner.GetNumber();
		prop.dwChgParamVal[2]	= scanner.GetNumber();

		prop.nDestData1[0]		= scanner.GetNumber();
		prop.nDestData1[1]		= scanner.GetNumber();
		prop.nDestData1[2]		= scanner.GetNumber();
		prop.dwActiveSkill		= scanner.GetNumber();
		prop.dwActiveSkillLv	= scanner.GetNumber();
		prop.dwActiveSkillRate	= scanner.GetNumber();
		prop.dwReqMp_			= scanner.GetNumber();
		prop.dwReqFp_			= scanner.GetNumber();
		prop.dwReqDisLV			= scanner.GetNumber();
		prop.dwReqSkill1			= scanner.GetNumber();
		prop.dwReqSkillLevel1	= scanner.GetNumber();
		prop.dwReqSkill2			= scanner.GetNumber();
		prop.dwReqSkillLevel2	= scanner.GetNumber();
		prop.dwSkillReadyType_	= scanner.GetNumber();
		prop.dwSkillReady		= scanner.GetNumber();
		prop.dwSkillRange		= scanner.GetNumber();
		prop.dwSfxElemental_		= scanner.GetNumber();
		prop.dwSfxObj			= scanner.GetNumber();
		prop.dwSfxObj2			= scanner.GetNumber();
		prop.dwSfxObj3			= scanner.GetNumber();
		prop.dwSfxObj4			= scanner.GetNumber();
		prop.dwSfxObj5			= scanner.GetNumber();
		prop.dwUseMotion		= scanner.GetNumber();
		prop.dwCircleTime_		= scanner.GetNumber();
		prop.dwSkillTime		= scanner.GetNumber();
		prop.dwExeTarget		= scanner.GetNumber();
		prop.dwUseChance		= scanner.GetNumber();
		prop.dwSpellRegion		= scanner.GetNumber();
		prop.dwSkillSpellType		= scanner.GetNumber();
		prop.dwReferStat1		= scanner.GetNumber();
		prop.dwReferStat2		= scanner.GetNumber();
		prop.dwReferTarget1		= scanner.GetNumber();
		prop.dwReferTarget2		= scanner.GetNumber();
		prop.dwReferValue1		= scanner.GetNumber();
		prop.dwReferValue2		= scanner.GetNumber();
		prop.dwSkillType		= scanner.GetNumber();
		prop.nItemResistElecricity_	= (int)(scanner.GetFloat() * 100.0f);
		prop.nItemResistFire_	    = (int)(scanner.GetFloat() * 100.0f);
		prop.nItemResistWind_	    = (int)(scanner.GetFloat() * 100.0f);
		prop.nItemResistWater_	    = (int)(scanner.GetFloat() * 100.0f);
		prop.nItemResistEarth_	    = (int)(scanner.GetFloat() * 100.0f);
		prop.nEvildoing			= scanner.GetNumber();
		prop.dwExpertLV_		= scanner.GetNumber();
		prop.dwExpertMax		= scanner.GetNumber();
		prop.dwSubDefine		= scanner.GetNumber();
		prop.dwReqPartyPoint	= scanner.GetNumber();
		prop.dwComboStyle		= scanner.GetNumber();
		prop.fFlightSpeed_		= scanner.GetFloat();
		prop.fFlightLRAngle_		= scanner.GetFloat();
		prop.fFlightTBAngle_		= scanner.GetFloat();
		prop.dwFlightLimit_		= scanner.GetNumber();
		prop.dwFFuelReMax_		= scanner.GetNumber();
		prop.dwAFuelReMax_		= scanner.GetNumber();
		prop.dwFuelRe_			= scanner.GetNumber();
		prop.dwLimitLevel1_		= scanner.GetNumber();
		prop.nReflect_			= scanner.GetNumber();
		prop.dwSndAttack1		= scanner.GetNumber();
		prop.dwSndAttack2_		= scanner.GetNumber();

		// szIcon
		scanner.GetToken();
		scanner.GetToken();
	#ifdef __CLIENT
		FLStrncpy( prop.szIcon, _countof( prop.szIcon ), scanner.token, _countof(prop.szIcon)-1 );
		prop.szCommand[sizeof(prop.szIcon)-1] = 0;
	#endif

		scanner.GetToken();

		// dwQuestId
		prop.dwQuestId_	= scanner.GetNumber();

		// szTextFileName
		scanner.GetToken();
		scanner.GetToken();
		FLStrcpy( prop.szTextFileName_, _countof( prop.szTextFileName_ ), scanner.token );
		scanner.GetToken();

		// szCommand
		scanner.GetToken();
	#ifdef __CLIENT
		FLStrncpy( prop.szCommand, _countof( prop.szCommand ), scanner.token, _countof( prop.szCommand )-1 );
		prop.szCommand[ _countof(prop.szCommand)-1 ] = 0;
	#endif // __CLIENT

		prop.byBuffTickType			= static_cast< BYTE >( scanner.GetNumber() );	// Buff type

		prop.dwAdjMonsterGrade		= static_cast<DWORD>( scanner.GetNumber() );	// Applicable monster grade

		prop.dwEquipItemKeepSkill	= static_cast<DWORD>( scanner.GetNumber() );

		prop.bCanUseActionSlot		= static_cast<bool>( scanner.GetNumber() != 0 );


		if( nVer <= __VER )
		{
			m_mapII.insert( std::map<std::string, DWORD>::value_type( prop.szName, prop.dwID ) );
			apObjProp->SetAt( prop.dwID, &prop);
		}

		nVer = scanner.GetNumber();	// version;
	}
	apObjProp->Optimize();
	return TRUE;
}

CString CProject::GetLangScript( CScript& script )
{
	CString string;
	script.GetToken();
	string	= script.Token;
	script.GetToken();	// )
	script.GetToken(); // ;
	if( string.IsEmpty() )
		string = " ";
	return string;
}

// Test hook: with FLYFF_TEXT_DUMP=<file> the loaded string map is written sorted (key<TAB>text) for comparisons.
static void DumpStringMap( CIndexArray< tagColorText >& rColorText )
{
	const char* szFile = getenv( "FLYFF_TEXT_DUMP" );
	if( szFile == NULL || szFile[ 0 ] == '\0' )
		return;

	char szPath[ MAX_PATH ] = { 0, };
	_snprintf_s( szPath, _countof( szPath ), _TRUNCATE, "%s.%s", szFile, PROGRAM_NAME );

	FILE* fp = NULL;
	if( fopen_s( &fp, szPath, "wb" ) != 0 || fp == NULL )
		return;

	for( std::map<std::string, std::string>::const_iterator it = CScript::m_mapString.begin(); it != CScript::m_mapString.end(); ++it )
		fprintf( fp, "%s\t%s\n", it->first.c_str(), it->second.c_str() );

	for( int i = 0; i < rColorText.GetSize(); ++i )
	{
		const tagColorText* pText = rColorText.GetAt( i );
		if( pText != NULL )
			fprintf( fp, "TID#%d\t%08X\t%s\n", i, pText->dwColor, pText->lpszData );
	}
	fclose( fp );
}

bool CProject::LoadStrings()
{
#ifdef __SERVER
	const bool bServer = true;
#else
	const bool bServer = false;
#endif
	std::vector< FLTextCatalog::Entry > vecEntries;
	const std::string strLanguage = FLTextCatalog::LanguageFolder( g_xFlyffConfig->GetMainLanguage() );
	if( FLTextCatalog::Load( strLanguage.c_str(), bServer, vecEntries ) == false || vecEntries.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD TEXT CATALOG. Language:(%s) ]" ), strLanguage.c_str() );
		return false;
	}

	// TID_xxx keys are the numbered client texts with a colour (the numbers come from defineText.h); the others are IDS_xxx strings.
	for( size_t i = 0; i < vecEntries.size(); ++i )
	{
		const FLTextCatalog::Entry& rEntry = vecEntries[ i ];
		if( rEntry.key.compare( 0, 4, "TID_" ) != 0 )
		{
			CScript::AddString( rEntry.key, rEntry.text );
			continue;
		}

		const int nId = CScript::GetDefineNum( rEntry.key.c_str() );
		if( nId < 0 || rEntry.text.empty() == true )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TEXT CATALOG: no text id for (%s) ]" ), rEntry.key.c_str() );
			continue;
		}

		tagColorText colorText;
		m_colorText.SetAt( nId, &colorText );
		tagColorText* pColorText = m_colorText.GetAt( nId );
		pColorText->dwColor = strtoul( rEntry.color.c_str(), NULL, 0 );
		pColorText->lpszData = _strdup( rEntry.text.c_str() );
	}
	m_colorText.Optimize();
	DumpStringMap( m_colorText );

	return true;
}

bool	CProject::LoadDefines()
{
	CScript kScanner;

	const TCHAR* pszPreLoadFileName	= _T( "PreLoadDefine.txt" );
	if( kScanner.Load( pszPreLoadFileName, FALSE ) == FALSE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD DEFINE LIST. FileName:(%s) ]" ), pszPreLoadFileName );
		return false;
	}

	DWORD dwLine	= 0;

	kScanner.GetToken();	// COMMON, SERVER, CLIENT

	while( kScanner.tok != FINISHED )
	{
		++dwLine;

		TCHAR szCategory[ 32 ] = { 0, };
		FLStrcpy( szCategory, _countof( szCategory ), kScanner.Token );

		kScanner.GetToken();	// FILE NAME
		TCHAR szDefineFileName[ _MAX_PATH + _MAX_FNAME ] = { 0, };
		FLStrcpy( szDefineFileName, _countof( szDefineFileName ), kScanner.Token );

#ifdef __SERVER
		if( _tcscmp( szCategory, _T( "CLIENT" ) ) != 0 )
#else	// !__SERVER
		if( _tcscmp( szCategory, _T( "SERVER" ) ) != 0 )
#endif // __SERVER
		{
			CScript kScript;
			if( kScript.Load( szDefineFileName ) == FALSE )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD DEFINE FILE. FileName:(%s), Line:(%d), DefineFile:(%s) ]" )
					, pszPreLoadFileName, dwLine, szDefineFileName );
				return false;
			}

			kScript.PreScan();
		}

		kScanner.GetToken();	// COMMON, SERVER, CLIENT
	}

	return ( dwLine > 0 ) ? true : false;

// 	const char* pszCDefines[] =
// 		"define.h",
// 		"defineNeuz.h",
// 		"defineQuest.h",
// 		"defineJob.h",
// 		"defineItem.h",
// 		"defineWorld.h",
// 		"defineItemkind.h",
// 		"lang.h",
// 		"defineObj.h",
// 		"defineAttribute.h",
// 		"defineSkill.h",
// 		"defineText.h",
// 		"defineSound.h",
// 		"resdata.h",
// 		"WndStyle.h",
// 		"definelordskill.h"	//sun: 12, lord
// 		, "defineHonor.h"	//sun: 13, master
//
// #ifdef __IMPROVE_MAP_SYSTEM
// 		, "ContinentDef.h"
// 		, "defineMapComboBoxData.h"
// #endif // __IMPROVE_MAP_SYSTEM
//
// 		, "defineEventArena.h"
// 		, "defineItemGrade.h"
// 		, "defineItemType.h"
//
// 		CScript kScript;

	// TODO txt defines
	/*
	const char* pszTxtDefines[] =
	{
	};

	for( int i = 0; i < _countof( pszTxtDefines ); ++i )
	{
		CScript kScript;
		if( kScript.LoadTxtDefines( pszTxtDefines[i] ) == FALSE )
		{
		}
	}
	*/
}

bool CProject::LoadPreFiles()
{
	const bool bRet = ( LoadDefines()
						&& LoadStrings()
						&& CLangMan::GetInstance()->Load( "Language/propLang.txt" ) );

	return bRet;
}


//sun: 10, __RULE_0615
BOOL CProject::LoadInvalidName( void )
{
	CScanner s;
	TCHAR szName[64] = { 0, };

	CString strFilter;
	strFilter	= GetLangFileName( g_xFlyffConfig->GetMainLanguage(), FILE_INVALID );

	if( s.Load( strFilter ) )
	{
		s.GetToken();
		while( s.tok != FINISHED )
		{
			FLStrcpy( szName, _countof( szName ), s.Token );
			FLStrLowercase( szName, _countof( szName ) );

			m_sInvalidNames.insert( (LPCSTR)szName );
			s.GetToken();
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CProject::IsInvalidName( LPCSTR szName )
{
	TCHAR pszName[ 64 ] = { 0, };
	FLStrcpy( pszName, _countof( pszName ), szName );
	FLStrLowercase( pszName, _countof( pszName ) );
	CString str = pszName;
	for(std::set<std::string>::iterator i = m_sInvalidNames.begin(); i != m_sInvalidNames.end(); ++i )
	{
		std::string strstr = *i;

		if( str.Find( (*i).c_str(), 0 ) != -1 )
			return TRUE;
	}
	return FALSE;
}

#ifdef __VENDOR_1106
BOOL	CProject::LoadAllowedLetter( BOOL bVendor )
#else	// __VENDOR_1106
BOOL	CProject::LoadAllowedLetter( void )
#endif	// __VENDOR_1106
{
	CScanner s;
	CString strFile;

#ifdef __VENDOR_1106
	std::set<char>*	ptr	= NULL;
	if( bVendor )
	{
		ptr		= &m_sAllowedLetter2;
		strFile		= GetLangFileName( g_xFlyffConfig->GetMainLanguage(), FILE_ALLOWED_LETTER2 );
	}
	else
	{
		ptr		= &m_sAllowedLetter;
		strFile		= GetLangFileName( g_xFlyffConfig->GetMainLanguage(), FILE_ALLOWED_LETTER );
	}
#else	// __VENDOR_1106
	strFile		= GetLangFileName( g_xFlyffConfig->GetMainLanguage(), FILE_ALLOWED_LETTER );
	set<char>*	ptr		= &m_sAllowedLetter;
#endif	// __VENDOR_1106
	if( s.Load( strFile ) )
	{
		s.GetToken();
		while( s.tok != FINISHED )
		{
			if( s.Token.GetLength() )
				ptr->insert( s.Token.GetAt( 0 ) );
			s.GetToken();
		}
		return TRUE;
	}
	return FALSE;
}

BOOL	CProject::IsAllowedLetter( LPCSTR szName, BOOL bVendor )
{
#ifdef __VENDOR_1106
	std::set<char>* ptr		= NULL;
	if( bVendor )
		ptr		= &m_sAllowedLetter2;
	else
		ptr		= &m_sAllowedLetter;
#else	// __VENDOR_1106
	std::set<char>* ptr		= &m_sAllowedLetter;
#endif	// __VENDOR_1106

	if( !ptr->size() )	// Ignore if there is no rule
		return TRUE;

	int nLen	= lstrlen( szName );
	for( int i = 0; i < nLen; i++ )
	{
		char chLetter	= szName[i];
		std::set<char>::iterator it	= ptr->find( chLetter );
		if( it == ptr->end() )
		{
#ifndef __VENDOR_1106
			if( bVendor && ( chLetter == ' ' || chLetter == '+' ) )
				continue;
#endif	// __VENDOR_1106
			return FALSE;
		}
	}
	return TRUE;
}

void	CProject::Formalize( LPSTR szName, size_t cchName )
{
	int nLen	= lstrlen( szName );
	if( nLen == 0 )
		return;

	DWORD dwLanguage	= g_xFlyffConfig->GetMainLanguage();
	switch( dwLanguage )
	{
		case LANG_GER:
		case LANG_FRE:
			{
				FLStrLowercase( szName, cchName );	// Convert to lowercase
				char szBuffer[2];
				szBuffer[0]	= szName[0];
				szBuffer[1]	= '\0';
				FLStrUppercase( szBuffer, _countof( szBuffer ) );
				szName[0]	= szBuffer[0];
				break;
			}
		default:
			{
				break;
			}
	}
}
