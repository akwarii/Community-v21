// EventMonster.cpp: implementation of the CEventMonster class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "FLTable.h"
#include "EventMonster.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#ifdef __EVENT_MONSTER

CEventMonster::CEventMonster()
{

}

CEventMonster::~CEventMonster()
{

}

CEventMonster* CEventMonster::GetInstance( void )
{
	static CEventMonster sEventMonster;
	return &sEventMonster;
}

// Mover/EventMonsters.csv
void CEventMonster::LoadScript()
{
	if( _GetContentState( CT_DROP_ITEM_REFORM ) == CS_VER1 )
		return;

	FLTable kTable;
	if( kTable.Load( "Mover/EventMonsters.csv", { { "monster", FLColumn::SYMBOL, FLColumn::UNIQUE, "MI_" }, { "level", FLColumn::INT }, { "loot_seconds", FLColumn::UINT },
		{ "drop_range", FLColumn::FLOAT }, { "pet", FLColumn::BOOL }, { "gift_box", FLColumn::BOOL } } ) == false )
	{
		FLASSERT(0);
		return;
	}
	for( const FLRow& kRow : kTable )
	{
		__EVENTMONSTER EventMonster;
		EventMonster.nLevel			= kRow.Int( "level" );
		EventMonster.dwLootTime		= kRow.UInt( "loot_seconds" );
		EventMonster.fItemDropRange	= kRow.Float( "drop_range" );
		EventMonster.bPet			= kRow.Bool( "pet" );
		EventMonster.bGiftBox		= kRow.Bool( "gift_box" );
		m_mapEventMonster.insert( make_pair( static_cast<DWORD>( kRow.Symbol( "monster" ) ), EventMonster ) );
	}
}

BOOL CEventMonster::IsEventMonster( DWORD dwId )
{
	std::map< DWORD, __EVENTMONSTER >::iterator it = m_mapEventMonster.find( dwId );
	if( it != m_mapEventMonster.end() )
		return TRUE;

	return FALSE;
}

BOOL CEventMonster::SetEventMonster( DWORD dwId )
{
	m_it = m_mapEventMonster.find( dwId );
	if( m_it != m_mapEventMonster.end() )
		return TRUE;

	return FALSE;
}

BOOL CEventMonster::IsPetAble()
{
	if( m_it != m_mapEventMonster.end() )
		return m_it->second.bPet;

	return FALSE;
}

BOOL CEventMonster::IsGiftBoxAble()
{
	if( m_it != m_mapEventMonster.end() )
		return m_it->second.bGiftBox;

	return FALSE;
}


DWORD CEventMonster::GetLootTime()
{
	if( m_it != m_mapEventMonster.end() )
		return m_it->second.dwLootTime;

	return 0;
}

int CEventMonster::GetLevelGap()
{
	if( m_it != m_mapEventMonster.end() )
		return m_it->second.nLevel;

	return MAX_CHARACTER_LEVEL;
}

float CEventMonster::GetItemDropRange()
{
	if( m_it != m_mapEventMonster.end() )
		return m_it->second.fItemDropRange;

	return 2.0f;
}
#endif // __EVENT_MONSTER
