#include "StdAfx.h"
#include "../Common/FLTable.h"
#include "FLBarunaUpgradeNpc.h"


FLBarunaUpgradeNpc::FLBarunaUpgradeNpc()
: m_dwExpLimit( 0 )
{
	Clear();
}

FLBarunaUpgradeNpc::~FLBarunaUpgradeNpc()
{
	Clear();
}

FLBarunaUpgradeNpc*	FLBarunaUpgradeNpc::GetInstance()
{
	static FLBarunaUpgradeNpc	xBarunaUpgradeNpc;

	return & xBarunaUpgradeNpc;
}

void	FLBarunaUpgradeNpc::Clear()
{
	m_tblBarunaNPCLevel.clear();
	m_mapBarunaNPCExpEnchantGeneral.clear();
	m_mapBarunaNPCExpEnchantAttribute.clear();
	m_mapBarunaNPCExpRandomOption.clear();
}

// ItemData/BarunaNpcLevels.csv (levels 1, 2 ... with a rising exp_required) and ItemData/BarunaNpcExp.csv
bool	FLBarunaUpgradeNpc::LoadScript()
{
	FLTable kLevels;
	if( kLevels.Load( "ItemData/BarunaNpcLevels.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "exp_required", FLColumn::UINT }, { "success_bonus_10k", FLColumn::UINT } } ) == false )
		return false;

	DWORD dwExpRequiredOld	= 0;
	DWORD dwValidLevel		= 0;
	for( const FLRow& kRow : kLevels )
	{
		++dwValidLevel;
		const DWORD dwLevel			= static_cast< DWORD >( kRow.Int( "level" ) );
		if( dwValidLevel != dwLevel )			//Check for missing level values
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ MISSING LEVEL : ItemData/BarunaNpcLevels.csv Level(%d) ]" ), dwValidLevel );
			RELEASE_BREAK;
			return false;
		}

		T_BARUNA_NPC_LEVEL LevelElem = { 0 };
		LevelElem.dwExpRequired	= kRow.UInt( "exp_required" );
		if( LevelElem.dwExpRequired <= dwExpRequiredOld )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID exp_required : ItemData/BarunaNpcLevels.csv Level(%u) exp_required(%u) previous(%u) ]" ), dwValidLevel, LevelElem.dwExpRequired, dwExpRequiredOld );
			RELEASE_BREAK;
			return false;
		}
		LevelElem.dwEachExp					= LevelElem.dwExpRequired - dwExpRequiredOld;
		dwExpRequiredOld					= LevelElem.dwExpRequired;
		m_dwExpLimit						= LevelElem.dwExpRequired;
		LevelElem.dwAdditionalSuccessProp	= kRow.UInt( "success_bonus_10k" );
		m_tblBarunaNPCLevel.insert( MapBarunaNPCLevelTbl::value_type( dwLevel, LevelElem ) );
	}

	FLTable kExp;
	if( kExp.Load( "ItemData/BarunaNpcExp.csv", { { "upgrade", FLColumn::STRING }, { "upgrade_level", FLColumn::UINT }, { "success_exp", FLColumn::UINT }, { "fail_exp", FLColumn::UINT }, { "minus_exp", FLColumn::UINT } } ) == false )
		return false;
	for( const FLRow& kRow : kExp )
	{
		const std::string strUpgrade	= kRow.String( "upgrade" );
		MapBarunaNPCExp* pMap	= strUpgrade == "enchant_general" ? &m_mapBarunaNPCExpEnchantGeneral : strUpgrade == "enchant_attribute" ? &m_mapBarunaNPCExpEnchantAttribute
			: strUpgrade == "random_option" ? &m_mapBarunaNPCExpRandomOption : NULL;
		if( pMap == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE ItemData/BarunaNpcExp.csv row %d upgrade: %s is not enchant_general, enchant_attribute or random_option ]" ), (int)kRow.Index() + 1, strUpgrade.c_str() );
			return false;
		}
		T_BARUNA_NPC_EXP kBarunaNPCExp;
		kBarunaNPCExp.dwSuccessExp		= kRow.UInt( "success_exp" );
		kBarunaNPCExp.dwFailExp			= kRow.UInt( "fail_exp" );
		kBarunaNPCExp.dwMinusExp		= kRow.UInt( "minus_exp" );
		pMap->insert( MapBarunaNPCExp::value_type( kRow.UInt( "upgrade_level" ), kBarunaNPCExp ) );
	}

	return true;
}

DWORD	FLBarunaUpgradeNpc::GetExp( FLWSUser* pUser )
{
	DWORD dwExp = 0;

	const DWORD dwBarunaNpcItemObjid = pUser->GetBarunaNPCSummoner().GetNPCItemOBJID();

	FLItemElem* pBarunaNpcItem = pUser->m_Inventory.GetAtId( dwBarunaNpcItemObjid );
	if( IsUsableItem( pBarunaNpcItem ) == TRUE && pBarunaNpcItem->m_pPet != NULL )
	{
		dwExp = pBarunaNpcItem->m_pPet->GetExp();
	}

	return dwExp;
}

DWORD	FLBarunaUpgradeNpc::ExpToLevel( const DWORD dwExp )
{
	for( MapBarunaNPCLevelTbl::const_iterator it = m_tblBarunaNPCLevel.begin(); it != m_tblBarunaNPCLevel.end(); ++it )
	{
		const T_BARUNA_NPC_LEVEL & level = it->second;
		if( level.dwExpRequired >= dwExp )
		{
			return it->first;
		}
	}

	return m_tblBarunaNPCLevel.size();				//Return max level
}

DWORD	FLBarunaUpgradeNpc::GetEachExp( const DWORD dwLevel ) const
{
	MapBarunaNPCLevelTbl::const_iterator it = m_tblBarunaNPCLevel.find( dwLevel );
	if( it != m_tblBarunaNPCLevel.end() )
	{
		const T_BARUNA_NPC_LEVEL & level = it->second;

		return level.dwEachExp;
	}

	return 0;
}

DWORD	FLBarunaUpgradeNpc::GetExpRequired(  const DWORD dwLevel  ) const
{
	MapBarunaNPCLevelTbl::const_iterator it = m_tblBarunaNPCLevel.find( dwLevel );
	if( it != m_tblBarunaNPCLevel.end() )
	{
		const T_BARUNA_NPC_LEVEL & level = it->second;

		return level.dwExpRequired;
	}

	return 0;
}

DWORD	FLBarunaUpgradeNpc::GetAdditionalSuccessProb( FLWSUser* pUser )
{
	DWORD dwAdditionalSuccessProp = 0;

	if( IsValidObj( pUser ) == TRUE )
	{
		const DWORD dwBarunaNpcExp	= GetExp( pUser );

		const DWORD dwLevel			= ExpToLevel( dwBarunaNpcExp );

		MapBarunaNPCLevelTbl::const_iterator it = m_tblBarunaNPCLevel.find( dwLevel );
		if( it != m_tblBarunaNPCLevel.end() )
		{
			dwAdditionalSuccessProp = it->second.dwAdditionalSuccessProp;
		}
	}

	return dwAdditionalSuccessProp;
}

void	FLBarunaUpgradeNpc::AddExpToBarunaNPC( FLWSUser* pUser, DWORD dwUpgradeType, DWORD dwUpgradeLevel, DWORD dwUpgradeResult )
{
	if( IsValidObj( pUser ) == FALSE )
	{
		return;
	}

	const DWORD dwBarunaNpcItemObjid	= pUser->GetBarunaNPCSummoner().GetNPCItemOBJID();
	FLItemElem* pBarunaNpcItem			= pUser->m_Inventory.GetAtId( dwBarunaNpcItemObjid );

	if( IsUsableItem( pBarunaNpcItem ) == FALSE || pBarunaNpcItem->m_pPet == NULL )
	{
		return;
	}

	const DWORD dwBarunaNpcExp			= pBarunaNpcItem->m_pPet->GetExp();
	const DWORD dwBarunaNPCLevelOld		= pBarunaNpcItem->m_pPet->GetLevel();

	DWORD dwAddExp = 0;

	if( dwUpgradeType == IUTYPE_ENCHANT_GENERAL )
	{
		dwAddExp = GetAcquisitionExpEnchantGeneral( dwUpgradeLevel, dwUpgradeResult );
	}
	else if( dwUpgradeType == IUTYPE_ENCHANT_ATTRIBUTE )
	{
		dwAddExp = GetAcquisitionExpEnchantAttribute( dwUpgradeLevel, dwUpgradeResult );
	}
	else if( dwUpgradeType == IUTYPE_RANDOM_OPTION_EXTENSION )
	{
		dwAddExp = GetAcquisitionExpRandomOption( dwUpgradeLevel, dwUpgradeResult );
	}

	if( dwAddExp > 0 )
	{
		const DWORD dwNewExp		= min( GetLimitExp(), ( dwBarunaNpcExp + dwAddExp ) );

		pBarunaNpcItem->m_pPet->SetExp( dwNewExp );
		pBarunaNpcItem->m_pPet->SetLevel( static_cast<BYTE>( ExpToLevel(  pBarunaNpcItem->m_pPet->GetExp() ) ) );
		if( dwBarunaNPCLevelOld != pBarunaNpcItem->m_pPet->GetLevel() )
		{
			g_dpDBClient.CalluspPetLog( pUser->m_idPlayer, pBarunaNpcItem->GetSerialNumber(), 0, PETLOGTYPE_LEVELUP, pBarunaNpcItem->m_pPet );
		}

		pUser->AddBarunaNPCInfo( /*dwBarunaNPCLevelOld*/ );
	}
}

bool	FLBarunaUpgradeNpc::IsValidStateUpgradeNPC( FLWSUser* pUser, const DWORD dwUpgradeNpcObjID )
{
	if( pUser->GetBarunaNPCSummoner().GetNPCOBJID() == NULL_ID || pUser->GetBarunaNPCSummoner().GetNPCOBJID() != dwUpgradeNpcObjID )
	{
		pUser->AddDefinedText( TID_GAME_CALLED_NPC_IS_NOT_MINE );
		return false;
	}

	CMover* pBarunaNpc = prj.GetMover( dwUpgradeNpcObjID );
	if( pBarunaNpc == NULL )
	{
		pUser->AddDefinedText( TID_GAME_CALLED_NPC_IS_NOT_MINE );
		return false;
	}

	const D3DXVECTOR3 vDist	= pUser->GetPos() - pBarunaNpc->GetPos();
	if( fabs( (double)D3DXVec3LengthSq( &vDist ) ) > MAX_LEN_MOVER_MENU )
	{
		pUser->AddDefinedText( TID_GAME_CALLED_NPC_IS_NOT_MINE );
		return false;
	}

	FLItemElem* pBarunaNpcItem = pUser->m_Inventory.GetAtId( pUser->GetBarunaNPCSummoner().GetNPCItemOBJID() );
	if( pBarunaNpcItem == NULL || pBarunaNpcItem->m_pPet == NULL )
	{
		pUser->AddDefinedText( TID_GAME_CALLED_NPC_IS_NOT_MINE );
		return false;
	}

	return true;
}

DWORD	FLBarunaUpgradeNpc::GetAcquisitionExpEnchantGeneral( DWORD dwUpgradeLevel, DWORD dwUpgradeResult )
{
	DWORD dwAcquisitionExp			= 0;

	BarunaNPCExpItr it = m_mapBarunaNPCExpEnchantGeneral.find( dwUpgradeLevel );
	if( it != m_mapBarunaNPCExpEnchantGeneral.end() )
	{
		T_BARUNA_NPC_EXP kBarunaNPCExp = it->second;

		switch( dwUpgradeResult )
		{
		case FSC_ITEMUPGRADE_UPGRADE_SUCCESS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwSuccessExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_FAIL:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwFailExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_MINUS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwMinusExp;
			}
			break;

		default:
			break;
		}
	}

	return dwAcquisitionExp;
}

DWORD	FLBarunaUpgradeNpc::GetAcquisitionExpEnchantAttribute( DWORD dwUpgradeLevel, DWORD dwUpgradeResult )
{
	DWORD dwAcquisitionExp			= 0;

	BarunaNPCExpItr it = m_mapBarunaNPCExpEnchantAttribute.find( dwUpgradeLevel );
	if( it != m_mapBarunaNPCExpEnchantAttribute.end() )
	{
		T_BARUNA_NPC_EXP kBarunaNPCExp = it->second;

		switch( dwUpgradeResult )
		{
		case FSC_ITEMUPGRADE_UPGRADE_SUCCESS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwSuccessExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_FAIL:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwFailExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_MINUS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwMinusExp;
			}
			break;

		default:
			break;
		}
	}

	return dwAcquisitionExp;
}

DWORD	FLBarunaUpgradeNpc::GetAcquisitionExpRandomOption( DWORD dwUpgradeLevel, DWORD dwUpgradeResult )
{
	DWORD dwAcquisitionExp			= 0;

	BarunaNPCExpItr it = m_mapBarunaNPCExpRandomOption.find( dwUpgradeLevel );
	if( it != m_mapBarunaNPCExpRandomOption.end() )
	{
		T_BARUNA_NPC_EXP kBarunaNPCExp = it->second;

		switch( dwUpgradeResult )
		{
		case FSC_ITEMUPGRADE_UPGRADE_SUCCESS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwSuccessExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_FAIL:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwFailExp;
			}
			break;

		case FSC_ITEMUPGRADE_UPGRADE_MINUS:
			{
				dwAcquisitionExp = kBarunaNPCExp.dwMinusExp;
			}
			break;

		default:
			{
				dwAcquisitionExp = 0;
			}
			break;
		}
	}

	return dwAcquisitionExp;
}
