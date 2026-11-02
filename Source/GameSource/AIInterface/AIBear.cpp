#include "stdafx.h"


#include "AIBear.h"
#include "../WorldServer/User.h"
#include "Party.h"

#ifdef __INTERNALSERVER
static const TCHAR LOG_BOSS_AI_BEAR[] = _T( "Boss(CAIBear)" );
#endif

extern	CPartyMng		g_PartyMng;

// Event Pattern Type
#define		EPT_READY			0		// Doing nothing.
#define		EPT_MOVING			1		// Watch/Move
#define		EPT_ATTACKING		2		// Attacking.
#define		EPT_TRACKING		3		// Chasing.

// ClockWorks Attack Pattern
#define		CAT_NONE					0
#define		CAT_NORMAL					1		// Basic attack
#define		CAT_LOOT					2		// Smash down with an axe using both hands 
#define		CAT_BUFFTIME				3		// Gather the party members in one place and rain down fireballs!!
#define		CAT_LASTER					4		// 

enum
{
	STATE_INIT = 1,
	STATE_APPEAR,		// Appearance scene
	STATE_IDLE,			// Idle state - run this first when respawning the boss mob in a normal field.
	STATE_RAGE,			// Attack state.
	STATE_SUPER_RAGE	// Extremely angry state.
};
BEGIN_AISTATE_MAP( CAIBear, CAIInterface )

	ON_STATE( STATE_INIT   , StateInit   )
	ON_STATE( STATE_IDLE   , StateIdle   )
	ON_STATE( STATE_RAGE   , StateRage   )
	ON_STATE( STATE_SUPER_RAGE   , StateRage   )
//	ON_STATE( STATE_RUNAWAY, StateRunaway  )

END_AISTATE_MAP()

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
MEMPOOLER_IMPLEMENT( CAIBear, 4 );

CAIBear::CAIBear()
{
	Init();
}
CAIBear::CAIBear( CObj* pObj ) : CAIInterface( pObj )
{
	Init();
}

CAIBear::~CAIBear()
{
	Destroy();
}

void CAIBear::Init( void )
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

void CAIBear::Destroy( void )
{
}

void CAIBear::InitAI()
{
	m_cTimeBuff.Set( SEC(30) );
	m_vPosBegin = GetMover()->GetPos();
	PostAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );	// Initialize to the initial idle state.
#ifdef __INTERNALSERVER
	FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "CAIBear start" ) );
#endif
}

BOOL CAIBear::IsIdleMode()
{
	FUNCAISTATE pStateFunc	= GetAIStateFunc( STATE_IDLE );
	if( pStateFunc != NULL && pStateFunc == m_pStateFunc )
		return TRUE;

	return FALSE;
}

BOOL CAIBear::StateInit( const AIMSG & /*msg*/ )
{
	return TRUE;
}

BOOL CAIBear::MoveProcessIdle()
{
#ifdef __MOVER_STATE_EFFECT
	CMover* pMover = GetMover();

	if( IsValidObj( pMover ) == TRUE && pMover->m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) == TRUE )
	{
		if( pMover->m_pActMover->SendActMsg( OBJMSG_MODE_PEACE ) == TRUE )
		{
			g_xWSUserManager->AddSendActMsg( pMover, OBJMSG_MODE_PEACE );
		}
	}
#endif // __MOVER_STATE_EFFECT

	return TRUE;
}

BOOL CAIBear::StateIdle( const AIMSG & msg )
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

BOOL	CAIBear::SelectTarget( void )
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
//	CModelObject *pModel = (CModelObject *)pMover->GetModel();

	FLOAT fRadius = pMover->GetRadiusXZ();		// this's radius
	FLOAT fRadiusSq = fRadius * fRadius;		// Radius Sq version.
	
	CMover *pLastAttacker = prj.GetMover( m_idLastAttacker );
	if( pLastAttacker == NULL || (pLastAttacker && pLastAttacker->IsDie()) )			// If LastAttacker is gone, let it be able to pick a target again.
	{
		m_idLastAttacker = NULL_ID;
		pLastAttacker = NULL;
	} else
	{		
		D3DXVECTOR3 vDist = pLastAttacker->GetPos() - pMover->GetPos();
		FLOAT fDistSq = D3DXVec3LengthSq( &vDist );		// Distance to the destination.
		if( fDistSq >= fRadiusSq * 10.0f )				// If LastAttacker is more than 10 times my radius away
		{
			// Give up target
#ifdef __INTERNALSERVER
			FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "LastAtker(%s) is too far (%5.2f), giving up target" ), pLastAttacker->GetName(), sqrt(fDistSq) );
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
				FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "scanTarget:%s" ), pTarget->GetName() );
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
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "Leader:%s %d" ), pTarget->GetName(), pTarget->GetLevel() );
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
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "OverHealer:%s" ), pTarget->GetName() );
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
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, pMover->GetName(), _T( "None" ) );
			}
			else
			{
				if( pTarget )
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), pTarget->GetName() );
				else
					FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "rand:%d LastAttacker:%s SelectTarget:%s" ), dwNum, _T( "None." ), _T( "None" ) );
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

void CAIBear::SummonMonster( DWORD dwObjIndex, D3DXVECTOR3 vPos )
{
	CObj* pObj	= CreateObj( D3DDEVICE, OT_MOVER, dwObjIndex );
	if( pObj )
	{
		pObj->SetPos( vPos );
		pObj->InitMotion( MTI_STAND );
		pObj->UpdateLocalMatrix();
		((CMover*)pObj)->m_bActiveAttack = 1;		
		((CMover*)pObj)->SetGold(((CMover*)pObj)->GetLevel()*15);  // Set the basic Penya when the monster is created

		if( GetWorld()->ADDOBJ( pObj, TRUE, GetMover()->GetLayer() ) == FALSE )
		{
			SAFE_DELETE( pObj );
		}
	}
}

BOOL CAIBear::MoveProcessRage()
{
	CMover	*pMover = GetMover();
//	CWorld	*pWorld = GetWorld();
	CModelObject *pModel = (CModelObject *)pMover->GetModel();

	// Event message
	// The boss monster speaks to the user.
	CMover * pTarget = NULL;
	
	if( m_bEventFlag[0] == FALSE )
	{
		pTarget = ScanTarget( pMover, 80, JOB_ALL );		// Pick anyone within an 80 meter radius.

		if( pTarget )
		{
			m_bEventFlag[0] = TRUE;

			g_DPCoreClient.SendCaption( prj.GetText(TID_GAME_BOSS_MUSHMOOT_MSG_01), pTarget->GetWorld()->GetID(), FALSE, pTarget->m_idparty );	

			D3DXVECTOR3 vLocal;
			D3DXVECTOR3 vPos = pTarget->GetPos();

			AngleToVectorXZ( &vLocal, pTarget->GetAngle(), 2.0f );
			vPos+=vLocal;
			DWORD dwIndex; 
			dwIndex = ( pTarget->GetWorld()->GetID() == WI_INSTANCE_CONTAMINTRAILS ? OBJECT_INDEX( 1553, MI_SMALL_MUSHPOIE2 ) : OBJECT_INDEX( 168, MI_SMALL_MUSHPOIE ) );
			
			if( pTarget->GetWorld()->GetID() != WI_DUNGEON_FL_MAS )
			{
				SummonMonster( dwIndex, vPos );
				vPos = pTarget->GetPos();
				AngleToVectorXZ( &vLocal, pTarget->GetAngle(), -2.0f );
				vPos+=vLocal;
				
				SummonMonster( dwIndex, vPos );	
			}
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
	
//			int ppp = pMover->GetHitPointPercent();


			if( fDistSq < fRadiusSq * 32.0f )		// If melee.
			{
				DWORD dwRate = xRandom(100);

				if( dwRate > 85 )
				{
					if( m_nAttackType != CAT_LOOT )
					{
						m_nAttackType = CAT_LOOT;
						fArrivalRange = 7.0f;		
					}
				}
				else
				{
					m_nAttackType = CAT_NORMAL;		// Stomp with the front foot.
					fArrivalRange = 7.0f;				// Must stick close and stomp.
				}
			} 
			else
			{
				// Give up on ones that are very far away.
				m_idTarget = NULL_ID;
				return FALSE;
			}
					
			if( m_cTimeBuff.IsTimeOut() )
			{
				m_nAttackType = CAT_BUFFTIME;
				m_cTimeBuff.Set( SEC(30) );
				fArrivalRange = 10.0f;	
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
				case CAT_LOOT:		strType = "Two-hand slam - area";	break;
				case CAT_BUFFTIME:		strType = "One-hand slam";	break;
				}

				FLERROR_LOG( LOG_BOSS_AI_BEAR, _T( "AtkType:%s Dist:%5.2f" ), strType, sqrt(fDistSq) );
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
BOOL CAIBear::StateRage( const AIMSG & msg )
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
		case CAT_NORMAL:
			{
				if( xRandom(2) )
					dwMsg = OBJMSG_ATK1;
				else
					dwMsg = OBJMSG_ATK2;
				
				dwItemID = pProp->dwAtk1;
			}
			break;
		case CAT_LOOT:			 dwMsg = OBJMSG_ATK3;	dwItemID = pProp->dwAtk2;	break;
		case CAT_BUFFTIME:		 dwMsg = OBJMSG_ATK4;	dwItemID = pProp->dwAtk3;	break;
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
					case CAT_LOOT:
						{
							g_xWSUserManager->AddWorldShout( pMover->GetName(), prj.GetText(TID_GAME_BOSS_MUSHMOOT_MSG_02),
								pMover->GetPos(), pMover->GetWorld() );
						}
						break;
					case CAT_BUFFTIME:
						{
							g_DPCoreClient.SendCaption( prj.GetText(TID_GAME_BOSS_MUSHMOOT_MSG_03), pMover->GetWorld()->GetID(), FALSE, pTarget->m_idparty );

							// Summons
							int nCount = 2;
							D3DXVECTOR3 vLocal;
							D3DXVECTOR3 vPos = pTarget->GetPos();
							DWORD dwIndex; 
							dwIndex = ( pTarget->GetWorld()->GetID() == WI_INSTANCE_CONTAMINTRAILS ? OBJECT_INDEX( 1553, MI_SMALL_MUSHPOIE2 ) : OBJECT_INDEX( 168, MI_SMALL_MUSHPOIE ) );
							if( pTarget->GetWorld()->GetID() == WI_DUNGEON_FL_MAS )
								nCount = 0;
							while( nCount-- )
							{
								vPos.x += xRandomF( 9.0f ) + -4.0f;
								vPos.z += xRandomF( 9.0f ) + -4.0f;
								SummonMonster( dwIndex, vPos );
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
		case CAT_LOOT:
			// Create missile object;
			break;
		case CAT_BUFFTIME:		// Stomp attack hit point.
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
//		SendAIMsg( AIMSG_SETPROCESS, FALSE );
	
	EndAIHandler( )
	return TRUE;
}





