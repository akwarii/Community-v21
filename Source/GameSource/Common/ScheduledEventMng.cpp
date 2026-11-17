// ScheduledEventMng.cpp: the scheduled events (CScheduledEventMng): game side of FLScheduledEvents.
//
//////////////////////////////////////////////////////////////////////


#include "StdAfx.h"
#include "ScheduledEventMng.h"
#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#ifdef __SCHEDULED_EVENT_SPAWN
#include "worldmng.h"
extern	CWorldMng	g_WorldMng;
#endif // __SCHEDULED_EVENT_SPAWN
#endif // __WORLDSERVER
#ifdef __DBSERVER
#include "defineLanguage.h"
#endif // __DBSERVER
#include <ctime>
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CScheduledEventMng::CScheduledEventMng()
{
	Clear();

	m_bRun = FALSE;
#ifdef __DBSERVER
	m_bTimeLimit = TRUE;
#endif // __DBSERVER
}

CScheduledEventMng::~CScheduledEventMng()
{
	Clear();
}

void	CScheduledEventMng::Clear()
{
#ifdef __WORLDSERVER
#ifdef __SCHEDULED_EVENT_SPAWN
	m_mapSpawnList.clear();			// Item and monster info to be created during a spawn event
	m_mapMonsterId.clear();			// Needed to check whether a monster created during a spawn event is for the event
	m_vecSpawnRegion.clear();		// Creation position (world and coordinates) info of items and monsters during a spawn event
	m_mapSpawnedMonster.clear();	// Stores the list of monsters actually created during a spawn event (needed to delete them when the event ends)
	m_vecEndSpawnEvent.clear();		// List of ended event IDs ( if spawn monsters remain, delete them all and then remove the ID )
#endif // __SCHEDULED_EVENT_SPAWN
#ifdef __SCHEDULED_EVENT_KEEPCONNECT
	m_vecKeepConnectUser.clear();
	m_vecKeepConnectItem.clear();
#endif // __SCHEDULED_EVENT_KEEPCONNECT
	m_vecTroupeExpUpData.clear();
#endif // __WORLDSERVER
}

#ifdef __DBSERVER
BOOL CScheduledEventMng::IsNoticeTime()
{
	if( !IsPossible() )
		return FALSE;

	return m_kEvents.IsNoticeTime( time( NULL ) ) ? TRUE : FALSE;
}

std::vector<std::string> CScheduledEventMng::GetNoticeMessage()
{
	if( !IsPossible() )
		return std::vector<std::string>();

	return m_kEvents.NoticeMessages();
}

BOOL CScheduledEventMng::CheckEventState()
{
	if( !IsPossible() )
		return FALSE;

	const std::vector< std::pair<int, int> > vecChanged = m_kEvents.UpdateStates( time( NULL ) );
	m_mapState.clear();
	for( size_t i = 0; i < vecChanged.size(); ++i )
		m_mapState.insert( std::make_pair( static_cast<BYTE>( vecChanged[i].first ), static_cast<BOOL>( vecChanged[i].second ) ) );

	return m_mapState.empty() ? FALSE : TRUE;
}
#endif // __DBSERVER

#if defined(__WORLDSERVER) || defined(__DBSERVER)
std::vector<BYTE> CScheduledEventMng::GetEventList( BOOL bProxy )
{
	std::vector<BYTE> vecList;

	if( !IsPossible() )
		return vecList;

#ifdef __WORLDSERVER
		if( bProxy )
			return m_proxy.GetEventList();
#else
	UNREFERENCED_PARAMETER( bProxy );
#endif // __WORLDSERVER

	const std::vector<int> vecIds = m_kEvents.ActiveEvents();
	for( size_t i = 0; i < vecIds.size(); ++i )
		vecList.push_back( static_cast<BYTE>( vecIds[i] ) );

	return vecList;
}

void CScheduledEventMng::LoadScript()
{
	m_bRun = FALSE;

	BOOL bLoaded = m_kEvents.LoadEvents( "Event/ScheduledEvents.toml", "Event/DailyEventDrop.toml" ) ? TRUE : FALSE;
#ifdef __DBSERVER
	if( bLoaded && m_kEvents.LoadNotices( "Event/Notices.toml", time( NULL ) ) == false )
		bLoaded = FALSE;
#endif // __DBSERVER

	if( bLoaded )
	{
		m_bRun = TRUE;
#ifdef __WORLDSERVER
		PrepareProxy();

#ifdef __SCHEDULED_EVENT_SPAWN
		for( std::map<BYTE, VECSPAWNINFO>::iterator it=m_mapSpawnList.begin(); it!=m_mapSpawnList.end(); it++ )
			m_vecEndSpawnEvent.push_back( it->first );
		m_mapSpawnList.clear();
#endif // __SCHEDULED_EVENT_SPAWN
#endif // __WORLDSERVER

#ifdef __DBSERVER
		if( g_xFlyffConfig->GetMainLanguage() == LANG_VTN )
			m_bTimeLimit = m_kEvents.VietnamPlayTimeLimit() ? TRUE : FALSE;
#endif // __DBSERVER
	}
	else
	{
		m_kEvents.Clear();
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD Event/ScheduledEvents.toml, Event/DailyEventDrop.toml or Event/Notices.toml: the scheduled events are off ]" ) );
	}
}
#endif // __WORLDSERVER, __DBSERVER

#ifdef __WORLDSERVER
void CScheduledEventMng::SetState( BYTE nId, BOOL bState )
{
	if( !IsPossible() )
		return;

	if( m_kEvents.SetState( nId, bState ? 1 : 0 ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Have Not Event - ID:%d" ), nId );
		return;
	}
	FLINFO_LOG( PROGRAM_NAME, _T( "Event - ID:%d,  Title:%s,  State:%d" ), nId, GetDesc( nId ).c_str(), bState ? 1 : 0 );
#ifdef __SCHEDULED_EVENT_SPAWN
	SetSpawnEvent( nId, bState );
#endif // __SCHEDULED_EVENT_SPAWN
}

string CScheduledEventMng::GetDesc( BYTE nId )
{
	const FLScheduledEvents::Event* pEvent = IsPossible() ? m_kEvents.Find( nId ) : NULL;
	return pEvent != NULL ? pEvent->title : string();
}

std::map<DWORD, int> CScheduledEventMng::GetItem( DWORD dwLevel )
{
	std::map<DWORD, int> mapItem;

	if( !IsPossible() )
		return mapItem;

	const time_t tNow = time( NULL );
	tm kNow = {};
	localtime_s( &kNow, &tNow );
	const std::vector< std::pair<const FLScheduledEvents::DropItem*, int> > vecDrops
		= m_kEvents.DropItems( static_cast<double>( GetTickCount() ), static_cast<int>( dwLevel ), kNow.tm_hour,
			[]( int nMax ) { return static_cast<int>( xRandom( static_cast<DWORD>( nMax ) + 1 ) ); } );
	for( size_t i = 0; i < vecDrops.size(); ++i )
		mapItem.insert( make_pair( static_cast<DWORD>( vecDrops[i].first->itemId ), vecDrops[i].second ) );

	return mapItem;
}

float CScheduledEventMng::GetExpFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetExpFactor();

	return static_cast<float>( m_kEvents.ExpFactor() );
}

float CScheduledEventMng::GetItemDropRate( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetItemDropRate();

	return static_cast<float>( m_kEvents.ItemDropRate() );
}

float CScheduledEventMng::GetPieceItemDropRate( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetPieceItemDropRate();

	return static_cast<float>( m_kEvents.PieceItemDropRate() );
}

float CScheduledEventMng::GetGoldDropFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetGoldDropFactor();

	return static_cast<float>( m_kEvents.GoldDropFactor() );
}

void CScheduledEventMng::GetAllEventList( FLWSUser* pUser )
{
	if( !IsPossible() )
		return;

	const std::vector<std::string> vecLines = m_kEvents.EventListText();
	for( size_t i = 0; i < vecLines.size(); ++i )
		pUser->AddText( vecLines[i].c_str() );
}

void CScheduledEventMng::GetEventInfo( FLWSUser* pUser, int nId )
{
	if( !IsPossible() )
		return;

	const std::vector<std::string> vecLines = m_kEvents.EventInfoText( nId );
	for( size_t i = 0; i < vecLines.size(); ++i )
		pUser->AddText( vecLines[i].c_str() );
}

int CScheduledEventMng::GetAttackPower( BOOL bProxy )
{
	if( !IsPossible() )
		return 0;

	if( bProxy )
		return m_proxy.GetAttackPower();

	return m_kEvents.AttackPower();
}

int CScheduledEventMng::GetDefensePower( BOOL bProxy )
{
	if( !IsPossible() )
		return 0;

	if( bProxy )
		return m_proxy.GetDefensePower();

	return m_kEvents.DefensePower();
}

DWORD CScheduledEventMng::GetCouponEvent( BOOL bProxy )
{
	if( !IsPossible() )
		return 0;

	if( bProxy )
		return m_proxy.GetCouponEvent();

	return m_kEvents.CouponMs();
}

void CScheduledEventMng::SetCoupon( FLWSUser* pUser, DWORD dwTick )
{
	if( !IsPossible() )
		return;

	if( !IsValidObj( pUser ) )
		return;

	DWORD dwCouponEvent	= GetCouponEvent();

	if( dwCouponEvent )
	{
		if( dwTick > pUser->m_dwTickCoupon + dwCouponEvent )
		{
			pUser->m_nCoupon++;
			pUser->m_dwTickCoupon = dwTick;
			pUser->AddCoupon( pUser->m_nCoupon );
		}
	}
	else
		pUser->m_dwTickCoupon	= dwTick;
}

#ifdef __SCHEDULED_EVENT_GIFT
void CScheduledEventMng::SetLevelUpGift( FLWSUser* pUser, int nLevel )
{
	if( !IsPossible() )
		return;

	const std::vector<const FLScheduledEvents::Gift*> vecGifts
		= m_kEvents.LevelUpGifts( nLevel, pUser->m_playAccount.lpszAccount, pUser->GetLegendChar(), pUser->GetJob() );
	for( size_t i = 0; i < vecGifts.size(); ++i )
	{
		const FLScheduledEvents::Gift& kGift = *vecGifts[i];
		const DWORD dwItemId = kGift.itemId;
		const int nItemNum = kGift.count;

		if( !g_xSpecManager->GetSpecItem( dwItemId ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL. ItemId = \"%s\"" ), kGift.item.c_str() );
			continue;
		}

		FLItemElem itemElem;
		itemElem.m_dwItemId = dwItemId;
		itemElem.m_nItemNum	= nItemNum;
		BYTE byFlag = static_cast<BYTE>( kGift.flag );
		if( byFlag != FLItemElem::normal )
		{
			byFlag = FLItemElem::binds;
		}
		itemElem.SetFlag( byFlag );
		itemElem.SetSerialNumber();

		LogItemInfo aLogItem;
		FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "E" );
		FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), pUser->GetName() );
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();


		if( pUser->CreateItem( &itemElem ) )
		{	// Write log
			FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "EVENT_LEVELUP_GIFT" );
			g_DPSrvr.OnLogItem( aLogItem, &itemElem, nItemNum );
		}
		else
		{	// Pay by mail
			g_dpDBClient.SendQueryPostMail( pUser->m_idPlayer, 0, itemElem, 0, "", "" );
			FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "EVENT_LEVELUP_GIFT_POST" );
			g_DPSrvr.OnLogItem( aLogItem, &itemElem, nItemNum );
		}

		pUser->AddDefinedText( TID_GAME_EVENT_LEVELUP_GIFT, "\"%s\"", (LPCTSTR)( itemElem.GetName() ) );
	}
}
#endif // __SCHEDULED_EVENT_GIFT

#ifdef __SCHEDULED_EVENT_CHEEREXP
float CScheduledEventMng::GetCheerExpFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetCheerExpFactor();

	return static_cast<float>( m_kEvents.CheerExpFactor() );
}
#endif // __SCHEDULED_EVENT_CHEEREXP

#ifdef __SCHEDULED_EVENT_SPAWN
void CScheduledEventMng::SetSpawnEvent( BYTE nId, BOOL bState )
{
	const FLScheduledEvents::Event* pEvent = m_kEvents.Find( nId );
	const size_t nSize = pEvent != NULL ? pEvent->spawns.size() : 0;

	if( bState && nSize > 0 )
	{
		VECSPAWNINFO vecTemp;
		for( size_t i = 0; i < nSize; ++i )
		{
			const FLScheduledEvents::Spawn& kSpawn = pEvent->spawns[i];
			int nType = kSpawn.type;
			DWORD dwId = kSpawn.objId;
			DWORD dwInterval = static_cast<DWORD>( kSpawn.perDay );

			//////////////////////////////////////////////////////////////////////////
			// mirchang_101012 Added setup according to type
			BYTE byFlag = static_cast<BYTE>( kSpawn.flag );
			if( nType == OT_ITEM )
			{
				if( byFlag != FLItemElem::normal )
				{
					byFlag = FLItemElem::binds;
				}
			}
			else if( nType == OT_MOVER )
			{
				if( byFlag != 0 )
				{
					byFlag = 1;
				}
			}
			//////////////////////////////////////////////////////////////////////////

			dwInterval = 86400000 / dwInterval;

			//////////////////////////////////////////////////////////////////////////
			// mirchang_101012 Added setup according to type
			vecTemp.push_back( __SPAWNINFO( nType, dwId, dwInterval, byFlag ) );
			//////////////////////////////////////////////////////////////////////////

			if( nType == OT_MOVER )
				m_mapMonsterId.insert( make_pair( dwId, nId ) );
		}

		std::map<BYTE, VECSPAWNINFO>::iterator it = m_mapSpawnList.find( nId );
		if( it == m_mapSpawnList.end() )
			m_mapSpawnList.insert( make_pair( nId, vecTemp ) );
		else
			it->second.assign( vecTemp.begin(), vecTemp.end() );

		// Remove the re-applied event from the completed list.
		for( std::vector<BYTE>::iterator itVec=m_vecEndSpawnEvent.begin(); itVec!=m_vecEndSpawnEvent.end(); )
		{
			if( (*itVec) == nId )
				itVec = m_vecEndSpawnEvent.erase( itVec );
			else
				itVec++;
		}
	}
	else
	{
		std::map<BYTE, VECSPAWNINFO>::iterator it = m_mapSpawnList.find( nId );
		if( it != m_mapSpawnList.end() )
		{
			m_vecEndSpawnEvent.push_back( it->first );	// Add the event ID to the completed list. Needed to remove the spawned monsters.
			m_mapSpawnList.erase( it );
		}
	}
}

void CScheduledEventMng::EventSpawnProcess()
{
	if( m_vecSpawnRegion.empty() == true )
	{
		return;
	}

	for( std::map<BYTE, VECSPAWNINFO>::iterator itMap=m_mapSpawnList.begin(); itMap!=m_mapSpawnList.end(); itMap++ )
	{
		VECSPAWNINFO* pVecSP = &itMap->second;
		for( VECSPAWNINFO::iterator itVec=pVecSP->begin(); itVec!=pVecSP->end(); itVec++ )
		{
			__SPAWNREGION sp = GetSpawnRegion();
				CWorld* pWorld	= g_WorldMng.GetWorld( sp.dwWorldId );
			if( !pWorld )
				continue;

			__SPAWNINFO* pSI = &(*itVec);
			if( !pSI->IsTimeOut() )
				continue;

			switch( pSI->nType )
			{
				case OT_ITEM:
				{
					PT_ITEM_SPEC pProp = g_xSpecManager->GetSpecItem( pSI->dwId );
					if( pProp )
					{
						D3DXVECTOR3 v = sp.GetPos();
						v.y = pWorld->GetLandHeight( v.x, v.z ) + 1.0f;
						CObj* pObj = CreateObj( D3DDEVICE, OT_ITEM, pProp->dwID );
						if( pObj )
						{
							FLItemElem* pItemElem	= new FLItemElem;
							pItemElem->m_dwItemId	= pProp->dwID;
							pItemElem->m_nItemNum	= 1;
							pItemElem->m_nHitPoint	= ( pProp->dwEndurance == -1 ) ? 0 : pProp->dwEndurance;
							pItemElem->SetSerialNumber();
							( (CItem*)pObj )->m_dwDropTime	= g_tmCurrent + MIN( 1440 );	// Kept for 24 hours
							( (CItem*)pObj )->m_pItemBase	= pItemElem;
							pObj->SetPos( v );

							//////////////////////////////////////////////////////////////////////////
							// mirchang_101012 Added setup according to type
							pItemElem->SetFlag( pSI->byFlag );
							//////////////////////////////////////////////////////////////////////////

							if( pWorld->ADDOBJ( pObj, TRUE, nDefaultLayer ) == TRUE )
							{
								FLTRACE_LOG( PROGRAM_NAME, _T( "Scheduled event spawn: type = ITEM, index = %d, world = %d, x = %f, z = %f" )
									, pItemElem->m_dwItemId, pWorld->GetID(), pObj->GetPos().x, pObj->GetPos().z );
							}
							else
							{
								SAFE_DELETE( pObj );
							}
						}
					}
					break;
				}
				case OT_MOVER:
				{
					MoverProp* pMoverProp = prj.GetMoverPropEx( pSI->dwId );
					if( pMoverProp )
					{
						CMover* pMover	= static_cast<CMover*>( CreateObj( D3DDEVICE, OT_MOVER, pMoverProp->dwID ) );
						if( pMover )
						{
							D3DXVECTOR3 v = sp.GetPos();
							v.y = pWorld->GetLandHeight( v.x, v.z ) + 1.0f;
							pMover->SetPos( v );
							pMover->InitMotion( MTI_STAND );
							pMover->UpdateLocalMatrix();
							pMover->AddItToGlobalId();

							//////////////////////////////////////////////////////////////////////////
							// mirchang_101012 Added setup according to type
							pMover->m_bActiveAttack = pSI->byFlag == 0 ? FALSE : TRUE;
							//////////////////////////////////////////////////////////////////////////

							if( pWorld->ADDOBJ( pMover, FALSE, nDefaultLayer ) == TRUE )
							{
								m_mapSpawnedMonster.insert( make_pair( pMover->GetId(), itMap->first ) );
								FLTRACE_LOG( PROGRAM_NAME, _T( "Scheduled event spawn: type = MONSTER, index = %d, world = %d, x = %f, z = %f" )
									, pSI->dwId, pWorld->GetID(), pMover->GetPos().x, pMover->GetPos().z );
							}
							else
							{
								SAFE_DELETE( pMover );
							}
						}
					}
					break;
				}
			}	// switch
		}	// for vector
	}	// for map

	DeleteEndEventProcess();
}

void CScheduledEventMng::DeleteEndEventProcess()
{
	if( m_vecEndSpawnEvent.empty() == true )
	{
		return;
	}
	// Remove spawned monsters in the event completed list. (100 per process)
	for( std::vector<BYTE>::iterator itVec=m_vecEndSpawnEvent.begin(); itVec!=m_vecEndSpawnEvent.end(); )
	{
		int nDelCount = 0;
		for( std::map<OBJID, BYTE>::iterator itMSM=m_mapSpawnedMonster.begin(); itMSM!=m_mapSpawnedMonster.end(); )
		{
			if( itMSM->second == (*itVec) )
			{
				CMover* pMover = prj.GetMover( itMSM->first );
				if( IsValidObj( pMover ) )
				{
					pMover->Delete();
					FLTRACE_LOG( PROGRAM_NAME, _T( "ID:%d, %s(%d):%d, Remain:%d" ), (*itVec), pMover->GetName(), pMover->GetIndex(), pMover->GetId(), m_mapSpawnedMonster.size() - 1 );
				}
				m_mapSpawnedMonster.erase( itMSM++ );

				nDelCount++;
				if( nDelCount == static_cast< int >(100/m_vecEndSpawnEvent.size()) )	// If 100 were deleted, delete the rest in the next process.
					break;
			}
			else
				itMSM++;
		}

		if( nDelCount == 0 )	// If there is nothing left to delete, remove the ID from the event completed list.
		{
			for( std::map<DWORD, BYTE>::iterator itMId=m_mapMonsterId.begin(); itMId!=m_mapMonsterId.end(); )
			{
				if( itMId->second == (*itVec) )
					m_mapMonsterId.erase( itMId++ );
				else
					itMId++;
			}
			FLTRACE_LOG( PROGRAM_NAME, _T( "m_vecEndSpawnEvent : %d" ), (*itVec) );
			itVec = m_vecEndSpawnEvent.erase( itVec );
		}
		else
			itVec++;
	}
}
#endif // __SCHEDULED_EVENT_SPAWN

#ifdef __SCHEDULED_EVENT_KEEPCONNECT
void CScheduledEventMng::SetKeepConnectEvent( FLWSUser* pUser, DWORD dwTick )
{
	if( !IsPossible() )
		return;

	if( !IsValidObj( pUser ) )
		return;

	DWORD dwKeepConnect	= GetKeepConnectTime();

	if( dwKeepConnect )
	{
		if( dwTick > pUser->m_dwTickKeepConnect + dwKeepConnect )
		{
			pUser->m_dwTickKeepConnect = dwTick;
			m_vecKeepConnectUser.push_back( pUser->m_idPlayer );
		}
	}
	else
		pUser->m_dwTickKeepConnect	= dwTick;
}

DWORD CScheduledEventMng::GetKeepConnectTime( BOOL bProxy )
{
	if( !IsPossible() )
		return 0;

	if( bProxy )
		return m_proxy.GetKeepConnectTime();

	return m_kEvents.KeepConnectMs();
}

void CScheduledEventMng::GetKeepConnectItem()
{
	if( !IsPossible() )
		return;

	m_vecKeepConnectItem.clear();
	const std::vector<const FLScheduledEvents::KeepConnect*> vecItems = m_kEvents.KeepConnectItems();
	for( size_t i = 0; i < vecItems.size(); ++i )
	{
		T_KEEP_CONNECT_ITEM tKeepConnectItem = { 0 };

		tKeepConnectItem.dwItemId	= vecItems[i]->itemId;
		tKeepConnectItem.nItemNum	= vecItems[i]->count;
		tKeepConnectItem.byFlag		= static_cast<BYTE>( vecItems[i]->flag );
		if( tKeepConnectItem.byFlag != FLItemElem::normal )
		{
			tKeepConnectItem.byFlag = FLItemElem::binds;
		}
		m_vecKeepConnectItem.push_back( tKeepConnectItem );
	}
}

void CScheduledEventMng::KeepConnectEventProcess()
{
	if( !IsPossible() )
		return;

	int nVecSize = m_vecKeepConnectUser.size();
	if( !nVecSize )
		return;

	u_long idPlayer;
	int nCount = 0;

	for( int i = 0; i < nVecSize; ++i )
	{
		if( nCount >= 10 )
			break;

		idPlayer = m_vecKeepConnectUser.back();
		m_vecKeepConnectUser.pop_back();

		for( std::vector<T_KEEP_CONNECT_ITEM>::iterator it = m_vecKeepConnectItem.begin(); it != m_vecKeepConnectItem.end(); ++it )
		{
			T_KEEP_CONNECT_ITEM tKeepConnectItem = { 0 };
			tKeepConnectItem = *it;
			FLItemElem itemElem;
			itemElem.m_dwItemId = tKeepConnectItem.dwItemId;
			itemElem.m_nItemNum	= tKeepConnectItem.nItemNum;
			itemElem.SetFlag( tKeepConnectItem.byFlag );
			itemElem.SetSerialNumber();

			g_dpDBClient.SendQueryPostMail( idPlayer, 0, itemElem, 0, "", "" );
		}
		++nCount;
	}
}
#endif // __SCHEDULED_EVENT_KEEPCONNECT

float CScheduledEventMng::GetWeatherEventExpFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetWeatherEventExpFactor();

	return static_cast<float>( m_kEvents.WeatherExpFactor() );
}

string CScheduledEventMng::GetWeatherEventTitle()
{
	if( !IsPossible() )
		return string();

	return m_kEvents.WeatherTitle();
}

float CScheduledEventMng::GetShopBuyFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetShopBuyFactor();

	return static_cast<float>( m_kEvents.ShopBuyFactor() );
}

float CScheduledEventMng::GetShopSellFactor( BOOL bProxy )
{
	if( !IsPossible() )
		return 1.0f;

	if( bProxy )
		return m_proxy.GetShopSellFactor();

	return static_cast<float>( m_kEvents.ShopSellFactor() );
}

void CScheduledEventMng::GetTroupeExpUpEvent()
{
	if( IsPossible() == FALSE )
	{
		return;
	}

	m_vecTroupeExpUpData.clear();

	const std::vector<const FLScheduledEvents::TroupeExp*> vecTroupes = m_kEvents.TroupeExps();
	for( size_t i = 0; i < vecTroupes.size(); ++i )
	{
		T_TROUPE_EXPUP_DATA kTroupeExpUpData;

		kTroupeExpUpData.dwTroupeMemberCount	= static_cast<DWORD>( vecTroupes[i]->members );
		if( kTroupeExpUpData.dwTroupeMemberCount > MAX_PTMEMBER_SIZE )
		{
			kTroupeExpUpData.dwTroupeMemberCount = MAX_PTMEMBER_SIZE;
		}

		kTroupeExpUpData.fTroupeExpUpFactor		= static_cast<float>( vecTroupes[i]->factor );
		if( kTroupeExpUpData.fTroupeExpUpFactor < 1.0f )
		{
			kTroupeExpUpData.fTroupeExpUpFactor = 1.0f;
		}

		m_vecTroupeExpUpData.push_back( kTroupeExpUpData );
	}
}


float CScheduledEventMng::GetTroupeExpUpFactor( DWORD dwTroupeMemberCount )
{
	float fFactor = 1.0f;

	if( IsPossible() == FALSE )
	{
		return fFactor;
	}

	if( m_vecTroupeExpUpData.empty() == true )
	{
		return fFactor;
	}

	for( std::vector<T_TROUPE_EXPUP_DATA>::const_iterator it = m_vecTroupeExpUpData.begin(); it != m_vecTroupeExpUpData.end(); ++it )
	{
		if( dwTroupeMemberCount >= it->dwTroupeMemberCount )
		{
			fFactor		= it->fTroupeExpUpFactor;
		}
	}

	if( fFactor < 1.0f )
	{
		fFactor = 1.0f;
	}

	return fFactor;
}

//////////////////////////////////////////////////////////////////////////
// void	CScheduledEventMng::GetDailyKeepConnectEvent()
//
//
//
//
//
//
//
//
//
// void	CScheduledEventMng::OnDailyKeepConnection( FLWSUser* pUser, const DWORD dwTick ) const
//
// bool	CScheduledEventMng::StartBurningMode( const T_BURNING_MODE & kMode )
//
// bool	CScheduledEventMng::EndBurningMode()
//
// void	CScheduledEventMng::ProcessCheckBurningMode( const time_t time )
//
// // 		FLPacketBroadCastMessageNoti toCoreSrvr;
// // 		toCoreSrvr.byBroadCastType	= BROADCAST_TYPE_PUTSTRING;
// // 		FLStrcpy( toCoreSrvr.szMessage, _countof( toCoreSrvr.szMessage ), prj.GetText( TID_MMI_FLYFFPIECE_TEXT07 ) );
// //
// // 		g_DPCoreClient.SendPacket( &toCoreSrvr );
//
//////////////////////////////////////////////////////////////////////////

#endif // __WORLDSERVER

#ifdef __WORLDSERVER
CScheduledEventProxy::CScheduledEventProxy()
:
m_fExpFactor( 1.0f ),
m_fItemDropRate( 1.0f ),
m_fPieceItemDropRate( 1.0f ),
m_fGoldDropFactor( 1.0f ),
m_nAttackPower( 0 ),
m_fDefensePower( 0 ),
m_dwCouponEvent( 0 )
#ifdef __SCHEDULED_EVENT_CHEEREXP
,m_fCheerExpFactor( 1.0f )
#endif // __SCHEDULED_EVENT_CHEEREXP
#ifdef __SCHEDULED_EVENT_KEEPCONNECT
, m_dwKeepConnect( 0 )
#endif // __SCHEDULED_EVENT_KEEPCONNECT
, m_fWeatherEventExpFactor( 1.0f )
, m_fShopBuyFactor( 1.0f )
, m_fShopSellFactor( 1.0f )
{
}

CScheduledEventProxy::~CScheduledEventProxy()
{
}

void CScheduledEventProxy::Initialize( CScheduledEventMng* pScheduledEvents )
{
	FLTRACE_LOG( PROGRAM_NAME, _T( "CScheduledEventProxy::Initialize" ) );

	SetEventList( pScheduledEvents->GetEventList( FALSE ) );
	SetExpFactor( pScheduledEvents->GetExpFactor( FALSE ) );
	SetItemDropRate( pScheduledEvents->GetItemDropRate( FALSE ) );
	SetPieceItemDropRate( pScheduledEvents->GetPieceItemDropRate( FALSE ) );
	SetGoldDropFactor( pScheduledEvents->GetGoldDropFactor( FALSE ) );
	SetAttackPower( pScheduledEvents->GetAttackPower( FALSE ) );
	SetDefensePower( pScheduledEvents->GetDefensePower( FALSE ) );
	SetCouponEvent( pScheduledEvents->GetCouponEvent( FALSE ) );
#ifdef __SCHEDULED_EVENT_CHEEREXP
	SetCheerExpFactor( pScheduledEvents->GetCheerExpFactor( FALSE ) );
#endif // __SCHEDULED_EVENT_CHEEREXP
#ifdef __SCHEDULED_EVENT_KEEPCONNECT
	SetKeepConnectTime( pScheduledEvents->GetKeepConnectTime( FALSE ) );
	pScheduledEvents->GetKeepConnectItem();
#endif // __SCHEDULED_EVENT_KEEPCONNECT

	SetWeatherEventExpFactor( pScheduledEvents->GetWeatherEventExpFactor( FALSE ) );

	SetShopBuyFactor( pScheduledEvents->GetShopBuyFactor( FALSE ) );
	SetShopSellFactor( pScheduledEvents->GetShopSellFactor( FALSE ) );

	pScheduledEvents->GetTroupeExpUpEvent();

	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
}
#endif // __WORLDSERVER
