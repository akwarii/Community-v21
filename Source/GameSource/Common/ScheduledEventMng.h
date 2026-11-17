// ScheduledEventMng.h: the scheduled events (CScheduledEventMng): game side of FLScheduledEvents.
//
// The scheduled events (Event/ScheduledEvents.toml) and the automatic notices (Event/Notices.toml) on the database and
// world servers (they replaced the Lua scripts Lua/Event.lua + Lua/Func/EventFunc.lua); FLScheduledEvents holds the data and
// answers the questions, this class does the game side.
//////////////////////////////////////////////////////////////////////

#if !defined(SCHEDULEDEVENTMNG_H)
#define SCHEDULEDEVENTMNG_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FLScheduledEvents.h"

// #ifdef __WORLDSERVER
// #include "FLFlyffPieceDailyPayment.h"
// #endif // __WORLDSERVER

#ifdef __WORLDSERVER
class CScheduledEventMng;
class CScheduledEventProxy
{
public:
	CScheduledEventProxy();
	virtual	~CScheduledEventProxy();
public:
	std::vector<BYTE>	GetEventList()	{	return m_vEventLists;	}
	void	SetEventList( const std::vector<BYTE> & vEventLists )	{	m_vEventLists.assign( vEventLists.begin(), vEventLists.end() );	}
	float	GetExpFactor()	{	return m_fExpFactor;	}
	void	SetExpFactor( float fExpFactor )	{	m_fExpFactor	= fExpFactor;	}
	float	GetItemDropRate()	{	return m_fItemDropRate;	}
	void	SetItemDropRate( float fItemDropRate )	{	m_fItemDropRate	= fItemDropRate;	}
	float	GetPieceItemDropRate()	{	return m_fPieceItemDropRate;	}
	void	SetPieceItemDropRate( float fPieceItemDropRate )	{	m_fPieceItemDropRate	= fPieceItemDropRate;	}
	float	GetGoldDropFactor()	{	return m_fGoldDropFactor;	}
	void	SetGoldDropFactor( float GoldDropFactor )	{	m_fGoldDropFactor	= GoldDropFactor;	}
	int		GetAttackPower()	{	return m_nAttackPower;	}
	void	SetAttackPower( int nAttackPower )	{	m_nAttackPower	= nAttackPower;		}
	int		GetDefensePower()	{	return m_fDefensePower;		}
	void	SetDefensePower( int fDefensePower )	{	m_fDefensePower	= fDefensePower;	}
	DWORD	GetCouponEvent()	{	return m_dwCouponEvent;	}
	void	SetCouponEvent( DWORD dwCouponEvent )	{	m_dwCouponEvent	= dwCouponEvent;	}
#ifdef __SCHEDULED_EVENT_CHEEREXP
	void	SetCheerExpFactor( float fCheerExpFactor ) { m_fCheerExpFactor = fCheerExpFactor; }
	float	GetCheerExpFactor() { return m_fCheerExpFactor; }
#endif // __SCHEDULED_EVENT_CHEEREXP
#ifdef __SCHEDULED_EVENT_KEEPCONNECT
	DWORD	GetKeepConnectTime()	{	return m_dwKeepConnect;	}
	void	SetKeepConnectTime( DWORD dwKeepConnect )	{	m_dwKeepConnect	= dwKeepConnect;	}
#endif // __SCHEDULED_EVENT_KEEPCONNECT

	void	SetWeatherEventExpFactor( float fWeatherEventExpFactor )	{ m_fWeatherEventExpFactor = fWeatherEventExpFactor; }
	float	GetWeatherEventExpFactor()	{ return m_fWeatherEventExpFactor; }

	void	SetShopBuyFactor( float fShopBuyFactor )	{	m_fShopBuyFactor = fShopBuyFactor;	}
	float	GetShopBuyFactor()	{	return m_fShopBuyFactor;	}
	void	SetShopSellFactor( float fShopSellFactor )	{	m_fShopSellFactor = fShopSellFactor;	}
	float	GetShopSellFactor()	{	return m_fShopSellFactor;	}

	void	Initialize( CScheduledEventMng* pScheduledEvents );
private:
	std::vector<BYTE>	m_vEventLists;
	float	m_fExpFactor;
	float	m_fItemDropRate;
	float	m_fPieceItemDropRate;
	float	m_fGoldDropFactor;
	int		m_nAttackPower;
	int		m_fDefensePower;
	DWORD	m_dwCouponEvent;
#ifdef __SCHEDULED_EVENT_CHEEREXP
	float	m_fCheerExpFactor;
#endif // __SCHEDULED_EVENT_CHEEREXP
#ifdef __SCHEDULED_EVENT_KEEPCONNECT
	DWORD	m_dwKeepConnect;
#endif // __SCHEDULED_EVENT_KEEPCONNECT
	float	m_fWeatherEventExpFactor;
	float	m_fShopBuyFactor;
	float	m_fShopSellFactor;
};

#endif // __WORLDSERVER

class CScheduledEventMng
{
public:
	CScheduledEventMng();
	virtual ~CScheduledEventMng();

	void			Clear();

#ifdef __DBSERVER
	BOOL			IsNoticeTime();
	std::vector<std::string>	GetNoticeMessage();
	BOOL			CheckEventState();
	std::map<BYTE, BOOL>	m_mapState;
	CMclCritSec		m_Access;
private:
	BOOL			m_bTimeLimit;
public:
	BOOL			IsTimeLimit()	{ return m_bTimeLimit; }
#endif // __DBSERVER

#if defined(__WORLDSERVER) || defined(__DBSERVER)
	std::vector<BYTE>	GetEventList( BOOL bProxy = TRUE );
	void			LoadScript();
	BOOL			IsPossible() { return m_bRun; }
	BOOL			m_bRun;
private:
	FLScheduledEvents	m_kEvents;
public:
#endif // __WORLDSERVER, __DBSERVER

#ifdef __WORLDSERVER
	void			SetState( BYTE nId, BOOL bState );
	float			GetExpFactor( BOOL bProxy = TRUE );
	float			GetItemDropRate( BOOL bProxy = TRUE );
	float			GetPieceItemDropRate( BOOL bProxy = TRUE );
	float			GetGoldDropFactor( BOOL bProxy = TRUE );
	int				GetAttackPower( BOOL bProxy = TRUE );
	int				GetDefensePower( BOOL bProxy = TRUE );

	void			SetCoupon( FLWSUser* pUser, DWORD dwTick );

	std::string			GetDesc( BYTE nId );	// x
#ifdef __SCHEDULED_EVENT_GIFT
	void			SetLevelUpGift( FLWSUser* pUser, int nLevel );		// x
#endif // __SCHEDULED_EVENT_GIFT
	std::map<DWORD, int>	GetItem( DWORD dwLevel );	// x
	void GetAllEventList( FLWSUser* pUser );	// x
	void GetEventInfo( FLWSUser* pUser, int nId );	// x
#ifdef __SCHEDULED_EVENT_CHEEREXP
	float GetCheerExpFactor( BOOL bProxy = TRUE );
#endif // __SCHEDULED_EVENT_CHEEREXP

	float			GetWeatherEventExpFactor( BOOL bProxy = TRUE );
	std::string			GetWeatherEventTitle();

	float			GetShopBuyFactor( BOOL bProxy = TRUE );
	float			GetShopSellFactor( BOOL bProxy = TRUE );
#endif // __WORLDSERVER

	DWORD	GetCouponEvent( BOOL bProxy = TRUE );

#ifdef __WORLDSERVER
	void	PrepareProxy()	{	m_proxy.Initialize( this );	}
private:
	CScheduledEventProxy	m_proxy;

#ifdef __SCHEDULED_EVENT_SPAWN
private:
	struct __SPAWNINFO
	{
		int		nType;
		DWORD	dwId, dwInterval, dwTimeOut;

		//////////////////////////////////////////////////////////////////////////
		// mirchang_101012 Added setup according to type
		BYTE	byFlag;

		__SPAWNINFO( int nT, DWORD dwI, DWORD dwIT, BYTE byFl ) : nType( nT ), dwId( dwI ), dwInterval( dwIT ), byFlag( byFl ), dwTimeOut( 0 ) {}
		//////////////////////////////////////////////////////////////////////////

		BOOL	IsTimeOut()
		{
			DWORD dwCurrentTime = timeGetTime();
			if( dwTimeOut > dwCurrentTime )
				return FALSE;
			dwTimeOut = dwCurrentTime + dwInterval;
			return TRUE;
		}
	};
	typedef std::vector<__SPAWNINFO> VECSPAWNINFO;

	struct __SPAWNREGION
	{
		DWORD	dwWorldId;		// World number
		CRect	rect;	// Reference area
		__SPAWNREGION( DWORD dwWI, CRect & r ) : dwWorldId( dwWI ), rect( r ) {}
		D3DXVECTOR3 GetPos() { return D3DXVECTOR3( (float)( xRandom( rect.left, rect.right ) ), 0.0f, (float)( xRandom( rect.top, rect.bottom ) ) ); }
	};

	std::vector<__SPAWNREGION>	m_vecSpawnRegion;		// Creation position (world and coordinates) info of items and monsters during a spawn event

	std::map<BYTE, VECSPAWNINFO>	m_mapSpawnList;			// Item and monster info to be created during a spawn event
	std::map<DWORD, BYTE>		m_mapMonsterId;			// Needed to check whether a monster created during a spawn event is for the event
	std::map<OBJID, BYTE>		m_mapSpawnedMonster;	// Stores the list of monsters actually created during a spawn event (needed to delete them when the event ends)
	std::vector<BYTE>			m_vecEndSpawnEvent;			// List of ended event IDs ( if spawn monsters remain, delete them all and then remove the ID )

	void	SetSpawnEvent( BYTE nId, BOOL bState );
	__SPAWNREGION GetSpawnRegion() { return m_vecSpawnRegion.at( xRandom( m_vecSpawnRegion.size() ) ); }
public:
	void	SetAddSpawnRegion( DWORD dwWorldId, CRect & rect ) { m_vecSpawnRegion.push_back( __SPAWNREGION( dwWorldId, rect ) ); }
	BOOL	IsEventSpawnMonster( DWORD dwMonsterId ) { return m_mapMonsterId.find( dwMonsterId ) != m_mapMonsterId.end(); }
	void	EventSpawnProcess();
	void	DeleteEndEventProcess();
	void	RemoveSpawnedMonster( OBJID objId ) { m_mapSpawnedMonster.erase( objId ); }
#endif // __SCHEDULED_EVENT_SPAWN

#ifdef __SCHEDULED_EVENT_KEEPCONNECT
private:

	typedef struct _T_KEEP_CONNECT_ITEM
	{
		DWORD	dwItemId;
		int		nItemNum;
		BYTE	byFlag;

	} T_KEEP_CONNECT_ITEM, *PT_KEEP_CONNECT_ITEM;

	std::vector<u_long>	m_vecKeepConnectUser;
	std::vector<T_KEEP_CONNECT_ITEM> m_vecKeepConnectItem;

public:
	void			SetKeepConnectEvent( FLWSUser* pUser, DWORD dwTick );
	DWORD			GetKeepConnectTime( BOOL bProxy = TRUE );
	void			GetKeepConnectItem();
	void			KeepConnectEventProcess();
#endif // __SCHEDULED_EVENT_KEEPCONNECT

	private:

		typedef struct _T_TROUPE_EXPUP_DATA
		{
			DWORD	dwTroupeMemberCount;
			float	fTroupeExpUpFactor;

			_T_TROUPE_EXPUP_DATA()
			{
				dwTroupeMemberCount		= 0;
				fTroupeExpUpFactor		= 1.0f;
			}

		} T_TROUPE_EXPUP_DATA, *PT_TROUPE_EXPUP_DATA;

		std::vector<T_TROUPE_EXPUP_DATA>		m_vecTroupeExpUpData;

	public:
		void		GetTroupeExpUpEvent();
		float		GetTroupeExpUpFactor( DWORD dwTroupeMemberCount );


	//////////////////////////////////////////////////////////////////////////
// 	private:
// 		FLFlyffPieceDailyPayment	m_kFlyffPiece;
//
// 	public:
//
//
	//////////////////////////////////////////////////////////////////////////


#endif // __WORLDSERVER
};

#endif // !defined(SCHEDULEDEVENTMNG_H)
