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
		{ "id", FLColumn::SYMBOL, FLColumn::REQUIRED }, { "name", FLColumn::STRING }, { "note", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "ai", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "str", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sta", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dex", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "int", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "hit_rate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "evasion_rate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "belligerence", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "flight_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "rank", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "has_parts", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "chaotic", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "usable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "atk_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "atk_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_item4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "frame", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "orthograde", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_speed", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "reattack_delay", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "add_hp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "add_mp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "natural_armor", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "abrasion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hardness", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "element_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "element_atk", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hide_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "speed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "flying", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "resist_magic", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "resist_electricity", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "resist_fire", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "resist_wind", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "resist_water", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "resist_earth", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "cash", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "source_material", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "material_amount", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "holding_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "correction_value", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "exp", FLColumn::INT64, FLColumn::NOT_REQUIRED }, { "fxp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "body_state", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "killable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sound_damage1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "sound_damage2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sound_idle1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "area_color", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "mark_file", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "madrigal_gift_point", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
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

		// the members set to NULL_ID below lost their column (empty in every row): they keep the old "not set" value
		pProperty->dwAI					= kRow.Symbol( "ai", NULL_ID );
		pProperty->dwStr				= kRow.Symbol( "str", NULL_ID );
		pProperty->dwSta				= kRow.Symbol( "sta", NULL_ID );
		pProperty->dwDex				= kRow.Symbol( "dex", NULL_ID );
		pProperty->dwInt				= kRow.Symbol( "int", NULL_ID );
		pProperty->dwHR					= kRow.Symbol( "hit_rate", NULL_ID );
		pProperty->dwER					= kRow.Symbol( "evasion_rate", NULL_ID );
		pProperty->dwRace				= NULL_ID;
		pProperty->dwBelligerence		= kRow.Symbol( "belligerence", NULL_ID );
		pProperty->dwGender				= NULL_ID;
		pProperty->dwLevel				= kRow.Symbol( "level", NULL_ID );
		pProperty->dwFlightLevel		= kRow.Symbol( "flight_level", NULL_ID );
		pProperty->dwSize				= NULL_ID;
		pProperty->dwClass				= kRow.Symbol( "rank", NULL_ID );
		pProperty->bIfParts				= kRow.Symbol( "has_parts", NULL_ID );

		if( pProperty->bIfParts == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "-1 must not be put in bIfParts. %s Columns may be shifted or the working folder may be wrong" ), pProperty->szName );

		pProperty->nChaotic				= kRow.Symbol( "chaotic", NULL_ID );
#ifdef __S1108_BACK_END_SYSTEM
		pProperty->dwUseable			= kRow.Symbol( "usable", NULL_ID );
#else // __S1108_BACK_END_SYSTEM
		pProperty->dwDefExtent			= kRow.Symbol( "dwDefExtent", NULL_ID );
#endif // __S1108_BACK_END_SYSTEM
		pProperty->dwActionRadius		= NULL_ID;
		pProperty->dwAtkMin				= kRow.Symbol( "atk_min", NULL_ID );
		pProperty->dwAtkMax				= kRow.Symbol( "atk_max", NULL_ID );
		pProperty->dwAtk1				= kRow.Symbol( "attack_item1", NULL_ID );
		pProperty->dwAtk2				= kRow.Symbol( "attack_item2", NULL_ID );
		pProperty->dwAtk3				= kRow.Symbol( "attack_item3", NULL_ID );
		pProperty->dwAtk4				= kRow.Symbol( "attack_item4", NULL_ID );
//sun: 9,	//__AI_0509
		pProperty->fFrame	= kRow.Float( "frame", -1.0f );	// If -1, no weight effect. Default value is 1.0
		if( abs( -1.0F  - pProperty->fFrame ) < 0.000001F )
			pProperty->fFrame	= 1.0F;
		pProperty->dwOrthograde	= kRow.Symbol( "orthograde", NULL_ID );
		pProperty->dwThrustRate			= NULL_ID;

		pProperty->dwChestRate			= NULL_ID;
		pProperty->dwHeadRate			= NULL_ID;
		pProperty->dwArmRate			= NULL_ID;
		pProperty->dwLegRate			= NULL_ID;

		pProperty->dwAttackSpeed		= kRow.Symbol( "attack_speed", NULL_ID );
		pProperty->dwReAttackDelay		= kRow.Symbol( "reattack_delay", NULL_ID );
		pProperty->dwAddHp				= kRow.Symbol( "add_hp", NULL_ID );
		pProperty->dwAddMp				= kRow.Symbol( "add_mp", NULL_ID );
		pProperty->dwNaturalArmor		= kRow.Symbol( "natural_armor", NULL_ID );
		pProperty->nAbrasion			= kRow.Symbol( "abrasion", NULL_ID );
		pProperty->nHardness			= kRow.Symbol( "hardness", NULL_ID );
		pProperty->dwAdjAtkDelay		= NULL_ID;

		pProperty->eElementType			= static_cast<SAI79::ePropType>(kRow.Symbol( "element_type", NULL_ID ));	// Integer type and enum type differ, so type conversion is allowed.
		pProperty->wElementAtk			= static_cast<short>(kRow.Symbol( "element_atk", NULL_ID ));				// Integer type and short type differ, so type conversion is allowed.

		pProperty->dwHideLevel			= kRow.Symbol( "hide_level", NULL_ID );
		pProperty->fSpeed				= kRow.Float( "speed", -1.0f );
		if ( pProperty->dwID == OBJECT_INDEX( 12, MI_FEMALE ) || pProperty->dwID == OBJECT_INDEX( 11, MI_MALE ) )
			pProperty->fSpeed = 0.1f;
		pProperty->dwShelter			= NULL_ID;
		pProperty->dwFlying				= kRow.Symbol( "flying", NULL_ID );
		pProperty->dwJumpIng			= NULL_ID;
		pProperty->dwAirJump			= NULL_ID;
		pProperty->bTaming				= NULL_ID;
		pProperty->dwResisMgic			= kRow.Symbol( "resist_magic", NULL_ID );

		pProperty->nResistElecricity	= (int)(kRow.Float( "resist_electricity", -1.0f ) * 100.0f);
		pProperty->nResistFire			= (int)(kRow.Float( "resist_fire", -1.0f ) * 100.0f);
		pProperty->nResistWind			= (int)(kRow.Float( "resist_wind", -1.0f ) * 100.0f);
		pProperty->nResistWater			= (int)(kRow.Float( "resist_water", -1.0f ) * 100.0f);
		pProperty->nResistEarth			= (int)(kRow.Float( "resist_earth", -1.0f ) * 100.0f);

		pProperty->dwCash				= kRow.Symbol( "cash", NULL_ID );
		pProperty->dwSourceMaterial		= kRow.Symbol( "source_material", NULL_ID );
		pProperty->dwMaterialAmount		= kRow.Symbol( "material_amount", NULL_ID );
		pProperty->dwCohesion			= NULL_ID;
		pProperty->dwHoldingTime		= kRow.Symbol( "holding_time", NULL_ID );
		pProperty->dwCorrectionValue	= kRow.Symbol( "correction_value", NULL_ID );
		pProperty->nExpValue			= kRow.Int64( "exp", NULL_ID );
		pProperty->nFxpValue			= kRow.Symbol( "fxp", NULL_ID );
		pProperty->nBodyState			= kRow.Symbol( "body_state", NULL_ID );
		pProperty->dwAddAbility			= NULL_ID;
		pProperty->bKillable			= kRow.Symbol( "killable", NULL_ID );


		pProperty->dwSndAtk1			= NULL_ID;
		pProperty->dwSndAtk2 			= NULL_ID;

		pProperty->dwSndDie1 			= NULL_ID;
		pProperty->dwSndDie2 			= NULL_ID;

		pProperty->dwSndDmg1 			= kRow.Symbol( "sound_damage1", NULL_ID );
		pProperty->dwSndDmg2 			= kRow.Symbol( "sound_damage2", NULL_ID );
		pProperty->dwSndDmg3 			= NULL_ID;

		pProperty->dwSndIdle1 			= kRow.Symbol( "sound_idle1", NULL_ID );
		pProperty->dwSndIdle2 			= NULL_ID;

		pProperty->dwAreaColor			= kRow.Symbol( "area_color", NULL_ID );


		FLStrcpy( pProperty->szMarkFileName, _countof( pProperty->szMarkFileName ), kRow.String( "mark_file", "=" ).c_str() );

		pProperty->nMadrigalGiftPoint	= kRow.Symbol( "madrigal_gift_point", NULL_ID );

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
		{ "version", FLColumn::INT }, { "id", FLColumn::SYMBOL }, { "name", FLColumn::STRING }, { "skill_kind1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_kind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "skill_kind3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_job", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "need_item_handed", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "need_item_bullet_kind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "need_item_kind3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "ability_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "ability_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "element", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "atk_style", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "weapon_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "continuous_pain", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dmg_shift", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_range", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "apply_prob_100", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "adj_param_val0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "chg_param_val0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "active_skill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_mp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_fp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "req_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_skill1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_skill_level1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_skill2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_skill_level2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "skill_ready_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_ready", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_range", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "sfx_obj3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "use_motion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "circle_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "skill_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "exe_target", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "use_when", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "spell_region", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "spell_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "refer_stat1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_stat2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_target1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_target2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_value1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "refer_value2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "evildoing", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "expert_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sub_define", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "req_party_point", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "combo_style", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "limit_level1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sound_attack1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "icon", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "description", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "buff_tick_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_monster_grade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "equip_item_keep_skill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "can_use_action_slot", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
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

		// the members without a column are set to the value the old empty (NULL_ID, -1.0) or constant cell gave them
		prop.nVer	= nVer;
		prop.dwID = dwID;
		CString strName	= kRow.Text( "name" ).c_str();
		strName.TrimRight();
		FLStrcpy( prop.szName, _countof( prop.szName ), (LPCSTR)strName );

 		prop.dwNum_				= 1;
		prop.dwPackMax_			= 1;
		prop.dwSkillKind1		= kRow.Symbol( "skill_kind1", NULL_ID );
		prop.dwSkillKind2		= kRow.Symbol( "skill_kind2", NULL_ID );
		prop.dwSkillKind3_		= kRow.Symbol( "skill_kind3", NULL_ID );
		prop.dwSkillJob_			= kRow.Symbol( "skill_job", NULL_ID );
		prop.bPermanence_		= NULL_ID;
		prop.dwUseable_			= NULL_ID;
		prop.dwItemSex_			= NULL_ID;
		prop.dwCost_				= NULL_ID;
		prop.dwEndurance_		= NULL_ID;
		prop.nAbrasion_			= NULL_ID;
		prop.nMaxRepair_			= NULL_ID;
		prop.dwNeedItemHanded			= kRow.Symbol( "need_item_handed", NULL_ID );
		prop.dwFlag_				= NULL_ID;
		prop.dwParts_			= NULL_ID;
		prop.dwPartsub_			= NULL_ID;
		prop.bPartsFile_			= NULL_ID;
		prop.dwExclusive_		= NULL_ID;
		prop.dwBasePartsIgnore_	= NULL_ID;
		prop.dwItemLV_			= NULL_ID;
		prop.dwSkillRare_			= NULL_ID;
		prop.dwShopAble_			= NULL_ID;
		prop.nSkillLog_				= NULL_ID;
		prop.bCharged_			= NULL_ID;
		prop.bCharged_	= ( prop.bCharged_ != 1? 0: 1 );
		prop.dwNeedItemBulletKind2	= kRow.Symbol( "need_item_bullet_kind2", NULL_ID );
		prop.dwNeedItemKind3			= kRow.Symbol( "need_item_kind3", NULL_ID );
		prop.dwAbilityMin		= kRow.Symbol( "ability_min", NULL_ID );
		prop.dwAbilityMax		= kRow.Symbol( "ability_max", NULL_ID );
		prop.eSkillType			= static_cast<SAI79::ePropType>(kRow.Symbol( "element", NULL_ID ));
		prop.wItemEatk_			= 0;
		prop.dwParry_			= 0;
		prop.dwblockRating_		= 0;
		prop.nAddSkillMin_		= NULL_ID;
		prop.nAddSkillMax_		= NULL_ID;
		prop.dwAtkStyle			= kRow.Symbol( "atk_style", NULL_ID );
		prop.dwWeaponType_		= kRow.Symbol( "weapon_type", NULL_ID );
		prop.dwItemAtkOrder1_	= NULL_ID;
		prop.dwItemAtkOrder2_	= NULL_ID;
		prop.dwItemAtkOrder3_	= NULL_ID;
		prop.dwItemAtkOrder4_	= NULL_ID;
		prop.tmContinuousPain	= kRow.Symbol( "continuous_pain", NULL_ID );
		prop.nShellQuantity_		= NULL_ID;
		prop.dwRecoil_			= NULL_ID;
		prop.dwLoadingTime_		= NULL_ID;
		prop.nAdjHitRate_		= NULL_ID;
		prop.fAttackSpeed_		= -1.0f;
		prop.dwDmgShift			= kRow.Symbol( "dmg_shift", NULL_ID );
		prop.dwAttackRange		= kRow.Symbol( "attack_range", NULL_ID );
		prop.nProbability		= kRow.Symbol( "apply_prob_100", NULL_ID );
		prop.dwDestParam[0]		= kRow.Symbol( "dest_param0", NULL_ID );
		prop.dwDestParam[1]		= NULL_ID;
		prop.dwDestParam[2]		= NULL_ID;
		prop.nAdjParamVal[0]	= kRow.Symbol( "adj_param_val0", NULL_ID );
		prop.nAdjParamVal[1]	= NULL_ID;
		prop.nAdjParamVal[2]	= NULL_ID;
		prop.dwChgParamVal[0]	= kRow.Symbol( "chg_param_val0", NULL_ID );
		prop.dwChgParamVal[1]	= NULL_ID;
		prop.dwChgParamVal[2]	= NULL_ID;
		prop.nDestData1[0]		= NULL_ID;
		prop.nDestData1[1]		= NULL_ID;
		prop.nDestData1[2]		= NULL_ID;
		prop.dwActiveSkill		= kRow.Symbol( "active_skill", NULL_ID );
		prop.dwActiveSkillLv	= NULL_ID;
		prop.dwActiveSkillRate	= NULL_ID;
		prop.dwReqMp_			= kRow.Symbol( "req_mp", NULL_ID );
		prop.dwReqFp_			= kRow.Symbol( "req_fp", NULL_ID );
		prop.dwReqDisLV			= kRow.Symbol( "req_level", NULL_ID );
		prop.dwReqSkill1			= kRow.Symbol( "req_skill1", NULL_ID );
		prop.dwReqSkillLevel1	= kRow.Symbol( "req_skill_level1", NULL_ID );
		prop.dwReqSkill2			= kRow.Symbol( "req_skill2", NULL_ID );
		prop.dwReqSkillLevel2	= kRow.Symbol( "req_skill_level2", NULL_ID );
		prop.dwSkillReadyType_	= kRow.Symbol( "skill_ready_type", NULL_ID );
		prop.dwSkillReady		= kRow.Symbol( "skill_ready", NULL_ID );
		prop.dwSkillRange		= kRow.Symbol( "skill_range", NULL_ID );
		prop.dwSfxElemental_		= NULL_ID;
		prop.dwSfxObj			= kRow.Symbol( "sfx_obj", NULL_ID );
		prop.dwSfxObj2			= kRow.Symbol( "sfx_obj2", NULL_ID );
		prop.dwSfxObj3			= kRow.Symbol( "sfx_obj3", NULL_ID );
		prop.dwSfxObj4			= kRow.Symbol( "sfx_obj4", NULL_ID );
		prop.dwSfxObj5			= kRow.Symbol( "sfx_obj5", NULL_ID );
		prop.dwUseMotion		= kRow.Symbol( "use_motion", NULL_ID );
		prop.dwCircleTime_		= kRow.Symbol( "circle_time", NULL_ID );
		prop.dwSkillTime		= kRow.Symbol( "skill_time", NULL_ID );
		prop.dwExeTarget		= kRow.Symbol( "exe_target", NULL_ID );
		prop.dwUseChance		= kRow.Symbol( "use_when", NULL_ID );
		prop.dwSpellRegion		= kRow.Symbol( "spell_region", NULL_ID );
		prop.dwSkillSpellType		= kRow.Symbol( "spell_type", NULL_ID );
		prop.dwReferStat1		= kRow.Symbol( "refer_stat1", NULL_ID );
		prop.dwReferStat2		= kRow.Symbol( "refer_stat2", NULL_ID );
		prop.dwReferTarget1		= kRow.Symbol( "refer_target1", NULL_ID );
		prop.dwReferTarget2		= kRow.Symbol( "refer_target2", NULL_ID );
		prop.dwReferValue1		= kRow.Symbol( "refer_value1", NULL_ID );
		prop.dwReferValue2		= kRow.Symbol( "refer_value2", NULL_ID );
		prop.dwSkillType		= kRow.Symbol( "skill_type", NULL_ID );
		prop.nItemResistElecricity_	= 0;
		prop.nItemResistFire_	    = 0;
		prop.nItemResistWind_	    = 0;
		prop.nItemResistWater_	    = 0;
		prop.nItemResistEarth_	    = 0;
		prop.nEvildoing			= kRow.Symbol( "evildoing", NULL_ID );
		prop.dwExpertLV_		= 1;
		prop.dwExpertMax		= kRow.Symbol( "expert_max", NULL_ID );
		prop.dwSubDefine		= kRow.Symbol( "sub_define", NULL_ID );
		prop.dwReqPartyPoint	= kRow.Symbol( "req_party_point", NULL_ID );
		prop.dwComboStyle		= kRow.Symbol( "combo_style", NULL_ID );
		prop.fFlightSpeed_		= -1.0f;
		prop.fFlightLRAngle_		= -1.0f;
		prop.fFlightTBAngle_		= -1.0f;
		prop.dwFlightLimit_		= NULL_ID;
		prop.dwFFuelReMax_		= NULL_ID;
		prop.dwAFuelReMax_		= NULL_ID;
		prop.dwFuelRe_			= NULL_ID;
		prop.dwLimitLevel1_		= kRow.Symbol( "limit_level1", NULL_ID );
		prop.nReflect_			= NULL_ID;
		prop.dwSndAttack1		= kRow.Symbol( "sound_attack1", NULL_ID );
		prop.dwSndAttack2_		= NULL_ID;
		// szIcon
	#ifdef __CLIENT
		FLStrncpy( prop.szIcon, _countof( prop.szIcon ), kRow.String( "icon" ).c_str(), _countof(prop.szIcon)-1 );
		prop.szCommand[sizeof(prop.szIcon)-1] = 0;
	#endif
		// dwQuestId
		prop.dwQuestId_	= 0;
		// szTextFileName
		prop.szTextFileName_[ 0 ] = '\0';
		// szCommand
	#ifdef __CLIENT
		FLStrncpy( prop.szCommand, _countof( prop.szCommand ), kRow.Text( "description" ).c_str(), _countof( prop.szCommand )-1 );
		prop.szCommand[ _countof(prop.szCommand)-1 ] = 0;
	#endif // __CLIENT
		prop.byBuffTickType			= static_cast< BYTE >( kRow.Symbol( "buff_tick_type", NULL_ID ) );	// Buff type
		prop.dwAdjMonsterGrade		= static_cast<DWORD>( kRow.Symbol( "adj_monster_grade", NULL_ID ) );	// Applicable monster grade
		prop.dwEquipItemKeepSkill	= static_cast<DWORD>( kRow.Symbol( "equip_item_keep_skill", NULL_ID ) );
		prop.bCanUseActionSlot		= static_cast<bool>( kRow.Symbol( "can_use_action_slot", NULL_ID ) != 0 );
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

const char* const FLScrollGroups::USE_HINT				= "use_hint";
const char* const FLScrollGroups::NO_BUFF_TIME			= "no_buff_time";
const char* const FLScrollGroups::PROTECTION_CONFIRM	= "protection_confirm";
const char* const FLScrollGroups::ACCESSORY_PROTECTION	= "accessory_protection";

FLScrollGroups& FLScrollGroups::GetInstance()
{
	static FLScrollGroups kInstance;
	return kInstance;
}

BOOL FLScrollGroups::Load( const char* szFile )
{
	m_mapGroup.clear();

	FLTable kTable;
	if( kTable.Load( szFile, { { "group", FLColumn::STRING, FLColumn::REQUIRED }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD %s: no scroll groups ]" ), szFile );
		return FALSE;
	}

	std::map< std::string, std::vector< DWORD > > mapGroup;
	for( const FLRow& kRow : kTable )
	{
		const std::string strGroup	= kRow.String( "group" );
		const DWORD dwItem	= static_cast< DWORD >( kRow.Symbol( "item" ) );
		std::vector< DWORD >& vecItems	= mapGroup[ strGroup ];
		if( std::find( vecItems.begin(), vecItems.end(), dwItem ) == vecItems.end() )
			vecItems.push_back( dwItem );
	}

	const char* const aszKnown[]	= { USE_HINT, NO_BUFF_TIME, PROTECTION_CONFIRM, ACCESSORY_PROTECTION };
	BOOL bOk	= TRUE;
	for( const char* szKnown : aszKnown )
	{
		if( mapGroup.count( szKnown ) == 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: the group %s has no item ]" ), szFile, szKnown );
			bOk	= FALSE;
		}
	}
	for( std::map< std::string, std::vector< DWORD > >::const_iterator it = mapGroup.begin(); it != mapGroup.end(); ++it )
	{
		bool bKnown	= false;
		for( const char* szKnown : aszKnown )
			bKnown	= bKnown || it->first == szKnown;
		if( bKnown == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE %s: unknown group %s ]" ), szFile, it->first.c_str() );
			bOk	= FALSE;
		}
	}
	if( bOk == FALSE )
		return FALSE;

	m_mapGroup.swap( mapGroup );
	return TRUE;
}

const std::vector< DWORD >& FLScrollGroups::Items( const char* szGroup ) const
{
	static const std::vector< DWORD > s_vecEmpty;
	std::map< std::string, std::vector< DWORD > >::const_iterator it	= m_mapGroup.find( szGroup );
	return it != m_mapGroup.end() ? it->second : s_vecEmpty;
}

bool FLScrollGroups::Has( const char* szGroup, DWORD dwItemId ) const
{
	const std::vector< DWORD >& vecItems	= Items( szGroup );
	return std::find( vecItems.begin(), vecItems.end(), dwItemId ) != vecItems.end();
}
