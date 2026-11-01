#ifndef __ACTIONMOVER_H
#define __ACTIONMOVER_H


#include <Mover.h>
#include "Action.h"
#include <MoverMsg.h>
#ifdef __CLIENT
#include <TailEffectMng.h>
#endif
#include <memory/FLMemPooler.h>

#ifdef __CLIENT
extern CDamageNumMng g_DamageNumMng;
#endif	// __CLIENT

#define MAX_MOVE_HEIGHT		270.0f
#define MIN_MOVE_HEIGHT		85.0f

#define	CTRLMSG_FORWARD		0x00000001
#define	CTRLMSG_BACKWARD	0x00000002
#define	CTRLMSG_LEFT		0x00000004
#define	CTRLMSG_RIGHT		0x00000008
#define	CTRLMSG_LDOWN		0x00000010
#define	CTRLMSG_RDOWN		0x00000020

#define	AF_GENERIC			(DWORD)0x00000001
#define	AF_MISS				(DWORD)0x00000002
#define	AF_RESERVED			(DWORD)0x00000004
#define	AF_MAGIC			(DWORD)0x00000008
#define AF_MELEESKILL		(DWORD)0x00000010
#define AF_MAGICSKILL		(DWORD)0x00000020
#define AF_CRITICAL1		(DWORD)0x00000040	// 2.3x critical
#define AF_CRITICAL2		(DWORD)0x00000080	// 2.6x critical
#define AF_CRITICAL			(DWORD)0x000000c0	// The sum of the above two.
#define AF_PUSH				(DWORD)0x00000100	// Pushed back when hit.
#define AF_PARRY			(DWORD)0x00000200	// Evade...
#define AF_RESIST			(DWORD)0x00000400	// Evade...
#define AF_STUN				(DWORD)0x00000800	// Stun - faint
#define AF_BLOCKING			(DWORD)0x00001000	// Blocking
#define AF_FORCE			(DWORD)0x00002000	// Used when giving calculated damage (e.g. reflect damage, Psychic Wall)
#define AF_RANGE			(DWORD)0x00004000	// Long-range attack damage
#define AF_MONSTER_SP_CLIENT (DWORD)0x00008000	// gmpbigsun: for monster special attack processing, client only!! The server handles it with AF_GENERIC CMover::OnAttackSP()
#define AF_FLYING			(DWORD)0x10000000	// Sent flying by a strong attack.

// Is it a skill type?
inline BOOL IsSkillAttack( DWORD dwAtkFlags )
{
	return (dwAtkFlags & (AF_MELEESKILL|AF_MAGICSKILL) );
}


#	ifdef __WORLDSERVER
#		define	MAX_CORR_SIZE_45	5
#		define	MAX_CORR_SIZE_150	9
#	else	// __WORLDSERVER
#		define	MAX_CORR_SIZE_45	22
#		define	MAX_CORR_SIZE_150	37
#	endif	// __WORLDSERVER


/////////////////////////////////////////////////////////////////////
// CActionMover 
/////////////////////////////////////////////////////////////////////
class CActionMover : public CAction
{
public:
	CActionMover();
	CActionMover( CMover* pMover );
	virtual	~CActionMover();

public:
	int				m_nCount;
	int				m_bGround;		// Touching the ground.
	float			m_fSpeed;		// Running speed

	float			m_fAccPower;	// Force applied to the object
	D3DXVECTOR3		m_vDelta;
	D3DXVECTOR3		m_vDeltaE;		// It is standard to use it together with m_vDelta as an external force, but our system has no concept of friction when walking, so it was prepared separately.
	D3DXVECTOR3		m_vDeltaAccu;	// Accumulated delta value
	D3DXVECTOR3		m_vPosLast;		// This time's coordinate value
	float			m_fCurrentHeight;	// Height coordinate of where currently standing
	FLOAT			m_fTurnAngle;
	DWORD			m_idTarget;		// Target ID (multipurpose target)
	int				m_nMotionEx;		
	float			m_fDistance;
	int				m_nShootCnt;	// Number of projectiles.  Fired once every ?? frames.
	int				m_nMotionHitCount;	
#ifdef __CLIENT
	DWORD			m_dwCtrlMsg;	// Control message
#endif
#ifdef __WORLDSERVER
	int				m_nDeadCnt;		
#endif

private:
	OBJID			m_objidHit;
	int				m_nCastingTime;

	//sun: 10th Succession System	Neuz, World, Trans
	DWORD			m_dwCastingEndTick;
	int				m_nCastingSKillID;
	int				m_nCastingTick;

	int				m_bMove;		// Has it moved this turn?

#ifdef __CLIENT
	CTailEffectBelt*	m_pTail;		// Tail effect when riding a board
#endif

public:
	virtual int		SendActMsg( OBJMSG dwMsg, int nParam1 = 0, int nParam2 = 0, int nParam3 = 0, int nParam4 = 0, int nParam5 = 0 );
	virtual	void	ProcessState( DWORD dwState, float fSpeed );	


//sun: 10th Succession System	Neuz, World, Trans
	int				GetCastingSKillID() { return m_nCastingSKillID;}
	DWORD			GetCastingEndTick() { return m_dwCastingEndTick;}
	void			SetCastingEndTick(DWORD dwCastingEnd) { m_dwCastingEndTick = dwCastingEnd;}
	int				GetCastingTick() { return m_nCastingTick;}

	void			DoDamageFly( float fAngleXZ, float fAngleY, float fPower );		
	void			SetExternalForce( const D3DXVECTOR3 &vForce ) { m_vDeltaE = vForce; }		// Force applied from outside.
	int				MakeParamDamage( int nMagicPower, int nSkill, int nDmgCnt = 0 );
	int				SendDamage( DWORD dwAtkFlags, OBJID idSender, int nParam = 0, BOOL bTarget = TRUE, int nReflect = 0 )	{	return SendActMsg( OBJMSG_DAMAGE, dwAtkFlags, idSender, nParam, bTarget, nReflect );	}
	int				SendDamageForce( DWORD dwAtkFlags, OBJID idSender, int nParam = 0, BOOL bTarget = TRUE );// { return SendActMsg( OBJMSG_DAMAGE_FORCE, dwAtkFlags, idSender, nParam, bTarget ); }	// Strong attack

	// Functions with an underscore (_) must not be called directly by anyone except XuZhu
	DWORD			_ProcessMsgDmg( DWORD dwMsg, CMover* pSender, DWORD dwAtkFlags, int nParam = 0, BOOL bTarget = TRUE, int nReflect = 0 );
	void			ProcessStateAttackMelee( DWORD dwState, int nParam = 0 );	// The attack part is long, so it was split out separately
	void			ProcessStateAttackMeleeFly( DWORD dwState, int nParam = 0 );

	void			ProcessStateAttackSP( DWORD dwState, int nParam = 0 );
	void			ProcessStateAttackMagic( DWORD dwState, int nParam = 0 );		// Wand attack
	void			ProcessStateAttackRange( DWORD dwState, int nParam = 0 );		// Range attack
	void			ProcessStateMeleeSkill( DWORD dwState, int nParam );	// Skill motion processing
	void			ProcessStateMagicSkill( DWORD dwState, int nParam );	// Magic skill motion processing
	void			ProcessStateMagicCasting( DWORD dwState, int nParam );
	void			ProcessPreAction();
	int				ProcessAction( const D3DXVECTOR3 *vPos );
	int				ProcessActMsg( CMover* pMover, OBJMSG dwMsg, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5 );
	int				ProcessActMsgFly( CMover* pMover, OBJMSG dwMsg, int nParam1, int nParam2, int nparam3, int nParam4, int nParam5 );
	void			ProcessState( CMover* pMover, DWORD dwState, float fSpeed );
	void			ProcessStateFly( CMover* pMover, DWORD dwState, float fSpeed );
	void			ProcessFlyMove();
	BOOL			ProcessCollisionFly( D3DXVECTOR3 *vPos );
	BOOL			ProcessCollisionGround( D3DXVECTOR3 *vPos );
	BOOL			ProcessCollision( D3DXVECTOR3 *vPos );


	void			SetObjHit( OBJID idHit ) {	m_objidHit = idHit;	}
	OBJID			GetObjHit() {	return m_objidHit; }	
	CMover*			PreProcessDamage( CMover* pMover, OBJID idAttacker, BOOL bTarget, int nReflect );

#ifdef __CLIENT
	DWORD			OnDamageMsgC( DWORD dwMsg, CMover* pAttacker, DWORD dwAtkFlags, int nParam );
#endif	// __CLIENT

	MEMPOOLER_DECLARE( CActionMover );

protected:
	void			Init();
	void			Destroy();
	void			ProcessFlyParticle( float fLenSq );
	void			ProcessFlyTracking();
};

inline int CActionMover::MakeParamDamage( int nMagicPower, int nSkill, int nDmgCnt)
{
	int nParam = nMagicPower;	// D0~D7
	nParam |= (nDmgCnt << 8);	// D7~D15
	nParam |= (nSkill << 16);	// D16~D31
	return nParam;
}



#endif	// __ACTIONMOVER_H