
#include "StdAfx.h"
#include "../../Common/FLTable.h"


static std::string Col( const char* szName, size_t nIndex )
{
	char szColumn[ 64 ];
	_snprintf_s( szColumn, sizeof( szColumn ), _TRUNCATE, "%s%d", szName, (int)nIndex );
	return szColumn;
}

bool	FLSpecManager::LoadSpecItem()
{
	FLTable kTable;
	if( kTable.Load( "Item/Spec_Item.csv", {
		{ "version", FLColumn::INT }, { "id", FLColumn::SYMBOL }, { "name", FLColumn::STRING }, { "pack_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "item_kind1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "item_kind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "item_kind3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "job", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "permanent", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "usable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "sex", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "cost", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "endurance", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "abrasion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "max_repair", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "handed", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "flag", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "parts", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "parts_sub", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "parts_file", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "exclusive", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "base_parts_ignore", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "item_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "rare", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "shop_able", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "log", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "charged", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "link_kind_bullet", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "link_kind", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "ability_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "ability_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "element", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "element_atk", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "parry", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "block_rating", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "add_skill_min", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "add_skill_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "weapon_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_order1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_order2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "attack_order3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_order4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "shell_quantity", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "loading_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attack_speed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "attack_range", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "apply_prob_100", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dest_param3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_param5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_param_val0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_param_val1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "adj_param_val2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_param_val3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_param_val4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "adj_param_val5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dest_data0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "active_skill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "active_skill_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "active_skill_prob_100", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "req_mp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_ready_type", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "skill_ready", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_range", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_elemental", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "sfx_obj3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sfx_obj5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "use_motion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "circle_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "skill_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "exe_target", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "use_when", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "spell_region", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_stat1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_stat2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "refer_target1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_target2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "refer_value1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "resist_electricity", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "resist_fire", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "resist_water", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "evildoing", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sub_define", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "combo_style", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "flight_speed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "flight_lr_angle", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "flight_tb_angle", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "flight_limit", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "flight_fuel_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "accel_fuel_max", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "fuel_recharge", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "limit_level1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "reflect", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sound_attack1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sound_attack2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "icon", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "quest_id", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "text_file", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "description", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "min_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "max_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "item_group", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "use_limit_group", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "max_duplication", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "effect_value", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "target_min_enchant", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "target_max_enchant", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "reset_bind", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bind_condition", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "reset_bind_condition", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "hit_skill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hit_skill_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hit_skill_prob_10k", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "hit_skill_target", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "damage_skill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "damage_skill_level", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "damage_skill_prob_10k", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "damage_skill_target", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "general_enchant_mode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "attribute_enchant_mode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "gem_enchant_mode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "piercing_mode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "random_option_mode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "absolute_time", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "grade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "can_trade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "main_category", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "sub_category", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "can_have_server_transform", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "can_save_potion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "can_looks_change", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "is_looks_change_material", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Item Property Load Failed." ) );
		return false;
	}

	T_ITEM_SPEC tItemSpec = { 0 };
	for( const FLRow& kRow : kTable )
	{
		const int nVer = kRow.Int( "version" );	// version
		DWORD dwID = static_cast<DWORD>( kRow.Symbol( "id" ) );	// Item Index
		if( static_cast<int>( dwID ) <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ID:%d last_read(ID:%d name:%s)" ), dwID, tItemSpec.dwID, tItemSpec.szName );
			return false;
		}

		memset( &tItemSpec, 0, sizeof( tItemSpec ) );

		// the members without a column get the value the old empty cell (NULL_ID, -1.0) or the one value of every row gave them
		tItemSpec.nVer	= nVer;
		tItemSpec.dwID	= dwID;

		CString strName	= kRow.Text( "name" ).c_str();
		strName.TrimRight();

		FLStrcpy( tItemSpec.szName, _countof( tItemSpec.szName ), (LPCSTR)strName );

		tItemSpec.dwNum							= 1;
		tItemSpec.dwPackMax						= static_cast<DWORD>( kRow.Symbol( "pack_max", NULL_ID ) );
		if( static_cast<int>( tItemSpec.dwPackMax ) <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID ITEM PACK MAX. ITEM_ID(%u), dwPackMax(%u) ]" ), tItemSpec.dwID, tItemSpec.dwPackMax );
			return false;
		}
		tItemSpec.dwItemKind1					= static_cast<DWORD>( kRow.Symbol( "item_kind1", NULL_ID ) );
		tItemSpec.dwItemKind2					= static_cast<DWORD>( kRow.Symbol( "item_kind2", NULL_ID ) );
		tItemSpec.dwItemKind3					= static_cast<DWORD>( kRow.Symbol( "item_kind3", NULL_ID ) );

		tItemSpec.dwItemJob						= static_cast<DWORD>( kRow.Symbol( "job", NULL_ID ) );
		tItemSpec.bPermanence					= static_cast<BOOL>( kRow.Symbol( "permanent", NULL_ID ) != 0 );

		tItemSpec.dwUseable						= static_cast<DWORD>( kRow.Symbol( "usable", NULL_ID ) );
		tItemSpec.dwItemSex						= static_cast<DWORD>( kRow.Symbol( "sex", NULL_ID ) );
		tItemSpec.dwCost						= static_cast<DWORD>( kRow.Symbol( "cost", NULL_ID ) );

		tItemSpec.dwEndurance					= static_cast<DWORD>( kRow.Symbol( "endurance", NULL_ID ) );
		tItemSpec.nAbrasion						= kRow.Symbol( "abrasion", NULL_ID );
		tItemSpec.nMaxRepair					= kRow.Symbol( "max_repair", NULL_ID );
		tItemSpec.dwHanded						= static_cast<DWORD>( kRow.Symbol( "handed", NULL_ID ) );
		tItemSpec.dwFlag						= static_cast<DWORD>( kRow.Symbol( "flag", NULL_ID ) );
		if( tItemSpec.dwFlag == NULL_ID )
		{
			tItemSpec.dwFlag = 0;
		}

		tItemSpec.dwParts						= static_cast<DWORD>( kRow.Symbol( "parts", NULL_ID ) );
		tItemSpec.dwPartsub						= static_cast<DWORD>( kRow.Symbol( "parts_sub", NULL_ID ) );
		tItemSpec.bPartsFile					= static_cast<BOOL>( kRow.Symbol( "parts_file", NULL_ID ) != 0 );

		tItemSpec.dwExclusive					= static_cast<DWORD>( kRow.Symbol( "exclusive", NULL_ID ) );
		tItemSpec.dwBasePartsIgnore				= static_cast<DWORD>( kRow.Symbol( "base_parts_ignore", NULL_ID ) );

		tItemSpec.dwItemLV						= static_cast<DWORD>( kRow.Symbol( "item_level", NULL_ID ) );
		tItemSpec.dwItemRare					= static_cast<DWORD>( kRow.Symbol( "rare", NULL_ID ) );
		tItemSpec.dwShopAble					= static_cast<DWORD>( kRow.Symbol( "shop_able", NULL_ID ) );
		tItemSpec.nLog							= kRow.Symbol( "log", NULL_ID );
		tItemSpec.bCharged						= static_cast<BOOL>( kRow.Symbol( "charged", NULL_ID ) != 0 );

		tItemSpec.dwLinkKindBullet				= static_cast<DWORD>( kRow.Symbol( "link_kind_bullet", NULL_ID ) );
		tItemSpec.dwLinkKind					= static_cast<DWORD>( kRow.Symbol( "link_kind", NULL_ID ) );
		tItemSpec.dwAbilityMin					= static_cast<DWORD>( kRow.Symbol( "ability_min", NULL_ID ) );
		tItemSpec.dwAbilityMax					= static_cast<DWORD>( kRow.Symbol( "ability_max", NULL_ID ) );

		tItemSpec.eItemType						= static_cast<SAI79::ePropType>(kRow.Symbol( "element", NULL_ID ));
		tItemSpec.wItemEatk						= static_cast<short>(kRow.Symbol( "element_atk", NULL_ID ));
		tItemSpec.dwParry						= static_cast<DWORD>( kRow.Symbol( "parry", NULL_ID ) );
		tItemSpec.dwblockRating					= static_cast<DWORD>( kRow.Symbol( "block_rating", NULL_ID ) );
		tItemSpec.nAddSkillMin					= kRow.Symbol( "add_skill_min", NULL_ID );

		tItemSpec.nAddSkillMax					= kRow.Symbol( "add_skill_max", NULL_ID );
		tItemSpec.dwAtkStyle					= NULL_ID;
		tItemSpec.dwWeaponType					= static_cast<DWORD>( kRow.Symbol( "weapon_type", NULL_ID ) );
		tItemSpec.dwItemAtkOrder1				= static_cast<DWORD>( kRow.Symbol( "attack_order1", NULL_ID ) );
		tItemSpec.dwItemAtkOrder2				= static_cast<DWORD>( kRow.Symbol( "attack_order2", NULL_ID ) );

		tItemSpec.dwItemAtkOrder3				= static_cast<DWORD>( kRow.Symbol( "attack_order3", NULL_ID ) );
		tItemSpec.dwItemAtkOrder4				= static_cast<DWORD>( kRow.Symbol( "attack_order4", NULL_ID ) );
		tItemSpec.tmContinuousPain				= NULL_ID;
		tItemSpec.nShellQuantity				= kRow.Symbol( "shell_quantity", NULL_ID );
		tItemSpec.dwRecoil						= NULL_ID;

		tItemSpec.dwLoadingTime					= static_cast<DWORD>( kRow.Symbol( "loading_time", NULL_ID ) );
		tItemSpec.nAdjHitRate					= NULL_ID;
		tItemSpec.fAttackSpeed					= kRow.Float( "attack_speed", -1.0f );
		tItemSpec.dwDmgShift					= NULL_ID;
		tItemSpec.dwAttackRange					= static_cast<DWORD>( kRow.Symbol( "attack_range", NULL_ID ) );

		tItemSpec.nProbability					= kRow.Symbol( "apply_prob_100", NULL_ID );

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.dwDestParam[ Nth ]		= static_cast<DWORD>( kRow.Symbol( Col( "dest_param", Nth ).c_str(), NULL_ID ) );
		}

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.nAdjParamVal[ Nth ]		= kRow.Symbol( Col( "adj_param_val", Nth ).c_str(), NULL_ID );
		}

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.dwChgParamVal[ Nth ]		= NULL_ID;
		}

		tItemSpec.nDestData1[ 0 ]			= kRow.Symbol( "dest_data0", NULL_ID );
		for( size_t Nth = 1; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.nDestData1[ Nth ]			= NULL_ID;
		}

//
//
//

		tItemSpec.dwActiveSkill					= static_cast<DWORD>( kRow.Symbol( "active_skill", NULL_ID ) );
		tItemSpec.dwActiveSkillLv				= static_cast<DWORD>( kRow.Symbol( "active_skill_level", NULL_ID ) );
		tItemSpec.dwActiveSkillRate				= static_cast<DWORD>( kRow.Symbol( "active_skill_prob_100", NULL_ID ) );
		tItemSpec.dwReqMp						= static_cast<DWORD>( kRow.Symbol( "req_mp", NULL_ID ) );
		tItemSpec.dwReqFp						= NULL_ID;

		tItemSpec.dwReqDisLV					= NULL_ID;
		tItemSpec.dwReSkill1					= NULL_ID;
		tItemSpec.dwReSkillLevel1				= NULL_ID;
		tItemSpec.dwReSkill2					= NULL_ID;
		tItemSpec.dwReSkillLevel2				= NULL_ID;

		tItemSpec.dwSkillReadyType				= static_cast<DWORD>( kRow.Symbol( "skill_ready_type", NULL_ID ) );
		tItemSpec.dwSkillReady					= static_cast<DWORD>( kRow.Symbol( "skill_ready", NULL_ID ) );
		tItemSpec._dwSkillRange					= static_cast<DWORD>( kRow.Symbol( "skill_range", NULL_ID ) );
		tItemSpec.dwSfxElemental				= static_cast<DWORD>( kRow.Symbol( "sfx_elemental", NULL_ID ) );
		tItemSpec.dwSfxObj						= static_cast<DWORD>( kRow.Symbol( "sfx_obj", NULL_ID ) );

		tItemSpec.dwSfxObj2						= static_cast<DWORD>( kRow.Symbol( "sfx_obj2", NULL_ID ) );
		tItemSpec.dwSfxObj3						= static_cast<DWORD>( kRow.Symbol( "sfx_obj3", NULL_ID ) );
		tItemSpec.dwSfxObj4						= NULL_ID;
		tItemSpec.dwSfxObj5						= static_cast<DWORD>( kRow.Symbol( "sfx_obj5", NULL_ID ) );
		tItemSpec.dwUseMotion					= static_cast<DWORD>( kRow.Symbol( "use_motion", NULL_ID ) );

		tItemSpec.dwCircleTime					= static_cast<DWORD>( kRow.Symbol( "circle_time", NULL_ID ) );
		tItemSpec.dwSkillTime					= static_cast<DWORD>( kRow.Symbol( "skill_time", NULL_ID ) );
		tItemSpec.dwExeTarget					= static_cast<DWORD>( kRow.Symbol( "exe_target", NULL_ID ) );
		tItemSpec.dwUseChance					= static_cast<DWORD>( kRow.Symbol( "use_when", NULL_ID ) );
		tItemSpec.dwSpellRegion					= static_cast<DWORD>( kRow.Symbol( "spell_region", NULL_ID ) );

		tItemSpec.dwSpellType					= NULL_ID;
		tItemSpec.dwReferStat1					= static_cast<DWORD>( kRow.Symbol( "refer_stat1", NULL_ID ) );
		tItemSpec.dwReferStat2					= static_cast<DWORD>( kRow.Symbol( "refer_stat2", NULL_ID ) );
		tItemSpec.dwReferTarget1				= static_cast<DWORD>( kRow.Symbol( "refer_target1", NULL_ID ) );
		tItemSpec.dwReferTarget2				= static_cast<DWORD>( kRow.Symbol( "refer_target2", NULL_ID ) );

		tItemSpec.dwReferValue1					= static_cast<DWORD>( kRow.Symbol( "refer_value1", NULL_ID ) );
		tItemSpec.dwReferValue2					= NULL_ID;
		tItemSpec.dwSkillType					= NULL_ID;
		tItemSpec.nItemResistElecricity			= static_cast<int>( kRow.Float( "resist_electricity", -1.0f ) * 100.0f );
		tItemSpec.nItemResistFire	    		= static_cast<int>( kRow.Float( "resist_fire", -1.0f ) * 100.0f );

		tItemSpec.nItemResistWind	    		= 0;
		tItemSpec.nItemResistWater	    		= static_cast<int>( kRow.Float( "resist_water", -1.0f ) * 100.0f );
		tItemSpec.nItemResistEarth	    		= 0;
		tItemSpec.nEvildoing					= kRow.Symbol( "evildoing", NULL_ID );
		tItemSpec.dwExpertLV					= NULL_ID;

		tItemSpec.dwExpertMax					= NULL_ID;
		tItemSpec.dwSubDefine					= static_cast<DWORD>( kRow.Symbol( "sub_define", NULL_ID ) );
		tItemSpec.dwExp							= NULL_ID;
		tItemSpec.dwComboStyle					= static_cast<DWORD>( kRow.Symbol( "combo_style", NULL_ID ) );
		tItemSpec.fFlightSpeed					= kRow.Float( "flight_speed", -1.0f );

		tItemSpec.fFlightLRAngle				= kRow.Float( "flight_lr_angle", -1.0f );
		tItemSpec.fFlightTBAngle				= kRow.Float( "flight_tb_angle", -1.0f );
		tItemSpec.dwFlightLimit					= static_cast<DWORD>( kRow.Symbol( "flight_limit", NULL_ID ) );
		tItemSpec.dwFFuelReMax					= static_cast<DWORD>( kRow.Symbol( "flight_fuel_max", NULL_ID ) );
		tItemSpec.dwAFuelReMax					= static_cast<DWORD>( kRow.Symbol( "accel_fuel_max", NULL_ID ) );

		tItemSpec.dwFuelRe						= static_cast<DWORD>( kRow.Symbol( "fuel_recharge", NULL_ID ) );
		tItemSpec.dwLimitLevel1					= static_cast<DWORD>( kRow.Symbol( "limit_level1", NULL_ID ) );
		tItemSpec.nReflect						= kRow.Symbol( "reflect", NULL_ID );
		tItemSpec.dwSndAttack1					= static_cast<DWORD>( kRow.Symbol( "sound_attack1", NULL_ID ) );
		tItemSpec.dwSndAttack2					= static_cast<DWORD>( kRow.Symbol( "sound_attack2", NULL_ID ) );

		// szIcon
		FLStrncpy( tItemSpec.szIcon, _countof( tItemSpec.szIcon ), kRow.String( "icon" ).c_str(), _countof(tItemSpec.szIcon)-1 );
		tItemSpec.szCommand[sizeof(tItemSpec.szIcon)-1] = 0;

		// dwQuestId
		tItemSpec.dwQuestId						= static_cast<DWORD>( kRow.Symbol( "quest_id", NULL_ID ) );

		// szTextFileName
		FLStrcpy( tItemSpec.szTextFileName, _countof( tItemSpec.szTextFileName ), kRow.String( "text_file" ).c_str() );

		// szCommand
		FLStrncpy( tItemSpec.szCommand, _countof( tItemSpec.szCommand ), kRow.Text( "description" ).c_str(), _countof( tItemSpec.szCommand )-1 );
		tItemSpec.szCommand[ _countof(tItemSpec.szCommand)-1 ] = 0;


		tItemSpec.nMinLimitLevel				= kRow.Symbol( "min_level", NULL_ID );
		if( tItemSpec.nMinLimitLevel <= 0 )
		{
			tItemSpec.nMinLimitLevel = 1;
		}
		tItemSpec.nMaxLimitLevel				= kRow.Symbol( "max_level", NULL_ID );
		if( tItemSpec.nMaxLimitLevel > MAX_CHARACTER_LEVEL )
		{
			tItemSpec.nMaxLimitLevel = MAX_CHARACTER_LEVEL;
		}

		tItemSpec.nItemGroup					= kRow.Symbol( "item_group", NULL_ID );
		tItemSpec.nUseLimitGroup				= kRow.Symbol( "use_limit_group", NULL_ID );

		tItemSpec.nMaxDuplication				= kRow.Symbol( "max_duplication", NULL_ID );
		tItemSpec.nEffectValue					= kRow.Symbol( "effect_value", NULL_ID );
		tItemSpec.nTargetMinEnchant				= kRow.Symbol( "target_min_enchant", NULL_ID );
		tItemSpec.nTargetMaxEnchant				= kRow.Symbol( "target_max_enchant", NULL_ID );


		tItemSpec.bResetBind					= static_cast<BOOL>( kRow.Symbol( "reset_bind", NULL_ID ) != 0 );
		tItemSpec.nBindCondition				= kRow.Symbol( "bind_condition", NULL_ID );
		tItemSpec.nResetBindCondition			= kRow.Symbol( "reset_bind_condition", NULL_ID );


		tItemSpec.dwHitActiveSkillId			= static_cast<DWORD>( kRow.Symbol( "hit_skill", NULL_ID ) );
		tItemSpec.dwHitActiveSkillLv			= static_cast<DWORD>( kRow.Symbol( "hit_skill_level", NULL_ID ) );
		tItemSpec.dwHitActiveSkillProb			= static_cast<DWORD>( kRow.Symbol( "hit_skill_prob_10k", NULL_ID ) );
		tItemSpec.dwHitActiveSkillTarget		= static_cast<DWORD>( kRow.Symbol( "hit_skill_target", NULL_ID ) );

		tItemSpec.dwDamageActiveSkillId			= static_cast<DWORD>( kRow.Symbol( "damage_skill", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillLv			= static_cast<DWORD>( kRow.Symbol( "damage_skill_level", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillProb		= static_cast<DWORD>( kRow.Symbol( "damage_skill_prob_10k", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillTarget		= static_cast<DWORD>( kRow.Symbol( "damage_skill_target", NULL_ID ) );

		tItemSpec.dwEquipActiveSkillId			= NULL_ID;
		tItemSpec.dwEquipActiveSkillLv			= NULL_ID;

		tItemSpec.dwGeneralEnchantMode			= static_cast<DWORD>( kRow.Symbol( "general_enchant_mode", NULL_ID ) );
		tItemSpec.dwAttributeEnchantMode		= static_cast<DWORD>( kRow.Symbol( "attribute_enchant_mode", NULL_ID ) );
		tItemSpec.dwGemEnchantMode				= static_cast<DWORD>( kRow.Symbol( "gem_enchant_mode", NULL_ID ) );
		tItemSpec.dwPiercingMode				= static_cast<DWORD>( kRow.Symbol( "piercing_mode", NULL_ID ) );
		tItemSpec.dwRandomOptionMode			= static_cast<DWORD>( kRow.Symbol( "random_option_mode", NULL_ID ) );

		tItemSpec.bAbsoluteTime					= static_cast<BOOL>( kRow.Symbol( "absolute_time", NULL_ID ) != 0 );

		tItemSpec.dwItemGrade					= static_cast<DWORD>( kRow.Symbol( "grade", NULL_ID ) );
		if( tItemSpec.dwItemGrade == ITEM_GRADE_NONE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ItemGrade is None. ItemID:[%d], Name:[%s]" ), tItemSpec.dwID, tItemSpec.szName );
			return false;
		}
		tItemSpec.bCanTrade						= static_cast<BOOL>( kRow.Symbol( "can_trade", NULL_ID ) != 0 );
		tItemSpec.dwMainCategory				= static_cast<DWORD>( kRow.Symbol( "main_category", NULL_ID ) );
		tItemSpec.dwSubCategory					= static_cast<DWORD>( kRow.Symbol( "sub_category", NULL_ID ) );
		if( tItemSpec.dwMainCategory == TYPE1_NONE || tItemSpec.dwSubCategory == TYPE2_NONE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Category Value Invalid. ItemID:[%d], Name:[%s], Main:[%d], Sub:[%d]" )
				, tItemSpec.dwID, tItemSpec.szName, tItemSpec.dwMainCategory, tItemSpec.dwSubCategory );
			return false;
		}

		tItemSpec.bCanHaveServerTransform		= static_cast<BOOL>( kRow.Symbol( "can_have_server_transform", NULL_ID ) != 0 );

		tItemSpec.bCanSavePotion				= static_cast<BOOL>( kRow.Symbol( "can_save_potion", NULL_ID ) != 0 );

		tItemSpec.bCanLooksChange				= static_cast<BOOL>( kRow.Symbol( "can_looks_change", NULL_ID ) != 0 );
		tItemSpec.bIsLooksChangeMaterial		= static_cast<BOOL>( kRow.Symbol( "is_looks_change_material", NULL_ID ) != 0 );


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////


#ifdef __WORLDSERVER
#ifdef __INTERNALSERVER
		tItemSpec.nLog = -1;			// Do not leave a log..
#endif // __INTERNALSERVER

		if( g_eLocal.GetState( EVE_SCHOOL ) )
		{
			tItemSpec.dwShopAble = 1;
			if( tItemSpec.dwItemRare == NULL_ID )
			{
				tItemSpec.dwItemRare = tItemSpec.dwItemLV;
			}
		}
#endif	// __WORLDSERVER

		if( g_xFlyffConfig->GetMainLanguage() == LANG_THA )		// why???
		{
			if( tItemSpec.nMinLimitLevel > 0 && tItemSpec.nMinLimitLevel <= 5 )
			{
				tItemSpec.nMinLimitLevel	= 1;
			}
			else if( tItemSpec.nMinLimitLevel > 5 && tItemSpec.nMinLimitLevel <= 15 )
			{
				tItemSpec.nMinLimitLevel	= 5;
			}
			else if( tItemSpec.nMinLimitLevel > 15 && tItemSpec.nMinLimitLevel <= 30 )
			{
				tItemSpec.nMinLimitLevel	= 15;
			}
			else if( tItemSpec.nMinLimitLevel > 30 && tItemSpec.nMinLimitLevel <= 45 )
			{
				tItemSpec.nMinLimitLevel	= 30;
			}
			else if( tItemSpec.nMinLimitLevel > 45 && tItemSpec.nMinLimitLevel < 60 )
			{
				tItemSpec.nMinLimitLevel	= 45;
			}
		}

		if( nVer <= __VER )
		{
			m_SpecItemNameMap.insert( SpecItemNameMap::value_type( tItemSpec.szName, tItemSpec ) );

#ifdef __CLIENT
			if( tItemSpec.dwReferStat1 == WEAPON_ULTIMATE
				&& ( tItemSpec.dwItemKind2 == IK2_WEAPON_DIRECT || tItemSpec.dwItemKind2 == IK2_WEAPON_MAGIC ) )
			{
				CString strName	= tItemSpec.szName;
				int	nFind	= strName.Find( "@", 0 );
				if( nFind > -1 )
				{
					strName.Delete( nFind - 1, 2 );
					FLStrcpy( tItemSpec.szName, _countof( tItemSpec.szName ), (LPCTSTR)strName );
				}
			}
#endif	// __CLIENT

			bool bResult = m_SpecItemIdMap.insert( SpecItemIdMap::value_type( tItemSpec.dwID, tItemSpec ) ).second;
			if( bResult == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Exist Same Item. ID:[%d], Name:[%s]" ), tItemSpec.dwID, tItemSpec.szName );
				return false;
			}
		}

	}

	if( m_SpecItemIdMap.empty() == false )
	{
		return true;
	}

	return false;
}


bool	FLSpecManager::LoadSpecTeleportMap()
{
	if( _GetContentState( CT_TELEPORTER ) == CS_NOT_SUPPORTED )
	{
		return true;
	}

	FLTable kTable;
	if( kTable.Load( "Item/TeleportScrollDestinations.csv", { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "x", FLColumn::FLOAT }, { "y", FLColumn::FLOAT }, { "z", FLColumn::FLOAT }, { "name", FLColumn::STRING }, { "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "TeleportMap Point Property Load Failed." ) );
		return false;
	}

	for( const FLRow& kRow : kTable )
	{
		T_TELEPORTMAP_POINT tSpec = { 0 };

		tSpec.dwIndex = static_cast<DWORD>( kRow.Int( "index" ) );
		tSpec.byType = TELEPORT_MAP_TYPE_SPEC;

		tSpec.tPosition.dwWorldID = static_cast<DWORD>( kRow.Symbol( "world" ) );

		tSpec.tPosition.tPos.x = kRow.Float( "x" );
		tSpec.tPosition.tPos.y = kRow.Float( "y" );
		tSpec.tPosition.tPos.z = kRow.Float( "z" );

		std::string strName = kRow.Text( "name" );		// the text of the id (client text catalog)
		while( strName.empty() == false && isspace( static_cast<unsigned char>( strName[ strName.size() - 1 ] ) ) )
			strName.erase( strName.size() - 1 );

		FLStrcpy( tSpec.szName, _countof( tSpec.szName ), strName.c_str() );

		bool bResult = m_mapTeleportMapPoint.insert( SpecTeleportMapPointMap::value_type( tSpec.dwIndex, tSpec ) ).second;
		if( bResult == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "TeleportMap Point insert failed. Index: %d" ), tSpec.dwIndex );
			return false;
		}
	}


	return true;
}

bool	FLSpecManager::LoadSpecWorldExpandLayer()
{
	FLTable kTable;
	if( kTable.Load( "World/WorldLayers.csv", { { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "expand", FLColumn::UINT, FLColumn::REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "World Expand Layer Property Load Failed." ) );
		return false;
	}

	for( const FLRow& kRow : kTable )
	{
		T_WORLD_EXPAND_LAYER	kLayer = { 0 };

		kLayer.dwWorldID			= static_cast<DWORD>( kRow.Symbol( "world" ) );
		kLayer.byExpandLayerCount	= static_cast<BYTE>( kRow.UInt( "expand" ) );

		bool bResult = m_mapWorldExpandLayer.insert( SpecWorldExpandLayerMap::value_type( kLayer.dwWorldID, kLayer ) ).second;
		if( bResult == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "World Expand Layer insert failed. WorldID:[%d]" ), kLayer.dwWorldID );
			return false;
		}
	}


	return true;
}

bool	FLSpecManager::LoadSpecChargeZoneWorld()
{
	FLTable kTable;
	if( kTable.Load( "World/PaidWorlds.csv", { { "index", FLColumn::UINT, FLColumn::UNIQUE }, { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "x", FLColumn::FLOAT },
		{ "y", FLColumn::FLOAT }, { "z", FLColumn::FLOAT }, { "name", FLColumn::STRING } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone World Property Load Failed." ) );
		return false;
	}

	for( const FLRow& kRow : kTable )
	{
		T_CHARGE_ZONE_WORLD		kWorld = { 0 };

		kWorld.dwIndex			= kRow.UInt( "index" );
		kWorld.dwWorldID		= static_cast<DWORD>( kRow.Symbol( "world" ) );
		kWorld.kStartingPos.x	= kRow.Float( "x" );
		kWorld.kStartingPos.y	= kRow.Float( "y" );
		kWorld.kStartingPos.z	= kRow.Float( "z" );

		FLStrcpy( kWorld.szWorldName, _countof( kWorld.szWorldName ), kRow.Text( "name" ).c_str() );

		PT_WORLD_EXPAND_LAYER pSpec	= GetSpecWorldExpandLayer( kWorld.dwWorldID );
		if( pSpec != NULL )
		{
			kWorld.byChannelCount	= pSpec->byExpandLayerCount + 1;	// This is the number of extension layers, so add the default layer.
		}
		else
		{
			kWorld.byChannelCount	= 1;	// There are no extension layers, so only the default layer exists.
		}

		bool bResult = m_mapChargeZoneWorldByPointID.insert( SpecChargeZoneWorldMap::value_type( kWorld.dwIndex, kWorld ) ).second;
		if( bResult == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone World insert failed. Index:[%d], WorldID:[%d]" ), kWorld.dwIndex, kWorld.dwWorldID );
			return false;
		}

		m_mapChargeZoneWorldByWorldID.insert( SpecChargeZoneWorldMap::value_type( kWorld.dwWorldID, kWorld ) );
	}


	return true;
}

bool	FLSpecManager::LoadSpecChargeZoneTicket()
{
	FLTable kTable;
	if( kTable.Load( "World/PaidWorldTickets.csv", { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "point", FLColumn::INT } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone Ticket Property Load Failed." ) );
		return false;
	}

	PT_ITEM_SPEC pItemSpec	= NULL;

	for( const FLRow& kRow : kTable )
	{
		T_CHARGE_ZONE_TICKET	kTicket = { 0 };

		kTicket.dwItemID	= static_cast<DWORD>( kRow.Symbol( "item" ) );
		kTicket.dwPointID	= static_cast<DWORD>( kRow.Int( "point" ) );

		pItemSpec	= GetSpecItem( kTicket.dwItemID );
		if( pItemSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone Ticket Item Not Found. ItemID:[%d]" ), kTicket.dwItemID );
			return false;
		}

		// Check whether paid area world data exists
		PT_CHARGE_ZONE_WORLD pSpec	= GetSpecChargeZoneWorldByPointID( kTicket.dwPointID );
		if( pSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone Ticket Point Index Invalid. ItemID:[%d], PointID:[%d]" )
				, kTicket.dwItemID, kTicket.dwPointID );
			return false;
		}

		SpecChargeZoneTicketMapItr kItr	= m_mapChargeZoneTicket.find( kTicket.dwItemID );
		if( kItr != m_mapChargeZoneTicket.end() )
		{
			kItr->second.push_back( kTicket );
		}
		else
		{
			SpecChargeZoneTicketVec vecTicket;
			vecTicket.clear();
			vecTicket.push_back( kTicket );

			bool bResult = m_mapChargeZoneTicket.insert( SpecChargeZoneTicketMap::value_type( kTicket.dwItemID, vecTicket ) ).second;
			if( bResult == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Charge Zone Ticket insert failed. ItemID:[%d], PointID:[%d]" ), kTicket.dwItemID, kTicket.dwPointID );
				return false;
			}
		}
	}


	return true;
}

bool	FLSpecManager::LoadSpecTreasureKey()
{
	FLTable kTable;
	if( kTable.Load( "Item/TreasureRewards.csv", { { "key", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "prob_10k", FLColumn::INT }, { "max_quantity", FLColumn::INT }, { "roll_count", FLColumn::INT }, { "limit_count", FLColumn::INT }, { "notice", FLColumn::INT } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Property Load Failed." ) );
		return false;
	}

	PT_ITEM_SPEC pItemSpec	= NULL;

	for( const FLRow& kRow : kTable )
	{
		T_TREASURE_KEY	kKey = { 0 };

		kKey.dwItemID			= static_cast<DWORD>( kRow.Symbol( "key" ) );
		kKey.dwTreasureItemID	= static_cast<DWORD>( kRow.Symbol( "item" ) );
		kKey.dwProb				= static_cast<DWORD>( kRow.Int( "prob_10k" ) );
		kKey.dwMaxQuantity		= static_cast<DWORD>( kRow.Int( "max_quantity" ) );
		kKey.dwLoopCount		= static_cast<DWORD>( kRow.Int( "roll_count" ) );
		kKey.dwLimitCount		= static_cast<DWORD>( kRow.Int( "limit_count" ) );
		kKey.bNotice			= static_cast<bool>( kRow.Int( "notice" ) != 0 );

		pItemSpec	= GetSpecItem( kKey.dwItemID );
		if( pItemSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Not Found. KeyItemID:[%d]" ), kKey.dwItemID );
			return false;
		}

		pItemSpec	= GetSpecItem( kKey.dwTreasureItemID );
		if( pItemSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Item Not Found. KeyItemID:[%d], TreasureItemID:[%d]" )
				, kKey.dwItemID, kKey.dwTreasureItemID );
			return false;
		}

		// Check the maximum quantity
		if( kKey.dwMaxQuantity == 0 || kKey.dwMaxQuantity > pItemSpec->dwPackMax )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Item Max Quantity Invalid. ItemID:[%d], MaxQuantity:[%d], PackMax:[%d]" )
				, kKey.dwTreasureItemID, kKey.dwMaxQuantity, pItemSpec->dwPackMax );
			return false;
		}

		// Check the roll count
		if( kKey.dwLoopCount == 0 || kKey.dwLoopCount > MAX_TREASURE_ITEM_COUNT )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Loop Count Invalid. ItemID:[%d], LoopCount:[%d]" )
				, kKey.dwItemID, kKey.dwLoopCount );
			return false;
		}

		// Check the limit quantity
		if( kKey.dwLimitCount == 0 || kKey.dwLimitCount > kKey.dwLoopCount )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Item Limit Count Overflow. ItemID:[%d], LimitCount:[%d], LoopCount:[%d]" )
				, kKey.dwTreasureItemID, kKey.dwLimitCount, kKey.dwLoopCount );
			return false;
		}

		SpecTreasureKeyMapItr kItr	= m_mapTreasureKey.find( kKey.dwItemID );
		if( kItr != m_mapTreasureKey.end() )
		{
			// Check the roll count setting
			if( kItr->second.begin()->dwLoopCount == kKey.dwLoopCount )
			{
				T_TREASURE_KEY kTreasureKey	= kItr->second.back();

				kKey.dwProb	= kKey.dwProb + kTreasureKey.dwProb;

				// Check the probability
				if( kKey.dwProb > MAX_TREASURE_KEY_PROB )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Prob Invalid. ItemID:[%d], CurrentProb:[%d], MaxProb:[%d]" )
						, kKey.dwItemID, kKey.dwProb, MAX_TREASURE_KEY_PROB );
					return false;
				}

				kItr->second.push_back( kKey );
			}
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Loop Count Different. ItemID:[%d], LoopCount:[%d]" )
					, kKey.dwItemID, kKey.dwLoopCount );
				return false;
			}
		}
		else
		{
			SpecTreasureKeyVec vecKey;
			vecKey.clear();
			vecKey.push_back( kKey );

			bool bResult	= m_mapTreasureKey.insert( SpecTreasureKeyMap::value_type( kKey.dwItemID, vecKey ) ).second;
			if( bResult == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key insert failed. ItemID:[%d]" ), kKey.dwItemID );
				return false;
			}
		}
	}

	// Check the probability
	if( CheckProbTreasureKey() == false )
	{
		return false;
	}


	return true;
}

bool	FLSpecManager::LoadSpecTreasureChest()
{
	FLTable kTable;
	if( kTable.Load( "Item/TreasureKeys.csv", { { "chest", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "key_low", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "key_medium", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "key_high", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Chest Property Load Failed." ) );
		return false;
	}

	PT_ITEM_SPEC pItemSpec	= NULL;

	static_assert( TREASURE_KEY_MAX == 3, "TreasureKeys.csv has one key column per grade" );
	static const char* s_aszKey[ TREASURE_KEY_MAX ]	= { "key_low", "key_medium", "key_high" };

	for( const FLRow& kRow : kTable )
	{
		T_TREASURE_CHEST	kChest = { 0 };

		kChest.dwItemID		= static_cast<DWORD>( kRow.Symbol( "chest" ) );

		pItemSpec	= GetSpecItem( kChest.dwItemID );
		if( pItemSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Chest Item Not Found. ItemID:[%d]" ), kChest.dwItemID );
			return false;
		}

		DWORD dwKeySize		= 0;

		for( DWORD dwGrade = TREASURE_KEY_LOW_LEVEL; dwGrade < TREASURE_KEY_MAX; ++dwGrade )
		{
			kChest.arrKeyItemID[ dwGrade ]	= static_cast<DWORD>( kRow.Symbol( s_aszKey[ dwGrade ], static_cast<int>( NULL_ID ) ) );	// = : no key of that grade

			// If a key is set
			if( kChest.arrKeyItemID[ dwGrade ] != NULL_ID )
			{
				pItemSpec	= GetSpecItem( kChest.arrKeyItemID[ dwGrade ] );
				if( pItemSpec == NULL )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Item Not Found. ChestItemID:[%d], KeyItemID:[%d]" )
						, kChest.dwItemID, kChest.arrKeyItemID[ dwGrade ] );
					return false;
				}

				if( IsTreasureKey( kChest.arrKeyItemID[ dwGrade ] ) == false )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Item is Not Treasure Key. ChestItemID:[%d], KeyItemID:[%d]" )
						, kChest.dwItemID, kChest.arrKeyItemID[ dwGrade ] );
					return false;
				}

				// Check the key grade
				if( pItemSpec->dwItemLV != dwGrade )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Key Item Grade Invalid. ChestItemID:[%d], KeyItemID:[%d], KeyGrade:[%d], PropKeyGrade:[%d]" )
						, kChest.dwItemID, kChest.arrKeyItemID[ dwGrade ], dwGrade, pItemSpec->dwItemLV );
					return false;
				}

				++dwKeySize;
			}
		}

		// There is no key setting at all
		if( dwKeySize == 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Chest Key Size is Zero. ChestItemID:[%d]" ), kChest.dwItemID );
			return false;
		}

		bool bResult	= m_mapTreasureChest.insert( SpecTreasureChestMap::value_type( kChest.dwItemID, kChest ) ).second;
		if( bResult == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Chest insert failed. ItemID:[%d]" ), kChest.dwItemID );
			return false;
		}
	}


	return true;
}




/************************************************************************/
// Date    : 2012. 05. 17
// Author  : imParkth
// Description : Load the Item/VisGroups.csv file
/************************************************************************/
bool	FLSpecManager::LoadSpecVisGroupList()
{
	FLTable kTable;
	if( kTable.Load( "Item/VisGroups.csv", { { "group", FLColumn::INT, FLColumn::UNIQUE }, { "name", FLColumn::SYMBOL, FLColumn::REQUIRED, "TID_" }, { "vis1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis6", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis7", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis8", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis9", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis10", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "VisGroupList Property Load Failed." ) );
		return false;
	}

	static_assert( MAX_VIS_GROUP_ITEM_COUNT == 10, "VisGroups.csv has vis1 ... vis10" );

	for( const FLRow& kRow : kTable )
	{
		const DWORD dwIndex = static_cast<DWORD>( kRow.Int( "group" ) );

		T_VIS_GROUP_LIST kVisGroup = { 0, };
		T_VIS_GROUP_LIST_BY_ITEM_ID kVisItemID = { 0, };

		kVisItemID.dwVisGroupID = dwIndex;
		kVisGroup.dwVisGroupID = dwIndex;
		kVisGroup.dwGroupName = static_cast<DWORD>( kRow.Symbol( "name" ) );

		DWORD dwData = NULL_ID;
		for( int iIndex = 0; iIndex < MAX_VIS_GROUP_ITEM_COUNT ; ++iIndex )
		{
			dwData = static_cast<DWORD>( kRow.Symbol( Col( "vis", iIndex + 1 ).c_str(), static_cast<int>( NULL_ID ) ) );	// = : no item
			kVisGroup.dwVisID[iIndex] = dwData;

			// If NULL_ID, do not put it in m_mapVisGroupListByVistItemID
			if( NULL_ID == dwData )
				continue;

			kVisItemID.dwVisItemID = dwData;

			bool bGroupResult = m_mapVisGroupListByVisItemID.insert( SpecVisGroupMapByVisItemID::value_type( kVisItemID.dwVisItemID, kVisItemID ) ).second;
			if( false == bGroupResult )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "VisGroupList insert failed. SpecVisGroupMapByVisItemID VisItemID:[%d]" ), kVisItemID.dwVisItemID );
				return false;
			}
		}

		bool bResult = m_mapVisGroupListByGroupID.insert( SpecVisGroupMap::value_type( kVisGroup.dwVisGroupID, kVisGroup ) ).second;
		if( false == bResult )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "VisGroupList insert failed. SpecVisGroupMap VisGroupID:[%d]" ), kVisGroup.dwVisGroupID );
			return false;
		}
	}


	return true;
}


/************************************************************************/
// Date    : 2012. 05. 17
// Author  : imParkth
// Description : Load the Item/VisRequirements.csv file
/************************************************************************/
bool	FLSpecManager::LoadSpecVisCheckList()
{
	FLTable kTable;
	if( kTable.Load( "Item/VisRequirements.csv", { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "group1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "group2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "VisCheckList Property Load Failed." ) );
		return false;
	}

	static_assert( MAX_VIS_CONDITION_COUNT == 2, "VisRequirements.csv has group1, group2" );

	for( const FLRow& kRow : kTable )
	{
		T_VIS_CHECK_LIST kVisCheckList = {0, };

		kVisCheckList.dwVisItemID = static_cast<DWORD>( kRow.Symbol( "item" ) );
		for( int iIndex = 0; iIndex < MAX_VIS_CONDITION_COUNT ; ++iIndex )
			kVisCheckList.dwGroupID[iIndex] = static_cast<DWORD>( kRow.Symbol( Col( "group", iIndex + 1 ).c_str(), static_cast<int>( NULL_ID ) ) );	// = : no prerequisite

		bool bResult = m_mapVisCheckList.insert( SpecVisCheckListMap::value_type( kVisCheckList.dwVisItemID, kVisCheckList ) ).second;
		if( bResult == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "VisCheckList insert failed. VisItemID:[%d]" ), kVisCheckList.dwVisItemID );
			return false;
		}
	}


	return true;
}
