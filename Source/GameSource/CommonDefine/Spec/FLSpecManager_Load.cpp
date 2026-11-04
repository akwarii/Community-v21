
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
	if( kTable.Load( "ItemData/Spec_Item.csv", {
		{ "version", FLColumn::INT }, { "id", FLColumn::SYMBOL }, { "name", FLColumn::STRING }, { "dwNum", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwPackMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemKind1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemKind2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemKind3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwItemJob", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bPermanence", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwUseable", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemSex", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwCost", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwEndurance", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAbrasion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nMaxRepair", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwHanded", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFlag", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwParts", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwPartsub", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bPartsFile", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExclusive", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwBasePartsIgnore", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemLV", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwItemRare", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwShopAble", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nLog", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bCharged", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwLinkKindBullet", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwLinkKind", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMin", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAbilityMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "eItemType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "wItemEatk", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwParry", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwblockRating", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAddSkillMin", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAddSkillMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAtkStyle", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwWeaponType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwItemAtkOrder1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemAtkOrder4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "tmContinuousPain", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nShellQuantity", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwRecoil", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwLoadingTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAdjHitRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "fAttackSpeed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "dwDmgShift", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAttackRange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nProbability", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwDestParam3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDestParam5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAdjParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nAdjParamVal4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nAdjParamVal5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal0", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwChgParamVal3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwChgParamVal5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData10", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nDestData11", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData12", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData13", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nDestData14", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nDestData15", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkill", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillLv", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwActiveSkillRate", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReqMp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqFp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReqDisLV", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReSkill1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReSkillLevel1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReSkill2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReSkillLevel2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillReadyType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSkillReady", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "_dwSkillRange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxElemental", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwSfxObj2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSfxObj5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwUseMotion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwCircleTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExeTarget", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwUseChance", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSpellRegion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSpellType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferStat1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReferStat2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferTarget1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferTarget2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwReferValue1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwReferValue2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSkillType", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nItemResistElecricity", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistFire", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "nItemResistWind", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistWater", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nItemResistEarth", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "nEvildoing", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwExpertLV", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExpertMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSubDefine", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwExp", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwComboStyle", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "fFlightSpeed", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "fFlightLRAngle", FLColumn::FLOAT, FLColumn::NOT_REQUIRED }, { "fFlightTBAngle", FLColumn::FLOAT, FLColumn::NOT_REQUIRED },
		{ "dwFlightLimit", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFFuelReMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAFuelReMax", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwFuelRe", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwLimitLevel1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nReflect", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndAttack1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSndAttack2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "szIcon", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "dwQuestId", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "szTextFileName", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "szCommand", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "nMinLimitLevel", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nMaxLimitLevel", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nItemGroup", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nUseLimitGroup", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "nMaxDuplication", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nEffectValue", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nTargetMinEnchant", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nTargetMaxEnchant", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bResetBind", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nBindCondition", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "nResetBindCondition", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHitActiveSkillId", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwHitActiveSkillLv", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHitActiveSkillProb", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwHitActiveSkillTarget", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDamageActiveSkillId", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwDamageActiveSkillLv", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDamageActiveSkillProb", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwDamageActiveSkillTarget", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwEquipActiveSkillId", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwEquipActiveSkillLv", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwGeneralEnchantMode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwAttributeEnchantMode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwGemEnchantMode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "dwPiercingMode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwRandomOptionMode", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bAbsoluteTime", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwItemGrade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bCanTrade", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwMainCategory", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "dwSubCategory", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bCanHaveServerTransform", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED },
		{ "bCanSavePotion", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bCanLooksChange", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "bIsLooksChangeMaterial", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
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

		tItemSpec.nVer	= nVer;
		tItemSpec.dwID	= dwID;

		CString strName	= kRow.Text( "name" ).c_str();
		strName.TrimRight();

		FLStrcpy( tItemSpec.szName, _countof( tItemSpec.szName ), (LPCSTR)strName );

		tItemSpec.dwNum							= static_cast<DWORD>( kRow.Symbol( "dwNum", NULL_ID ) );
		tItemSpec.dwPackMax						= static_cast<DWORD>( kRow.Symbol( "dwPackMax", NULL_ID ) );
		if( static_cast<int>( tItemSpec.dwPackMax ) <= 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID ITEM PACK MAX. ITEM_ID(%u), dwPackMax(%u) ]" ), tItemSpec.dwID, tItemSpec.dwPackMax );
			return false;
		}
		tItemSpec.dwItemKind1					= static_cast<DWORD>( kRow.Symbol( "dwItemKind1", NULL_ID ) );
		tItemSpec.dwItemKind2					= static_cast<DWORD>( kRow.Symbol( "dwItemKind2", NULL_ID ) );
		tItemSpec.dwItemKind3					= static_cast<DWORD>( kRow.Symbol( "dwItemKind3", NULL_ID ) );

		tItemSpec.dwItemJob						= static_cast<DWORD>( kRow.Symbol( "dwItemJob", NULL_ID ) );
		tItemSpec.bPermanence					= static_cast<BOOL>( kRow.Symbol( "bPermanence", NULL_ID ) != 0 );

		tItemSpec.dwUseable						= static_cast<DWORD>( kRow.Symbol( "dwUseable", NULL_ID ) );
		tItemSpec.dwItemSex						= static_cast<DWORD>( kRow.Symbol( "dwItemSex", NULL_ID ) );
		tItemSpec.dwCost						= static_cast<DWORD>( kRow.Symbol( "dwCost", NULL_ID ) );

		tItemSpec.dwEndurance					= static_cast<DWORD>( kRow.Symbol( "dwEndurance", NULL_ID ) );
		tItemSpec.nAbrasion						= kRow.Symbol( "nAbrasion", NULL_ID );
		tItemSpec.nMaxRepair					= kRow.Symbol( "nMaxRepair", NULL_ID );
		tItemSpec.dwHanded						= static_cast<DWORD>( kRow.Symbol( "dwHanded", NULL_ID ) );
		tItemSpec.dwFlag						= static_cast<DWORD>( kRow.Symbol( "dwFlag", NULL_ID ) );
		if( tItemSpec.dwFlag == NULL_ID )
		{
			tItemSpec.dwFlag = 0;
		}

		tItemSpec.dwParts						= static_cast<DWORD>( kRow.Symbol( "dwParts", NULL_ID ) );
		tItemSpec.dwPartsub						= static_cast<DWORD>( kRow.Symbol( "dwPartsub", NULL_ID ) );
		tItemSpec.bPartsFile					= static_cast<BOOL>( kRow.Symbol( "bPartsFile", NULL_ID ) != 0 );

		tItemSpec.dwExclusive					= static_cast<DWORD>( kRow.Symbol( "dwExclusive", NULL_ID ) );
		tItemSpec.dwBasePartsIgnore				= static_cast<DWORD>( kRow.Symbol( "dwBasePartsIgnore", NULL_ID ) );

		tItemSpec.dwItemLV						= static_cast<DWORD>( kRow.Symbol( "dwItemLV", NULL_ID ) );
		tItemSpec.dwItemRare					= static_cast<DWORD>( kRow.Symbol( "dwItemRare", NULL_ID ) );
		tItemSpec.dwShopAble					= static_cast<DWORD>( kRow.Symbol( "dwShopAble", NULL_ID ) );
		tItemSpec.nLog							= kRow.Symbol( "nLog", NULL_ID );
		tItemSpec.bCharged						= static_cast<BOOL>( kRow.Symbol( "bCharged", NULL_ID ) != 0 );

		tItemSpec.dwLinkKindBullet				= static_cast<DWORD>( kRow.Symbol( "dwLinkKindBullet", NULL_ID ) );
		tItemSpec.dwLinkKind					= static_cast<DWORD>( kRow.Symbol( "dwLinkKind", NULL_ID ) );
		tItemSpec.dwAbilityMin					= static_cast<DWORD>( kRow.Symbol( "dwAbilityMin", NULL_ID ) );
		tItemSpec.dwAbilityMax					= static_cast<DWORD>( kRow.Symbol( "dwAbilityMax", NULL_ID ) );

		tItemSpec.eItemType						= static_cast<SAI79::ePropType>(kRow.Symbol( "eItemType", NULL_ID ));
		tItemSpec.wItemEatk						= static_cast<short>(kRow.Symbol( "wItemEatk", NULL_ID ));
		tItemSpec.dwParry						= static_cast<DWORD>( kRow.Symbol( "dwParry", NULL_ID ) );
		tItemSpec.dwblockRating					= static_cast<DWORD>( kRow.Symbol( "dwblockRating", NULL_ID ) );
		tItemSpec.nAddSkillMin					= kRow.Symbol( "nAddSkillMin", NULL_ID );

		tItemSpec.nAddSkillMax					= kRow.Symbol( "nAddSkillMax", NULL_ID );
		tItemSpec.dwAtkStyle					= static_cast<DWORD>( kRow.Symbol( "dwAtkStyle", NULL_ID ) );
		tItemSpec.dwWeaponType					= static_cast<DWORD>( kRow.Symbol( "dwWeaponType", NULL_ID ) );
		tItemSpec.dwItemAtkOrder1				= static_cast<DWORD>( kRow.Symbol( "dwItemAtkOrder1", NULL_ID ) );
		tItemSpec.dwItemAtkOrder2				= static_cast<DWORD>( kRow.Symbol( "dwItemAtkOrder2", NULL_ID ) );

		tItemSpec.dwItemAtkOrder3				= static_cast<DWORD>( kRow.Symbol( "dwItemAtkOrder3", NULL_ID ) );
		tItemSpec.dwItemAtkOrder4				= static_cast<DWORD>( kRow.Symbol( "dwItemAtkOrder4", NULL_ID ) );
		tItemSpec.tmContinuousPain				= kRow.Symbol( "tmContinuousPain", NULL_ID );
		tItemSpec.nShellQuantity				= kRow.Symbol( "nShellQuantity", NULL_ID );
		tItemSpec.dwRecoil						= static_cast<DWORD>( kRow.Symbol( "dwRecoil", NULL_ID ) );

		tItemSpec.dwLoadingTime					= static_cast<DWORD>( kRow.Symbol( "dwLoadingTime", NULL_ID ) );
		tItemSpec.nAdjHitRate					= kRow.Symbol( "nAdjHitRate", NULL_ID );
		tItemSpec.fAttackSpeed					= kRow.Float( "fAttackSpeed", -1.0f );
		tItemSpec.dwDmgShift					= static_cast<DWORD>( kRow.Symbol( "dwDmgShift", NULL_ID ) );
		tItemSpec.dwAttackRange					= static_cast<DWORD>( kRow.Symbol( "dwAttackRange", NULL_ID ) );

		tItemSpec.nProbability					= kRow.Symbol( "nProbability", NULL_ID );

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.dwDestParam[ Nth ]		= static_cast<DWORD>( kRow.Symbol( Col( "dwDestParam", Nth ).c_str(), NULL_ID ) );
		}

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.nAdjParamVal[ Nth ]		= kRow.Symbol( Col( "nAdjParamVal", Nth ).c_str(), NULL_ID );
		}

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.dwChgParamVal[ Nth ]		= static_cast<DWORD>( kRow.Symbol( Col( "dwChgParamVal", Nth ).c_str(), NULL_ID ) );
		}

		for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
		{
			tItemSpec.nDestData1[ Nth ]			= kRow.Symbol( Col( "nDestData1", Nth ).c_str(), NULL_ID );
		}

//
//
//

		tItemSpec.dwActiveSkill					= static_cast<DWORD>( kRow.Symbol( "dwActiveSkill", NULL_ID ) );
		tItemSpec.dwActiveSkillLv				= static_cast<DWORD>( kRow.Symbol( "dwActiveSkillLv", NULL_ID ) );
		tItemSpec.dwActiveSkillRate				= static_cast<DWORD>( kRow.Symbol( "dwActiveSkillRate", NULL_ID ) );
		tItemSpec.dwReqMp						= static_cast<DWORD>( kRow.Symbol( "dwReqMp", NULL_ID ) );
		tItemSpec.dwReqFp						= static_cast<DWORD>( kRow.Symbol( "dwReqFp", NULL_ID ) );

		tItemSpec.dwReqDisLV					= static_cast<DWORD>( kRow.Symbol( "dwReqDisLV", NULL_ID ) );
		tItemSpec.dwReSkill1					= static_cast<DWORD>( kRow.Symbol( "dwReSkill1", NULL_ID ) );
		tItemSpec.dwReSkillLevel1				= static_cast<DWORD>( kRow.Symbol( "dwReSkillLevel1", NULL_ID ) );
		tItemSpec.dwReSkill2					= static_cast<DWORD>( kRow.Symbol( "dwReSkill2", NULL_ID ) );
		tItemSpec.dwReSkillLevel2				= static_cast<DWORD>( kRow.Symbol( "dwReSkillLevel2", NULL_ID ) );

		tItemSpec.dwSkillReadyType				= static_cast<DWORD>( kRow.Symbol( "dwSkillReadyType", NULL_ID ) );
		tItemSpec.dwSkillReady					= static_cast<DWORD>( kRow.Symbol( "dwSkillReady", NULL_ID ) );
		tItemSpec._dwSkillRange					= static_cast<DWORD>( kRow.Symbol( "_dwSkillRange", NULL_ID ) );
		tItemSpec.dwSfxElemental				= static_cast<DWORD>( kRow.Symbol( "dwSfxElemental", NULL_ID ) );
		tItemSpec.dwSfxObj						= static_cast<DWORD>( kRow.Symbol( "dwSfxObj", NULL_ID ) );

		tItemSpec.dwSfxObj2						= static_cast<DWORD>( kRow.Symbol( "dwSfxObj2", NULL_ID ) );
		tItemSpec.dwSfxObj3						= static_cast<DWORD>( kRow.Symbol( "dwSfxObj3", NULL_ID ) );
		tItemSpec.dwSfxObj4						= static_cast<DWORD>( kRow.Symbol( "dwSfxObj4", NULL_ID ) );
		tItemSpec.dwSfxObj5						= static_cast<DWORD>( kRow.Symbol( "dwSfxObj5", NULL_ID ) );
		tItemSpec.dwUseMotion					= static_cast<DWORD>( kRow.Symbol( "dwUseMotion", NULL_ID ) );

		tItemSpec.dwCircleTime					= static_cast<DWORD>( kRow.Symbol( "dwCircleTime", NULL_ID ) );
		tItemSpec.dwSkillTime					= static_cast<DWORD>( kRow.Symbol( "dwSkillTime", NULL_ID ) );
		tItemSpec.dwExeTarget					= static_cast<DWORD>( kRow.Symbol( "dwExeTarget", NULL_ID ) );
		tItemSpec.dwUseChance					= static_cast<DWORD>( kRow.Symbol( "dwUseChance", NULL_ID ) );
		tItemSpec.dwSpellRegion					= static_cast<DWORD>( kRow.Symbol( "dwSpellRegion", NULL_ID ) );

		tItemSpec.dwSpellType					= static_cast<DWORD>( kRow.Symbol( "dwSpellType", NULL_ID ) );
		tItemSpec.dwReferStat1					= static_cast<DWORD>( kRow.Symbol( "dwReferStat1", NULL_ID ) );
		tItemSpec.dwReferStat2					= static_cast<DWORD>( kRow.Symbol( "dwReferStat2", NULL_ID ) );
		tItemSpec.dwReferTarget1				= static_cast<DWORD>( kRow.Symbol( "dwReferTarget1", NULL_ID ) );
		tItemSpec.dwReferTarget2				= static_cast<DWORD>( kRow.Symbol( "dwReferTarget2", NULL_ID ) );

		tItemSpec.dwReferValue1					= static_cast<DWORD>( kRow.Symbol( "dwReferValue1", NULL_ID ) );
		tItemSpec.dwReferValue2					= static_cast<DWORD>( kRow.Symbol( "dwReferValue2", NULL_ID ) );
		tItemSpec.dwSkillType					= static_cast<DWORD>( kRow.Symbol( "dwSkillType", NULL_ID ) );
		tItemSpec.nItemResistElecricity			= static_cast<int>( kRow.Float( "nItemResistElecricity", -1.0f ) * 100.0f );
		tItemSpec.nItemResistFire	    		= static_cast<int>( kRow.Float( "nItemResistFire", -1.0f ) * 100.0f );

		tItemSpec.nItemResistWind	    		= static_cast<int>( kRow.Float( "nItemResistWind", -1.0f ) * 100.0f );
		tItemSpec.nItemResistWater	    		= static_cast<int>( kRow.Float( "nItemResistWater", -1.0f ) * 100.0f );
		tItemSpec.nItemResistEarth	    		= static_cast<int>( kRow.Float( "nItemResistEarth", -1.0f ) * 100.0f );
		tItemSpec.nEvildoing					= kRow.Symbol( "nEvildoing", NULL_ID );
		tItemSpec.dwExpertLV					= static_cast<DWORD>( kRow.Symbol( "dwExpertLV", NULL_ID ) );

		tItemSpec.dwExpertMax					= static_cast<DWORD>( kRow.Symbol( "dwExpertMax", NULL_ID ) );
		tItemSpec.dwSubDefine					= static_cast<DWORD>( kRow.Symbol( "dwSubDefine", NULL_ID ) );
		tItemSpec.dwExp							= static_cast<DWORD>( kRow.Symbol( "dwExp", NULL_ID ) );
		tItemSpec.dwComboStyle					= static_cast<DWORD>( kRow.Symbol( "dwComboStyle", NULL_ID ) );
		tItemSpec.fFlightSpeed					= kRow.Float( "fFlightSpeed", -1.0f );

		tItemSpec.fFlightLRAngle				= kRow.Float( "fFlightLRAngle", -1.0f );
		tItemSpec.fFlightTBAngle				= kRow.Float( "fFlightTBAngle", -1.0f );
		tItemSpec.dwFlightLimit					= static_cast<DWORD>( kRow.Symbol( "dwFlightLimit", NULL_ID ) );
		tItemSpec.dwFFuelReMax					= static_cast<DWORD>( kRow.Symbol( "dwFFuelReMax", NULL_ID ) );
		tItemSpec.dwAFuelReMax					= static_cast<DWORD>( kRow.Symbol( "dwAFuelReMax", NULL_ID ) );

		tItemSpec.dwFuelRe						= static_cast<DWORD>( kRow.Symbol( "dwFuelRe", NULL_ID ) );
		tItemSpec.dwLimitLevel1					= static_cast<DWORD>( kRow.Symbol( "dwLimitLevel1", NULL_ID ) );
		tItemSpec.nReflect						= kRow.Symbol( "nReflect", NULL_ID );
		tItemSpec.dwSndAttack1					= static_cast<DWORD>( kRow.Symbol( "dwSndAttack1", NULL_ID ) );
		tItemSpec.dwSndAttack2					= static_cast<DWORD>( kRow.Symbol( "dwSndAttack2", NULL_ID ) );

		// szIcon
		FLStrncpy( tItemSpec.szIcon, _countof( tItemSpec.szIcon ), kRow.String( "szIcon" ).c_str(), _countof(tItemSpec.szIcon)-1 );
		tItemSpec.szCommand[sizeof(tItemSpec.szIcon)-1] = 0;

		// dwQuestId
		tItemSpec.dwQuestId						= static_cast<DWORD>( kRow.Symbol( "dwQuestId", NULL_ID ) );

		// szTextFileName
		FLStrcpy( tItemSpec.szTextFileName, _countof( tItemSpec.szTextFileName ), kRow.String( "szTextFileName" ).c_str() );

		// szCommand
		FLStrncpy( tItemSpec.szCommand, _countof( tItemSpec.szCommand ), kRow.Text( "szCommand" ).c_str(), _countof( tItemSpec.szCommand )-1 );
		tItemSpec.szCommand[ _countof(tItemSpec.szCommand)-1 ] = 0;


		tItemSpec.nMinLimitLevel				= kRow.Symbol( "nMinLimitLevel", NULL_ID );
		if( tItemSpec.nMinLimitLevel <= 0 )
		{
			tItemSpec.nMinLimitLevel = 1;
		}
		tItemSpec.nMaxLimitLevel				= kRow.Symbol( "nMaxLimitLevel", NULL_ID );
		if( tItemSpec.nMaxLimitLevel > MAX_CHARACTER_LEVEL )
		{
			tItemSpec.nMaxLimitLevel = MAX_CHARACTER_LEVEL;
		}

		tItemSpec.nItemGroup					= kRow.Symbol( "nItemGroup", NULL_ID );
		tItemSpec.nUseLimitGroup				= kRow.Symbol( "nUseLimitGroup", NULL_ID );

		tItemSpec.nMaxDuplication				= kRow.Symbol( "nMaxDuplication", NULL_ID );
		tItemSpec.nEffectValue					= kRow.Symbol( "nEffectValue", NULL_ID );
		tItemSpec.nTargetMinEnchant				= kRow.Symbol( "nTargetMinEnchant", NULL_ID );
		tItemSpec.nTargetMaxEnchant				= kRow.Symbol( "nTargetMaxEnchant", NULL_ID );


		tItemSpec.bResetBind					= static_cast<BOOL>( kRow.Symbol( "bResetBind", NULL_ID ) != 0 );
		tItemSpec.nBindCondition				= kRow.Symbol( "nBindCondition", NULL_ID );
		tItemSpec.nResetBindCondition			= kRow.Symbol( "nResetBindCondition", NULL_ID );


		tItemSpec.dwHitActiveSkillId			= static_cast<DWORD>( kRow.Symbol( "dwHitActiveSkillId", NULL_ID ) );
		tItemSpec.dwHitActiveSkillLv			= static_cast<DWORD>( kRow.Symbol( "dwHitActiveSkillLv", NULL_ID ) );
		tItemSpec.dwHitActiveSkillProb			= static_cast<DWORD>( kRow.Symbol( "dwHitActiveSkillProb", NULL_ID ) );
		tItemSpec.dwHitActiveSkillTarget		= static_cast<DWORD>( kRow.Symbol( "dwHitActiveSkillTarget", NULL_ID ) );

		tItemSpec.dwDamageActiveSkillId			= static_cast<DWORD>( kRow.Symbol( "dwDamageActiveSkillId", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillLv			= static_cast<DWORD>( kRow.Symbol( "dwDamageActiveSkillLv", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillProb		= static_cast<DWORD>( kRow.Symbol( "dwDamageActiveSkillProb", NULL_ID ) );
		tItemSpec.dwDamageActiveSkillTarget		= static_cast<DWORD>( kRow.Symbol( "dwDamageActiveSkillTarget", NULL_ID ) );

		tItemSpec.dwEquipActiveSkillId			= static_cast<DWORD>( kRow.Symbol( "dwEquipActiveSkillId", NULL_ID ) );
		tItemSpec.dwEquipActiveSkillLv			= static_cast<DWORD>( kRow.Symbol( "dwEquipActiveSkillLv", NULL_ID ) );

		tItemSpec.dwGeneralEnchantMode			= static_cast<DWORD>( kRow.Symbol( "dwGeneralEnchantMode", NULL_ID ) );
		tItemSpec.dwAttributeEnchantMode		= static_cast<DWORD>( kRow.Symbol( "dwAttributeEnchantMode", NULL_ID ) );
		tItemSpec.dwGemEnchantMode				= static_cast<DWORD>( kRow.Symbol( "dwGemEnchantMode", NULL_ID ) );
		tItemSpec.dwPiercingMode				= static_cast<DWORD>( kRow.Symbol( "dwPiercingMode", NULL_ID ) );
		tItemSpec.dwRandomOptionMode			= static_cast<DWORD>( kRow.Symbol( "dwRandomOptionMode", NULL_ID ) );

		tItemSpec.bAbsoluteTime					= static_cast<BOOL>( kRow.Symbol( "bAbsoluteTime", NULL_ID ) != 0 );

		tItemSpec.dwItemGrade					= static_cast<DWORD>( kRow.Symbol( "dwItemGrade", NULL_ID ) );
		if( tItemSpec.dwItemGrade == ITEM_GRADE_NONE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ItemGrade is None. ItemID:[%d], Name:[%s]" ), tItemSpec.dwID, tItemSpec.szName );
			return false;
		}
		tItemSpec.bCanTrade						= static_cast<BOOL>( kRow.Symbol( "bCanTrade", NULL_ID ) != 0 );
		tItemSpec.dwMainCategory				= static_cast<DWORD>( kRow.Symbol( "dwMainCategory", NULL_ID ) );
		tItemSpec.dwSubCategory					= static_cast<DWORD>( kRow.Symbol( "dwSubCategory", NULL_ID ) );
		if( tItemSpec.dwMainCategory == TYPE1_NONE || tItemSpec.dwSubCategory == TYPE2_NONE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Category Value Invalid. ItemID:[%d], Name:[%s], Main:[%d], Sub:[%d]" )
				, tItemSpec.dwID, tItemSpec.szName, tItemSpec.dwMainCategory, tItemSpec.dwSubCategory );
			return false;
		}

		tItemSpec.bCanHaveServerTransform		= static_cast<BOOL>( kRow.Symbol( "bCanHaveServerTransform", NULL_ID ) != 0 );

		tItemSpec.bCanSavePotion				= static_cast<BOOL>( kRow.Symbol( "bCanSavePotion", NULL_ID ) != 0 );

		tItemSpec.bCanLooksChange				= static_cast<BOOL>( kRow.Symbol( "bCanLooksChange", NULL_ID ) != 0 );
		tItemSpec.bIsLooksChangeMaterial		= static_cast<BOOL>( kRow.Symbol( "bIsLooksChangeMaterial", NULL_ID ) != 0 );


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
	if( kTable.Load( "ItemData/TeleportScrollDestinations.csv", { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "x", FLColumn::FLOAT }, { "y", FLColumn::FLOAT }, { "z", FLColumn::FLOAT }, { "name", FLColumn::STRING }, { "comment", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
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
	if( kTable.Load( "WorldData/WorldLayers.csv", { { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "expand", FLColumn::UINT, FLColumn::REQUIRED } } ) == false )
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
	if( kTable.Load( "WorldData/PaidWorlds.csv", { { "index", FLColumn::UINT, FLColumn::UNIQUE }, { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" }, { "x", FLColumn::FLOAT },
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
	if( kTable.Load( "WorldData/PaidWorldTickets.csv", { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "point", FLColumn::INT } } ) == false )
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
	if( kTable.Load( "ItemData/TreasureRewards.csv", { { "key", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "prob_10k", FLColumn::INT }, { "maxQuantity", FLColumn::INT }, { "rollCount", FLColumn::INT }, { "limitCount", FLColumn::INT }, { "notice", FLColumn::INT } } ) == false )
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
		kKey.dwMaxQuantity		= static_cast<DWORD>( kRow.Int( "maxQuantity" ) );
		kKey.dwLoopCount		= static_cast<DWORD>( kRow.Int( "rollCount" ) );
		kKey.dwLimitCount		= static_cast<DWORD>( kRow.Int( "limitCount" ) );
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
	if( kTable.Load( "ItemData/TreasureKeys.csv", { { "chest", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "keyLow", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "keyMedium", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "keyHigh", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Treasure Chest Property Load Failed." ) );
		return false;
	}

	PT_ITEM_SPEC pItemSpec	= NULL;

	static_assert( TREASURE_KEY_MAX == 3, "TreasureKeys.csv has one key column per grade" );
	static const char* s_aszKey[ TREASURE_KEY_MAX ]	= { "keyLow", "keyMedium", "keyHigh" };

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
// Description : Load the ItemData/VisGroups.csv file
/************************************************************************/
bool	FLSpecManager::LoadSpecVisGroupList()
{
	FLTable kTable;
	if( kTable.Load( "ItemData/VisGroups.csv", { { "group", FLColumn::INT, FLColumn::UNIQUE }, { "name", FLColumn::SYMBOL, FLColumn::REQUIRED, "TID_" }, { "vis1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis4", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis5", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis6", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis7", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis8", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis9", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "vis10", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" } } ) == false )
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
// Description : Load the ItemData/VisRequirements.csv file
/************************************************************************/
bool	FLSpecManager::LoadSpecVisCheckList()
{
	FLTable kTable;
	if( kTable.Load( "ItemData/VisRequirements.csv", { { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "group1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED }, { "group2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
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
