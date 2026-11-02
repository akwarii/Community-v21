#include "StdAfx.h"
#include "collecting.h"
#include "FLLuaData.h"

CCollectingProperty::CCollectingProperty()
{
	m_nMaxBattery	= 0;
}

CCollectingProperty::~CCollectingProperty()
{
}

CCollectingProperty* CCollectingProperty::GetInstance()
{
	static CCollectingProperty	sProperty;
	return &sProperty;
}

int CCollectingProperty::GetCool( int nAbilityOption )
{
	return( nAbilityOption <= (int)( m_anCool.size() ) ? m_anCool.at( nAbilityOption ): INT_MAX );
}

DWORD CCollectingProperty::GetItem( void )
{
	DWORD dwRand	= xRandom( 1000000000 );	// 0 ~ 999999999
	for( int i = 0; i < (int)( m_aItem.size() ); i++ )
	{
		COLLECTING_ITEM item	= m_aItem.at( i );
		if( dwRand < item.dwProb )
			return item.dwItemId;
	}
	return 0;
}

#ifdef BATTERY_PREMIUM
DWORD CCollectingProperty::GetPremiumItem( void )
{
	DWORD dwRand	= xRandom( 1000000000 );	// 0 ~ 999999999
	for( int i = 0; i < (int)( m_aPremiumItem.size() ); i++ )
	{
		COLLECTING_ITEM item	= m_aPremiumItem.at( i );
		if( dwRand < item.dwProb )
			return item.dwItemId;
	}
	return 0;
}
#endif

BOOL CCollectingProperty::LoadScript( LPCTSTR szFile )
{
	FLLuaData kData;
	if( kData.Load( szFile ) == false )
		return FALSE;

	const FLLuaTable kRoot = kData.Root();

	// Seconds
	if( kRoot.Has( "Cool" ) )
	{
		const std::vector< int > anCool = kRoot.Table( "Cool" ).Ints();
		m_anCool.insert( m_anCool.end(), anCool.begin(), anCool.end() );
	}
	// 1 / 1000
	if( kRoot.Has( "Enchant" ) )
	{
		const std::vector< int > anEnchant = kRoot.Table( "Enchant" ).Ints();
		m_anEnchant.insert( m_anEnchant.end(), anEnchant.begin(), anEnchant.end() );
	}
	if( kRoot.Has( "nMaxBattery" ) )
		m_nMaxBattery	= kRoot.Int( "nMaxBattery" );

	// { item, probability } rows; the probabilities are summed up
	const FLLuaTable kItems = kRoot.Table( "Item" );
	DWORD dwTotal	= 0;
	for( int i = 1; i <= kItems.Size(); ++i )
	{
		const FLLuaTable kRow = kItems.Table( i );
		COLLECTING_ITEM item;
		item.dwItemId	= kRow.Int( 1 );
		dwTotal		+= kRow.Int( 2 );
		item.dwProb	= dwTotal;
		m_aItem.push_back( item );
	}

	return TRUE;
}

int CCollectingProperty::GetEnchantProbability( int nAbilityOption )
{
	return	( nAbilityOption < (int)( m_anEnchant.size() ) ? m_anEnchant.at( nAbilityOption ): 0 );
}
