#include "StdAfx.h"
#include "collecting.h"
#include "FLTable.h"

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

// ItemData/Collecting/Settings.csv (settings) and ItemData/Collecting/Cooldown.csv (seconds to wait per refine level of the collector)
BOOL CCollectingProperty::Load()
{
	FLSettings kSettings;
	if( kSettings.Load( "ItemData/Collecting/Settings.csv" ) == false )
		return FALSE;
	m_nMaxBattery	= kSettings.Int( "nMaxBattery", m_nMaxBattery );
	kSettings.ReportUnused();

	FLTable kCooldown;
	if( kCooldown.Load( "ItemData/Collecting/Cooldown.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "seconds", FLColumn::INT } } ) == false )
		return FALSE;
	if( kCooldown.ToSeries( "level", "seconds", 0, m_anCool ) == false )
		return FALSE;

	return TRUE;
}

int CCollectingProperty::GetEnchantProbability( int nAbilityOption )
{
	return	( nAbilityOption < (int)( m_anEnchant.size() ) ? m_anEnchant.at( nAbilityOption ): 0 );
}
