#include "StdAfx.h"

#include "FLConsignmentSale.h"
#include "../Common/FLToml.h"

//----------------------------------------------------------------------------------------------------------//

FLConsignmentSale::T_USER_DATA::T_USER_DATA()
: dwLastQueryTick( 0 )
, bRegisting( FALSE )
{

}

DWORD FLConsignmentSale::GetExtendRegistCountMax( FLWSUser & kUser )
{
	return kUser.GetAdjValueDuplicationBuff( IK3_TRADEREGISTERITEM );
}

int FLConsignmentSale::GetTax( FLWSUser* kUser, const int nTotPrice )
{
	//Apply buffs and events here once the design document comes out
	UINT64 u64Tax	= 0;
	u64Tax	= ( static_cast< UINT64 >( nTotPrice ) * CONSIGNMENT_SALE_SPEC().m().nTaxRate ) / FLConsignmentSale_Spec::TAX_RATE_MAX;

	if( IsValidObj( kUser) == TRUE )
	{
		IBuff* pBuff			= kUser->GetBuffByIk3( IK3_TRADEREGISTERITEM );
		if( pBuff != NULL )
		{
			u64Tax	= 0;
		}
	}

	return static_cast< int >( u64Tax );
}


BOOL FLConsignmentSale::IsQueryableTime_TryUpdateTime( T_USER_DATA & kUserData )
{
	if( ::GetTickCount() >= ( kUserData.dwLastQueryTick + CONSIGNMENT_SALE_SPEC().m().nQueryIntervalTick ) )
	{
		kUserData.dwLastQueryTick	= ::GetTickCount();
		return TRUE;
	}

	return FALSE;
}




//----------------------------------------------------------------------------------------------------------//

FLConsignmentSale_Spec::T_STOCK::T_STOCK()
: nSaleHour( 0 )
, nDefaultRegistLimit( 0 )
, nTaxRate( 0 )
, nQueryIntervalTick( 0 )
{

}

//-----------------------------------------------------------------------------------------//

FLConsignmentSale_Spec::FLConsignmentSale_Spec()
{
}

FLConsignmentSale_Spec::~FLConsignmentSale_Spec()
{

}

FLConsignmentSale_Spec & FLConsignmentSale_Spec::GetInstance()
{
	static FLConsignmentSale_Spec inst;
	return inst;
}

// ConsignmentMarket/Settings.toml: the market settings (only when the content is on) and the worlds where it can be used
void FLConsignmentSale_Spec::Load()
{
	FLToml kToml;
	if( kToml.Load( "ConsignmentMarket/Settings.toml" ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), "ConsignmentMarket/Settings.toml" );
		if( CS_NOT_SUPPORTED != _GetContentState( CT_CONSIGNMENT_MARKET ) )
			RELEASE_BREAK;
		return;
	}
	loadConfig( kToml );
	loadVendibleWorldList( kToml );
	if( CS_NOT_SUPPORTED != _GetContentState( CT_CONSIGNMENT_MARKET ) )
		kToml.ReportUnused();
}

BOOL FLConsignmentSale_Spec::IsVendible( const DWORD dwWorldID ) const
{
	WorldIDMap::const_iterator it = m_mapVendibleWorldID.find( dwWorldID );
	return ( it != m_mapVendibleWorldID.end() ) ? TRUE : FALSE;
}


void FLConsignmentSale_Spec::loadConfig( const FLTomlTable & kToml )
{
	if( CS_NOT_SUPPORTED == _GetContentState( CT_CONSIGNMENT_MARKET ) )
		return;

	if( kToml.Need( "sale_hours" ) == false || kToml.Need( "default_listing_limit" ) == false || kToml.Need( "tax_10k" ) == false || kToml.Need( "query_interval_ms" ) == false )
		RELEASE_BREAK;
	m_kStock.nSaleHour				= kToml.Int( "sale_hours" );
	m_kStock.nDefaultRegistLimit	= kToml.Int( "default_listing_limit" );
	m_kStock.nTaxRate				= kToml.Int( "tax_10k" );
	m_kStock.nQueryIntervalTick		= kToml.Int( "query_interval_ms" );

	RELEASE_ASSERT( m_kStock.nSaleHour > 0 );
	RELEASE_ASSERT( m_kStock.nDefaultRegistLimit >= 0 );
	RELEASE_ASSERT( m_kStock.nTaxRate < TAX_RATE_MAX );
	RELEASE_ASSERT( m_kStock.nQueryIntervalTick >= 0 );
}

void FLConsignmentSale_Spec::loadVendibleWorldList( const FLTomlTable & kToml )
{
	for( const int nWorld : kToml.Symbols( "worlds", "WI_" ) )
	{
		const DWORD dwWorldID = static_cast<DWORD>( nWorld );
		if( dwWorldID == WI_WORLD_NONE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID WORLDID(%d) ]" ), nWorld );
			continue;
		}

		if( IsVendible( dwWorldID ) == TRUE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ DUPLICATE WORLDID(%d) ]" ), dwWorldID );
			continue;
		}

		m_mapVendibleWorldID.insert( WorldIDMap::value_type( dwWorldID, dwWorldID ) );
	}
}

const FLConsignmentSale_Spec::T_STOCK & FLConsignmentSale_Spec::m() const
{
	return m_kStock;
}
