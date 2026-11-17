#include "StdAfx.h"
#include "FLTable.h"
#include "FLToml.h"
#include "spevent.h"
#include "Script.h"
#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#ifdef __EVENT_0117
#include "Respawn.h"
#include "worldmng.h"
extern	CWorldMng	g_WorldMng;
#endif	// __EVENT_0117
#endif	// __WORLDSERVER

CXMasEvent::CXMasEvent()
: CSPEvent()
{
	m_dwTimeout	= GetTickCount();
	memset( m_adwInterval, 0, sizeof(m_adwInterval) );
	m_lSkip		= 0;
}

CXMasEvent::~CXMasEvent()
{

}

BOOL CXMasEvent::IsTimeout( int nHour )
{
	DWORD dwTickCount	= GetTickCount();
	if( dwTickCount >= m_dwTimeout )
	{
		m_dwTimeout	= dwTickCount + m_adwInterval[nHour];

		if( m_lSkip > 0 )
		{
			m_lSkip--;
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

CDailyEventDrop* CDailyEventDrop::GetInstance( void )
{
	static	CDailyEventDrop	sDailyEventDrop;
	return	&sDailyEventDrop;
}

BOOL CDailyEventDrop::Load( const char* szFile )
{
	FLToml kToml;
	if( kToml.Load( szFile ) == false )
		return FALSE;
	const int nDropsPerDay	= kToml.Int( "drops_per_day" );		// drop num a day
	const std::vector< int > vecWeights	= kToml.Ints( "hour_weights" );
	kToml.ReportUnused();
	bool bOk	= kToml.Ok() && vecWeights.size() == HOURS;
	for( int nWeight : vecWeights )
		bOk	&= nWeight > 0;
	if( bOk == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s: hour_weights needs 24 values above 0 (hours 0 ... 23) ]" ), szFile );
		return FALSE;
	}
	m_nDropsPerDay		= nDropsPerDay;
	m_vecHourWeights	= vecWeights;
	m_bLoaded			= TRUE;
	return TRUE;
}

void CDailyEventDrop::Intervals( int nPerDay, DWORD adwInterval[ HOURS ] ) const
{
	int nTotal	= 0;
	for( int i = 0; i < HOURS; i++ )
		nTotal	+= m_vecHourWeights[i];
	for( int i = 0; i < HOURS; i++ )
		adwInterval[i]	= (DWORD)( (float)MIN( 60 ) / ( nPerDay * (float)m_vecHourWeights[i] / (float)nTotal ) );
}

BOOL CXMasEvent::LoadScript()
{
	CDailyEventDrop* pDrop	= CDailyEventDrop::GetInstance();
	if( pDrop->Load() == FALSE )
		return FALSE;
	pDrop->Intervals( pDrop->DropsPerDay(), m_adwInterval );
	return TRUE;
}

void CXMasEvent::Skip( LONG lSkip )
{
	m_lSkip		= lSkip;
}

CXMasEvent*	CXMasEvent::GetInstance( void )
{
	static	CXMasEvent	sXMasEvent;
	return	&sXMasEvent;
}

CEventItem::CEventItem()
{
	m_dwItemId	= 0;
	m_nMax	= 0;
	m_nNum	= 0;
	m_dwTimeout	= 0;
	m_lSkip	= 0;
	memset( m_adwInterval, 0, sizeof(m_adwInterval) );
}

CEventItem::CEventItem( DWORD dwItemId, int nMax, int nNum )
{
	m_dwItemId	= dwItemId;
	m_nMax	= nMax;
	m_nNum	= nNum;
	m_dwTimeout	= GetTickCount();
	m_lSkip	= 0;

	memset( m_adwInterval, 0, sizeof(m_adwInterval) );
	CDailyEventDrop* pDrop	= CDailyEventDrop::GetInstance();
	if( pDrop->IsLoaded() )
		pDrop->Intervals( nMax, m_adwInterval );		// the hour weights of Event/DailyEventDrop.toml
}

BOOL CEventItem::IsTimeout( int nHour )
{
	DWORD dwTickCount	= GetTickCount();
	if( dwTickCount >= m_dwTimeout )
	{
		m_dwTimeout	= dwTickCount + m_adwInterval[nHour];

		if( m_lSkip > 0 )
		{
			m_lSkip--;
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

void CEventItem::Skip( LONG lSkip )
{
	m_lSkip		= lSkip;
}

void CEventItem::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << m_dwItemId;
		ar << m_nMax;
		ar << m_nNum;
		ar.Write( (const void*)m_adwInterval, sizeof(m_adwInterval) );
	}
	else
	{
		ar >> m_dwItemId;
		ar >> m_nMax;
		ar >> m_nNum;
		ar.Read( (void*)m_adwInterval, sizeof(m_adwInterval) );
		m_dwTimeout		= GetTickCount();
	}
}

CEventGeneric::CEventGeneric()
{
	m_dwFlag	= 0;
}

CEventGeneric::~CEventGeneric()
{
	Clear();	// clear all
}

void CEventGeneric::Clear( BOOL bDestructor )
{
	for(std::list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
		SAFE_DELETE( *i );
	m_lspEvent.clear();

	for( std::map<int, std::list<CEventItem*>*>::iterator i2 = m_mapEventItemList.begin(); i2 != m_mapEventItemList.end(); ++i2 )
	{
		std::list<CEventItem*>* pList	= i2->second;
		for(std::list<CEventItem*>::iterator i3 = pList->begin(); i3 != pList->end(); ++i3 )
			SAFE_DELETE( *i3 );
		pList->clear();
		SAFE_DELETE( pList );
	}
	m_mapEventItemList.clear();
#ifdef __EVENT_0117
	if( bDestructor )
	{
		for( std::map<int, CSpawn*>::iterator i3	= m_mapSpawn.begin(); i3 != m_mapSpawn.end(); ++i3 )
			SAFE_DELETE( i3->second );
		m_mapSpawn.clear();
	}
#else
	UNREFERENCED_PARAMETER( bDestructor );
#endif	// __EVENT_0117
}

#ifdef __DBSERVER
namespace
{
	// A local date and time of the file as time_t (0 when the date is missing).
	time_t ReadEventTime( const FLTomlTable& kEvent, const char* szDate, const char* szTime )
	{
		int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSecond = 0;
		const bool bDate	= kEvent.Date( szDate, nYear, nMonth, nDay );
		kEvent.Time( szTime, nHour, nMinute, nSecond );
		if( bDate == false )
			return 0;
		return static_cast< time_t >( CTime( nYear, nMonth, nDay, nHour, nMinute, nSecond ).GetTime() );
	}
}
#endif	// __DBSERVER

BOOL CEventGeneric::LoadScript( LPCSTR lpFilename )
{
	FLToml kToml;
	if( kToml.Load( lpFilename ) == false )
		return FALSE;

	// Every program reads the title; the database server the times, drop items and factors, the world server the limit level, the attendance prizes and the spawn.
	// What a program does not read is marked as read, so that only real typos are reported.
	BOOL bValid	= TRUE;
#ifdef __DBSERVER
	// the drop items share their drops over the hours by the hour weights
	if( CDailyEventDrop::GetInstance()->IsLoaded() == FALSE && CDailyEventDrop::GetInstance()->Load() == FALSE )
		bValid	= FALSE;
#endif	// __DBSERVER
	for( const FLTomlTable& kEvent : kToml.Tables( "event" ) )
	{
		if( kEvent.Need( "id" ) == false )
			continue;
		const int nId	= kEvent.Int( "id" );
		if( nId < 500 || nId > 531 )		// the event flag is 1 << ( id - 500 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s line %d event.id: %d is outside 500 ... 531 ]" ), lpFilename, kEvent.Line( "id" ), nId );
			bValid	= FALSE;
			continue;
		}

		PEVENT_GENERIC pEvent	= new EVENT_GENERIC;
		pEvent->nId		= nId;
		pEvent->nFlag	= 0x00000001 << ( pEvent->nId - 500 );
		m_lspEvent.push_back( pEvent );

		// the title is a text id of the catalog (Text/<language>/Tables/Events.csv)
		if( kEvent.Has( "title" ) )
			FLStrcpy( pEvent->pszTitle, _countof( pEvent->pszTitle ), kEvent.Text( "title" ).c_str() );

#ifdef __DBSERVER
		pEvent->tStart	= ReadEventTime( kEvent, "start_date", "start_time" );
		pEvent->tEnd	= ReadEventTime( kEvent, "end_date", "end_time" );
		for( const FLTomlTable& kItem : kEvent.Tables( "item" ) )
			AddItem( pEvent->nId, static_cast< DWORD >( kItem.Symbol( "item", 0, "II_" ) ), kItem.Int( "max" ), kItem.Int( "count" ) );
		pEvent->fExpFactor		= kEvent.Float( "exp_factor", pEvent->fExpFactor );
		pEvent->fItemDropRate	= kEvent.Float( "item_drop_rate", pEvent->fItemDropRate );
#else	// __DBSERVER
		kEvent.Has( "start_date" );
		kEvent.Has( "start_time" );
		kEvent.Has( "end_date" );
		kEvent.Has( "end_time" );
		kEvent.Has( "exp_factor" );
		kEvent.Has( "item_drop_rate" );
		for( const FLTomlTable& kItem : kEvent.Tables( "item" ) )
			kItem.Skip();
#endif	// __DBSERVER

#ifdef __WORLDSERVER
		if( kEvent.Has( "limit_level" ) )
			m_mapEventLimitLevel.insert( std::map<int, int>::value_type( pEvent->nId, kEvent.Int( "limit_level" ) ) );

		for( const FLTomlTable& kRoll : kEvent.Tables( "call_the_roll_items" ) )
		{
			kRoll.Need( "day" );
			kRoll.Need( "item" );
			kRoll.Need( "count" );
			kRoll.Need( "flag" );
			const int nCallTheRollCount	= kRoll.Int( "day" );
			const DWORD dwItemId	= static_cast< DWORD >( kRoll.Symbol( "item", 0, "II_" ) );
			const int nItemNum		= kRoll.Int( "count" );
			const int nBinds		= kRoll.Int( "flag" );

			PT_ITEM_SPEC pItemProp = NULL;
			pItemProp = g_xSpecManager->GetSpecItem( dwItemId );

			if( nCallTheRollCount < 0 || pItemProp == NULL || nItemNum <= 0 || nBinds < 0 )
			{
				::AfxMessageBox( "CEventGeneric::LoadScript - Invalid Data. Check Event/Events.toml call_the_roll_items" );
				ExitProcess( 0 );
			}

			AddCallTheRollItem( nCallTheRollCount, dwItemId, nItemNum, nBinds );
		}
#else	// __WORLDSERVER
		kEvent.Has( "limit_level" );
		for( const FLTomlTable& kRoll : kEvent.Tables( "call_the_roll_items" ) )
			kRoll.Skip();
#endif	// __WORLDSERVER

#if defined(__WORLDSERVER) && defined(__EVENT_0117)
		const FLTomlTable kSpawn	= kEvent.Table( "spawn" );
		if( kSpawn.Valid() )
		{
			kSpawn.Need( "type" );
			kSpawn.Need( "index" );
			kSpawn.Need( "max" );
			kSpawn.Need( "ratio" );
			const DWORD dwType	= static_cast< DWORD >( kSpawn.Symbol( "type", 0, "OT_" ) );
			const DWORD dwIndex	= static_cast< DWORD >( kSpawn.Symbol( "index" ) );
			const int nMax		= kSpawn.Int( "max" );
			const float fRatio	= kSpawn.Float( "ratio" );
			if( nMax <= 0 )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ TOML %s line %d event.spawn.max: %d must be positive ]" ), lpFilename, kSpawn.Line( "max" ), nMax );
				bValid	= FALSE;
			}
			else
			{
				DWORD dwInterval	= 86400000 / nMax;	// 86400000	= 1 day
				AddSpawn( pEvent->nId, dwType, dwIndex, nMax, fRatio, dwInterval );
			}
		}
#else	// __WORLDSERVER
		kEvent.Table( "spawn" ).Skip();
#endif	// __WORLDSERVER
	}
	kToml.ReportUnused();


	return ( kToml.Ok() && bValid ) ? TRUE : FALSE;
}

BOOL CEventGeneric::AddItem( int nEvent, DWORD dwItemId, int nMax, int nNum )
{
	std::list<CEventItem*>*	pList	= NULL;
	std::map<int, std::list<CEventItem*>*>::iterator i	= m_mapEventItemList.find( nEvent );
	if( i == m_mapEventItemList.end() )
	{
		pList	= new std::list<CEventItem*>;
		bool bResult	= m_mapEventItemList.insert( std::map<int, std::list<CEventItem*>*>::value_type( nEvent, pList ) ).second;
		if( !bResult )	// ?
		{
			SAFE_DELETE( pList );
			return FALSE;
		}
	}
	else
	{
		pList	= i->second;
	}
	CEventItem* pEventItem	= new CEventItem( dwItemId, nMax, nNum );
	pList->push_back( pEventItem );
	return TRUE;
}

bool CEventGeneric::AddCallTheRollItem( int nCallTheRollCount, DWORD dwItemId, int nItemNum, int nBinds )
{
	T_CALLTHEROLL_ITEM tCallTheRollItem( dwItemId, nItemNum, nBinds );

	std::map< int, std::vector<T_CALLTHEROLL_ITEM> >::iterator it = m_mapCallTheRollItem.find( nCallTheRollCount );
	if( it != m_mapCallTheRollItem.end() )
	{
		it->second.push_back( tCallTheRollItem );
		return true;
	}
	else
	{
		std::vector<T_CALLTHEROLL_ITEM> vecCallTheRollItem;
		vecCallTheRollItem.push_back( tCallTheRollItem );
		m_mapCallTheRollItem.insert( std::map< int, std::vector<T_CALLTHEROLL_ITEM> >::value_type( nCallTheRollCount, vecCallTheRollItem ) );
		return true;
	}

}

bool CEventGeneric::GetCallTheRollItem( int nCallTheRollCount, std::vector<T_CALLTHEROLL_ITEM> & vecCallTheRollItem )
{
	std::map< int, std::vector<T_CALLTHEROLL_ITEM> >::iterator it = m_mapCallTheRollItem.find( nCallTheRollCount );
	if( it != m_mapCallTheRollItem.end() )
	{
		vecCallTheRollItem = it->second;
		return true;
	}

	return false;
}

int CEventGeneric::GetEventLimitLevel( int nEventId )
{
	std::map<int, int>::iterator it = m_mapEventLimitLevel.find( nEventId );
	if( it != m_mapEventLimitLevel.end() )
	{
		return it->second;
	}

	return 0;
}

CEventGeneric*	CEventGeneric::GetInstance( void )
{
	static CEventGeneric	sEventGeneric;
	return &sEventGeneric;
}

#ifdef __WORLDSERVER
CEventItem* CEventGeneric::GetItem( int* pnNum )
{
	int nHour	= CTime::GetCurrentTime().GetHour();
	for( std::map<int, list<CEventItem*>*>::iterator i = m_mapEventItemList.begin(); i != m_mapEventItemList.end(); ++i )
	{
		if( g_eLocal.GetState( i->first ) )
		{
			list<CEventItem*>* pList	= i->second;
			for( list<CEventItem*>::iterator i2 = pList->begin(); i2 != pList->end(); ++i2 )
			{
				CEventItem* pEventItem	= *i2;
				if( pEventItem->IsTimeout( nHour ) )
				{
					int nNum	= xRandom( 1, pEventItem->m_nNum + 1 );
					pEventItem->Skip( (LONG)( nNum - 1 ) );
					*pnNum	= nNum;
					return pEventItem;
				}
			}
		}
	}
	return NULL;
}

FLOAT CEventGeneric::GetExpFactor( void )
{
	FLOAT	fExpFactor	= 1.0f;
	for( list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
	{
		PEVENT_GENERIC pEvent	= *i;
		if( g_eLocal.GetState( pEvent->nId ) )
			fExpFactor	*= pEvent->fExpFactor;
	}
	return fExpFactor;
}

FLOAT CEventGeneric::GetItemDropRateFactor( void )
{
	FLOAT	fFactor	= 1.0f;
	for( list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
	{
		PEVENT_GENERIC pEvent	= *i;
		if( g_eLocal.GetState( pEvent->nId ) )
			fFactor	*= pEvent->fItemDropRate;
	}
	return fFactor;
}
#endif	// __WORLDSERVER
void CEventGeneric::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << (int)m_lspEvent.size();
		for(std::list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
		{
			PEVENT_GENERIC pEvent	= *i;
			ar.Write( (const void*)pEvent, sizeof(EVENT_GENERIC) );
		}
		ar << (int)m_mapEventItemList.size();
		for( std::map<int, std::list<CEventItem*>*>::iterator i2 = m_mapEventItemList.begin(); i2 != m_mapEventItemList.end(); ++i2 )
		{
			ar << (int)i2->first;
			std::list<CEventItem*>* pList	= i2->second;
			ar << (int)pList->size();
			for(std::list<CEventItem*>::iterator i3 = pList->begin(); i3 != pList->end(); ++i3 )
			{
				CEventItem* pEventItem	= *i3;
				pEventItem->Serialize( ar );
			}
		}
	}
	else
	{
		Clear( FALSE );
		int nEventSize;
		ar >> nEventSize;
		for( int i = 0; i < nEventSize; i++ )
		{
			PEVENT_GENERIC pEvent	= new EVENT_GENERIC;
			ar.Read( (void*)pEvent, sizeof(EVENT_GENERIC) );
			m_lspEvent.push_back( pEvent );
		}
		int nEventItemListSize;
		ar >> nEventItemListSize;
		for( int i = 0; i < nEventItemListSize; i++ )
		{
			int nEvent;
			ar >> nEvent;
			std::list<CEventItem*>* pList	= new std::list<CEventItem*>;
			bool bResult	= m_mapEventItemList.insert( std::map<int, std::list<CEventItem*>*>::value_type( nEvent, pList ) ).second;
			if( !bResult )
			{
				//
			}
			int nEventItemSize;
			ar >> nEventItemSize;
			for( int j = 0; j < nEventItemSize; j++ )
			{
				CEventItem* pEventItem	= new CEventItem;
				pEventItem->Serialize( ar );
				pList->push_back( pEventItem );
			}
		}
	}
}

BOOL CEventGeneric::Run( void )
{
	BOOL f	= FALSE;
	time_t t	= time_null();
	for(std::list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
	{
		PEVENT_GENERIC pEvent	= *i;
		BOOL bEvent	= ( t >= pEvent->tStart && t < pEvent->tEnd );
		// ˬ
		FLTRACE_LOG( PROGRAM_NAME, _T( "m_dwFlag=0x%08x, nId=%d, tStart=%d, tEnd=%d, t=%d, nFlag=%d" ), m_dwFlag, pEvent->nId, pEvent->tStart, pEvent->tEnd, time_null(), pEvent->nFlag );

		if( bEvent && !( m_dwFlag & pEvent->nFlag ) )
		{
			m_dwFlag	|= pEvent->nFlag;
			f	= TRUE;
		}
		else if( !bEvent && ( m_dwFlag & pEvent->nFlag ) )
		{
			m_dwFlag	&= ~pEvent->nFlag;
			f	= TRUE;
		}
	}
	return f;
}

PEVENT_GENERIC CEventGeneric::GetEvent( int nEvent )
{
	for(std::list<EVENT_GENERIC*>::iterator i = m_lspEvent.begin(); i != m_lspEvent.end(); ++i )
	{
		PEVENT_GENERIC pEvent	= *i;
		if( pEvent->nId == nEvent )
			return pEvent;
	}
	return NULL;
}

#ifdef __WORLDSERVER
LONG CEventGeneric::GetEventElapsed( void )
{
	PEVENT_GENERIC pEvent	= GetEvent( 531 );
	if( pEvent == NULL )
	{
		return 0;
	}

	CTime tStart	= CTime( pEvent->tStart );
	CTime tCur	= CTime::GetCurrentTime();
	if( tCur < tStart )
	{
		return 0;
	}

	CTimeSpan ts	= tCur - tStart;
	return	( (LONG)( ts.GetDays() ) );
}

void CEventGeneric::CallTheRoll( void )
{
	PEVENT_GENERIC pEvent	= GetEvent( 531 );	// If no event is registered
	if( !pEvent )
		return;

	if( g_eLocal.GetState( 531 ) == 0 )	// If it is not the event period
		return;

	int nElapsed	= (int)GetEventElapsed();

	if( nElapsed > 62)
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "CallTheRoll: %d" ), nElapsed );
		return;
	}

	g_xWSUserManager->CallTheRoll( nElapsed );
}
#endif	// __WORLDSERVER

#ifdef __EVENT_0117
void CEventGeneric::AddSpawn( int nEvent, DWORD dwType, DWORD dwIndex, int nMax, float fRatio, DWORD dwInterval )
{
	CSpawn* pSpawn	= new CSpawn( dwType, dwIndex, nMax, fRatio, dwInterval );
	bool bResult	= m_mapSpawn.insert( std::map<int, CSpawn*>::value_type( nEvent, pSpawn ) ).second;

	if( bResult == false )
	{
		SAFE_DELETE( pSpawn );
	}
}

void CEventGeneric::AddRegionGeneric( int nLevel, DWORD dwWorldId, CRespawnInfo* pi )
{
	REGION_GENERIC	regionGeneric;
	regionGeneric.nLevel	= nLevel;
	regionGeneric.dwWorldId		= dwWorldId;
	regionGeneric.pi	= pi;

	m_aRegionGeneric.push_back( regionGeneric );
}

bool prRegionGeneric( REGION_GENERIC r1, REGION_GENERIC r2 )
{
	return r2.nLevel > r1.nLevel;
}

void CEventGeneric::SortRegionGeneric( void )
{
	std::sort( m_aRegionGeneric.begin(), m_aRegionGeneric.end(),  prRegionGeneric );
}

void CEventGeneric::Spawn( void )
{
	if( m_aRegionGeneric.size() == 0 )
		return;
	for( std::map<int, CSpawn*>::iterator i	= m_mapSpawn.begin(); i != m_mapSpawn.end(); ++i )
	{
		if( g_eLocal.GetState( i->first ) )
		{
			CSpawn* pSpawn	= i->second;
			if( pSpawn->IsTimeout() )
			{
				int nIndex	= pSpawn->GetSpawnIndex( m_aRegionGeneric.size() );
				CWorld* pWorld	= g_WorldMng.GetWorld( m_aRegionGeneric[nIndex].dwWorldId );
				if( pWorld )
				{
					D3DXVECTOR3 v;
					m_aRegionGeneric[nIndex].pi->GetPos( v );
					v.y		=	pWorld->GetLandHeight( v.x, v.z ) + 1.0f;
					CObj* pObj	= CreateObj( D3DDEVICE, pSpawn->m_dwType, pSpawn->m_dwIndex );
					if( pSpawn->m_dwType == OT_ITEM )
					{
						FLItemElem* pItemElem	= new FLItemElem;
						pItemElem->m_dwItemId	= pSpawn->m_dwIndex;
						pItemElem->m_nItemNum	= 1;
						PT_ITEM_SPEC pItemProp	= pItemElem->GetProp();
						pItemElem->m_nHitPoint	= ( pItemProp->dwEndurance == -1 ) ? 0 : pItemProp->dwEndurance;//pItemProp->dwEndurance;
						pItemElem->SetSerialNumber();
						( (CItem*)pObj )->m_dwDropTime	= g_tmCurrent + MIN( 1440 );	// Keep for 24 hours
						( (CItem*)pObj )->m_pItemBase	= pItemElem;
						pObj->SetPos( v );
//#ifdef _DEBUG
						FLTRACE_LOG( PROGRAM_NAME, _T( "spawn: type = %d, index = %d, world = %d, x = %f, z = %f" ), OT_ITEM, pItemElem->m_dwItemId, pWorld->GetID(), pObj->GetPos().x, pObj->GetPos().z );
//#endif	// _DEBUG
						if( pWorld->ADDOBJ( pObj, TRUE, nTempLayer ) == FALSE )
						{
							SAFE_DELETE( pObj );
						}
					}
					else
					{
						// Monster and control spawns are to be added later
						SAFE_DELETE( pObj );
					}
				}	// pWorld
			}	// IsTimeout
		}
	}
}

CSpawn::CSpawn()
{
	m_nMax	= 0;
	m_fRatio	= 0.0F;
	m_dwType	= 0;
	m_dwIndex	= 0;
	m_dwInterval	= 0;
	m_dwTimeout		= 0;
}

CSpawn::CSpawn( DWORD dwType, DWORD dwIndex, int nMax, float fRatio, DWORD dwInterval )
{
	m_dwType	= dwType;
	m_dwIndex	= dwIndex;
	m_nMax	= nMax;
	m_fRatio	= fRatio;
	m_dwInterval	= dwInterval;
	m_dwTimeout		= 0;
}

BOOL CSpawn::IsTimeout( void )
{
	if( g_tmCurrent >= m_dwTimeout )
	{
		m_dwTimeout		= g_tmCurrent + m_dwInterval;
		return TRUE;
	}
	return FALSE;
}
#endif	// __EVENT_0117
