#ifndef __SPEVENT_H__
#define	__SPEVENT_H__

// Event/DailyEventDrop.toml, loaded once per program: drops_per_day of the Christmas style event (CXMasEvent) and
// hour_weights, the relative share of the drops of each hour 0 ... 23. The hour weights share the drops of CXMasEvent,
// of the CEventGeneric items (Event/Events.toml) and of the drop_item of the scheduled events (FLScheduledEvents) over the day.
class CDailyEventDrop
{
public:
	enum { HOURS = 24 };

	static	CDailyEventDrop*	GetInstance( void );

	// (Re)reads the file; logs and keeps the previous values on failure.
	BOOL	Load( const char* szFile = "Event/DailyEventDrop.toml" );
	BOOL	IsLoaded() const	{	return m_bLoaded;	}
	int		DropsPerDay() const	{	return m_nDropsPerDay;	}
	const std::vector< int >&	HourWeights() const	{	return m_vecHourWeights;	}
	// adwInterval[ h ]: milliseconds between two drops in the hour h when nPerDay drops a day are shared by the hour weights
	void	Intervals( int nPerDay, DWORD adwInterval[ HOURS ] ) const;

private:
	CDailyEventDrop() : m_bLoaded( FALSE ), m_nDropsPerDay( 0 )	{}
	BOOL	m_bLoaded;
	int		m_nDropsPerDay;
	std::vector< int >	m_vecHourWeights;
};

class CSPEvent
{
private:

public:
	CSPEvent()	{}
	virtual	~CSPEvent()	{}
};

class CXMasEvent : public CSPEvent
{
public:
	CXMasEvent();
	virtual	~CXMasEvent();
	BOOL	LoadScript();
	BOOL	IsTimeout( int nHour );
	void	Skip( LONG lSkip );

	static	CXMasEvent*	GetInstance( void );

private:
	DWORD	m_adwInterval[24];
	DWORD	m_dwTimeout;
	LONG		m_lSkip;
};

#define	MAX_EVENT_TITLE		100
typedef	struct	_EVENT_GENERIC
{
	int	nId;	// Event number, starts at 500, maximum is 531
	int	nFlag;		// Event flag, 1 shifted left by (event number - 500)
	time_t	tStart;		// Start time
	time_t	tEnd;		// End time
	FLOAT	fExpFactor;
	FLOAT	fItemDropRate;
	char	pszTitle[MAX_EVENT_TITLE];
	_EVENT_GENERIC()
	{
		nId	= 0;
		nFlag	= 0;
		tStart	= 0;
		tEnd	= 0;
		pszTitle[0]	= '\0';
		fExpFactor	= 1.0f;
		fItemDropRate = 1.0f;
	}
}	EVENT_GENERIC,	*PEVENT_GENERIC;

class CEventItem
{
private:
	int		m_nMax;		// Maximum drops per day
	DWORD	m_adwInterval[24];
	DWORD	m_dwTimeout;
	LONG	m_lSkip;
public:
	DWORD	m_dwItemId;		// Item number
	int		m_nNum;		// Maximum drops per time
public:
//
	CEventItem();
	CEventItem( DWORD dwItemId, int nMax, int nNum );
	virtual	~CEventItem()	{}
//	op
	BOOL	IsTimeout( int nHour );		// Is it a drop cycle?
	void	Skip( LONG lSkip );		// Set the number of drops to ignore in the drop cycle
	void	Serialize( CAr & ar );
};
// Because the project is not loaded on the core server
// The trans server manages the objects.

#ifdef __EVENT_0117
typedef	struct	_REGION_GENERIC		// Area info used for spawn events (items, monsters)
{
	int		nLevel;	// Area level
	DWORD	dwWorldId;		// World number
	CRespawnInfo* pi;	// Reference area
}	REGION_GENERIC,	*PREGION_GENERIC;

class CSpawn
{
private:
	int		m_nMax;		// Maximum spawns per day
	float	m_fRatio;	// Spawn probability of the highest level relative to the lowest level area
	DWORD	m_dwInterval;	// Spawn interval ms
	DWORD	m_dwTimeout;	// Spawn time timeout
public:
	DWORD	m_dwType;	// Spawn object type
	DWORD	m_dwIndex;		// Spawn object index
public:
// Constructions
	CSpawn();
	CSpawn( DWORD dwType, DWORD dwIndex, int nMax, float fRatio, DWORD dwInterval );
	virtual	~CSpawn()	{}
//	Operations
	BOOL	IsTimeout( void );	// Is it a spawn cycle?
private:
	DWORD	GetMaxSpawnProbability( int nMax )
	{
		FLASSERT( m_fRatio > 0 );
		return	( (DWORD)( ( nMax + ( m_fRatio - 1.0F ) * ( nMax - 1 ) / 2.0F ) * 100.0F ) );
	}
public:
	int	GetSpawnIndex( int nMax )
	{
		FLASSERT( m_fRatio > 0 );
		DWORD dwProb	= xRand() % GetMaxSpawnProbability( nMax );
		float c	= ( m_fRatio - 1.0F ) / (float)nMax;
		float D	= pow( c + 2, 2 ) - 4 * c * ( 2 - dwProb / 50.0F );
		int nIndex	= 0;
		if( D > 0 )
			nIndex	= (int)( ( - ( 2 + c ) + sqrt( D ) ) / ( 2 * c ) + 1 );
		else
			nIndex	= (int)( ( - ( 2 + c ) - sqrt( D ) ) / ( 2 * c ) + 1 );
		if( nIndex < 0 || nIndex >= nMax )
		{
			// error
			nIndex	= 0;
		}
		return nIndex;
	}
};
#endif	// __EVENT_0117

#ifdef __EVENT_0117
class CRespawnInfo;
#endif	// __EVENT_0117
class CEventGeneric
{

public:
	typedef struct _T_CALLTHEROLL_ITEM
	{
		DWORD	dwItemId;
		int		nItemNum;
		int		nBinds;
		_T_CALLTHEROLL_ITEM( DWORD dwII, int nIN, int nB )
			: dwItemId( dwII ), nItemNum( nIN ), nBinds( nB ) {}
	} T_CALLTHEROLL_ITEM, *PT_CALLTHEROLL_ITEM;


private:
	std::map< int, std::vector<T_CALLTHEROLL_ITEM> >	m_mapCallTheRollItem;

	std::map<int, int> m_mapEventLimitLevel;

private:
	DWORD	m_dwFlag;
	std::list<PEVENT_GENERIC>	m_lspEvent;
	std::map<int, std::list<CEventItem*>*>	m_mapEventItemList;

#ifdef __EVENT_0117
	std::vector<REGION_GENERIC>	m_aRegionGeneric;	// Store the respawn areas of all worlds in a vector.	// world number, region, level
	std::map<int, CSpawn*>	m_mapSpawn;		// Map used to fetch spawns when an event is activated, if that event includes a spawn.
#endif	// __EVENT_0117

public:
	CEventGeneric();
	virtual	~CEventGeneric();
//	op
	void Clear( BOOL bDestructor = TRUE );
	// Load script
	BOOL	LoadScript( LPCSTR lpFilename );
	// Add items that drop while the event is active
	BOOL	AddItem( int nEvent, DWORD dwItemId, int nMax, int nNum );


	bool	AddCallTheRollItem( int nCallTheRollCount, DWORD dwItemId, int nItemNum, int nBinds );

	bool	GetCallTheRollItem( int nCallTheRollCount, std::vector<T_CALLTHEROLL_ITEM> & vecCallTheRollItem );

	int		GetEventLimitLevel( int nEventId );



#ifdef __WORLDSERVER
	CEventItem*	GetItem( int* pnNum );
	FLOAT	GetExpFactor( void );
	FLOAT	GetItemDropRateFactor( void );
	LONG	GetEventElapsed( void );
	void	CallTheRoll( void );

#ifdef __EVENT_0117
	void	AddSpawn( int nEvent, DWORD dwType, DWORD dwIndex, int nMax, float fRatio, DWORD dwInterval );		// Register spawn event info
	void	AddRegionGeneric( int nLevel, DWORD dwWorldId, CRespawnInfo* pi );	// Register spawn area
	void	SortRegionGeneric( void );	// Sort spawn areas
	void	Spawn( void );
#endif	// __EVENT_0117

#endif	// __WORLDSERVER
	static	CEventGeneric*	GetInstance( void );
	void	Serialize( CAr & ar );
	DWORD	GetFlag( void )		{	return m_dwFlag;	}
	BOOL	Run( void );
	std::list<PEVENT_GENERIC>*	GetEventList( void )	{	return &m_lspEvent;		}
	PEVENT_GENERIC	GetEvent( int nEvent );
};

#endif	// __SPEVENT_H__
