#ifndef __AIMETEONYKER_H__
#define	__AIMETEONYKER_H__

class CAIMeteonyker : public CAIInterface
{
//	0. Basic attack
	OBJID	m_dwIdTarget;
	u_long	m_uParty;
//	1. Find the user who dealt the most damage to itself over 30 seconds
//	Attack with Mvr_Meteonyker_dmg3.ani
//	Damage 5000-20000
	int		m_cbRetaliation;					// 30-second count
	std::map<OBJID, int>	m_mapDamage;	// Accumulated damage
	void	AddDamage( OBJID idAttacker, int nDamage );	// Accumulate damage
	void	ResetDamage( void );	// After initializing GetDealer
	OBJID	GetDealer( void );	// Among dealers that are not alive
	BOOL	ProcessRetaliation( void );
// 1. Triggers with a 5% chance on every attack.
// Summons all characters within a 30m range and attacks.
	BOOL	ProcessSummon( BOOL bUnconditional = FALSE );
//	3. Once Meteonyker R's own HP drops to 20% or below, triggers with a 2% chance on every attack.								
//	Damages all characters in the WdVolcaneRed map and inflicts 'burn'.
//	Burn (debuff)	The target takes 500 damage per tick for 120 seconds.
	BOOL	ProcessBurn( BOOL bUnconditional = FALSE );
//	4. When own HP drops to 30% or below, recover 50% HP once only.
//	BOOL	m_bHeal;

//	5. Changed	// Every 20th attack triggers a 'wide-area attack' or 'special attack'
	int		m_cbAttack;
	int		m_nSPAttackType;
	BOOL	ProcessSPAttack( void );

	BOOL	ProcessHeal( void );
	time_t	m_tmRecovery;
	void	ProcessRecovery( void );
//	5. When own HP reaches 2%, all attack power increases 2x
	DWORD	m_dwHPOld;
	BOOL	m_bCritical;
	time_t	m_tmAttackDelay;
	time_t	m_tmTrace;
	DWORD	m_dwAtk;
	BOOL	SelectTarget( void );
	OBJID	m_idLastAttacker;
	D3DXVECTOR3	m_vPosBegin;
	BOOL	m_bReturnToBegin;
	time_t	m_tmReturnToBegin;
	time_t	m_tmAttack;
	D3DXVECTOR3	m_vOldPos;
	time_t	m_tmMove;
	D3DXVECTOR3	m_vPosDamage;

	void Init( void );
	void Destroy( void );
	BOOL	MoveProcessIdle( void );
	BOOL	MoveProcessRage( void );
	BOOL	MoveProcessRunaway( void );
	BOOL	StateInit( const AIMSG & msg );
	BOOL	StateIdle( const AIMSG & msg );
	BOOL	StateRage( const AIMSG & msg );

	void	SetStop( DWORD dwTime );
	BOOL	IsEndStop( void );
	BOOL	IsMove() {	return GetMover()->m_pActMover->IsMove();	}
	void	MoveToDst( const D3DXVECTOR3& vDst );
	void	MoveToDst( OBJID dwIdTarget );
	void	MoveToRandom( UINT nState );
	BOOL	IsInRange( const D3DXVECTOR3& vDistant, FLOAT fRange );
	void	DoReturnToBegin( BOOL bReturn = TRUE );
#ifdef METEONYKER_SUBSUMMON
	std::vector<OBJID>	m_vecIdSummon;					// The IDs of summoned monsters are filled in.
	void SubSummonProcess( CMover * /*pTarget*/ );
	int m_nSummonHPPercent;
#endif // METEONYKER_SUBSUMMON
private:
	CMover*		GetTarget( OBJID objid );
public:
	CAIMeteonyker();
	CAIMeteonyker( CObj* pObj );
	virtual	~CAIMeteonyker();

	virtual	void			InitAI( void );
	virtual BOOL			IsIdleMode();
	virtual	BOOL			IsReturnToBegin( void )		{	return m_bReturnToBegin;	}

	void	SetTarget( OBJID dwIdTarget, u_long uParty );

	DECLARE_AISTATE( CAIMeteonyker );
};

#endif	// __AIMETEONYKER_H__