
#include "StdAfx.h"
#include "../Common/FLTable.h"
#include <sstream>
#include "FLItemUpgradeBase.h"
#include "../CommonDefine/Packet/FLPacketItemUpgrade.h"
#include <limits>
#undef max


FLItemUpgradeBase::FLItemUpgradeBase()
{
}

FLItemUpgradeBase::~FLItemUpgradeBase()
{
}

bool	FLItemUpgradeBase::CanUpgradeItemLooksChange( FLWSUser* pUser, const FLPacketItemUpgradeLooksChangeReq* pMsg ) const
{
	if( IsValidStateUpgradeItem( pUser, pMsg->dwMainItemObjID ) == false )
	{
		return false;
	}

	FLItemElem* pMainItem		= pUser->m_Inventory.GetAtId( pMsg->dwMainItemObjID );
	FLItemElem* pMaterialItem	= pUser->m_Inventory.GetAtId( pMsg->dwMaterialItemObjID );
	if( IsUsableItem( pMainItem ) == FALSE || IsUsableItem( pMaterialItem ) == FALSE )
	{
		return false;
	}

	const T_ITEM_SPEC* pMainProp		= pMainItem->GetProp();
	const T_ITEM_SPEC* pMaterialProp	= pMaterialItem->GetProp();
	if( pMainProp == NULL || pMaterialProp == NULL )
	{
		return false;
	}

	if( pMainProp->bCanLooksChange == FALSE )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE01 );
		return false;
	}

	if( pMainItem->GetLooksChangeItemID() != 0 || pMaterialItem->GetLooksChangeItemID() != 0 )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE01 );
		return false;
	}

	if( pMaterialProp->bIsLooksChangeMaterial == FALSE )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE08 );
		return false;
	}

	if( ( pMainProp->dwItemKind3 != pMaterialProp->dwItemKind3 ) || ( pMainProp->dwHanded != pMaterialProp->dwHanded ) )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE07 );
		return false;
	}

	/*
	If the original item has a gender, the material item must be the same gender or unisex, and
	if the original item is unisex, the material item must also be unisex.
	*/
	const bool bSexSame = pMainProp->dwItemSex != NULL_ID
		? ( pMainProp->dwItemSex == pMaterialProp->dwItemSex || pMaterialProp->dwItemSex == NULL_ID )
		: ( pMainProp->dwItemSex == pMaterialProp->dwItemSex );

	if( bSexSame == false )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHAGE12 );
		return false;
	}

	if( pUser->m_Inventory.IsEquip( pMaterialItem->m_dwObjId ) == TRUE )
	{
		pUser->AddDefinedText( TID_GAME_EQUIPPUT );
		return false;
	}

	if( pMaterialItem->m_dwKeepTime != 0 || ( pMaterialProp->dwFlag & IP_FLAG_PERIOD ) )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE08 );
		return false;
	}

	return true;
}

bool	FLItemUpgradeBase::CanUpgradeItemLooksInitialize( FLWSUser* pUser, const FLPacketItemUpgradeLooksInitializeReq* pMsg ) const
{
	if( IsValidStateUpgradeItem( pUser, pMsg->dwMainItemObjID ) == false )
	{
		return false;
	}

	FLItemElem* pMainItem		= pUser->m_Inventory.GetAtId( pMsg->dwMainItemObjID );
	FLItemElem* pMaterialItem	= pUser->m_Inventory.GetAtId( pMsg->dwMaterialItemObjID );
	if( IsUsableItem( pMainItem ) == FALSE || IsUsableItem( pMaterialItem ) == FALSE )
	{
		return false;
	}

	const T_ITEM_SPEC* pMainProp		= pMainItem->GetProp();
	const T_ITEM_SPEC* pMaterialProp	= pMaterialItem->GetProp();
	if( pMainProp == NULL || pMaterialProp == NULL )
	{
		return false;
	}

	if( pMainItem->GetLooksChangeItemID() == 0 )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE02 );
		return false;
	}

	if( pMaterialProp->dwItemKind3 != IK3_LOOKRESTOREITEM )
	{
		pUser->AddDefinedText( TID_MMI_LOOKCHANGE09 );
		return false;
	}

	return true;
}

DWORD	FLItemUpgradeBase::DoUpgradeItemLooksChange( FLWSUser* pUser, const FLPacketItemUpgradeLooksChangeReq* pMsg ) const
{
	FLItemElem* pMainItem		= pUser->m_Inventory.GetAtId( pMsg->dwMainItemObjID );
	FLItemElem* pMaterialItem	= pUser->m_Inventory.GetAtId( pMsg->dwMaterialItemObjID );

	pUser->UpdateItem( pMainItem->m_dwObjId, UI_LOOKS_CHANGE, pMaterialItem->m_dwItemId );

	g_DPSrvr.PutItemLog( pUser, "O", "LOOKS_CHANGE", pMainItem );

	// Remove material items
	g_DPSrvr.PutItemLog( pUser, "O", "LOOKS_CHANGE_MATERIAL", pMaterialItem );
	pUser->RemoveItem( pMaterialItem->m_dwObjId, pMaterialItem->m_nItemNum );

	return FSC_ITEMUPGRADE_UPGRADE_SUCCESS;
}

DWORD	FLItemUpgradeBase::DoUpgradeItemLooksInitialize( FLWSUser* pUser, const FLPacketItemUpgradeLooksInitializeReq* pMsg ) const
{
	FLItemElem* pMainItem		= pUser->m_Inventory.GetAtId( pMsg->dwMainItemObjID );
	FLItemElem* pMaterialItem	= pUser->m_Inventory.GetAtId( pMsg->dwMaterialItemObjID );

	pUser->UpdateItem( pMainItem->m_dwObjId, UI_LOOKS_CHANGE, 0 );

	g_DPSrvr.PutItemLog( pUser, "O", "LOOKS_CHANGE_INIT", pMainItem );

	// Remove material items
	g_DPSrvr.PutItemLog( pUser, "O", "LOOKS_CHANGE_INIT_MATERIAL", pMaterialItem );
	pUser->RemoveItem( pMaterialItem->m_dwObjId, 1 );

	return FSC_ITEMUPGRADE_UPGRADE_SUCCESS;
}

/************************************************************************/
/*
*/
/************************************************************************/
namespace
{
	// three item kind columns (an empty cell: 0)
	T_ITEM_KIND ReadItemKind( const FLRow& kRow, const char* szKind1, const char* szKind2, const char* szKind3 )
	{
		T_ITEM_KIND kKind;
		kKind.dwItemKind1	= static_cast<DWORD>( kRow.Symbol( szKind1 ) );
		kKind.dwItemKind2	= static_cast<DWORD>( kRow.Symbol( szKind2 ) );
		kKind.dwItemKind3	= static_cast<DWORD>( kRow.Symbol( szKind3 ) );
		return kKind;
	}

	void SetItemKind( T_ITEM_KIND& rKind, const T_ITEM_KIND& kValue )
	{
		rKind.dwItemKind1	= kValue.dwItemKind1;
		rKind.dwItemKind2	= kValue.dwItemKind2;
		rKind.dwItemKind3	= kValue.dwItemKind3;
	}

	#define UPGRADE_KIND_COLUMNS( prefix )	{ prefix "1", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "IK1_" }, { prefix "2", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "IK2_" }, { prefix "3", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "IK3_" }
}

// ItemData/Upgrade/Enchants.csv (groups of a module and type) + EnchantLevels.csv (their levels 1, 2 ... in order)
bool	FLItemUpgradeBase::LoadEnchantData( const char* szModule, const char* szType, EnchantDataVec & vecEnchantData ) const
{
	FLTable kGroups;
	FLTable kLevels;
	if( kGroups.Load( "ItemData/Upgrade/Enchants.csv", { { "id", FLColumn::INT, FLColumn::UNIQUE }, { "module", FLColumn::STRING }, { "type", FLColumn::STRING },
			UPGRADE_KIND_COLUMNS( "item_kind" ), UPGRADE_KIND_COLUMNS( "material_kind" ), { "remove_penya", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false
		|| kLevels.Load( "ItemData/Upgrade/EnchantLevels.csv", { { "enchant", FLColumn::INT }, { "level", FLColumn::UINT }, { "success_prob_10k", FLColumn::UINT }, { "fail_prob_10k", FLColumn::UINT },
			{ "add_damage_rate", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "add_defense_rate", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "add_atk_dmg_rate", FLColumn::UINT, FLColumn::NOT_REQUIRED } } ) == false )
	{
		RELEASE_BREAK;
		return false;
	}

	const bool bAttribute	= strcmp( szType, "attribute" ) == 0;
	for( const FLRow& kGroup : kGroups )
	{
		if( kGroup.String( "module" ) != szModule || kGroup.String( "type" ) != szType )
			continue;

		T_ENCHANT_DATA kEnchantData;
		SetItemKind( kEnchantData, ReadItemKind( kGroup, "item_kind1", "item_kind2", "item_kind3" ) );
		kEnchantData.kMaterialKind	= ReadItemKind( kGroup, "material_kind1", "material_kind2", "material_kind3" );
		if( bAttribute == true )
			kEnchantData.nAttributeRemovePenya	= kGroup.Int( "remove_penya" );

		const int nGroup	= kGroup.Int( "id" );
		DWORD dwValidLevel	= 0;
		for( const FLRow& kLevel : kLevels )
		{
			if( kLevel.Int( "enchant" ) != nGroup )
				continue;
			const DWORD dwLevel	= kLevel.UInt( "level" );
			if( ++dwValidLevel != dwLevel )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/EnchantLevels.csv row %d: enchant %d level %u, expected %u (levels 1, 2 ... in order) ]" ), (int)kLevel.Index() + 1, nGroup, dwLevel, dwValidLevel );
				RELEASE_BREAK;
				return false;
			}

			T_UPGRADE_PROBABILITY kProb;
			kProb.dwSuccessProb		= kLevel.UInt( "success_prob_10k" );
			kProb.dwFailProb		= kLevel.UInt( "fail_prob_10k" );
			kProb.dwMinusProb		= MAX_UPGRADE_PROB - kProb.dwSuccessProb - kProb.dwFailProb;
			if( kProb.dwSuccessProb + kProb.dwFailProb > MAX_UPGRADE_PROB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/EnchantLevels.csv row %d: success + fail > %u ]" ), (int)kLevel.Index() + 1, MAX_UPGRADE_PROB );
				RELEASE_BREAK;
				return false;
			}
			kEnchantData.mapUpgradeProb.insert( UpgradeProbDataMap::value_type( dwLevel, kProb ) );

			if( bAttribute == true )
			{
				T_ITEM_ABILITY_PROPERTY kAbilityProp;
				kAbilityProp.dwAddDamageRate	= kLevel.UInt( "add_damage_rate" );
				kAbilityProp.dwAddDefenseRate	= kLevel.UInt( "add_defense_rate" );
				kAbilityProp.dwAddAtkDmgRate	= kLevel.UInt( "add_atk_dmg_rate" );
				kEnchantData.mapAbilityPropData.insert( AbilityPropDataMap::value_type( dwLevel, kAbilityProp ) );
			}
		}
		vecEnchantData.push_back( kEnchantData );
	}

	if( vecEnchantData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY %s ENCHANT DATA of %s ]" ), szType, szModule );
		RELEASE_BREAK;
		return false;
	}
	return true;
}

bool	FLItemUpgradeBase::LoadGeneralEnchantData( const char* szModule, EnchantDataVec & vecGeneralEnchantData ) const
{
	return LoadEnchantData( szModule, "general", vecGeneralEnchantData );
}

bool	FLItemUpgradeBase::LoadAttributeEnchantData( const char* szModule, EnchantDataVec & vecAttributeEnchantData ) const
{
	return LoadEnchantData( szModule, "attribute", vecAttributeEnchantData );
}

// ItemData/Upgrade/Piercings.csv + PiercingSizes.csv (sockets 1, 2 ... in order)
bool	FLItemUpgradeBase::LoadPiercingData( const char* szModule, PiercingDataVec & vecPiercingData ) const
{
	FLTable kGroups;
	FLTable kSizes;
	if( kGroups.Load( "ItemData/Upgrade/Piercings.csv", { { "id", FLColumn::INT, FLColumn::UNIQUE }, { "module", FLColumn::STRING },
			UPGRADE_KIND_COLUMNS( "item_kind" ), UPGRADE_KIND_COLUMNS( "material_kind" ), UPGRADE_KIND_COLUMNS( "pierced_kind" ),
			{ "size_increase_penya", FLColumn::INT }, { "item_remove_penya", FLColumn::INT } } ) == false
		|| kSizes.Load( "ItemData/Upgrade/PiercingSizes.csv", { { "piercing", FLColumn::INT }, { "size", FLColumn::UINT }, { "prob_10k", FLColumn::UINT } } ) == false )
	{
		RELEASE_BREAK;
		return false;
	}

	for( const FLRow& kGroup : kGroups )
	{
		if( kGroup.String( "module" ) != szModule )
			continue;

		T_PIERCING_DATA kPiercingData;
		SetItemKind( kPiercingData, ReadItemKind( kGroup, "item_kind1", "item_kind2", "item_kind3" ) );
		kPiercingData.kMaterialKind			= ReadItemKind( kGroup, "material_kind1", "material_kind2", "material_kind3" );
		kPiercingData.kPiercedKind			= ReadItemKind( kGroup, "pierced_kind1", "pierced_kind2", "pierced_kind3" );
		kPiercingData.nSizeIncreasePenya	= kGroup.Int( "size_increase_penya" );
		kPiercingData.nItemRemovePenya		= kGroup.Int( "item_remove_penya" );

		const int nGroup	= kGroup.Int( "id" );
		DWORD dwValidSize	= 0;
		for( const FLRow& kSize : kSizes )
		{
			if( kSize.Int( "piercing" ) != nGroup )
				continue;
			const DWORD dwSize	= kSize.UInt( "size" );
			T_UPGRADE_PROBABILITY kProb;
			kProb.dwSuccessProb	= kSize.UInt( "prob_10k" );
			if( ++dwValidSize != dwSize || kProb.dwSuccessProb > MAX_UPGRADE_PROB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/PiercingSizes.csv row %d: piercing %d size %u (sizes 1, 2 ... in order, prob_10k up to %u) ]" ), (int)kSize.Index() + 1, nGroup, dwSize, MAX_UPGRADE_PROB );
				RELEASE_BREAK;
				return false;
			}
			kPiercingData.mapSizeProb.insert( UpgradeProbDataMap::value_type( dwSize, kProb ) );
		}
		vecPiercingData.push_back( kPiercingData );
	}

	if( vecPiercingData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY PIERCING DATA of %s ]" ), szModule );
		RELEASE_BREAK;
		return false;
	}
	return true;
}

// ItemData/Upgrade/DstValues.csv (the values of each stat) + RandomOptions.csv, RandomOptionSizes.csv, RandomOptionDsts.csv
bool	FLItemUpgradeBase::LoadRandomOptionExtensionData( const char* szModule, DstParameterDataMap & mapDstParameterData, RandomOptionDataVec & vecRandomOptionData ) const
{
	FLTable kValues;
	FLTable kGroups;
	FLTable kSizes;
	FLTable kDsts;
	if( kValues.Load( "ItemData/Upgrade/DstValues.csv", { { "module", FLColumn::STRING }, { "dst", FLColumn::SYMBOL, FLColumn::REQUIRED, "DST_" }, { "value", FLColumn::INT },
			{ "prob_1b", FLColumn::UINT }, { "retry_prob_1b", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "dummy_prob_1b", FLColumn::UINT, FLColumn::NOT_REQUIRED } } ) == false
		|| kGroups.Load( "ItemData/Upgrade/RandomOptions.csv", { { "id", FLColumn::INT, FLColumn::UNIQUE }, { "module", FLColumn::STRING },
			UPGRADE_KIND_COLUMNS( "item_kind" ), UPGRADE_KIND_COLUMNS( "material_kind" ), { "generate_penya", FLColumn::INT }, { "dummy_size", FLColumn::UINT } } ) == false
		|| kSizes.Load( "ItemData/Upgrade/RandomOptionSizes.csv", { { "random_option", FLColumn::INT }, { "size", FLColumn::UINT }, { "prob_10k", FLColumn::UINT } } ) == false
		|| kDsts.Load( "ItemData/Upgrade/RandomOptionDsts.csv", { { "random_option", FLColumn::INT }, { "dst", FLColumn::SYMBOL, FLColumn::REQUIRED, "DST_" },
			{ "prob_10k", FLColumn::UINT }, { "retry_prob_10k", FLColumn::UINT, FLColumn::NOT_REQUIRED }, { "dummy_prob_10k", FLColumn::UINT, FLColumn::NOT_REQUIRED } } ) == false )
	{
		RELEASE_BREAK;
		return false;
	}

	for( const FLRow& kValue : kValues )
	{
		if( kValue.String( "module" ) != szModule )
			continue;
		const int nDstID		= kValue.Symbol( "dst" );
		const int nAdjValue		= kValue.Int( "value" );
		const DWORD dwProb		= kValue.UInt( "prob_1b" );
		const DWORD dwRetryProb	= kValue.UInt( "retry_prob_1b" );
		const DWORD dwDummyProb	= kValue.UInt( "dummy_prob_1b" );
		if( nDstID <= 0 || nDstID >= std::numeric_limits<WORD>::max() || nAdjValue == 0 || nAdjValue >= std::numeric_limits<short>::max()
			|| dwProb > MAX_RANDOMOPTION_PROB || dwRetryProb > MAX_RANDOMOPTION_PROB || dwDummyProb > MAX_RANDOMOPTION_PROB )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/DstValues.csv row %d: invalid dst, value (not 0) or chance (up to %u) ]" ), (int)kValue.Index() + 1, MAX_RANDOMOPTION_PROB );
			RELEASE_BREAK;
			return false;
		}

		T_DST_PARAMETER_DATA& kDstParameterData	= mapDstParameterData[ static_cast<WORD>( nDstID ) ];
		kDstParameterData.wDstID	= static_cast<WORD>( nDstID );
		T_ADJ_PROBABILITY kAdjProb;
		kAdjProb.shAdjValue			= static_cast<short>( nAdjValue );
		kAdjProb.dwProb				= dwProb;
		kDstParameterData.vecAdjProb.push_back( kAdjProb );
		kAdjProb.dwProb				= dwRetryProb;
		kDstParameterData.vecRetryAdjProb.push_back( kAdjProb );
		kAdjProb.dwProb				= dwDummyProb;
		kDstParameterData.vecDummyAdjProb.push_back( kAdjProb );
	}
	if( mapDstParameterData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY DST PARAMETER DATA of %s ]" ), szModule );
		RELEASE_BREAK;
		return false;
	}

	for( const FLRow& kGroup : kGroups )
	{
		if( kGroup.String( "module" ) != szModule )
			continue;

		T_RANDOMOPTION_DATA kRandomOptionData;
		SetItemKind( kRandomOptionData, ReadItemKind( kGroup, "item_kind1", "item_kind2", "item_kind3" ) );
		kRandomOptionData.kMaterialKind					= ReadItemKind( kGroup, "material_kind1", "material_kind2", "material_kind3" );
		kRandomOptionData.nRandomOptionGeneratePenya	= kGroup.Int( "generate_penya" );
		kRandomOptionData.dwDummyRandomOptionSize		= kGroup.UInt( "dummy_size" );

		const int nGroup	= kGroup.Int( "id" );
		DWORD dwValidSize	= 0;
		for( const FLRow& kSize : kSizes )
		{
			if( kSize.Int( "random_option" ) != nGroup )
				continue;
			const DWORD dwSize	= kSize.UInt( "size" );
			T_UPGRADE_PROBABILITY kProb;
			kProb.dwSuccessProb	= kSize.UInt( "prob_10k" );
			if( ++dwValidSize != dwSize || dwSize > MAX_RANDOMOPTION_GENERAL_GENERATE_SIZE || kProb.dwSuccessProb > MAX_UPGRADE_PROB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/RandomOptionSizes.csv row %d: random option %d size %u (sizes 1, 2 ... in order up to %u, prob_10k up to %u) ]" ),
					(int)kSize.Index() + 1, nGroup, dwSize, MAX_RANDOMOPTION_GENERAL_GENERATE_SIZE, MAX_UPGRADE_PROB );
				RELEASE_BREAK;
				return false;
			}
			kRandomOptionData.mapSizeProb.insert( UpgradeProbDataMap::value_type( dwSize, kProb ) );
		}

		for( const FLRow& kDst : kDsts )
		{
			if( kDst.Int( "random_option" ) != nGroup )
				continue;
			const int nDstID		= kDst.Symbol( "dst" );
			const DWORD dwProb		= kDst.UInt( "prob_10k" );
			const DWORD dwRetryProb	= kDst.UInt( "retry_prob_10k" );
			const DWORD dwDummyProb	= kDst.UInt( "dummy_prob_10k" );
			if( nDstID <= 0 || nDstID >= std::numeric_limits<WORD>::max() || mapDstParameterData.find( static_cast<WORD>( nDstID ) ) == mapDstParameterData.end()
				|| dwProb > MAX_UPGRADE_PROB || dwRetryProb > MAX_UPGRADE_PROB || dwDummyProb > MAX_UPGRADE_PROB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/RandomOptionDsts.csv row %d: dst without values in DstValues.csv for %s, or chance over %u ]" ), (int)kDst.Index() + 1, szModule, MAX_UPGRADE_PROB );
				RELEASE_BREAK;
				return false;
			}
			T_DST_PROBABILITY kDstProb;
			kDstProb.wDstID	= static_cast<WORD>( nDstID );
			kDstProb.dwProb	= dwProb;
			kRandomOptionData.vecDstProb.push_back( kDstProb );
			kDstProb.dwProb	= dwRetryProb;
			kRandomOptionData.vecRetryDstProb.push_back( kDstProb );
			kDstProb.dwProb	= dwDummyProb;
			kRandomOptionData.vecDummyDstProb.push_back( kDstProb );
		}

		if( kRandomOptionData.mapSizeProb.empty() == true || kRandomOptionData.vecDstProb.empty() == true )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/RandomOptions.csv: random option %d of %s has no sizes or no dsts ]" ), nGroup, szModule );
			RELEASE_BREAK;
			return false;
		}
		vecRandomOptionData.push_back( kRandomOptionData );
	}

	if( vecRandomOptionData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY RANDOM OPTION DATA of %s ]" ), szModule );
		RELEASE_BREAK;
		return false;
	}
	return true;
}

// ItemData/Upgrade/Combines.csv: options = names of what is carried over
bool	FLItemUpgradeBase::LoadCombineData( const char* szModule, CombineDataVec & vecCombineData ) const
{
	if( _GetContentState( CT_COMPOSE_TWOWEAPON19 ) == CS_NOT_SUPPORTED )
	{
		return false;
	}

	FLTable kTable;
	if( kTable.Load( "ItemData/Upgrade/Combines.csv", { { "module", FLColumn::STRING }, UPGRADE_KIND_COLUMNS( "item_kind" ), { "options", FLColumn::STRING },
		{ "success_prob_10k", FLColumn::UINT }, { "initialize_penya", FLColumn::INT } } ) == false )
	{
		RELEASE_BREAK;
		return false;
	}

	static const struct { const char* szName; DWORD dwBit; } s_aOption[] = { { "enchant_general", 1 }, { "piercing_general", 8 }, { "random_option_origin", 16 }, { "random_option_extension", 32 } };
	for( const FLRow& kRow : kTable )
	{
		if( kRow.String( "module" ) != szModule )
			continue;

		T_COMBINE_DATA kCombineData;
		SetItemKind( kCombineData, ReadItemKind( kRow, "item_kind1", "item_kind2", "item_kind3" ) );
		std::istringstream kOptions( kRow.String( "options" ) );
		std::string strOption;
		while( kOptions >> strOption )
		{
			size_t i = 0;
			while( i < _countof( s_aOption ) && strOption != s_aOption[ i ].szName )
				++i;
			if( i == _countof( s_aOption ) )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/Combines.csv row %d options: unknown %s ]" ), (int)kRow.Index() + 1, strOption.c_str() );
				RELEASE_BREAK;
				return false;
			}
			kCombineData.dwCombineOption	+= s_aOption[ i ].dwBit;
		}
		kCombineData.dwSuccessProb		= kRow.UInt( "success_prob_10k" );
		kCombineData.nInitializePenya	= kRow.Int( "initialize_penya" );
		if( kCombineData.dwCombineOption == 0 || kCombineData.dwSuccessProb > MAX_UPGRADE_PROB || kCombineData.nInitializePenya < 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ ItemData/Upgrade/Combines.csv row %d: no option, chance over %u or a negative cost ]" ), (int)kRow.Index() + 1, MAX_UPGRADE_PROB );
			RELEASE_BREAK;
			return false;
		}
		vecCombineData.push_back( kCombineData );
	}

	if( vecCombineData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY COMBINE DATA of %s ]" ), szModule );
		RELEASE_BREAK;
		return false;
	}
	return true;
}

#ifdef CARD_UPGRADE_SYSTEM
// ItemData/Upgrade/CardCombines.csv
bool	FLItemUpgradeBase::LoadCardCombineData( const char* szModule, CardCombineDataVec & vecCardCombineData ) const
{
	if( _GetContentState( CT_COMPOSE_TWOWEAPON19 ) == CS_NOT_SUPPORTED )
	{
		return false;
	}

	FLTable kTable;
	if( kTable.Load( "ItemData/Upgrade/CardCombines.csv", { { "module", FLColumn::STRING }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "success_prob_10k", FLColumn::UINT },
		{ "note", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
	{
		RELEASE_BREAK;
		return false;
	}

	for( const FLRow& kRow : kTable )
	{
		if( kRow.String( "module" ) != szModule )
			continue;
		T_CARD_COMBINE_DATA kCardCombineData;
		kCardCombineData.dwItemIndex	= static_cast<DWORD>( kRow.Symbol( "item" ) );
		kCardCombineData.dwSuccessProb	= kRow.UInt( "success_prob_10k" );
		vecCardCombineData.push_back( kCardCombineData );
	}

	if( vecCardCombineData.empty() == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ EMPTY CARD COMBINE DATA of %s ]" ), szModule );
		RELEASE_BREAK;
		return false;
	}
	return true;
}
#endif	// CARD_UPGRADE_SYSTEM
const T_ENCHANT_DATA*	FLItemUpgradeBase::GetEnchantData( const T_ITEM_SPEC* pItemSpec, const EnchantDataVec & vecEnchantData ) const
{
	if( pItemSpec == NULL )
	{
		return NULL;
	}

	for( EnchantDataVec::const_iterator pos = vecEnchantData.begin(); pos != vecEnchantData.end(); ++pos )
	{
		if( pos->dwItemKind1 == pItemSpec->dwItemKind1
			&& ( pos->dwItemKind2 == pItemSpec->dwItemKind2 || pos->dwItemKind2 == IK2_NONE )
			&& ( pos->dwItemKind3 == pItemSpec->dwItemKind3 || pos->dwItemKind3 == IK3_NONE ) )
		{
			return &( *pos );
		}
	}

	return NULL;
}

const T_PIERCING_DATA*	FLItemUpgradeBase::GetPiercingData( const T_ITEM_SPEC* pItemSpec, const PiercingDataVec & vecPiercingData ) const
{
	if( pItemSpec == NULL )
	{
		return NULL;
	}

	for( PiercingDataVec::const_iterator pos = vecPiercingData.begin(); pos != vecPiercingData.end(); ++pos )
	{
		if( pos->dwItemKind1 == pItemSpec->dwItemKind1
			&& ( pos->dwItemKind2 == pItemSpec->dwItemKind2 || pos->dwItemKind2 == IK2_NONE )
			&& ( pos->dwItemKind3 == pItemSpec->dwItemKind3 || pos->dwItemKind3 == IK3_NONE ) )
		{
			return &( *pos );
		}
	}

	return NULL;
}

const T_RANDOMOPTION_DATA*	FLItemUpgradeBase::GetRandomOptionData( const T_ITEM_SPEC* pItemSpec, const RandomOptionDataVec & vecRandomOptionData ) const
{
	if( pItemSpec == NULL )
	{
		return NULL;
	}

	for( RandomOptionDataVec::const_iterator pos = vecRandomOptionData.begin(); pos != vecRandomOptionData.end(); ++pos )
	{
		if( pos->dwItemKind1 == pItemSpec->dwItemKind1
			&& ( pos->dwItemKind2 == pItemSpec->dwItemKind2 || pos->dwItemKind2 == IK2_NONE )
			&& ( pos->dwItemKind3 == pItemSpec->dwItemKind3 || pos->dwItemKind3 == IK3_NONE ) )
		{
			return &( *pos );
		}
	}

	return NULL;
}

const T_DST_PARAMETER_DATA*	FLItemUpgradeBase::GetDstParameterData( const WORD wDstID, const DstParameterDataMap & mapDstParameterData ) const
{
	DstParameterDataMap::const_iterator kCItr = mapDstParameterData.find( wDstID );
	if( kCItr != mapDstParameterData.end() )
	{
		return &( kCItr->second );
	}

	return NULL;
}

const T_COMBINE_DATA*	FLItemUpgradeBase::GetCombineData( const T_ITEM_SPEC* pItemSpec, const CombineDataVec & vecCombineData ) const
{
	if( pItemSpec == NULL )
	{
		return NULL;
	}

	for( CombineDataVec::const_iterator pos = vecCombineData.begin(); pos != vecCombineData.end(); ++pos )
	{
		if( pos->dwItemKind1 == pItemSpec->dwItemKind1
			&& ( pos->dwItemKind2 == pItemSpec->dwItemKind2 || pos->dwItemKind2 == IK2_NONE )
			&& ( pos->dwItemKind3 == pItemSpec->dwItemKind3 || pos->dwItemKind3 == IK3_NONE ) )
		{
			return &( *pos );
		}
	}

	return NULL;
}
#ifdef CARD_UPGRADE_SYSTEM
const T_CARD_COMBINE_DATA*	FLItemUpgradeBase::GetCardCombineData( const T_ITEM_SPEC* pItemSpec, const CardCombineDataVec & vecCardCombineData ) const
{
	if( pItemSpec == NULL )
	{
		return NULL;
	}

	for( CardCombineDataVec::const_iterator pos = vecCardCombineData.begin(); pos != vecCardCombineData.end(); ++pos )
	{
		if( pos->dwItemIndex == pItemSpec->dwID )
		{
			return &( *pos );
		}
	}

	return NULL;
}
#endif	// CARD_UPGRADE_SYSTEM
DWORD	FLItemUpgradeBase::DetermineRandomOptionSize( const UpgradeProbDataMap & mapSizeProb ) const
{
	DWORD dwRandomOptionSize = 0;

	if( mapSizeProb.empty() == true )
	{
		return dwRandomOptionSize;
	}

	const DWORD dwRandomProb = ::xRandom( MAX_UPGRADE_PROB );

	for( UpgradeProbDataMap::const_reverse_iterator pos = mapSizeProb.rbegin(); pos != mapSizeProb.rend(); ++pos )
	{
		if( dwRandomProb < pos->second.dwSuccessProb )
		{
			dwRandomOptionSize = pos->first;
			break;
		}
	}

	return dwRandomOptionSize;
}

WORD	FLItemUpgradeBase::DetermineRandomOptionDst( const DSTProbVec & vecDstProb ) const
{
	WORD wDstID	= 0;

	if( vecDstProb.empty() == true )
	{
		return wDstID;
	}

	const DWORD dwRandomProb = ::xRandom( MAX_UPGRADE_PROB );

	for( DSTProbVec::const_iterator pos = vecDstProb.begin(); pos != vecDstProb.end(); ++pos )
	{
		if( dwRandomProb < pos->dwProb )
		{
			wDstID	= pos->wDstID;
			break;
		}
	}

	return wDstID;
}

short	FLItemUpgradeBase::DetermineRandomOptionAdjValue( const ADJProbVec & vecAdjProb, const bool bDecreaseAdjValue ) const
{
	short shAdjValue	= 0;

	if( vecAdjProb.empty() == true )
	{
		return shAdjValue;
	}

	const DWORD dwRandomProb = ::xRandom( MAX_RANDOMOPTION_PROB );

	short shPrevAdjValue = 0;
	for( ADJProbVec::const_iterator pos = vecAdjProb.begin(); pos != vecAdjProb.end(); ++pos )
	{
		if( dwRandomProb < pos->dwProb )
		{
			shAdjValue = bDecreaseAdjValue == true ? shPrevAdjValue : pos->shAdjValue;
		}

		if( shAdjValue != 0 )
		{
			break;
		}

		shPrevAdjValue = pos->shAdjValue;
	}

	return shAdjValue;
}

bool	FLItemUpgradeBase::SetRandomOptionExtension( FLItemElem & kItemElem, const RandomOptionDataVec & vecRandomOptionData, const DstParameterDataMap & mapDstParameterData ) const
{
	const T_ITEM_SPEC* pItemSpec	= g_xSpecManager->GetSpecItem( kItemElem.m_dwItemId );
	if( pItemSpec == NULL )
	{
		return false;
	}

	const T_RANDOMOPTION_DATA* pRandomOptionData = GetRandomOptionData( pItemSpec, vecRandomOptionData );
	if( pRandomOptionData == NULL )
	{
		return false;
	}

	const DWORD dwSize = DetermineRandomOptionSize( pRandomOptionData->mapSizeProb );
	if( dwSize == 0 )
	{
		return false;
	}

	FLRandomOption kRandomOptionBackup;
	kItemElem.GetRandomOption( kRandomOptionBackup );

	kItemElem.InitializeRandomOptionExtension();

	for( DWORD dwIndex = 0; dwIndex < dwSize; ++dwIndex )
	{
		T_RANDOMOPTION_EXT  kRandomOption;

		kRandomOption.wDstID	= DetermineRandomOptionDst( pRandomOptionData->vecDstProb );

		const T_DST_PARAMETER_DATA* pDstParameterData = GetDstParameterData( kRandomOption.wDstID, mapDstParameterData );
		if( pDstParameterData == NULL )
		{
			kItemElem.CopyRandomOption( kRandomOptionBackup );
			return false;
		}

		kRandomOption.shAdjValue = DetermineRandomOptionAdjValue( pDstParameterData->vecAdjProb, false );

		if( kItemElem.SetRandomOptionExtension( kRandomOption ) == false )
		{
			kItemElem.CopyRandomOption( kRandomOptionBackup );
			return false;
		}
	}

	return true;
}

bool	FLItemUpgradeBase::SetNewRandomOptionExtension( FLItemElem & kItemElem, const RandomOptionDataVec & vecRandomOptionData, const DstParameterDataMap & mapDstParameterData ) const
{
	const T_ITEM_SPEC* pItemSpec	= g_xSpecManager->GetSpecItem( kItemElem.m_dwItemId );
	if( pItemSpec == NULL )
	{
		return false;
	}

	const T_RANDOMOPTION_DATA* pRandomOptionData = GetRandomOptionData( pItemSpec, vecRandomOptionData );
	if( pRandomOptionData == NULL )
	{
		return false;
	}

	const DWORD dwSize = DetermineRandomOptionSize( pRandomOptionData->mapSizeProb );
	if( dwSize == 0 )
	{
		return false;
	}

	FLRandomOption kRandomOptionBackup;
	kItemElem.GetRandomOption( kRandomOptionBackup );

	const DWORD dwDecreaseNth = ::xRandom( dwSize );

	kItemElem.InitializeNewRandomOptionExtension();

	for( DWORD dwIndex = 0; dwIndex < dwSize; ++dwIndex )
	{
		T_RANDOMOPTION_EXT  kRandomOption;

		kRandomOption.wDstID	= DetermineRandomOptionDst( pRandomOptionData->vecDstProb );

		const T_DST_PARAMETER_DATA* pDstParameterData = GetDstParameterData( kRandomOption.wDstID, mapDstParameterData );
		if( pDstParameterData == NULL )
		{
			kItemElem.CopyRandomOption( kRandomOptionBackup );
			return false;
		}

		const bool bDecreaseAdjValue = ( dwDecreaseNth == dwIndex ) ? true : false;

		kRandomOption.shAdjValue = DetermineRandomOptionAdjValue( pDstParameterData->vecAdjProb, bDecreaseAdjValue );

		if( kItemElem.SetNewRandomOptionExtension( kRandomOption ) == false )
		{
			kItemElem.CopyRandomOption( kRandomOptionBackup );
			return false;
		}
	}

	return true;
}

bool	FLItemUpgradeBase::SetRetryRandomOptionExtension( FLItemElem & kItemElem, const BYTE byIndex, const RandomOptionDataVec & vecRandomOptionData, const DstParameterDataMap & mapDstParameterData ) const
{
	const T_ITEM_SPEC* pItemSpec	= g_xSpecManager->GetSpecItem( kItemElem.m_dwItemId );
	if( pItemSpec == NULL )
	{
		return false;
	}

	const T_RANDOMOPTION_DATA* pRandomOptionData = GetRandomOptionData( pItemSpec, vecRandomOptionData );
	if( pRandomOptionData == NULL )
	{
		return false;
	}

	FLRandomOption kRandomOptionBackup;
	kItemElem.GetRandomOption( kRandomOptionBackup );

	kItemElem.InitializeRandomOptionExtension();

	const DWORD dwSize	= kRandomOptionBackup.GetRandomOptionExtensionSize();

	for( DWORD dwIndex = 0; dwIndex < dwSize; ++dwIndex )
	{
		T_RANDOMOPTION_EXT  kRandomOption;

		if( dwIndex == byIndex )
		{
			kRandomOption.wDstID		= DetermineRandomOptionDst( pRandomOptionData->vecRetryDstProb );

			const T_DST_PARAMETER_DATA* pDstParameterData = GetDstParameterData( kRandomOption.wDstID, mapDstParameterData );
			if( pDstParameterData == NULL )
			{
				kItemElem.CopyRandomOption( kRandomOptionBackup );
				return false;
			}

			kRandomOption.shAdjValue	= DetermineRandomOptionAdjValue( pDstParameterData->vecRetryAdjProb, false );
		}
		else
		{
			kRandomOption.wDstID		= kRandomOptionBackup.GetRandomOptionExtensionDstID( dwIndex );
			kRandomOption.shAdjValue	= kRandomOptionBackup.GetRandomOptionExtensionAdjValue( dwIndex );
		}

		if( kItemElem.SetRandomOptionExtension( kRandomOption ) == false )
		{
			kItemElem.CopyRandomOption( kRandomOptionBackup );
			return false;
		}
	}

	return true;
}

bool	FLItemUpgradeBase::SetDummyRandomOptionExtension( RandomOptionExtensionVec & vecDummyRandomOption, const FLItemElem & kItemElem, const RandomOptionDataVec & vecRandomOptionData, const DstParameterDataMap & mapDstParameterData ) const
{
	const T_ITEM_SPEC* pItemSpec	= g_xSpecManager->GetSpecItem( kItemElem.m_dwItemId );
	if( pItemSpec == NULL )
	{
		return false;
	}

	const T_RANDOMOPTION_DATA* pRandomOptionData = GetRandomOptionData( pItemSpec, vecRandomOptionData );
	if( pRandomOptionData == NULL )
	{
		return false;
	}

	vecDummyRandomOption.clear();

	for( DWORD dwIndex = 0; dwIndex < pRandomOptionData->dwDummyRandomOptionSize; ++dwIndex )
	{
		T_RANDOMOPTION_EXT  kRandomOption;

		kRandomOption.byIndex		= static_cast<BYTE>( dwIndex );
		kRandomOption.wDstID		= DetermineRandomOptionDst( pRandomOptionData->vecDummyDstProb );

		const T_DST_PARAMETER_DATA* pDstParameterData = GetDstParameterData( kRandomOption.wDstID, mapDstParameterData );
		if( pDstParameterData == NULL )
		{
			return false;
		}

		kRandomOption.shAdjValue	= DetermineRandomOptionAdjValue( pDstParameterData->vecDummyAdjProb, false );

		vecDummyRandomOption.push_back( kRandomOption );
	}

	if( vecDummyRandomOption.empty() == true )
	{
		return false;
	}

	return true;
}

bool	FLItemUpgradeBase::IsValidStateUpgradeItem( FLWSUser* pUser, const DWORD dwMainItemObjID, const DWORD dwUpgradeType ) const
{
	if( IsValidObj( pUser ) == FALSE )
	{
		return false;
	}

	if( pUser->IsDie() == TRUE )
	{
		return false;
	}

	if( pUser->m_bAllAction == FALSE )
	{
		return false;
	}

	CWorld* pWorld = pUser->GetWorld();
	if( pWorld == NULL || pWorld->GetID() == WI_WORLD_QUIZ )
	{
		pUser->AddDefinedText( TID_GAME_LIMITZONE_USE );
		return false;
	}

	if( pUser->m_vtInfo.GetOther() != NULL || pUser->m_vtInfo.VendorIsVendor() == TRUE )
	{
		pUser->AddDefinedText( TID_GAME_TRADELIMITUSING );
		return false;
	}

	FLItemElem* pItemElem	= pUser->m_Inventory.GetAtId( dwMainItemObjID );
	if( IsUsableItem( pItemElem ) == FALSE )
	{
		return false;
	}

	const T_ITEM_SPEC* pItemSpec	= g_xSpecManager->GetSpecItem( pItemElem->m_dwItemId );
	if( pItemSpec == NULL )
	{
		return false;
	}

	if( dwUpgradeType != NULL_ID && pItemSpec->IsUpgradeAble( dwUpgradeType ) == FALSE )
	{
		pUser->AddDefinedText( TID_GAME_NOTEQUALITEM );
		return false;
	}

	if( pItemElem->IsFlag( FLItemElem::period ) == TRUE || pItemElem->IsFlag( FLItemElem::expired ) == TRUE )
	{
		pUser->AddDefinedText( TID_GAME_NOTEQUALITEM );
		return false;
	}

	if( pItemElem->m_nResistSMItemId != 0 )
	{
		pUser->AddDefinedText( TID_GAME_NOTUPGRADE );
		return false;
	}

	if( pUser->m_Inventory.IsEquip( pItemElem->m_dwObjId ) == TRUE )
	{
		pUser->AddDefinedText( TID_GAME_EQUIPPUT );
		return false;
	}

	return true;
}
