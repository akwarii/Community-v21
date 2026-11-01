#ifndef __AI_BEAR_H
#define __AI_BEAR_H

#include <memory/FLMemPooler.h>

class CAIBear : public CAIInterface
{
	CTimer  m_cTimeBuff;
	BOOL	m_bEventFlag[5];
	D3DXVECTOR3 m_vPosBegin;		// Initially created coordinates.
	int		m_nEvent;				// Current pattern state.
	int		m_nAttackType;			// Attack method.
	DWORD	m_tmReattack;			// Re-attack timer.
	DWORD	m_tmAddReattack;		// Random offset of the re-attack timer. (this random value can sometimes make it fire sooner)
	DWORD	m_tmTrace;				// Chase time.
	DWORD	m_tmTimeOver;			// Detect cases where it stops attacking due to unexpected circumstances
	OBJID	m_idTarget;				// Attack target
	D3DXVECTOR3	m_vTarget;			// Attack position.
	int		m_nAppearCnt;			// Appearance counter.
	
	OBJID	m_idLastAttacker;		// The one who last attacked me.

	BOOL	m_bDefenseMode;			// Defense stance mode.
	
	BOOL	MoveProcessIdle();
	BOOL	MoveProcessRage();
	BOOL	MoveProcessRunaway();
	
	BOOL	StopProcessIdle();

	BOOL	SelectTarget( void );		// Select a target when it is re-attack timing.
		
	void Init( void );
	void Destroy( void );

public:
	
	CAIBear();
	CAIBear( CObj* pObj );
	virtual ~CAIBear();
	
	virtual void			InitAI();
	virtual BOOL			IsIdleMode();

	void	SummonMonster( DWORD dwObjIndex, D3DXVECTOR3 vPos );

	int GetEvent( void ) { return m_nEvent; }
	BOOL	StateInit( const AIMSG & msg );
	BOOL	StateIdle( const AIMSG & msg );
	BOOL	StateWander( const AIMSG & msg );
	BOOL	StateRunaway( const AIMSG & msg );
	BOOL	StateEvade( const AIMSG & msg );
	BOOL	StateRage( const AIMSG & msg );

public:
	MEMPOOLER_DECLARE( CAIBear );
	
	DECLARE_AISTATE( CAIBear )
};

#endif

