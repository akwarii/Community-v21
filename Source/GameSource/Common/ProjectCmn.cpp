#include "StdAfx.h"
#include "defineLanguage.h"
#include "langman.h"
#include "FLTextCatalog.h"
#include "FLTable.h"
#include "FLToml.h"

#if !( defined(__DBSERVER) )
	#include "Project.h"
#endif	// __DBSERVER

CString GetLangFileName( int nLang, int nType )
{
	// the order of the FILE_ enum (ProjectCmn.h); the notice and the guild combat board texts are in no package (MISSING_ASSETS.md)
	static const char* const file[] =
		{ "ChatFilter", "ForbiddenNames", "Notice", "GuildCombatTEXT_1", "GuildCombatTEXT_2", "GuildCombatTEXT_3", "GuildCombatTEXT_5", "GuildCombatTEXT_6",
		  "GuildCombat1to1_TEXT1", "GuildCombat1to1_TEXT2", "GuildCombat1to1_TEXT3", "GuildCombat1to1_TEXT4", "GuildCombat1to1_TEXT5" };

	// Text/<language>/<name>.txt; a language without its own file uses the English one (same fallback as the text catalog)
	const CString strName	= CString( "/" ) + file[nType] + ".txt";
	CString strLanguageFile	= CString( "Text/" ) + FLTextCatalog::LanguageFolder( nLang ).c_str() + strName;

	CResFile kProbe;
	if( kProbe.Open( strLanguageFile, "rb" ) == FALSE )
		return CString( "Text/" ) + FLTextCatalog::LanguageFolder( LANG_USA ).c_str() + strName;

	kProbe.Close();
	return strLanguageFile;
}

BOOL CProject::LoadJobItem()
{
	memset( m_jobItem, 0xff, sizeof( m_jobItem ) );

	// equipment: the rows of one job and sex give the slots in order
	FLTable kEquip;
	if( kEquip.Load( "Character/StartEquipment.csv", { { "job", FLColumn::SYMBOL, FLColumn::REQUIRED, "JOB_" }, { "sex", FLColumn::SYMBOL, FLColumn::REQUIRED, "SEX_" },
		{ "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" } } ) == false )
		return FALSE;
	int anSlot[ MAX_JOBITEM ][ 2 ]	= { { 0 } };
	for( const FLRow& kRow : kEquip )
	{
		const int nJob	= kRow.Symbol( "job" );
		const int nSex	= kRow.Symbol( "sex" );
		if( nJob < 0 || nJob >= MAX_JOBITEM || nSex < 0 || nSex > 1 || anSlot[ nJob ][ nSex ] >= MAX_BEGINEQUIP )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Character/StartEquipment.csv row %d: job %d sex %d is outside the table or has more than %d items ]" ), (int)kRow.Index() + 1, nJob, nSex, MAX_BEGINEQUIP );
			return FALSE;
		}
		m_jobItem[ nJob ].adwMale[ anSlot[ nJob ][ nSex ]++ ][ nSex ]	= kRow.Symbol( "item" );
	}

	FLTable kItems;
	if( kItems.Load( "Character/StartItems.csv", { { "job", FLColumn::SYMBOL, FLColumn::REQUIRED, "JOB_" }, { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "ITYPE_" },
		{ "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "num", FLColumn::INT } } ) == false )
		return FALSE;
	int anItem[ MAX_JOBITEM ]	= { 0 };
	for( const FLRow& kRow : kItems )
	{
		const int nJob	= kRow.Symbol( "job" );
		if( nJob < 0 || nJob >= MAX_JOBITEM || anItem[ nJob ] >= MAX_BEGINITEM )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Character/StartItems.csv row %d: job %d is outside the table or has more than %d items ]" ), (int)kRow.Index() + 1, nJob, MAX_BEGINITEM );
			return FALSE;
		}
		BEGINITEM& rItem	= m_jobItem[ nJob ].beginItem[ anItem[ nJob ]++ ];
		rItem.dwItemType	= kRow.Symbol( "type" );
		rItem.dwItemId		= kRow.Symbol( "item" );
		rItem.dwNum			= kRow.Int( "num" );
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
		{ "bKillable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSndAtk1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSndAtk2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDie1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDie2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDmg1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSndDmg2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndDmg3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndIdle1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndIdle2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dwAreaColor", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "szMarkFileName", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "nMadrigalGiftPoint", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "flags", FLColumn::SYMBOLS, FLColumn::NOT_REQUIRED, "MPF_" } } ) == false )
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

		pProperty->dwFlags	= 0;
		for( int nFlag : kRow.Symbols( "flags" ) )
			pProperty->dwFlags	|= static_cast< DWORD >( nFlag );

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




#ifdef __CLIENT
	m_bLoadedMoverProp = TRUE;
#endif // __CLIENT

	return TRUE;
}

BOOL CProject::LoadPropSkill( LPCTSTR lpszFileName, CIndexArray< SkillProp >* apObjProp )
{
	FLTable kTable;
	if( kTable.Load( lpszFileName, {
		{ "version", FLColumn::INT }, { "id", FLColumn::SYMBOL }, { "name", FLColumn::STRING }, { "dwNum_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwPackMax_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillKind1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillKind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillKind3_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSkillJob_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bPermanence_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwUseable_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemSex_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwCost_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwEndurance_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAbrasion_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nMaxRepair_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwNeedItemHanded", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFlag_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwParts_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwPartsub_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bPartsFile_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExclusive_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwBasePartsIgnore_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemLV_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSkillRare_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwShopAble_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nSkillLog_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bCharged_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwNeedItemBulletKind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwNeedItemKind3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMin", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "eSkillType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "wItemEatk_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwParry_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwblockRating_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAddSkillMin_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAddSkillMax_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtkStyle", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwWeaponType_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwItemAtkOrder1_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder2_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder3_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder4_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "tmContinuousPain", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nShellQuantity_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwRecoil_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwLoadingTime_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAdjHitRate_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "fAttackSpeed_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "dwDmgShift", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAttackRange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nProbability", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAdjParamVal0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwChgParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData10", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData11", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nDestData12", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillLv", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReqMp_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqFp_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqDisLV", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqSkill1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReqSkillLevel1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqSkill2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqSkillLevel2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillReadyType_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSkillReady", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillRange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxElemental_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSfxObj2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwUseMotion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCircleTime_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExeTarget", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwUseChance", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSpellRegion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillSpellType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferStat1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReferStat2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferTarget1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferTarget2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferValue1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReferValue2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nItemResistElecricity_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistFire_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "nItemResistWind_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistWater_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistEarth_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nEvildoing", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwExpertLV_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExpertMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSubDefine", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqPartyPoint", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwComboStyle", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "fFlightSpeed_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "fFlightLRAngle_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "fFlightTBAngle_", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "dwFlightLimit_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFFuelReMax_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAFuelReMax_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFuelRe_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwLimitLevel1_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nReflect_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndAttack1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndAttack2_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "szIcon", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dwQuestId_", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "szTextFileName", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "szCommand", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "byBuffTickType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAdjMonsterGrade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwEquipItemKeepSkill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bCanUseActionSlot", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
	#ifdef __CLIENT
		MessageBox( g_Neuz.GetSafeHwnd(), "LoadPropSkill", "flyff", MB_OK );
		FLERROR_LOG( PROGRAM_NAME, _T( "file open error" ) );
	#endif //__CLIENT
		return FALSE;
	}

	SkillProp prop;
	ZeroMemory( &prop, sizeof(prop) );

	for( const FLRow& kRow : kTable )
	{
		const int nVer = kRow.Int( "version" );	// version
		DWORD dwID = kRow.Symbol( "id" );	// IID_
		if( dwID <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "%s ID:%d last_read(ID:%d name:%s)" ), lpszFileName, dwID, prop.dwID, prop.szName);
			return FALSE;
		}

		prop.nVer	= nVer;
		prop.dwID = dwID;
		CString strName	= kRow.Text( "name" ).c_str();
		strName.TrimRight();
		FLStrcpy( prop.szName, _countof( prop.szName ), (LPCSTR)strName );

 		prop.dwNum_				= kRow.Symbol( "dwNum_", NULL_ID );
		prop.dwPackMax_			= kRow.Symbol( "dwPackMax_", NULL_ID );
		prop.dwSkillKind1		= kRow.Symbol( "dwSkillKind1", NULL_ID );
		prop.dwSkillKind2		= kRow.Symbol( "dwSkillKind2", NULL_ID );
		prop.dwSkillKind3_		= kRow.Symbol( "dwSkillKind3_", NULL_ID );
		prop.dwSkillJob_			= kRow.Symbol( "dwSkillJob_", NULL_ID );
		prop.bPermanence_		= kRow.Symbol( "bPermanence_", NULL_ID );
		prop.dwUseable_			= kRow.Symbol( "dwUseable_", NULL_ID );
		prop.dwItemSex_			= kRow.Symbol( "dwItemSex_", NULL_ID );
		prop.dwCost_				= kRow.Symbol( "dwCost_", NULL_ID );
		prop.dwEndurance_		= kRow.Symbol( "dwEndurance_", NULL_ID );
		prop.nAbrasion_			= kRow.Symbol( "nAbrasion_", NULL_ID );
		prop.nMaxRepair_			= kRow.Symbol( "nMaxRepair_", NULL_ID );
		prop.dwNeedItemHanded			= kRow.Symbol( "dwNeedItemHanded", NULL_ID );
		prop.dwFlag_				= kRow.Symbol( "dwFlag_", NULL_ID );
		prop.dwParts_			= kRow.Symbol( "dwParts_", NULL_ID );
		prop.dwPartsub_			= kRow.Symbol( "dwPartsub_", NULL_ID );
		prop.bPartsFile_			= kRow.Symbol( "bPartsFile_", NULL_ID );
		prop.dwExclusive_		= kRow.Symbol( "dwExclusive_", NULL_ID );
		prop.dwBasePartsIgnore_	= kRow.Symbol( "dwBasePartsIgnore_", NULL_ID );
		prop.dwItemLV_			= kRow.Symbol( "dwItemLV_", NULL_ID );
		prop.dwSkillRare_			= kRow.Symbol( "dwSkillRare_", NULL_ID );
		prop.dwShopAble_			= kRow.Symbol( "dwShopAble_", NULL_ID );
		prop.nSkillLog_				= kRow.Symbol( "nSkillLog_", NULL_ID );
		prop.bCharged_			= kRow.Symbol( "bCharged_", NULL_ID );
		prop.bCharged_	= ( prop.bCharged_ != 1? 0: 1 );
		prop.dwNeedItemBulletKind2	= kRow.Symbol( "dwNeedItemBulletKind2", NULL_ID );
		prop.dwNeedItemKind3			= kRow.Symbol( "dwNeedItemKind3", NULL_ID );
		prop.dwAbilityMin		= kRow.Symbol( "dwAbilityMin", NULL_ID );
		prop.dwAbilityMax		= kRow.Symbol( "dwAbilityMax", NULL_ID );
		prop.eSkillType			= static_cast<SAI79::ePropType>(kRow.Symbol( "eSkillType", NULL_ID ));
		prop.wItemEatk_			= static_cast<short>(kRow.Symbol( "wItemEatk_", NULL_ID ));
		prop.dwParry_			= kRow.Symbol( "dwParry_", NULL_ID );
		prop.dwblockRating_		= kRow.Symbol( "dwblockRating_", NULL_ID );
		prop.nAddSkillMin_		= kRow.Symbol( "nAddSkillMin_", NULL_ID );
		prop.nAddSkillMax_		= kRow.Symbol( "nAddSkillMax_", NULL_ID );
		prop.dwAtkStyle			= kRow.Symbol( "dwAtkStyle", NULL_ID );
		prop.dwWeaponType_		= kRow.Symbol( "dwWeaponType_", NULL_ID );
		prop.dwItemAtkOrder1_	= kRow.Symbol( "dwItemAtkOrder1_", NULL_ID );
		prop.dwItemAtkOrder2_	= kRow.Symbol( "dwItemAtkOrder2_", NULL_ID );
		prop.dwItemAtkOrder3_	= kRow.Symbol( "dwItemAtkOrder3_", NULL_ID );
		prop.dwItemAtkOrder4_	= kRow.Symbol( "dwItemAtkOrder4_", NULL_ID );
		prop.tmContinuousPain	= kRow.Symbol( "tmContinuousPain", NULL_ID );
		prop.nShellQuantity_		= kRow.Symbol( "nShellQuantity_", NULL_ID );
		prop.dwRecoil_			= kRow.Symbol( "dwRecoil_", NULL_ID );
		prop.dwLoadingTime_		= kRow.Symbol( "dwLoadingTime_", NULL_ID );
		prop.nAdjHitRate_		= kRow.Symbol( "nAdjHitRate_", NULL_ID );
		prop.fAttackSpeed_		= kRow.Float( "fAttackSpeed_", -1.0f );
		prop.dwDmgShift			= kRow.Symbol( "dwDmgShift", NULL_ID );
		prop.dwAttackRange		= kRow.Symbol( "dwAttackRange", NULL_ID );
		prop.nProbability		= kRow.Symbol( "nProbability", NULL_ID );
		prop.dwDestParam[0]		= kRow.Symbol( "dwDestParam0", NULL_ID );
		prop.dwDestParam[1]		= kRow.Symbol( "dwDestParam1", NULL_ID );
		prop.dwDestParam[2]		= kRow.Symbol( "dwDestParam2", NULL_ID );
		prop.nAdjParamVal[0]	= kRow.Symbol( "nAdjParamVal0", NULL_ID );
		prop.nAdjParamVal[1]	= kRow.Symbol( "nAdjParamVal1", NULL_ID );
		prop.nAdjParamVal[2]	= kRow.Symbol( "nAdjParamVal2", NULL_ID );
		prop.dwChgParamVal[0]	= kRow.Symbol( "dwChgParamVal0", NULL_ID );
		prop.dwChgParamVal[1]	= kRow.Symbol( "dwChgParamVal1", NULL_ID );
		prop.dwChgParamVal[2]	= kRow.Symbol( "dwChgParamVal2", NULL_ID );
		prop.nDestData1[0]		= kRow.Symbol( "nDestData10", NULL_ID );
		prop.nDestData1[1]		= kRow.Symbol( "nDestData11", NULL_ID );
		prop.nDestData1[2]		= kRow.Symbol( "nDestData12", NULL_ID );
		prop.dwActiveSkill		= kRow.Symbol( "dwActiveSkill", NULL_ID );
		prop.dwActiveSkillLv	= kRow.Symbol( "dwActiveSkillLv", NULL_ID );
		prop.dwActiveSkillRate	= kRow.Symbol( "dwActiveSkillRate", NULL_ID );
		prop.dwReqMp_			= kRow.Symbol( "dwReqMp_", NULL_ID );
		prop.dwReqFp_			= kRow.Symbol( "dwReqFp_", NULL_ID );
		prop.dwReqDisLV			= kRow.Symbol( "dwReqDisLV", NULL_ID );
		prop.dwReqSkill1			= kRow.Symbol( "dwReqSkill1", NULL_ID );
		prop.dwReqSkillLevel1	= kRow.Symbol( "dwReqSkillLevel1", NULL_ID );
		prop.dwReqSkill2			= kRow.Symbol( "dwReqSkill2", NULL_ID );
		prop.dwReqSkillLevel2	= kRow.Symbol( "dwReqSkillLevel2", NULL_ID );
		prop.dwSkillReadyType_	= kRow.Symbol( "dwSkillReadyType_", NULL_ID );
		prop.dwSkillReady		= kRow.Symbol( "dwSkillReady", NULL_ID );
		prop.dwSkillRange		= kRow.Symbol( "dwSkillRange", NULL_ID );
		prop.dwSfxElemental_		= kRow.Symbol( "dwSfxElemental_", NULL_ID );
		prop.dwSfxObj			= kRow.Symbol( "dwSfxObj", NULL_ID );
		prop.dwSfxObj2			= kRow.Symbol( "dwSfxObj2", NULL_ID );
		prop.dwSfxObj3			= kRow.Symbol( "dwSfxObj3", NULL_ID );
		prop.dwSfxObj4			= kRow.Symbol( "dwSfxObj4", NULL_ID );
		prop.dwSfxObj5			= kRow.Symbol( "dwSfxObj5", NULL_ID );
		prop.dwUseMotion		= kRow.Symbol( "dwUseMotion", NULL_ID );
		prop.dwCircleTime_		= kRow.Symbol( "dwCircleTime_", NULL_ID );
		prop.dwSkillTime		= kRow.Symbol( "dwSkillTime", NULL_ID );
		prop.dwExeTarget		= kRow.Symbol( "dwExeTarget", NULL_ID );
		prop.dwUseChance		= kRow.Symbol( "dwUseChance", NULL_ID );
		prop.dwSpellRegion		= kRow.Symbol( "dwSpellRegion", NULL_ID );
		prop.dwSkillSpellType		= kRow.Symbol( "dwSkillSpellType", NULL_ID );
		prop.dwReferStat1		= kRow.Symbol( "dwReferStat1", NULL_ID );
		prop.dwReferStat2		= kRow.Symbol( "dwReferStat2", NULL_ID );
		prop.dwReferTarget1		= kRow.Symbol( "dwReferTarget1", NULL_ID );
		prop.dwReferTarget2		= kRow.Symbol( "dwReferTarget2", NULL_ID );
		prop.dwReferValue1		= kRow.Symbol( "dwReferValue1", NULL_ID );
		prop.dwReferValue2		= kRow.Symbol( "dwReferValue2", NULL_ID );
		prop.dwSkillType		= kRow.Symbol( "dwSkillType", NULL_ID );
		prop.nItemResistElecricity_	= (int)(kRow.Float( "nItemResistElecricity_", -1.0f ) * 100.0f);
		prop.nItemResistFire_	    = (int)(kRow.Float( "nItemResistFire_", -1.0f ) * 100.0f);
		prop.nItemResistWind_	    = (int)(kRow.Float( "nItemResistWind_", -1.0f ) * 100.0f);
		prop.nItemResistWater_	    = (int)(kRow.Float( "nItemResistWater_", -1.0f ) * 100.0f);
		prop.nItemResistEarth_	    = (int)(kRow.Float( "nItemResistEarth_", -1.0f ) * 100.0f);
		prop.nEvildoing			= kRow.Symbol( "nEvildoing", NULL_ID );
		prop.dwExpertLV_		= kRow.Symbol( "dwExpertLV_", NULL_ID );
		prop.dwExpertMax		= kRow.Symbol( "dwExpertMax", NULL_ID );
		prop.dwSubDefine		= kRow.Symbol( "dwSubDefine", NULL_ID );
		prop.dwReqPartyPoint	= kRow.Symbol( "dwReqPartyPoint", NULL_ID );
		prop.dwComboStyle		= kRow.Symbol( "dwComboStyle", NULL_ID );
		prop.fFlightSpeed_		= kRow.Float( "fFlightSpeed_", -1.0f );
		prop.fFlightLRAngle_		= kRow.Float( "fFlightLRAngle_", -1.0f );
		prop.fFlightTBAngle_		= kRow.Float( "fFlightTBAngle_", -1.0f );
		prop.dwFlightLimit_		= kRow.Symbol( "dwFlightLimit_", NULL_ID );
		prop.dwFFuelReMax_		= kRow.Symbol( "dwFFuelReMax_", NULL_ID );
		prop.dwAFuelReMax_		= kRow.Symbol( "dwAFuelReMax_", NULL_ID );
		prop.dwFuelRe_			= kRow.Symbol( "dwFuelRe_", NULL_ID );
		prop.dwLimitLevel1_		= kRow.Symbol( "dwLimitLevel1_", NULL_ID );
		prop.nReflect_			= kRow.Symbol( "nReflect_", NULL_ID );
		prop.dwSndAttack1		= kRow.Symbol( "dwSndAttack1", NULL_ID );
		prop.dwSndAttack2_		= kRow.Symbol( "dwSndAttack2_", NULL_ID );
		// szIcon
	#ifdef __CLIENT
		FLStrncpy( prop.szIcon, _countof( prop.szIcon ), kRow.String( "szIcon" ).c_str(), _countof(prop.szIcon)-1 );
		prop.szCommand[sizeof(prop.szIcon)-1] = 0;
	#endif
		// dwQuestId
		prop.dwQuestId_	= kRow.Symbol( "dwQuestId_", NULL_ID );
		// szTextFileName
		FLStrcpy( prop.szTextFileName_, _countof( prop.szTextFileName_ ), kRow.String( "szTextFileName" ).c_str() );
		// szCommand
	#ifdef __CLIENT
		FLStrncpy( prop.szCommand, _countof( prop.szCommand ), kRow.Text( "szCommand" ).c_str(), _countof( prop.szCommand )-1 );
		prop.szCommand[ _countof(prop.szCommand)-1 ] = 0;
	#endif // __CLIENT
		prop.byBuffTickType			= static_cast< BYTE >( kRow.Symbol( "byBuffTickType", NULL_ID ) );	// Buff type
		prop.dwAdjMonsterGrade		= static_cast<DWORD>( kRow.Symbol( "dwAdjMonsterGrade", NULL_ID ) );	// Applicable monster grade
		prop.dwEquipItemKeepSkill	= static_cast<DWORD>( kRow.Symbol( "dwEquipItemKeepSkill", NULL_ID ) );
		prop.bCanUseActionSlot		= static_cast<bool>( kRow.Symbol( "bCanUseActionSlot", NULL_ID ) != 0 );
		if( nVer <= __VER )
		{
			m_mapII.insert( std::map<std::string, DWORD>::value_type( prop.szName, prop.dwID ) );
			apObjProp->SetAt( prop.dwID, &prop);
		}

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
		pColorText->dwColor = rEntry.color.empty() ? 0xffffffff : strtoul( rEntry.color.c_str(), NULL, 0 );		// no colour: white
		pColorText->lpszData = _strdup( rEntry.text.c_str() );
	}
	m_colorText.Optimize();
	DumpStringMap( m_colorText );

	return true;
}

bool	CProject::LoadDefines()
{
	const TCHAR* pszPreLoadFileName	= _T( "Define/DefineList.csv" );	// the headers it names are in Define/ too
	FLTable kTable;
	if( kTable.Load( pszPreLoadFileName, { { "scope", FLColumn::STRING }, { "file", FLColumn::STRING } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD DEFINE LIST. FileName:(%s) ]" ), pszPreLoadFileName );
		return false;
	}

	DWORD dwLine	= 0;
	for( const FLRow& kRow : kTable )
	{
		++dwLine;

		const std::string strScope = kRow.String( "scope" );
		if( strScope != "common" && strScope != "server" && strScope != "client" )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %u: scope must be common, server or client, not (%s) ]" ), pszPreLoadFileName, dwLine, strScope.c_str() );
			return false;
		}
		TCHAR szDefineFileName[ _MAX_PATH + _MAX_FNAME ] = { 0, };
		FLSPrintf( szDefineFileName, _countof( szDefineFileName ), _T( "Define/%s" ), kRow.String( "file" ).c_str() );

#ifdef __SERVER
		if( strScope != "client" )
#else	// !__SERVER
		if( strScope != "server" )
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
						&& CLangMan::GetInstance()->Load( "Text/Languages.toml" ) );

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

// Characters allowed in names (player, guild, party, title) and, with __VENDOR_1106, in private shop titles:
// Text/<language>/Letters.toml, keys `name` and `shop_title` (UTF-8, converted to the code page of the language).
// A language without its own file uses the English one; a missing key means no rule (every character is allowed).
#ifdef __VENDOR_1106
BOOL	CProject::LoadAllowedLetter( BOOL bVendor )
#else	// __VENDOR_1106
BOOL	CProject::LoadAllowedLetter( void )
#endif	// __VENDOR_1106
{
#ifdef __VENDOR_1106
	std::set<char>*	ptr		= bVendor ? &m_sAllowedLetter2 : &m_sAllowedLetter;
	const char*		szKey	= bVendor ? "shop_title" : "name";
#else	// __VENDOR_1106
	std::set<char>*	ptr		= &m_sAllowedLetter;
	const char*		szKey	= "name";
#endif	// __VENDOR_1106

	CString strFile;
	for( int nLang : { g_xFlyffConfig->GetMainLanguage(), static_cast< int >( LANG_USA ) } )
	{
		strFile		= CString( _T( "Text/" ) ) + FLTextCatalog::LanguageFolder( nLang ).c_str() + _T( "/Letters.toml" );
		CResFile kProbe;
		if( kProbe.Open( strFile, "rb" ) )
		{
			kProbe.Close();
			break;
		}
	}

	FLToml kToml;
	if( kToml.Load( strFile ) == false )
		return FALSE;
	const std::string strLetters	= FLTextCatalog::ToCodePage( kToml.String( szKey ) );
	for( size_t i = 0; i < strLetters.size(); ++i )
		ptr->insert( strLetters[ i ] );
	FLINFO_LOG( PROGRAM_NAME, _T( "[ ALLOWED LETTERS: (%s) %s: %d characters ]" ), strFile.GetString(), szKey, static_cast< int >( ptr->size() ) );
	return kToml.Ok() ? TRUE : FALSE;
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

FLBuffGroups& FLBuffGroups::GetInstance()
{
	static FLBuffGroups kInstance;
	return kInstance;
}

BOOL FLBuffGroups::Load( const char* szFile )
{
	m_mapGroup.clear();
	m_setExpIcon.clear();

	FLTable kTable;
	if( kTable.Load( szFile, { { "item", FLColumn::SYMBOL, FLColumn::UNIQUE, "II_" }, { "group", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" },
		{ "exp_icon", FLColumn::BOOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD %s: no buff groups ]" ), szFile );
		return FALSE;
	}

	std::map< DWORD, DWORD > mapGroup;
	std::set< DWORD > setItems, setExpIcon;
	for( const FLRow& kRow : kTable )
	{
		const DWORD dwItem	= static_cast< DWORD >( kRow.Symbol( "item" ) );
		setItems.insert( dwItem );
		if( kRow.IsSet( "group" ) )
			mapGroup[ dwItem ]	= static_cast< DWORD >( kRow.Symbol( "group" ) );
		if( kRow.Bool( "exp_icon" ) )
			setExpIcon.insert( dwItem );
	}

	BOOL bOk	= TRUE;
	for( std::map< DWORD, DWORD >::const_iterator it = mapGroup.begin(); it != mapGroup.end(); ++it )
	{
		if( setItems.count( it->second ) == 0 || mapGroup.count( it->second ) != 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: item %u: the group %u must be a row without a group ]" ), szFile, it->first, it->second );
			bOk	= FALSE;
		}
	}
	if( bOk == FALSE )
		return FALSE;

	m_mapGroup.swap( mapGroup );
	m_setExpIcon.swap( setExpIcon );
	return TRUE;
}

DWORD FLBuffGroups::Group( DWORD dwItemId ) const
{
	std::map< DWORD, DWORD >::const_iterator it	= m_mapGroup.find( dwItemId );
	return it != m_mapGroup.end() ? it->second : dwItemId;
}

bool FLBuffGroups::IsExpIcon( DWORD dwItemId ) const
{
	return m_setExpIcon.count( dwItemId ) != 0;
}
