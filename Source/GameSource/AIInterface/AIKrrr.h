#ifndef __AI_KRRR_H
#define __AI_KRRR_H

#include <memory/FLMemPooler.h>

class CAIKrrr : public CAIInterface
{
	BOOL	m_bEventFlag[5];
	D3DXVECTOR3 m_vPosBegin;		// Initially created coordinates.
	int		m_nEvent;				// Current pattern state.
	int		m_nAttackType;			// Attack method.
	DWORD	m_tmReattack;			// Re-attack timer.
	DWORD	m_tmAddReattack;		// Random offset of the re-attack timer. (this random value can sometimes make it fire sooner)
	DWORD	m_tmTrace;				// Chase time.
	DWORD	m_tmTimeOver;			// Detect cases where it stops attacking due to an unexpected situation
	OBJID	m_idTarget;				// Attack target
	D3DXVECTOR3	m_vTarget;			// Attack position.
	int		m_nAppearCnt;			// Appearance counter.
//	CMover*	m_pEventTarget;
	OBJID	m_idEventTarget;
	int		m_nEventCount;
	
	OBJID	m_idLastAttacker;		// The guy who last attacked me.

	BOOL	m_bDefenseMode;			// Defense stance mode.
	
	BOOL	MoveProcessIdle();
	BOOL	MoveProcessRage();
	BOOL	MoveProcessRunaway();
	
	BOOL	StopProcessIdle();

	BOOL	SelectTarget( void );		// Select a target when it is time to re-attack.
		
	void Init( void );
	void Destroy( void );
	int GetEvent( void ) { return m_nEvent; }
	BOOL	StateInit( const AIMSG & msg );
	BOOL	StateIdle( const AIMSG & msg );
	BOOL	StateWander( const AIMSG & msg );
	BOOL	StateRunaway( const AIMSG & msg );
	BOOL	StateEvade( const AIMSG & msg );
	BOOL	StateRage( const AIMSG & msg );

public:
	
	CAIKrrr();
	CAIKrrr( CObj* pObj );
	virtual ~CAIKrrr();
	
	virtual void			InitAI();
	virtual BOOL			IsIdleMode();

public:
	MEMPOOLER_DECLARE( CAIKrrr );
	
	DECLARE_AISTATE( CAIKrrr )
};

#endif

