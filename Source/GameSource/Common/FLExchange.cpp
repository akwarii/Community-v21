#include "StdAfx.h"
#include "FLToml.h"
#include "FLExchange.h"
#include <defineNeuz.h>

#ifdef __WORLDSERVER
#include "../WorldServer/FLItemUpgradeManager.h"
#endif // __WORLDSERVER

#define MAX_ITEMDRAWCOUNT		15
#define MAX_ITEMQUANTITYCOUNT	1000000

FLExchange::FLExchange()
{

}

FLExchange::~FLExchange()
{
	Clear();
}

void	FLExchange::Clear()
{
	for( ExchangeDataItr kItr = m_mapExchange.begin(); kItr != m_mapExchange.end(); ++kItr )
	{
		for( ExchangeItemListItr kItr2 = kItr->second.mapExchangeItemList.begin(); kItr2 != kItr->second.mapExchangeItemList.end(); ++kItr2 )
		{
			kItr2->second.vecResultMsgTextID.clear();
			kItr2->second.mapConditionItem.clear();
			kItr2->second.mapPaymentItem.clear();
		}

		kItr->second.vecDesciprtionTextID.clear();
		kItr->second.mapExchangeItemList.clear();
	}

	m_mapExchange.clear();
}

bool	FLExchange::CheckExchangeData()
{
	//	BEGIN120201
	for( ExchangeDataCItr posExchangeData = m_mapExchange.begin(); posExchangeData != m_mapExchange.end(); ++posExchangeData )
	{
		const DWORD	dwMenuID								= posExchangeData->first;
		const T_EXCHANGE_DATA kExchangeData					= posExchangeData->second;

		for( ExchangeItemListCItr posExchangeItemList = kExchangeData.mapExchangeItemList.begin(); posExchangeItemList != kExchangeData.mapExchangeItemList.end(); ++posExchangeItemList )
		{
			const T_EXCHANGE_ITEM_LIST kExchangeItemList	= posExchangeItemList->second;

			if( kExchangeItemList.byExchangeType <= EXCHANGE_TYPE_NONE || kExchangeItemList.byExchangeType >= EXCHANGE_TYPE_MAX )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID EXCHANGE TYPE. MMI_ID(%u), TYPE(%d) ]" ), dwMenuID, kExchangeItemList.byExchangeType );
				FLASSERT( 0 );
				return false;
			}

			//////////////////////////////////////////////////////////////////////////
			// Check whether refining is possible
#ifdef __WORLDSERVER
			if( kExchangeItemList.byExchangeType == EXCHANGE_TYPE_ENCHANT_ITEM )
			{
				for( ExchangeItemCItr pos = kExchangeItemList.mapConditionItem.begin(); pos != kExchangeItemList.mapConditionItem.end(); ++pos )
				{
					const T_EXCHANGE_ITEM kExchangeItemData		= pos->second;

					const DWORD dwMaxGeneralEnchantLevel		= g_pItemUpgradeManager->GetMaxSizeGeneralEnchant( kExchangeItemData.dwItemID );
					if( dwMaxGeneralEnchantLevel < kExchangeItemData.dwMaxGeneralEnchant )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID GENERAL ENCHANT LEVEL. MMI_ID(%u), COND_ITEM_ID(%u) ]" ), dwMenuID, kExchangeItemData.dwItemID );
						FLASSERT( 0 );
						return false;
					}

					const DWORD dwMaxAttributeEnchantLevel		= g_pItemUpgradeManager->GetMaxSizeAttributeEnchant( kExchangeItemData.dwItemID );
					if( dwMaxAttributeEnchantLevel < kExchangeItemData.dwMaxAttributeEnchant )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID ATTRIBUTE ENCHANT LEVEL. MMI_ID(%u), COND_ITEM_ID(%u) ]" ), dwMenuID, kExchangeItemData.dwItemID );
						FLASSERT( 0 );
						return false;
					}
				}

				for( ExchangeItemCItr pos = kExchangeItemList.mapPaymentItem.begin(); pos != kExchangeItemList.mapPaymentItem.end(); ++pos )
				{
					const T_EXCHANGE_ITEM kExchangeItemData		= pos->second;

					const DWORD dwMaxGeneralEnchantLevel		= g_pItemUpgradeManager->GetMaxSizeGeneralEnchant( kExchangeItemData.dwItemID );
					if( dwMaxGeneralEnchantLevel < kExchangeItemData.dwMaxGeneralEnchant )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID GENERAL ENCHANT LEVEL. MMI_ID(%u), PAY_ITEM_ID(%u) ]" ), dwMenuID, kExchangeItemData.dwItemID );
						FLASSERT( 0 );
						return false;
					}

					const DWORD dwMaxAttributeEnchantLevel		= g_pItemUpgradeManager->GetMaxSizeAttributeEnchant( kExchangeItemData.dwItemID );
					if( dwMaxAttributeEnchantLevel < kExchangeItemData.dwMaxAttributeEnchant )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID ATTRIBUTE ENCHANT LEVEL. MMI_ID(%u), PAY_ITEM_ID(%u) ]" ), dwMenuID, kExchangeItemData.dwItemID );
						FLASSERT( 0 );
						return false;
					}
				}
			}
#endif // __WORLDSERVER
			//////////////////////////////////////////////////////////////////////////

			if( kExchangeItemList.byExchangeType == EXCHANGE_TYPE_ENCHANT_MOVE )
			{
				const DWORD dwCondItemCount	= kExchangeItemList.mapConditionItem.size();
				if( dwCondItemCount > MAX_EXCHANGE_ENCHANT_MOVE )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ COND ITEM COUNT INVALID. COUNT(%d), MAX(%d) ]" )
						, dwCondItemCount, MAX_EXCHANGE_ENCHANT_MOVE );
					FLASSERT( 0 );
					return	false;
				}

				const DWORD dwPayItemCount		= kExchangeItemList.mapConditionItem.size();
				if( dwPayItemCount > MAX_EXCHANGE_ENCHANT_MOVE )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ PAY ITEM COUNT INVALID. COUNT(%d), MAX(%d) ]" )
						, dwPayItemCount, MAX_EXCHANGE_ENCHANT_MOVE );
					FLASSERT( 0 );
					return	false;
				}

				if( kExchangeItemList.dwPaymentLimitCount > MAX_EXCHANGE_ENCHANT_MOVE )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ PAY ITEM LIMIT COUNT INVALID. COUNT(%d), MAX(%d) ]" )
						, kExchangeItemList.dwPaymentLimitCount, MAX_EXCHANGE_ENCHANT_MOVE );
					FLASSERT( 0 );
					return	false;
				}


				{
					const DWORD dwCondItemID				= kExchangeItemList.mapConditionItem.begin()->first;
					const DWORD dwPayItemID					= kExchangeItemList.mapPaymentItem.begin()->first;

					const T_ITEM_SPEC* pConditionItemSpec	= g_xSpecManager->GetSpecItem( dwCondItemID );
					const T_ITEM_SPEC* pPaymentItemSpec		= g_xSpecManager->GetSpecItem( dwPayItemID );

					if( pConditionItemSpec == NULL || pPaymentItemSpec == NULL )
					{
						FLASSERT( 0 );
						return	false;
					}

					if( pConditionItemSpec->dwItemKind1 != pPaymentItemSpec->dwItemKind1
						|| pConditionItemSpec->dwItemKind2 != pPaymentItemSpec->dwItemKind2
						|| pConditionItemSpec->dwItemKind3 != pPaymentItemSpec->dwItemKind3 )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "[ COND ITEM and PAY ITEM MISMATCH. CHECK ITEM PROPERTY. MMI_ID(%d), COND_ITEM(%d), PAY_ITEM(%d) ]" )
							, dwMenuID, pConditionItemSpec->dwID, pPaymentItemSpec->dwID );
						FLASSERT( 0 );
						return	false;
					}
				}
			}
		}
	}

	return	true;
}


bool	FLExchange::IsPenyaItem(  const DWORD dwItemID  ) const
{
	if( dwItemID == ITEM_INDEX( 12, II_GOLD_SEED1 ) ||
		dwItemID == ITEM_INDEX( 13, II_GOLD_SEED2 ) ||
		dwItemID == ITEM_INDEX( 14, II_GOLD_SEED3 ) ||
		dwItemID == ITEM_INDEX( 15, II_GOLD_SEED4 ) )
		return true;

	return false;
}


bool    FLExchange::LoadScript()
{
	FLToml kToml;

	if( kToml.Load( "Item/NpcExchanges.toml" ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ Item/NpcExchanges.toml LOAD FAILED. ]" ) );
		return false;
	}

	// One condition item (bPay false) or payment item of a set, validated like the old script reader did; rdwSumPaymentProb is the running sum of the payment chances.
	auto ReadItem = [this]( const FLTomlTable& kRow, const BYTE byExchangeType, const bool bPay, const char* szMMIID, DWORD& rdwSumPaymentProb, T_EXCHANGE_ITEM& rItem ) -> bool
	{
		const char* szWhat = bPay ? "PAY" : "CONDITION";

		kRow.Need( "item" );
		rItem.dwItemID = static_cast<DWORD>( kRow.Symbol( "item", static_cast<int>( NULL_ID ) ) );
		if( IsPenyaItem( rItem.dwItemID ) )
			FLERROR_ASSERT_LOG_RETURN( NULL, false, _T("[EXCHANGE SCRIPT] Not Support PENYA Please Fix Script!!") );

		PT_ITEM_SPEC pItemSpec = g_xSpecManager->GetSpecItem( rItem.dwItemID );
		if( pItemSpec == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s ITEM ID INVALID. MMI_ID:(%s), ITEM_ID:(%d) ]" ), szWhat, szMMIID, rItem.dwItemID );
			return false;
		}

		if( byExchangeType == EXCHANGE_TYPE_ENCHANT_MOVE )
		{
			rItem.nItemQuantity = 1;
		}
		else
		{
			rItem.nItemQuantity = kRow.Int( "count" );
			if( rItem.nItemQuantity <= 0 )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s ITEM NUM INVALID. MMI_ID:(%s), ITEM_ID:(%d), ITEM_NUM:(%d) ]" ), szWhat, szMMIID, rItem.dwItemID, rItem.nItemQuantity );
				return false;
			}

			if( rItem.nItemQuantity > MAX_ITEMQUANTITYCOUNT )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[EXCHANGE SCRIPT] WARNING!! %s ITEM QUANTITY COUNT TOO MUCH - MAXIMUM [%d]. Maybe UserInterface Clip - MMI_ID:(%s) ]" ), szWhat, MAX_ITEMQUANTITYCOUNT, szMMIID );
				FLASSERT( NULL );
			}
		}

		if( bPay )
		{
			if( byExchangeType == EXCHANGE_TYPE_ENCHANT_MOVE )
			{
				rItem.dwPaymentProb = MAX_PAYMENT_PROB;
			}
			else
			{
				kRow.Need( "prob_1m" );
				rItem.dwPaymentProb = kRow.UInt( "prob_1m" );
				rdwSumPaymentProb += rItem.dwPaymentProb;
				rItem.dwPaymentProb = rdwSumPaymentProb;
				if( rdwSumPaymentProb > MAX_PAYMENT_PROB )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ PAYMENT PROB SUM INVALID. MMI_ID:(%s), ITEM_ID:(%d), PROB:(%d) ]" ), szMMIID, rItem.dwItemID, rdwSumPaymentProb );
					return false;
				}
			}

			// the flag of the received item (soulbound...), absent = normal
			if( kRow.Has( "flag" ) )
				rItem.byItemFlag = static_cast<BYTE>( kRow.Int( "flag" ) );
		}

		if( byExchangeType == EXCHANGE_TYPE_ENCHANT_ITEM )
		{
			const std::vector<int> anGeneral = kRow.Ints( "general" );
			const std::vector<int> anAttribute = kRow.Ints( "attribute" );
			if( anGeneral.size() != 2 || anAttribute.size() != 2 )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s ENCHANT LEVEL RANGES MISSING (general and attribute need [min, max]). MMI_ID:(%s), ITEM_ID:(%d) ]" ), szWhat, szMMIID, rItem.dwItemID );
				return false;
			}

			rItem.dwMinGeneralEnchant = static_cast<DWORD>( anGeneral[0] );
			rItem.dwMaxGeneralEnchant = static_cast<DWORD>( anGeneral[1] );
			if( rItem.dwMinGeneralEnchant > rItem.dwMaxGeneralEnchant )
			{
				FLERROR_LOG( PROGDLG_NORMAL, _T( "[ %s GENERAL ENCHANT LEVEL INVALID. MMI_ID:(%s), MIN:(%d), MAX:(%d) ]" ), szWhat, szMMIID, rItem.dwMinGeneralEnchant, rItem.dwMaxGeneralEnchant );
				return false;
			}

			rItem.dwMinAttributeEnchant = static_cast<DWORD>( anAttribute[0] );
			rItem.dwMaxAttributeEnchant = static_cast<DWORD>( anAttribute[1] );
			if( rItem.dwMinAttributeEnchant > rItem.dwMaxAttributeEnchant )
			{
				FLERROR_LOG( PROGDLG_NORMAL, _T( "[ %s ATTRIBUTE ENCHANT LEVEL INVALID. MMI_ID:(%s), MIN:(%d), MAX:(%d) ]" ), szWhat, szMMIID, rItem.dwMinAttributeEnchant, rItem.dwMaxAttributeEnchant );
				return false;
			}

			rItem.byAttributeKind = static_cast<BYTE>( kRow.Int( "attribute_kind" ) );
			rItem.bCheckScriptAttribute = static_cast<bool>( kRow.Int( "check_attribute" ) != 0 );
			if( rItem.bCheckScriptAttribute == true
				&& ( rItem.byAttributeKind <= SAI79::NO_PROP || rItem.byAttributeKind >= SAI79::END_PROP ) )
			{
				FLERROR_LOG( PROGDLG_NORMAL, _T( "[ %s ATTRIBUTE PROPERTY INVALID. MMI_ID:(%s), PROP:(%d) ]" ), szWhat, szMMIID, rItem.byAttributeKind );
				return false;
			}
		}

		return true;
	};

	for( const FLTomlTable& kMenu : kToml.Tables( "menu" ) )
	{
		kMenu.Need( "id" );
		const std::string strMMIID = kMenu.String( "id" );
		const DWORD dwMenuID = static_cast<DWORD>( kMenu.Symbol( "id", static_cast<int>( NULL_ID ) ) );
		if( dwMenuID == NULL_ID || dwMenuID >= MAX_MOVER_MENU )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ MMI ID INVALID. MMI_ID:(%s) ]" ), strMMIID.c_str() );
			return false;
		}

		TCHAR szMMIID[128] = { 0, };
		FLStrcpy( szMMIID, _countof( szMMIID ), strMMIID.c_str() );

		T_EXCHANGE_DATA kSetList;
		DWORD dwNth = 0;

		const std::vector<int> anDescription = kMenu.Symbols( "description" );
		for( size_t i = 0; i < anDescription.size(); ++i )
		{
			const DWORD dwTextID = static_cast<DWORD>( anDescription[i] );
			if( dwTextID == NULL_ID )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ DESCRIPTION TEXT ID INVALID. MMI_ID:(%s), TEXT_ID:(%d) ]" ), szMMIID, anDescription[i] );
				return false;
			}
			kSetList.vecDesciprtionTextID.push_back( dwTextID );
		}

		for( const FLTomlTable& kSetTable : kMenu.Tables( "set" ) )
		{
			T_EXCHANGE_ITEM_LIST kSet;
			const std::string strKind = kSetTable.String( "kind" );
			if( strKind == "set" )
				kSet.byExchangeType = EXCHANGE_TYPE_NORMAL_ITEM;
			else if( strKind == "smelt" )
				kSet.byExchangeType = EXCHANGE_TYPE_ENCHANT_ITEM;
			else if( strKind == "enchant_move" )
				kSet.byExchangeType = EXCHANGE_TYPE_ENCHANT_MOVE;
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ EXCHANGE KIND INVALID (set, smelt or enchant_move). MMI_ID:(%s), KIND:(%s) ]" ), szMMIID, strKind.c_str() );
				return false;
			}

			// the text of the list entry: a name the define headers lack stays NULL_ID, as it always did (not an error)
			kSet.dwSetTextID = static_cast<DWORD>( kSetTable.Symbol( "text", static_cast<int>( NULL_ID ) ) );

			const std::vector<int> anResult = kSetTable.Symbols( "result" );
			for( size_t i = 0; i < anResult.size(); ++i )
			{
				const DWORD dwTextID = static_cast<DWORD>( anResult[i] );
				if( dwTextID == NULL_ID )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ RESULTMSG TEXT ID INVALID. MMI_ID:(%s), TEXT_ID:(%d) ]" ), szMMIID, anResult[i] );
					return false;
				}
				kSet.vecResultMsgTextID.push_back( dwTextID );
			}

			DWORD dwSumConditionUnused = 0;
			for( const FLTomlTable& kCondition : kSetTable.Tables( "condition" ) )
			{
				T_EXCHANGE_ITEM kExchangeItem;
				if( ReadItem( kCondition, kSet.byExchangeType, false, szMMIID, dwSumConditionUnused, kExchangeItem ) == false )
					return false;

				const bool bRet = kSet.mapConditionItem.insert( ExchangeItemMap::value_type( kExchangeItem.dwItemID, kExchangeItem ) ).second;
				if( bRet == false )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ CONDITION ITEM DUPLICATED. MMI_ID(%s), ITEM_ID(%d) ]" ), szMMIID, kExchangeItem.dwItemID );
					FLASSERT( 0 );
					return false;
				}
			}

			kSetTable.Need( "pay_limit" );
			kSet.dwPaymentLimitCount = static_cast<DWORD>( kSetTable.Int( "pay_limit" ) );

			DWORD dwSumPaymentProb = 0;
			for( const FLTomlTable& kPay : kSetTable.Tables( "pay" ) )
			{
				T_EXCHANGE_ITEM kExchangeItem;
				if( ReadItem( kPay, kSet.byExchangeType, true, szMMIID, dwSumPaymentProb, kExchangeItem ) == false )
					return false;

				const bool bRet = kSet.mapPaymentItem.insert( ExchangeItemMap::value_type( kExchangeItem.dwItemID, kExchangeItem ) ).second;
				if( bRet == false )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "[ PAY ITEM DUPLICATED. MMI_ID(%s), ITEM_ID(%d) ]" ), szMMIID, kExchangeItem.dwItemID );
					FLASSERT( 0 );
					return false;
				}
			}

			// the chances of a payment list add up to 1000000 (a move of the refine has no chances)
			if( kSet.byExchangeType != EXCHANGE_TYPE_ENCHANT_MOVE && dwSumPaymentProb != MAX_PAYMENT_PROB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ PAYMENT PROB SUM INVALID. MMI_ID:(%s), PROB:(%d) ]" ), szMMIID, dwSumPaymentProb );
				return false;
			}

			if( kSet.mapConditionItem.empty() == true || kSet.mapPaymentItem.empty() == true )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ COND ITEM or PAY ITEM COUNT ZERO. MMI_ID:(%s) ]" ), szMMIID );
				return false;
			}

			int nItemTotalCount( kSet.mapConditionItem.size() + kSet.mapPaymentItem.size() );
			if( nItemTotalCount > MAX_ITEMDRAWCOUNT )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[EXCHANGE SCRIPT] WARNING!!  COND and PAY ITEM TOTAL COUNT MORE THAN [%d]. Maybe UserInterface Clip - MMI_ID:(%s) ]" ), MAX_ITEMDRAWCOUNT, szMMIID );
				FLASSERT( NULL );
			}

			kSetList.mapExchangeItemList.insert( ExchangeItemListMap::value_type( dwNth, kSet ) );

			++dwNth;
		}

		const bool bRet = m_mapExchange.insert( ExchangeDataMap::value_type( dwMenuID, kSetList ) ).second;
		if( bRet == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ DUPLICATED. MMI_ID(%u) ]" ), dwMenuID );
			return false;
		}
	}

	kToml.ReportUnused();
	if( kToml.Ok() == false )
		return false;

	return CheckExchangeData();
}

const T_EXCHANGE_DATA*	FLExchange::Find( DWORD dwMenuID ) const
{
	ExchangeDataCItr kCItr = m_mapExchange.find( dwMenuID );
	if( kCItr != m_mapExchange.end() )
	{
		return &kCItr->second;
	}

	return NULL;
}
