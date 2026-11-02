#include "stdafx.h"

#include "AIBigMuscle.h"
#include "../WorldServer/User.h"
#include "Party.h"

#include "../Common/FLSkillSystem.h"

extern	CPartyMng		g_PartyMng;

#ifdef __INTERNALSERVER
static const TCHAR LOG_BOSS_AI_BIGMUSCLE[] = _T( "Boss(BigMuscle)" );
#endif

// Event Pattern Type
#define		EPT_READY			0		// Doing nothing.
#define		EPT_MOVING			1		// Watch/Move
#define		EPT_ATTACKING		2		// Attacking.
#define		EPT_TRACKING		3		// Chasing.

// ClockWorks Attack Pattern
#define		CAT_NONE					0
#define		CAT_NORMAL					1		// Basic attack
#define		CAT_NORMAL2					2
#define		CAT_QUAKE_ONE				3		// Smash the ground with one hand
#define		CAT_QUAKEDOUBLE				4		// Smash the ground with both hands - stun

enum
{
	STATE_INIT = 1,
	STATE_APPEAR,		// Appearance scene
	STATE_IDLE,			// Idle state - run this first when respawning the boss mob in a normal field.
//	STATE_RUNAWAY,		// Run away.
	STATE_RAGE,			// Attack state.
	STATE_SUPER_RAGE	// Extremely angry state.
};
BEGIN_AISTATE_MAP( CAIBigMuscle, CAIInterface )

	ON_STATE( STATE_INIT   , StateInit   )
	ON_STATE( STATE_IDLE   , StateIdle   )
	ON_STATE( STATE_RAGE   , StateRage   )
	ON_STATE( STATE_SUPER_RAGE   , StateRage   )
//	ON_STATE( STATE_RUNAWAY, StateRunaway  )

END_AISTATE_MAP()

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
MEMPOOLER_IMPLEMENT( CAIBigMuscle, 4 );

CAIBigMuscle::CAIBigMuscle()
{
	Init();
}
CAIBigMuscle::CAIBigMuscle( CObj* pObj ) : CAIInterface( pObj )
{
	Init();
}

CAIBigMuscle::~CAIBigMuscle()
{
	Destroy();
}

void CAIBigMuscle::Init( void )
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

	memset( m_bEventFlag, 0, sizeof(m_bEventFlag) );
}

void CAIBigMuscle::Destroy( void )
{
}

void CAIBigMuscle::InitAI()
{
	m_vPosBegin = GetMover()->GetPos();
	PostAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );	// Initialize to the initial idle state.

#ifdef __INTERNALSERVER
	FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "ClockWorks start" ) );
#endif
}

BOOL CAIBigMuscle::IsIdleMode()
{
	FUNCAISTATE pStateFunc	= GetAIStateFunc( STATE_IDLE );
	if( pStateFunc != NULL && pStateFunc == m_pStateFunc )
		return TRUE;

	return FALSE;
}

BOOL CAIBigMuscle::StateInit( const AIMSG & /*msg*/ )
{
	return TRUE;
}

BOOL CAIBigMuscle::MoveProcessIdle()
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

BOOL CAIBigMuscle::StateIdle( const AIMSG & msg )
{
//	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	
	BeginAIHandler( )
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
//		if( pMover->TryDelete_IntoIdleMode() == TRUE )
//			return TRUE;
		
////		SendAIMsg( AIMSG_SETPROCESS, TRUE );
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
//		SendAIMsg( AIMSG_SETPROCESS, FALSE );
		
	EndAIHandler( )
			return TRUE;
}

BOOL	CAIBigMuscle::SelectTarget( void )
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
//	CModelObject *pModel = (CModelObject *)pMover->GetModel();

	FLOAT fRadius = pMover->GetRadiusXZ();		// this's radius
	FLOAT fRadiusSq = fRadius * fRadius;		// Radius Sq version.
	
	CMover *pLastAttacker = prj.GetMover( m_idLastAttacker );
	
	if( pLastAttacker && pLastAttacker->IsDie() )
	{
		m_idLastAttacker = NULL_ID;
		pLastAttacker = NULL;
	}
	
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
			FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "LastAtker(%s) is too far (%5.2f), giving up target" ), pLastAttacker->GetName(), sqrt(fDistSq) );
#endif
			
			m_idLastAttacker = NULL_ID;
			pLastAttacker = NULL;
		}
	}


	m_idTarget = NULL_ID;
	m_vTarget.x = m_vTarget.y = m_vTarget.z = 0;	// For now, let's not use this.

	if( m_idLastAttacker == NULL_ID )		// No one has hit me yet.
	{
		CMover* pTarget = NULL;
		pTarget = ScanTarget( pMover, 40, JOB_ALL );		// Pick anyone within a 40 meter radius.
		if( pTarget )
		{
			// Attack only if this is a flying monster || the target is not flying.
			if( pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE )	
			{
				m_idTarget = pTarget->GetId();
#ifdef __INTERNALSERVER
				FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "scanTarget:%s" ), pTarget->GetName() );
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
		DWORD dwAggroRate = 50;
		
		if( IsValidObj( pLastAttacker ) )
		{
			if( pLastAttacker->GetJob() == JOB_MERCENARY )		// If the last one who hit me is strong, give a bit more aggro.
				dwAggroRate = 70;
		}
		if( dwNum < dwAggroRate )		
		{
			// With dwAggroRate% probability, attack the last one who hit me.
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
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "Leader:%s %d" ), pTarget->GetName(), pTarget->GetLevel() );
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
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "OverHealer:%s" ), pTarget->GetName() );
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
			if( pMover )
			{
				if( pTarget )
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), _T( "None" ) );
			}
			else
			{
				if( pTarget )
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), _T( "None" ) );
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
BOOL CAIBigMuscle::MoveProcessRage()
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
	CModelObject *pModel = (CModelObject *)pMover->GetModel();
/*
	if( m_bDefenseMode == FALSE && pMover->GetHitPointPercent() <= 100 )		// When HP drops to 20% or below
	{
		m_bDefenseMode = TRUE;
		pMover->SetDestParam( DST_ADJDEF_RATE, 800, NULL_CHGPARAM );			// Defense +30%.
#ifdef __INTERNALSERVER
//		FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "Boss defense increased. Press Enter and keep enjoying the game" ) );
#endif
	}
*/
	
	// Event message
	// The boss monster speaks to the user.
	CMover * pTarget = NULL;
	
	if( m_bEventFlag[0] == FALSE )
	{
		pTarget = ScanTarget( pMover, 80, JOB_ALL );		// Pick anyone within an 80 meter radius.

		if( pTarget )
		{
			m_bEventFlag[0] = TRUE;

			g_DPCoreClient.SendCaption( prj.GetText(TID_GAME_BOSS_BIGMUSCLE_MSG_01), pTarget->GetWorld()->GetID(), FALSE, pTarget->m_idparty );	
			
			g_xWSUserManager->AddWorldShout( pMover->GetName(), prj.GetText(TID_GAME_BOSS_BIGMUSCLE_MSG_02),
				pTarget->GetPos(), pTarget->GetWorld() );
			g_xWSUserManager->AddWorldShout( pMover->GetName(), prj.GetText(TID_GAME_BOSS_BIGMUSCLE_MSG_03),
					pTarget->GetPos(), pTarget->GetWorld() );
			
			g_xWSUserManager->AddCreateSfxObj( pTarget, XI_INDEX( 1745, XI_SKILL_DROP_DUST_RAIN ) );
			g_xWSUserManager->AddCommonPlace( pTarget, COMMONPLACE_QUAKE );

			SkillProp *pSkillProp;
			AddSkillProp *pAddSkillProp;
			BOOL bSuccess = pMover->GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 228, SI_GEN_BLEEDING ), 10, "CAIBigMuscle::MoveProcessRage" );
			if( bSuccess )
				g_cSkillSystem->ApplySkillAround( pMover, pMover, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false, FALSE, 255.0f );										
		}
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
		{
			bEnd = TRUE;		// Has the attack frame ended? - It is fine without this, but good to have in case the end of the attack motion is missed.
		}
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

			if( fDistSq < fRadiusSq * 4.0f )		// If melee.
			{
				DWORD dwNum = xRandom( 100 );		// Random number from 0 to 99.
				
				if( dwNum < 85 )
				{
					if( xRandom( 2 ) )
						m_nAttackType = CAT_NORMAL;		// Stomp with the front foot.
					else
						m_nAttackType = CAT_NORMAL2;

					fArrivalRange = 5.0f;				// Must stick close and stomp.
				}
				else
				{
					m_nAttackType = CAT_QUAKEDOUBLE;	// Smash down with both hands - stun
					fArrivalRange = fRadius;			// Approach by the radius length.
				}
			} else
			if( fDistSq < fRadiusSq * 6.0f )		// Fire if within x times the radius.
			{								
				DWORD dwNum = xRandom( 100 );		// Random number from 0 to 99.
				// Ranged if 3 times the radius distance or more.
				if( dwNum < 60 )
				{						
					m_nAttackType = CAT_QUAKE_ONE;		// Drop rocks from the sky
					fArrivalRange = 15.0f;			// Approach up to xx meters.
				}
				else
				{
					m_idTarget = NULL_ID;
					return FALSE;
				}
			} else
			{
				m_nAttackType = CAT_NORMAL;		// Stomp with the front foot.
				fArrivalRange = 10.0f;

				// Give up on ones that are very far away.
				//m_idTarget = NULL_ID;
				//return FALSE;
			}
						
			m_tmTrace = timeGetTime();		// Time the chase started.
			m_nEvent = EPT_TRACKING;		// Switch to attack-chase state.
			pMover->CMD_SetMeleeAttack( m_idTarget, fArrivalRange );		// About this's radius is appropriate for the attack radius.

#ifdef __INTERNALSERVER
			{
				CString strType;
				switch( m_nAttackType )
				{
				case CAT_NORMAL:		strType = "Basic";	break;
				case CAT_QUAKE_ONE:		strType = "Two-hand slam - area";	break;
				case CAT_QUAKEDOUBLE:		strType = "Two-hand slam";	break;
				case CAT_NORMAL2:		strType = "One-hand slam";	break;
				}
				FLERROR_LOG( LOG_BOSS_AI_BIGMUSCLE, _T( "AtkType:%s Dist:%5.2f" ), strType, sqrt(fDistSq) );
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
BOOL CAIBigMuscle::StateRage( const AIMSG & msg )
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
		case CAT_NORMAL:			dwMsg = OBJMSG_ATK1;	dwItemID = pProp->dwAtk1;	break;
		case CAT_NORMAL2:			dwMsg = OBJMSG_ATK2;	dwItemID = pProp->dwAtk1;	break;
		case CAT_QUAKEDOUBLE:		dwMsg = OBJMSG_ATK3;	dwItemID = pProp->dwAtk3;	break;
		case CAT_QUAKE_ONE:			dwMsg = OBJMSG_ATK4;	dwItemID = pProp->dwAtk2;	break;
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

					CMover *pTarget = NULL;
					pTarget = prj.GetMover( m_idTarget );

					// Event message
					// The boss monster speaks to the user.
					switch( m_nAttackType )
					{
					case CAT_NORMAL:	
						{
						}
						break;
					case CAT_QUAKEDOUBLE:
						{
							// Event message
							// The boss monster speaks to the user.
							if( pTarget )
							{
								g_xWSUserManager->AddWorldShout( pMover->GetName(), prj.GetText(TID_GAME_BOSS_BIGMUSCLE_MSG_04),
									pTarget->GetPos(), pTarget->GetWorld() );
							}
						}
						break;
					case CAT_QUAKE_ONE:
						{
							if( pTarget )
							{
								TCHAR szChar[128] = { 0 };
								FLSPrintf( szChar, _countof( szChar ), prj.GetText(TID_GAME_BOSS_BIGMUSCLE_MSG_05), pTarget->GetName() );
								g_xWSUserManager->AddWorldShout( pMover->GetName(), szChar, pTarget->GetPos(), pTarget->GetWorld() );
							}
						}
						break;
					}					
				} else
					m_nEvent = EPT_MOVING;			// The attack failed, returning to idle state.
			}
		} else
			m_nEvent = EPT_MOVING;		// Abnormal state. Restore to original.
	}

	

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ATTACK_MELEE )
		switch( m_nAttackType )			// Selected attack pattern.
		{
		case CAT_NORMAL:
			// Calculate the explosion effect spawn point.
			// Create explosion effect;
			// Area attack;
			break;
		case CAT_QUAKEDOUBLE:
			// Create missile object;
			break;
		case CAT_QUAKE_ONE:		// Stomp attack hit point.
			// Area damage;
			break;
		case CAT_NORMAL2:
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
//		SendAIMsg( AIMSG_SETPROCESS, FALSE );
	
	EndAIHandler( )

	return TRUE;
}
