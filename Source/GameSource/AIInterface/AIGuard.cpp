#include "stdafx.h"

#include "AIGuard.h"
#include "lang.h"
#include "dialogMsg.h"
#include "../WorldServer/User.h"
#include "Party.h"

extern	CPartyMng		g_PartyMng;


#define RANGE_MOVE   15.0f

enum
{
	STATE_INIT = 1,
	STATE_IDLE,
	STATE_WANDER,
	STATE_PURSUE,
	STATE_EVADE,
	STATE_RUNAWAY,
	STATE_RAGE
};
BEGIN_AISTATE_MAP( CAIGuard, CAIInterface )

	ON_STATE( STATE_INIT   , StateInit   )
	ON_STATE( STATE_IDLE   , StateIdle   )
	ON_STATE( STATE_WANDER , StateWander )
	ON_STATE( STATE_EVADE  , StateEvade  )
	ON_STATE( STATE_RAGE   , StateRage   )
	ON_STATE( STATE_RUNAWAY, StateRunaway  )

END_AISTATE_MAP()

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
MEMPOOLER_IMPLEMENT( CAIGuard, 16 );

static DWORD s_tmAttack = SEC(10);		//  m_tmAttack 10 sec 

CAIGuard::CAIGuard()
{
}
CAIGuard::CAIGuard( CObj* pObj ) : CAIMonster( pObj )
{
}

CAIGuard::~CAIGuard()
{
}

void CAIGuard::InitAI()
{
	// Check that the parent class InitAI() is called
}

BOOL CAIGuard::IsIdleMode()
{
	FUNCAISTATE pStateFunc	= GetAIStateFunc( STATE_IDLE );
	if( pStateFunc != NULL && pStateFunc == m_pStateFunc )
		return TRUE;

	return FALSE;
}

BOOL CAIGuard::StateInit( const AIMSG & /*msg*/ )
{
	return TRUE;
}

BOOL CAIGuard::MoveProcessIdle( const AIMSG & /*msg*/ )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
//	MoverProp *pProp = pMover->GetProp();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

/*
	if( has movement path? )
	{
		Move along the movement path nodes in the beast data (town patrol)
	} else
		wait at the current position;
*/

	{
		// Mob with looting option.
/*		if( pProp->m_nLoot )
		{
			if( (pMover->GetCount() & 63) == 0 )		// Occasionally scan the surroundings. (63 is about 4.2 sec)
			{	
				if( pProp->m_nLootProb == 0 || xRandom(100) < pProp->m_nLootProb  )	// Default value (0) is 100% / or if within the loot probability, try looting
					if( m_bLootMove == FALSE )		// Do not check again while on the way to loot
						SubItemLoot();		// Loot the item.
			}
		}

		if( m_bLootMove == TRUE )
		{
			CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// Check, since that item may have disappeared.
			if( IsInvalidObj(pCtrl) )		// If the item disappears while moving to pick it up
			{
				MoveToDst( pMover->GetPos() );	// Stand still.
			}
		} */

		// If it has the aggressive attribute, always watch the surroundings.
		if( GetMover()->m_bActiveAttack )
		{
			int nAttackFirstRange = pMover->GetProp()->m_nAttackFirstRange;

			if( pMover->GetProp()->m_nAttackFirstRange > 10 || pMover->GetProp()->m_nAttackFirstRange < 0 )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "m_nAttackFirstRange exceeded: %d %s" ), pMover->GetProp()->m_nAttackFirstRange, pMover->GetName() );
				return TRUE;
			}

			MoverProp *pProp = GetMover()->GetProp();
			CMover* pTarget = ScanTarget( pMover, nAttackFirstRange, pProp->m_nScanJob );		// Added a function to search for users opposite to own karma.
			if( IsValidObj( (CObj*)pTarget ) )
			{
				// Attack only if this is a flying monster || the target is not flying.
				if( pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE )	
				{
					m_dwIdTarget = pTarget->GetId();
					// If a target exists, switch to chase mode 
					if( m_dwIdTarget != NULL_ID )	
					{
						g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_ATTACK );
						SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );
					}
				}
			}
		}
	}
	return TRUE;
}

BOOL CAIGuard::StateIdle( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
//		if( pMover->TryDelete_IntoIdleMode() == TRUE )
//			return TRUE;

		float fRangeMove = RANGE_MOVE;
		if( pMover->IsFlyingNPC() )
			fRangeMove *= 3.0f;
		D3DXVECTOR3	vTargetTo = pMover->GetPos() - m_vPosBegin;
		if( IsInRange( vTargetTo, fRangeMove ) == FALSE )
			m_bReturnToBegin = TRUE;
		SetStop( SEC( 0 ) );
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )
		m_dwIdTarget = NULL_ID;
			
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessIdle( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		//Switch to rage mode!
		if( m_bReturnToBegin == FALSE || (m_bReturnToBegin && (int)(g_tmCurrent - m_tmReturnToBegin) > SEC(5)) )
		{
			m_dwIdTarget = msg.dwParam1;
			MoveToDst( m_dwIdTarget );
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );
			m_tmAttack = timeGetTime() + s_tmAttack;	// If attacked while idle, start 10 sec timer
		}


	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		MoveToRandom( STATE_IDLE );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )
		if( pMover->IsFlyingNPC() )		
		{
			// Flying mobs do not stop after arriving. The movement pattern changes to figure-8 flight.
			if( msg.dwParam2 == 1 )
			{
				int nPattern = 2;
				pMover->SetMovePattern( nPattern );
				// Send to client
				g_xWSUserManager->AddSetMovePattern( pMover, nPattern, pMover->GetPos(), pMover->GetAngle(), pMover->GetAngleX() );
			}
		} else
		{
			if( m_bReturnToBegin )
				SetStop( xRandom( SEC( 1 ) ) ); // Stop for 1 second 
			else
				SetStop( SEC( 5 ) + xRandom( SEC( 1 ) ) ); // Stop for 1 second 

			// --------
			// Let this part use the CAIMonster routine as is.
/*			if( m_bLootMove )	// Was in item looting mode.
			{
				CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// Check, since that item may have disappeared.
				if( IsValidObj(pCtrl) )
				{
					CItem *pItem = (CItem *)pCtrl;
					D3DXVECTOR3 vDist = pCtrl->GetPos() - pMover->GetPos();
					FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
					if( fDistSq < 3.0f * 3.0f )		// After arriving, check the distance once more 
					{
						pItem->Lock();	// lock
						if( pItem->IsDelete() )
						{
							pItem->Unlock();	// unlock
							return TRUE;
						}
						FLItemElem* pItemElem = (FLItemElem *)pItem->m_pItemBase;
						PT_ITEM_SPEC pItemProp = pItem->GetProp();
						BOOL bSuccess = FALSE;
						if( pItemProp->dwItemKind1 == IK1_GOLD )	// Is the picked-up item money?
						{
							//pMover->SetPointParam( DST_GOLD, pMover->GetGold() + pItemElem->m_nItemNum );	// Increase money.
							pMover->AddGold( pItemElem->m_nItemNum );	// Increase money.
							bSuccess = TRUE;
						} else
						// not GOLD
						{
							bSuccess = pMover->CreateItem( pItemElem );			// Create the picked-up item.
						}

						if( bSuccess )
						{
							pItem->Delete();		// If it was successfully put into the inventory, delete the item on the ground.
						}
						pItem->Unlock();	// unlock
					}
				}
				m_bLootMove = FALSE;		// Clear the flag that this is picking up an item.
				m_idLootItem = NULL_ID;
			} */
		}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	return TRUE;
}

BOOL CAIGuard::StateWander( const AIMSG & /*msg*/ )
	{	return TRUE;	}
BOOL CAIGuard::StateEvade( const AIMSG & /*msg*/ )
	{	return TRUE;	}
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////



// Process in combat mode.
BOOL CAIGuard::MoveProcessRage( const AIMSG & msg )
{
	CAIMonster::MoveProcessRage( msg );		// Use the monster's combat pattern as is.
	return TRUE;
}

BOOL CAIGuard::StateRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	if( IsInvalidObj(pMover) )	return FALSE;

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		if( msg.dwParam2 != NULL_ID )
			m_dwIdTarget = msg.dwParam2;
		m_tmAttack = timeGetTime() + s_tmAttack;
		m_tmAttackDelay = timeGetTime(); // Initialize the attack delay. Otherwise the first attack is delayed.
		SetStop( 0 ); // Setting to 0 ends the stopped state immediately so attacking becomes possible. 
		              // In the stopped state, it must be maintained for a certain time, which may prevent attacking.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )		// Clear the target and return to idle mode.
		m_dwIdTarget = NULL_ID;
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRage( msg );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		if( IsMove() && m_bGoTarget == FALSE )
		{
			if( xRandom( 2 ) == 0 )		// 50% chance to hit the attacker.
			{
				m_dwIdTarget = msg.dwParam1;
				// Set the target to the attacker 
				MoveToDst( m_dwIdTarget );
			}
			m_bGoTarget = TRUE;
		}
		MoverProp* pMoverProp = pMover->GetProp();
		int nHPPercent = pMover->GetHitPointPercent( 100 );
		// If current HP percent is lower than the flee HP percent, run away.
		if( nHPPercent < pMoverProp->m_nRunawayHP )
		{
			// Set to flee mode 
			SendAIMsg( AIMSG_SETSTATE, STATE_RUNAWAY );
			g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_EVADE );
		}
		// If current HP percent is lower than the Call HP percent, call allies.
		if( pMoverProp->m_bHelpWho )	// If there is Help AI.
		{
			if( timeGetTime() - m_tmHelp > pMoverProp->m_tmUnitHelp )	// The initial m_tmHelp is 0, so help is called.
			{
				if( m_bCallHelper == FALSE )
				{
					CallHelper( pMoverProp );
					g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_HELPER );
					m_tmHelp = timeGetTime();
					if( pMoverProp->m_tmUnitHelp == 0 )		// If 0, call only once and never again.
						m_bCallHelper = TRUE;
				}
			}
		}
		else
			m_bCallHelper = FALSE;
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		MoveToRandom( STATE_RAGE );
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		if( m_dwIdTarget == msg.dwParam1 )
			m_dwIdTarget = NULL_ID;
		FLTRACE_LOG( PROGRAM_NAME, _T( "TARGET CLEARED" ) );
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );

	OnMessage( AIMSG_BEGINMOVE )
		m_bGoTarget = FALSE; 

	OnMessage( AIMSG_ARRIVAL )

	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////

BOOL CAIGuard::MoveProcessRunaway()
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL))
		return FALSE;

	CCtrl* pTarget = prj.GetCtrl( m_dwIdTarget ); // Reset the target.

	// Is the target invalid?
	if( IsValidObj( pTarget ) == FALSE )
	{
		m_dwIdTarget = NULL_ID;
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );
	}
	return TRUE;
}

BOOL CAIGuard::StateRunaway( const AIMSG & msg )
{

	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		// In this case it is not fleeing due to a normal option, but fleeing because the opponent is at a location it cannot attack, with a geographic advantage
		// so it flees. 
		m_bTargetNoMovePos	= msg.dwParam2;
		// Start fleeing in the opposite direction of the current one 
		// Change the angle with a 5 degree width. The larger the width, the more zigzag the movement.
		pMover->AddAngle( (float)( 180 + ( 20 - xRandom( 40 ) ) ) );
		// After taking the angle, find the coordinates on its extension line.
		CMover* pMoverTarget = (CMover*)prj.GetCtrl( m_dwIdTarget ); // Reset the target.
		if( IsValidObj(pMoverTarget) )
		{
			DWORD dwAttackRange = pMoverTarget->GetActiveHandItemProp()->dwAttackRange;
			FLOAT fRange = pMoverTarget->GetAttackRange( dwAttackRange ) * 1.7f;
			FLOAT fAngle = pMover->GetAngle();
			D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, fRange );
			MoveToDst( vDst );
//			SendAIMsg( AIMSG_SETPROCESS, TRUE );
			m_bFirstRunaway = TRUE; // Is this the first time fleeing?
		}
		else
			SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRunaway();
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		if( m_bTargetNoMovePos == TRUE && m_bFirstRunaway == FALSE )
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		// Start fleeing in the opposite direction of the current one 
		// Change the angle with a 5 degree width. The larger the width, the more zigzag the movement.
		pMover->AddAngle( (float)( 180 + ( 20 - xRandom( 40 ) ) ) );
		// After taking the angle, find the coordinates on its extension line.
		FLOAT fAngle = pMover->GetAngle();
		D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, 5 );
		MoveToDst( vDst );
		// m_bFirstRunaway = FALSE; <-- 04.10.08 thought to cause deadlock.
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		if( m_dwIdTarget == msg.dwParam1 )
			m_dwIdTarget = NULL_ID;
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );

	OnMessage( AIMSG_ARRIVAL )
		m_bFirstRunaway = FALSE;
		//SetStop( xRandom( SEC( 2 ) ) + SEC( 1 ) ); // Stop for 2 to 3 seconds 
		MoverProp* pMoverProp = pMover->GetProp();
		if( pMoverProp->m_dwRunawayDelay )
			SetStop( pMover->GetProp()->m_dwRunawayDelay + xRandom( SEC( 1 ) ) ); // + xRandom is to give a slight variable difference.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	
//		SendAIMsg( AIMSG_SETPROCESS, FALSE );

	EndAIHandler( )

	return TRUE;
}

