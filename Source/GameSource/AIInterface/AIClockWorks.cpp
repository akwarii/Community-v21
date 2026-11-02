#include "stdafx.h"

#include "AIClockWorks.h"
#include "../WorldServer/User.h"
#include "Party.h"

extern	CPartyMng		g_PartyMng;

#ifdef __INTERNALSERVER
static const TCHAR LOG_BOSS_AI_CLOCKWORKS[] = _T( "Boss(ClockWorks)" );
#endif

// Event Pattern Type
#define		EPT_READY			0		// Doing nothing.
#define		EPT_MOVING			1		// Watch/Move
#define		EPT_ATTACKING		2		// Attacking.
#define		EPT_TRACKING		3		// Chasing.

// ClockWorks Attack Pattern
#define		CAT_NONE			0
#define		CAT_SLASH			1		// Slash down hard from top to bottom and strike.
#define		CAT_SHOOT			2		// Fire a rocket launcher with the left arm
#define		CAT_LASER			3		// Scrape with laser.
#define		CAT_QUAKE			4		// Stomp with the front foot to cause a shockwave.

enum
{
	STATE_INIT = 1,
	STATE_APPEAR,		// Appearance scene
	STATE_IDLE,			// Idle state - run this first when respawning the boss mob in a normal field.
	STATE_RAGE,			// Attack state.
	STATE_SUPER_RAGE	// Extremely angry state.
};
BEGIN_AISTATE_MAP( CAIClockWorks, CAIInterface )

	ON_STATE( STATE_INIT   , StateInit   )
	ON_STATE( STATE_IDLE   , StateIdle   )
	ON_STATE( STATE_RAGE   , StateRage   )
	ON_STATE( STATE_SUPER_RAGE   , StateRage   )

END_AISTATE_MAP()

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
MEMPOOLER_IMPLEMENT( CAIClockWorks, 4 );

CAIClockWorks::CAIClockWorks()
{
	Init();
}
CAIClockWorks::CAIClockWorks( CObj* pObj ) : CAIInterface( pObj )
{
	Init();
}

CAIClockWorks::~CAIClockWorks()
{
	Destroy();
}

void CAIClockWorks::Init( void )
{
	m_vPosBegin.x = m_vPosBegin.y = m_vPosBegin.z = 0;
	m_nEvent = EPT_READY;
	m_nAttackType = 0;
	m_tmReattack = m_tmAddReattack = m_tmTrace = m_tmTimeOver = timeGetTime();
	m_idTarget = NULL_ID;
	m_vTarget.x = m_vTarget.y = m_vTarget.z = 0;
	m_idLastAttacker = NULL_ID;
	m_bDefenseMode = FALSE;
	m_nAppearCnt = 0;
}

void CAIClockWorks::Destroy( void )
{
}

void CAIClockWorks::InitAI()
{
	m_vPosBegin = GetMover()->GetPos();
	PostAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );	// Initialize to the initial idle state.
#ifdef __INTERNALSERVER
	FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "ClockWorks start" ) );
#endif
}

BOOL CAIClockWorks::IsIdleMode()
{
	FUNCAISTATE pStateFunc	= GetAIStateFunc( STATE_IDLE );
	if( pStateFunc != NULL && pStateFunc == m_pStateFunc )
		return TRUE;

	return FALSE;
}

BOOL CAIClockWorks::StateInit( const AIMSG & /*msg*/ )
{
	return TRUE;
}

BOOL CAIClockWorks::MoveProcessIdle()
{
#ifdef __MOVER_STATE_EFFECT
	CMover* pMover = GetMover();

	if( IsInvalidObj( pMover ) == TRUE && pMover->m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) == TRUE )
	{
		if( pMover->m_pActMover->SendActMsg( OBJMSG_MODE_PEACE ) == TRUE )
		{
			g_xWSUserManager->AddSendActMsg( pMover, OBJMSG_MODE_PEACE );
		}
	}
#endif // __MOVER_STATE_EFFECT

	return TRUE;
}

BOOL CAIClockWorks::StateIdle( const AIMSG & msg )
{
//	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	
	BeginAIHandler( )
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
//		if( pMover->TryDelete_IntoIdleMode() == TRUE )
//			return TRUE;

		SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );	// The boss has no IDLE pattern. It goes straight into attacking.
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessIdle();
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
		SendAIMsg( AIMSG_EXIT );
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )
		
		///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	
		
	EndAIHandler( )
			return TRUE;
}

BOOL	CAIClockWorks::SelectTarget( void )
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
//	CModelObject *pModel = (CModelObject *)pMover->GetModel();

	FLOAT fRadius = pMover->GetRadiusXZ();		// this's radius
	FLOAT fRadiusSq = fRadius * fRadius;		// Radius Sq version.
	
	CMover *pLastAttacker = prj.GetMover( m_idLastAttacker );
	if( pLastAttacker == NULL )			// If LastAttacker is gone, let it be able to pick a target again.
	{
		m_idLastAttacker = NULL_ID;
	} else
	{		
		D3DXVECTOR3 vDist = pLastAttacker->GetPos() - pMover->GetPos();
		FLOAT fDistSq = D3DXVec3LengthSq( &vDist );		// Distance to the destination.
		if( fDistSq >= fRadiusSq * 10.0f )				// If LastAttacker is more than 10 times my radius away
		{
			// Give up target
#ifdef __INTERNALSERVER
			FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "LastAtker(%s) is too far (%5.2f), giving up target" ), pLastAttacker->GetName(), sqrt(fDistSq) );
#endif
			
			m_idLastAttacker = NULL_ID;
			pLastAttacker = NULL;
		}
	}


	m_idTarget = NULL_ID;
	m_vTarget.x = m_vTarget.y = m_vTarget.z = 0;	// For now, let's not use this.

	if( m_idLastAttacker == NULL_ID )		// No one has hit me yet.
	{
		// 2006.06.08 ata2k JOB_ALL added
		CMover* pTarget = ScanTarget( pMover, 80, JOB_ALL );		// Pick anyone within an 80 meter radius.
		if( pTarget )
		{
			// Attack only if this is a flying monster || the target is not flying.
			if( pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE )	
			{
				m_idTarget = pTarget->GetId();
#ifdef __INTERNALSERVER
				FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "scanTarget:%s" ), pTarget->GetName() );
#endif
				
			}
			else
				return FALSE;		// If not found, just return. - Originally it should find another target.
		} else
			return FALSE;
	} else
	// There is someone who hit me.
	{
		DWORD dwNum = xRandom( 100 );		// Random number from 0 to 99.
		if( dwNum < 50 )		
		{
			// Attack the last one who hit me with 50% probability.
			m_idTarget = m_idLastAttacker;		// Designate the one who attacked me as the target.
		} else
		if( dwNum < 75 )
		{
			// Grab the strongest within a 50 meter radius.
			CMover *pTarget = ScanTargetStrong( pMover, 50 );		
			if( pTarget )
			{
				// Attack only if this is a flying monster || the target is not flying.
				if( pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE )	
				{
					m_idTarget = pTarget->GetId();
#ifdef __INTERNALSERVER
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "Leader:%s %d" ), pTarget->GetName(), pTarget->GetLevel() );
#endif
				}
				else
					m_idTarget = m_idLastAttacker;		// If the target is hard to attack, attack the last one who hit me.
			} else
				m_idTarget = m_idLastAttacker;		// If the target is hard to attack, attack the last one who hit me.
		} else
		if( dwNum < 100 )
		{
			// Kill the assist who is overhealing.
			CMover *pTarget = ScanTargetOverHealer( pMover, 50 );		
			if( pTarget )
			{
				// Attack only if this is a flying monster || the target is not flying.
				if( pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE )	
				{
					m_idTarget = pTarget->GetId();
#ifdef __INTERNALSERVER
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "OverHealer:%s" ), pTarget->GetName() );
#endif
				}
				else
					m_idTarget = m_idLastAttacker;		// If the target is hard to attack, attack the last one who hit me.
			} else
				m_idTarget = m_idLastAttacker;		// If the target is hard to attack, attack the last one who hit me.
		}
#ifdef __INTERNALSERVER
		{
			CMover *pTarget = prj.GetMover( m_idTarget );
			CMover *pMover = prj.GetMover( m_idLastAttacker );
			CString str;
			if( pMover )
			{
				if( pTarget )
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), _T( "None" ) );
			}
			else
			{
				if( pTarget )
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), _T( "None" ) );
			}

		}
#endif
	}

	// Choose an appropriate attack target.
	// .The last one who hit me - 50%. - Gives a feeling of attacking evenly.
	// .The one most threatening to me (dealing lots of damage or the strongest) - 25%
	// .The assist who overheals - 25%.
	// .The one at the center of the most crowded area. - 10% - for later

	return TRUE;
}

//
//	Rage Processs
//
BOOL CAIClockWorks::MoveProcessRage()
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
	CModelObject *pModel = (CModelObject *)pMover->GetModel();

	if( m_bDefenseMode == FALSE && pMover->GetHitPointPercent() <= 100 )		// When HP drops to 20% or below
	{
		m_bDefenseMode = TRUE;
		pMover->SetDestParam( DST_ADJDEF_RATE, 800, NULL_CHGPARAM );			// Defense +30%.
	}


	if( m_nEvent == EPT_READY )
	{
		if( pMover->m_pActMover->m_bGround == 1 && pMover->m_pActMover->GetActionState() != OBJSTA_APPEAR )		// When it falls to the ground..
			pMover->SendActMsg( OBJMSG_APPEAR );		// Roar. The appearance motion probably won't show on the client...
		if( ++m_nAppearCnt >= PROCESS_COUNT * 5 )		// 
		{
			PostAIMsg( AIMSG_END_APPEAR );		// Notify that the appearance scene animation has ended.
			pMover->m_pActMover->ResetState( OBJSTA_ACTION_ALL );
			m_nAppearCnt = 0;
		}
		// Do nothing.
	} else
	// Attack animation.
	if( m_nEvent == EPT_ATTACKING )
	{
		BOOL bEnd = FALSE;

		if( pMover->m_dwMotion == MTI_STAND || pModel->IsEndFrame()	)
			bEnd = TRUE;		// Has the attack frame ended? - It is fine without this, but good to have in case the end of the attack motion is missed.
		if( timeGetTime() >= m_tmTimeOver + SEC(15) )				// If more than 10 seconds have passed since the attack started, just end.
			bEnd = TRUE;
		if( bEnd )
		{
			m_nEvent = EPT_MOVING;				// Switch to move state.
			m_tmReattack = timeGetTime();		// Reset re-attack time;
			m_tmAddReattack = 2000; // xRandom( 2000 );	// The re-attack can be shortened within a range of x seconds.
			m_idTarget = NULL_ID;				// Clear the target.
		} 
	} else
	// Chasing in order to attack.
	if( m_nEvent == EPT_TRACKING )
	{
		if( timeGetTime() >= m_tmTrace + 3000 )		// Give up the chase when 3 seconds pass since starting it
		{
			m_nEvent = EPT_MOVING;
			m_idTarget = NULL;			// This must be cleared here so SelectTarget() is called again below .
			m_vTarget.x = m_vTarget.y = m_vTarget.z = 0;			
		}
	} else
	//------------- Not attacking. --------------------
	{

		if( timeGetTime() >= m_tmReattack + (2000 - m_tmAddReattack) )		// Is it re-attack time?  Basically at 5 second intervals, can be reduced by AddReattack.
		{
			FLOAT fRadius = pMover->GetRadiusXZ();		// this's radius
			FLOAT fRadiusSq = fRadius * fRadius;		// Radius Sq version.
			
			if( m_idTarget == NULL_ID &&										// Attack target has not been decided and
				(m_vTarget.x == 0 && m_vTarget.y == 0 && m_vTarget.z == 0) )	// The attack position has not been decided either.
			{
				// Select which guy to attack....?
				if( SelectTarget() == FALSE )
					return FALSE;
			}

			D3DXVECTOR3	vTarget;
			FLOAT	fDistSq = 0;					// Distance between the attack point and this.
			CMover *pTarget = NULL;
			if( m_idTarget != NULL_ID )		// When there is a target object
			{
				pTarget = prj.GetMover( m_idTarget );
				if( IsValidObj(pTarget) )
					vTarget = pTarget->GetPos();		// Attack coordinates are the target mover's coordinates
				else
				{
					m_idTarget = NULL_ID;
					return FALSE;		// If something is off with the target, just return.
				}
			} else
			if( m_vTarget.x && m_vTarget.y && m_vTarget.z )		// When set as attack coordinates.
			{
				vTarget = m_vTarget;
			} else
			{
//				FLERROR_LOG( PROGRAM_NAME, _T( "No target" ) );
				return FALSE;
			}

			D3DXVECTOR3 vDist = vTarget - pMover->GetPos();
			fDistSq = D3DXVec3LengthSq( &vDist );		// Distance to the destination.
			FLOAT fArrivalRange = fRadius;			// How close must it get? Default is the radius length.

			if( fDistSq < fRadiusSq * 1.5f )		// If melee.
			{
				m_nAttackType = CAT_QUAKE;		// Stomp with the front foot.
				fArrivalRange = 0;				// Must stick close and stomp.
			} else
			if( fDistSq < fRadiusSq * 3.0f )		// If within x times this's radius, medium range.
			{
				if( xRandom(100) < 50 )
					m_nAttackType = CAT_SLASH;	// Strike with a sword
				else
					m_nAttackType = CAT_LASER;	// Laser
				fArrivalRange = fRadius;		// Approach by the radius length.
			
			} else
			if( fDistSq < fRadiusSq * 6.0f )		// Fire if within x times the radius.
			{								
				// Ranged if 3 times the radius distance or more.
				m_nAttackType = CAT_SHOOT;		// Fire the cannon.
				fArrivalRange = 30.0f;			// Approach up to xx meters.
			} else
			{
				// Give up on ones that are very far away.
				m_idTarget = NULL_ID;
				return FALSE;
			}

//			m_nAttackType = CAT_LASER;	// Laser
//			fArrivalRange = fRadius;		// Approach by the radius length.
			
			m_tmTrace = timeGetTime();		// Time the chase started.
			m_nEvent = EPT_TRACKING;		// Switch to attack-chase state.
			pMover->CMD_SetMeleeAttack( m_idTarget, fArrivalRange );		// About this's radius is appropriate for the attack radius.

#ifdef __INTERNALSERVER
			{
				CString strType;
				switch( m_nAttackType )
				{
				case CAT_SLASH:		strType = "Slash";	break;
				case CAT_SHOOT:		strType = "Shoot";	break;
				case CAT_LASER:		strType = "Laser";	break;
				case CAT_QUAKE:		strType = "Stomp";	break;
				}
				FLERROR_LOG( LOG_BOSS_AI_CLOCKWORKS, _T( "AtkType:%s Dist:%5.2f" ), strType, sqrt(fDistSq) );
			}
#endif
			
				
		} else	// Attack at re-attack timing.
		{
			// Move to an appropriate position to attack.
		}
	}

	return TRUE;
}

//
// 
//
BOOL CAIClockWorks::StateRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	
	BeginAIHandler( )
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRage();
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		// Remember those who dealt a lot of damage to me. Punish them later.
		m_idLastAttacker = msg.dwParam1;
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
		SendAIMsg( AIMSG_EXIT );
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )
	{
		OBJMSG	dwMsg = OBJMSG_NONE;
		DWORD	dwItemID = 0;
		MoverProp	*pProp = pMover->GetProp();
		// When arriving by chasing, apply the selected attack method.
		switch( m_nAttackType )
		{
		case CAT_SLASH:		dwMsg = OBJMSG_ATK1;	dwItemID = pProp->dwAtk1;	break;
		case CAT_LASER:		dwMsg = OBJMSG_ATK3;	dwItemID = pProp->dwAtk2;	break;
		case CAT_SHOOT:		dwMsg = OBJMSG_ATK2;	dwItemID = pProp->dwAtk3;	break;
		case CAT_QUAKE:		dwMsg = OBJMSG_ATK4;	dwItemID = pProp->dwAtk4;	break;
		default:
			FLERROR_LOG( PROGRAM_NAME, _T( "AIMSG_ARRIVAL m_nAttackType=%d" ), m_nAttackType );
		}

		if( dwMsg )
		{
			if( m_idTarget != NULL_ID )
			{
				if( pMover->DoAttackMelee( m_idTarget, dwMsg, dwItemID ) == 1 )
				{
					m_nEvent = EPT_ATTACKING;		// Switch to attack state.
					m_tmTimeOver = timeGetTime();	// For time-over calculation after attack start
				} else
					m_nEvent = EPT_MOVING;			// The attack failed, returning to idle state.
				

/*				CMover *pTarget = prj.GetMover( m_idTarget );
				if( IsValidObj(pTarget) )
				{
					int nError = pMover->SendActMsg( dwMsg, pTarget->GetId(), MAKELONG( 0, 0 ), MAKELONG( 0, 0 ) );
					if( nError > 0 ) 
					{
						g_xWSUserManager->AddMeleeAttack( pMover, dwMsg, pTarget->GetId(), MAKELONG( 0, 0 ), MAKELONG( 0, (WORD)nError ) );
					}
					m_nEvent = EPT_ATTACKING;		// Switch to attack state.
				} else
					m_nEvent = EPT_MOVING;		// Abnormal state. Restore to original.
*/
			}
		} else
			m_nEvent = EPT_MOVING;		// Abnormal state. Restore to original.
	}

	

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ATTACK_MELEE )
		switch( m_nAttackType )			// Selected attack pattern.
		{
		case CAT_SLASH:
			// Calculate the explosion effect spawn point.
			// Create explosion effect;
			// Area attack;
			break;
		case CAT_LASER:
//			if( from the hit point onward )
			{
				//Move laser coordinates;
				//Area damage;
			}
			break;
		case CAT_SHOOT:
			// Create missile object;
			break;
		case CAT_QUAKE:		// Stomp attack hit point.
			// Area damage;
			break;
		default:
			FLERROR_LOG( PROGRAM_NAME, _T( "AIMSG_ATTACK_MELEE %d" ), m_nAttackType );
			break;
		}
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_END_APPEAR )	
		m_nEvent = EPT_MOVING;		// When the appearance state ends, switch to watch/move state.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_END_MELEEATTACK )	
		m_nEvent = EPT_MOVING;				// Switch to move state.
		m_tmReattack = timeGetTime();		// Reset re-attack time;
		m_tmAddReattack = xRandom( 2000 );	// The re-attack can be shortened within a range of x seconds.
		m_idTarget = NULL_ID;				// Clear the target.
				
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	
	
	EndAIHandler( )
	return TRUE;
}





