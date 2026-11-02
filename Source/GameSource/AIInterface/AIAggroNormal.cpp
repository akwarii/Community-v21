#include "stdafx.h"

#if defined __WORLDSERVER && defined __AGGRO16

#include "AIAggroNormal.h"

#include "lang.h"
#include "dialogMsg.h"
#include "../WorldServer/User.h"
#include "../worldserver/FLMapGrid.h"
#include "../worldserver/LinkMap.h"
#include "Party.h"
#include "PathObj.h"



extern	CPartyMng		g_PartyMng;

#define RANGE_CANCEL			120.0f
#define RANGE_MOVE				30.0f
#define	RANGE_RETURN_TO_BEGIN	120.0F

#define	TIMEGETTIME		g_tmCurrent

enum
{
	STATE_NONE = 0, 
	STATE_INIT = 1,
	STATE_IDLE,
	STATE_WANDER,
	STATE_PURSUE,
	STATE_EVADE,
	STATE_RUNAWAY,
	STATE_RAGE
	, STATE_STAND
	, STATE_PATROL	
	, STATE_RAGE_PATROL	
};

BEGIN_AISTATE_MAP( CAIAggroNormal, CAIAggroInterface )

	ON_STATE( STATE_INIT   , StateInit   )
	ON_STATE( STATE_IDLE   , StateIdle   )
	ON_STATE( STATE_WANDER , StateWander )
	ON_STATE( STATE_EVADE  , StateEvade  )
	ON_STATE( STATE_RAGE   , StateRage   )
	ON_STATE( STATE_RUNAWAY, StateRunaway  )
	ON_STATE( STATE_STAND  , StateStand   )
	ON_STATE( STATE_PATROL , StatePatrol  )
	ON_STATE( STATE_RAGE_PATROL , StateRagePatrol  )
	
END_AISTATE_MAP()

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef __INTERNALSERVER
	const int INITIAL_AI_MONSTER = 4;
#else
	const int INITIAL_AI_MONSTER = 128 * 5;
#endif

MEMPOOLER_IMPLEMENT( CAIAggroNormal, INITIAL_AI_MONSTER );

static DWORD s_tmAttack = SEC(15);		//  m_tmAttack 20 sec 



CAIAggroNormal::CAIAggroNormal( CObj* pObj, const DWORD dwAggroID ) : CAIAggroInterface( pObj, dwAggroID )
{
	Init();
	GetAggroMng()->Initialize( pObj->GetIndex() );
}

void CAIAggroNormal::Init()
{
	SetTarget( NULL_ID, 0 );
	m_bReturnToBegin	= FALSE;
	m_bGoTarget			= FALSE;
	m_bTargetNoMovePos	= FALSE;
	m_dwAtkMethod		= 0;
	m_bFirstRunaway		= FALSE;
	m_bCallHelper		= FALSE;
	m_tmAttack			= TIMEGETTIME + s_tmAttack;		// Chases for 20 sec after attacking.
	m_vOldPos.x			= m_vOldPos.y = m_vOldPos.z = 0;
	m_bRangeAttack		= FALSE;
	m_tmSummon			= TIMEGETTIME;
	m_tmHelp			= 0;

	m_bLootMove			= FALSE;
	m_idLootItem		= NULL_ID;
	m_tmAttackDelay		= m_tmMove = m_tmReturnToBegin = TIMEGETTIME;
	m_fAngleBegine		= 0.0f;
	m_vPosDamage		= D3DXVECTOR3( 0, 0, 0 );
}

CAIAggroNormal::~CAIAggroNormal()
{
}

void CAIAggroNormal::InitAI()
{
	m_vPosBegin = GetMover()->GetPos();
	m_fAngleBegine = GetMover()->GetAngle();
	PostAIMsg( AIMSG_SETSTATE, GetMover()->m_dwAIInterfaceState ); 	
}

BOOL CAIAggroNormal::IsIdleMode()
{
	FUNCAISTATE pStateFunc	= GetAIStateFunc( STATE_IDLE );
	if( pStateFunc != NULL && pStateFunc == m_pStateFunc )
		return TRUE;

	return FALSE;
}

void CAIAggroNormal::SetStop( DWORD dwTime ) 
{ 
	m_tmMove = TIMEGETTIME + dwTime;
	GetMover()->SetStop(); 
} 

BOOL CAIAggroNormal::IsEndStop() 
{ 
	return ( TIMEGETTIME > m_tmMove ) && ( IsMove() == FALSE ) ; 
}

void CAIAggroNormal::MoveToDst(	const D3DXVECTOR3& vDst )
{
	CMover* pMover = GetMover();
	if( pMover->GetDestPos() == vDst )
		return;

	pMover->SetDestPos( vDst );
	g_xWSUserManager->AddSetDestPos( pMover, vDst, 1 );
}

void CAIAggroNormal::MoveToDst(	OBJID dwIdTarget )
{
	CMover* pMover = GetMover();
	if( pMover->GetDestId() == dwIdTarget )
		return;

	GetMover()->SetSpeedFactor( 2.0F );

	CMover* pTarget	= prj.GetMover( dwIdTarget );
	if( IsValidObj( pTarget ) )
		SetTarget( pTarget->GetId(), pTarget->m_idparty );

	pMover->SetDestObj( dwIdTarget, 0.0f, TRUE ); // Reset the target.
	//g_xWSUserManager->AddMoverSetDestObj( (CMover*)pMover, dwIdTarget );
}

void CAIAggroNormal::MoveToRandom( UINT nState )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	D3DXVECTOR3 vPos = pMover->GetPos();
	DWORD x1 = xRand();
	DWORD x2 = xRand();

	vPos.x += int( x1 % 21 ) - 10;
	vPos.z += int( x2 % 21 ) - 10;

	if( nState == STATE_IDLE )
	{
		D3DXVECTOR3 vDistant = vPos - m_vPosBegin;
		vDistant.y = 0.0f;

		float fRange = RANGE_MOVE;
		if( pMover->IsFlyingNPC() )			// 3x distance for flying mobs
			fRange *= 3.0f;
		
		if( IsInRange( vDistant, fRange ) )	// Cannot leave the 15 meter radius 
		{
			MoveToDst( vPos );
		}
		else
		{
			// If called randomly while heading home, it is a collision; avoid it.
			if( m_bReturnToBegin )
				MoveToDst( vPos );
			else
			{
				// If already far outside the spawn area, try to return.
				vDistant = pMover->GetPos() - m_vPosBegin;
				if( IsInRange( vDistant, fRange ) == FALSE )
					DoReturnToBegin();
			}
		}
	}
	else
	{
		MoveToDst( vPos );
	}
}

BOOL CAIAggroNormal::IsInRange( const D3DXVECTOR3& vDistant, FLOAT fRange )
{
	D3DXVECTOR3 vDist = vDistant;
	vDist.y	= 0.0f;
	const float fDistSq = D3DXVec3LengthSq( &vDist );	
	if( fDistSq > fRange * fRange )	
		return FALSE;
	return TRUE;
}

// Go pick up a nearby item.
BOOL CAIAggroNormal::SubItemLoot()
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
//	MoverProp *pProp = pMover->GetProp();
	D3DXVECTOR3 vPos = pMover->GetPos();
	CObj *pObj = NULL;
	int nRange = 0;
	D3DXVECTOR3 vDist;
	FLOAT fDistSq;
	CObj *pMinObj = NULL;

	// Search for nearby items.
	FOR_LINKMAP( pWorld, vPos, pObj, nRange, CObj::linkDynamic, pMover->GetLayer() )
	{
		if( pObj->GetType() == OT_ITEM )
		{
			PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( pObj->m_dwIndex );
			if( pItemProp && pItemProp->dwItemKind3 != IK3_QUEST && pItemProp->dwItemKind1 != IK1_GOLD
#ifdef __EVENT_0117
				&& pItemProp->dwID != ITEM_INDEX( 26409, II_SYS_SYS_SCR_BXPIG )
				&& pItemProp->dwID != ITEM_INDEX( 26412, II_SYS_SYS_SCR_BXPIG_TWN )
#endif	// __EVENT_0117
				)
			{
				vDist = pObj->GetPos() - pMover->GetPos();
				fDistSq = D3DXVec3LengthSq( &vDist );			// Get distance.
				if( fDistSq < 10.0f * 10.0f )					// Within 10 meters... random
				{
					pMinObj = pObj;			
					goto NEXT;
				}
			}
		}
	}
	END_LINKMAP

NEXT:
	if( pMinObj )
	{
		MoveToDst( pMinObj->GetPos() );		// Move toward the target.
		m_idLootItem = ((CItem *)pMinObj)->GetId();
		m_bLootMove = TRUE;
		g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_LOOT );
	}

	return TRUE;
}

BOOL CAIAggroNormal::StateInit( const AIMSG & /*msg*/ )
{
	return TRUE;
}

// Return to the spawn point.
void CAIAggroNormal::DoReturnToBegin( BOOL bReturn )
{
	if( bReturn )
	{
		CAIAggroInterface::Init();					//Init the aggro AI info.

		m_bReturnToBegin	= TRUE;
		m_tmReturnToBegin	= TIMEGETTIME;		// Record the time the return command was received.
		SetTarget( NULL_ID, 0 );
		
		CMover* pMover	= GetMover();
		pMover->SetSpeedFactor( 2.66F );

		MoveToDst( m_vPosBegin );
	}
	else
	{
		m_bReturnToBegin	= FALSE;
		SetTarget( NULL_ID, 0 );

		CMover* pMover	= GetMover();
		pMover->SetPointParam( DST_HP, pMover->GetMaxHitPoint() );
		pMover->RemoveAllEnemies();
	}
}

BOOL CAIAggroNormal::MoveProcessIdle( const AIMSG & /*msg*/ )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

	if( pMover->m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) == TRUE )
	{
		if( pMover->m_pActMover->SendActMsg( OBJMSG_MODE_PEACE ) == TRUE )
		{
			g_xWSUserManager->AddSendActMsg( pMover, OBJMSG_MODE_PEACE );
		}
	}

	// Return to spawn location 
	if( m_bReturnToBegin )
	{
		if( IsInRange( m_vPosBegin - pMover->GetPos(), 7.0f ) )		// Returned to the start point.
		{
			DoReturnToBegin( FALSE );
			SendAIMsg( AIMSG_ARRIVAL, NULL_ID );
		}

		if( TIMEGETTIME - m_tmReturnToBegin >= SEC(20) )		// 10 seconds have passed since starting to return home.
		{
			// Judged as unable to return properly; warp to the start point.
			pMover->SetPos( m_vPosBegin );
			g_xWSUserManager->AddSetPos( pMover, m_vPosBegin );
			m_tmReturnToBegin	= TIMEGETTIME;
		}
	}
	else
	{
		if( pMover->GetMovePattern() == 0 )	// Only enters during normal pattern movement.
		{
			if( IsEndStop() )						// If the stand-still wait time is over
				MoveToRandom( STATE_IDLE );			// Designate the next target.
		}
		else								// In figure-8 flight		
		{
			if( pMover->GetMoveEvent() == 99 )		// Pattern flight over.
				pMover->SetMovePattern( 0 );		// Switch to normal movement.
		}

		// Mob with looting option.
		if( pProp->m_nLoot )
		{
			if( (pMover->GetCount() & 63) == 0 )		// Occasionally scan the surroundings. (63 is about 4.2 sec)
			{	
				if(  pProp->m_nLootProb == 0 || xRandom(100) < (DWORD)( pProp->m_nLootProb )  )	// Default value (0) is 100% / or if within the loot probability, try looting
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
				m_idLootItem = NULL_ID;
				m_bLootMove = FALSE;
			}
		}

		// -1 means scan nothing!!!
		if( pProp->m_nScanJob != -1 )
		{
			CMover* pTarget = NULL;
			int nAttackFirstRange = pProp->m_nAttackFirstRange;
			//if( nAttackFirstRange > 10 || nAttackFirstRange < 0 )
			//{
			//	FLERROR_LOG( PROGRAM_NAME, _T( "m_nAttackFirstRange above:%d %s" ), pProp->m_nAttackFirstRange, pMover->GetName() );
			//	return TRUE;
			//}

			// Scan whether there is a player matching some condition.
			//pTarget = ScanTargetAndSetTarget( nAttackFirstRange, pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao );

			// If no player matches the condition and it is an aggressive mob, do an aggressive-mob style scan.
			if( pTarget == NULL && GetMover()->m_bActiveAttack )//&& GetMover()->IsRegionAttr( RA_SAFETY ) == FALSE )
				pTarget = ScanTargetAndSetTarget( nAttackFirstRange, JOB_ALL );

			if( pTarget && IsValidObj( (CObj*)pTarget ) )
			{
				if( (pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE) || pProp->dwClass == RANK_GUARD )	// Guards always attack.
				{
					// If a target exists, switch to chase mode 
					if( pTarget )	
					{
						g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_ATTACK );
						SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pTarget->GetId() );
					}
				}
			}
		}	// if( scan )

	}
	return TRUE;
}

BOOL CAIAggroNormal::StateIdle( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
//		if( pMover->TryDelete_IntoIdleMode() == TRUE )
//			return TRUE;

		int nRangeMove = (int)( RANGE_MOVE );
		if( pMover->IsFlyingNPC() )
			nRangeMove *= 3;

		D3DXVECTOR3	vTargetTo = pMover->GetPos() - m_vPosBegin;
		if( IsInRange( vTargetTo, (float)( nRangeMove ) ) == FALSE )
			DoReturnToBegin();
		SetStop( SEC( 0 ) );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )
		SetTarget( NULL_ID, 0 );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessIdle( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		//Switch to rage mode

		if( m_bReturnToBegin == FALSE )
		{
			MoveToDst( msg.dwParam1 );
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, msg.dwParam1 );
			m_tmAttack	= TIMEGETTIME + s_tmAttack;		// If attacked while idle, start 20 sec timer

			m_vPosDamage	= pMover->GetPos();
		}
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE )		// Squawk!
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )  // Collided while playing around!"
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
		} 
		else
		{
			if( m_bReturnToBegin )
				SetStop( xRandom( SEC( 1 ) ) ); // Stop for 1 second 
			else
				SetStop( SEC( 5 ) + xRandom( SEC( 1 ) ) ); // Stop for 1 second 

			if( m_bLootMove )	// Was in item looting mode.
			{
				CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// Check, since that item may have disappeared.
				if( IsValidObj(pCtrl) )
				{
					CItem *pItem = (CItem *)pCtrl;
					D3DXVECTOR3 vDist = pCtrl->GetPos() - pMover->GetPos();
					FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
					if( fDistSq < 3.0f * 3.0f )		// After arriving, check the distance once more 
					{
						if( pItem->IsDelete() )
							return TRUE;
						FLItemElem* pItemElem = (FLItemElem *)pItem->m_pItemBase;
						PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( pItem->m_dwIndex );
						BOOL bSuccess = FALSE;
						if( pItemProp->dwItemKind1 == IK1_GOLD )	// Is the picked-up item money?
						{
							pMover->AddGold( pItemElem->GetGold() );	// Increase money.
							bSuccess = TRUE;
						} 
						else
						{
							// not GOLD
							bSuccess = pMover->CreateItem( pItemElem );			// Create the picked-up item.
						}

						if( bSuccess )
						{
							pItem->Delete();		// If it was successfully put into the inventory, delete the item on the ground.
						}
					}
				}
				m_bLootMove = FALSE;		// Clear the flag that this is picking up an item.
				m_idLootItem = NULL_ID;
			}
		}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	return TRUE;
}

BOOL CAIAggroNormal::StateWander( const AIMSG & /*msg*/ )
	{	return TRUE;	}
BOOL CAIAggroNormal::StateEvade( const AIMSG & /*msg*/ )
	{	return TRUE;	}


BOOL CAIAggroNormal::StateStand( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		D3DXVECTOR3	vTargetTo = pMover->GetPos() - m_vPosBegin;
		int nRangeMove = (int)( RANGE_MOVE );
		if( pMover->IsFlyingNPC() )
			nRangeMove *= 3;
		if( IsInRange( vTargetTo, (float)( nRangeMove ) ) == FALSE )
			DoReturnToBegin();
		
		SetStop( SEC( 0 ) );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )
		SetTarget( NULL_ID, 0 );
			
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessStand( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		//Switch to rage mode

		if( m_bReturnToBegin == FALSE )
		{
			MoveToDst( msg.dwParam1 );
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, msg.dwParam1 );
			m_tmAttack	= TIMEGETTIME + s_tmAttack;		// If attacked while idle, start 20 sec timer

			m_vPosDamage	= pMover->GetPos();
		}


	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE )		// Squawk!
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )  // Collided while playing around!"
//		MoveToRandom( STATE_IDLE );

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
		} 
		else
		{
			if( m_bReturnToBegin )
			{
				SetStop( xRandom( SEC( 1 ) ) ); // Stop for 1 second 
			}
			else
			{
				SetStop( SEC( 5 ) + xRandom( SEC( 1 ) ) ); // Stop for 1 second 
			}

			if( m_bLootMove )	// Was in item looting mode.
			{
				CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// Check, since that item may have disappeared.
				if( IsValidObj(pCtrl) )
				{
					CItem *pItem = (CItem *)pCtrl;
					D3DXVECTOR3 vDist = pCtrl->GetPos() - pMover->GetPos();
					FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
					if( fDistSq < 3.0f * 3.0f )		// After arriving, check the distance once more 
					{
						if( pItem->IsDelete() )
							return TRUE;
						FLItemElem* pItemElem = (FLItemElem *)pItem->m_pItemBase;
						PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( pItem->m_dwIndex );
						BOOL bSuccess = FALSE;
						if( pItemProp->dwItemKind1 == IK1_GOLD )	// Is the picked-up item money?
						{
							pMover->AddGold( pItemElem->GetGold() );	// Increase money.
							bSuccess = TRUE;
						} 
						else
						{
							// not GOLD
							bSuccess = pMover->CreateItem( pItemElem );			// Create the picked-up item.
						}

						if( bSuccess )
						{
							pItem->Delete();		// If it was successfully put into the inventory, delete the item on the ground.
						}
					}
				}
				m_bLootMove = FALSE;		// Clear the flag that this is picking up an item.
				m_idLootItem = NULL_ID;
			}
		}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	return TRUE;
}
BOOL CAIAggroNormal::StatePatrol( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		D3DXVECTOR3	vTargetTo	= pMover->GetPos() - m_vPosBegin;
		int nRangeMove	= (int)( RANGE_MOVE );
		if( pMover->IsFlyingNPC() )
			nRangeMove	*= 3;
		if( IsInRange( vTargetTo, (float)( nRangeMove ) ) == FALSE )
			DoReturnToBegin();
		SetStop( SEC( 0 ) );
		if( pMover->m_dwPatrolIndex != NULL_ID && m_bReturnToBegin == FALSE )
		{
			CPatrolPath::GetInstance()->GetNextPosInfo( (CObj*)pMover, pMover->GetPos(), m_vDestPos, m_vecPatrolInfo );
			g_xWSUserManager->AddMotionArrive( pMover, (m_vecPatrolInfo.m_dwDelay == 0 ) ? OBJMSG_STOP_RUN: OBJMSG_STOP );
			m_vPosBegin	= m_vDestPos;			
		}

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )
		SetTarget( NULL_ID, 0 );
			
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessPatrol( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_TIMEOUT )
		
		
	///////////////////////////////////////////////////////////////////////////////////////////////////			
	OnMessage( AIMSG_DAMAGE ) 
		//Switch to rage mode

		if( m_bReturnToBegin == FALSE )
		{
			MoveToDst( msg.dwParam1 );
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, msg.dwParam1 );
			m_tmAttack	= TIMEGETTIME + s_tmAttack;		// If attacked while idle, start 20 sec timer

			m_vPosDamage	= pMover->GetPos();
		}


	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE )		// Squawk!
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )  // Collided while moving along the path!"

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )
	{
		g_xWSUserManager->AddMotionArrive( pMover, (m_vecPatrolInfo.m_dwDelay == 0 ) ? OBJMSG_STOP_RUN: OBJMSG_STOP );
		SetStop( SEC(m_vecPatrolInfo.m_dwDelay) );
		D3DXVECTOR3 v3Pos = m_vDestPos;
//		FLTRACE_LOG( PROGRAM_NAME, _T( "Before = %d\t After = %d" ), pMover->m_dwPatrolIndexCount, pMover->m_dwPatrolIndexCount+1 );		
		CPatrolPath::GetInstance()->GetNextPosInfo( (CObj*)pMover, v3Pos, m_vDestPos, m_vecPatrolInfo );
//		CPatrolPath::GetInstance()->GetNextPosInfo( pMover->m_dwPatrolIndex, pMover->m_dwPatrolIndexCount, v3Pos, m_vDestPos, m_vecPatrolInfo );
		m_vPosBegin = m_vDestPos;			
	}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	return TRUE;
}

BOOL CAIAggroNormal::MoveProcessStand( const AIMSG & /*msg*/ )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

	// Return to spawn location 
	if( m_bReturnToBegin )
	{
		if( IsInRange( m_vPosBegin - pMover->GetPos(), 0.1f ) )		// Returned to the start point.
		{
			DoReturnToBegin( FALSE );
			pMover->SetAngle( m_fAngleBegine );
			g_xWSUserManager->AddMoverBehavior( pMover );
			SendAIMsg( AIMSG_ARRIVAL, NULL_ID );
		}

		if( TIMEGETTIME - m_tmReturnToBegin >= SEC(10) )	// 10 seconds have passed since starting to return home.
		{
			// Judged as unable to return properly; warp to the start point.
			pMover->SetPos( m_vPosBegin );
			g_xWSUserManager->AddSetPos( pMover, m_vPosBegin );
			m_tmReturnToBegin	= TIMEGETTIME;
		}
	}
	else
	{
		if( pMover->GetMovePattern() == 0 )	// Only enters during normal pattern movement.
		{
		}
		else								// In figure-8 flight		
		{
			if( pMover->GetMoveEvent() == 99 )		// Pattern flight over.
				pMover->SetMovePattern( 0 );		// Switch to normal movement.
		}

		// Mob with looting option.
		if( pProp->m_nLoot )
		{
			if( (pMover->GetCount() & 63) == 0 )		// Occasionally scan the surroundings. (63 is about 4.2 sec)
			{	
				if( pProp->m_nLootProb == 0 || (int)( xRandom(100) ) < pProp->m_nLootProb  )	// Default value (0) is 100% / or if within the loot probability, try looting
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
				m_idLootItem = NULL_ID;
				m_bLootMove = FALSE;
			}
		}

		// -1 means scan nothing!!!
		if( pProp->m_nScanJob != -1 )
		{
			CMover* pTarget = NULL;
			int nAttackFirstRange = pProp->m_nAttackFirstRange;
			//if( nAttackFirstRange > 10 || nAttackFirstRange < 0 )
			//{
			//	FLERROR_LOG( PROGRAM_NAME, _T( "m_nAttackFirstRange above:%d %s" ), pProp->m_nAttackFirstRange, pMover->GetName() );
			//	return TRUE;
			//}

			// Scan whether there is a player matching some condition.
			if( pProp->m_nScanJob || pProp->m_dwScanQuestId || pProp->m_dwScanItemIdx || pProp->m_nScanChao )
				pTarget = ScanTargetAndSetTarget( nAttackFirstRange, pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao );

			// If no player matches the condition and it is an aggressive mob, do an aggressive-mob style scan.
			if( pTarget == NULL && GetMover()->m_bActiveAttack )
				pTarget = ScanTargetAndSetTarget( nAttackFirstRange, JOB_ALL );

			if( pTarget && IsValidObj( (CObj*)pTarget ) )
				{
					if( (pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE) || pProp->dwClass == RANK_GUARD )	// Guards always attack.
					{
						// If a target exists, switch to chase mode 
						if( pTarget )	
						{
							g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_ATTACK );
							SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pTarget->GetId() );
						}
					}
				}
		}	// if( scan )

	}
	return TRUE;
}
BOOL CAIAggroNormal::MoveProcessPatrol( const AIMSG & /*msg*/ )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

	// Return to spawn location 
	if( m_bReturnToBegin )
	{
		if( IsInRange( m_vPosBegin - pMover->GetPos(), 3.0f ) )		// Returned to the start point.
		{
			DoReturnToBegin( FALSE );
//			SendAIMsg( AIMSG_ARRIVAL, NULL_ID );
		}

		if( TIMEGETTIME - m_tmReturnToBegin >= SEC(10) )	// 10 seconds have passed since starting to return home.
		{
			// Judged as unable to return properly; warp to the start point.
			pMover->SetPos( m_vPosBegin );
			g_xWSUserManager->AddSetPos( pMover, m_vPosBegin );
			m_tmReturnToBegin	= TIMEGETTIME;
		}
	}
	else
	{
		if( pMover->GetMovePattern() == 0 )	// Only enters during normal pattern movement.
		{
			D3DXVECTOR3 vPos1 = pMover->GetPos();
			D3DXVECTOR3 vPos2 = m_vDestPos;

			if( IsEndStop() )
			{
				MoveToDst( m_vDestPos );
			}
		}
		else								// In figure-8 flight		
		{
			if( pMover->GetMoveEvent() == 99 )		// Pattern flight over.
				pMover->SetMovePattern( 0 );		// Switch to normal movement.
		}

		// Mob with looting option.
		if( pProp->m_nLoot )
		{
			if( (pMover->GetCount() & 63) == 0 )		// Occasionally scan the surroundings. (63 is about 4.2 sec)
			{	
				if( pProp->m_nLootProb == 0 || (int)( xRandom(100) ) < pProp->m_nLootProb  )	// Default value (0) is 100% / or if within the loot probability, try looting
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
				m_idLootItem = NULL_ID;
				m_bLootMove = FALSE;
			}
		}

		// -1 means scan nothing!!!
		if( pProp->m_nScanJob != -1 )
		{
			CMover* pTarget = NULL;
			int nAttackFirstRange = pProp->m_nAttackFirstRange;
			//if( nAttackFirstRange > 10 || nAttackFirstRange < 0 )
			//{
			//	FLERROR_LOG( PROGRAM_NAME, _T( "m_nAttackFirstRange above:%d %s" ), pProp->m_nAttackFirstRange, pMover->GetName() );
			//	return TRUE;
			//}

			// Scan whether there is a player matching some condition.
			if( pProp->m_nScanJob || pProp->m_dwScanQuestId || pProp->m_dwScanItemIdx || pProp->m_nScanChao )
				pTarget = ScanTargetAndSetTarget( nAttackFirstRange, pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao );

			// If no player matches the condition and it is an aggressive mob, do an aggressive-mob style scan.
			if( pTarget == NULL && GetMover()->m_bActiveAttack )
				pTarget = ScanTargetAndSetTarget( nAttackFirstRange, JOB_ALL );

			if( pTarget && IsValidObj( (CObj*)pTarget ) )
			{
				if( (pMover->IsFlyingNPC() || pTarget->m_pActMover->IsFly() == FALSE) || pProp->dwClass == RANK_GUARD )	// Guards always attack.
				{
					// If a target exists, switch to chase mode 
					if( pTarget )	
					{
						g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_ATTACK );
						SendAIMsg( AIMSG_SETSTATE, STATE_RAGE_PATROL, pTarget->GetId() );
					}
				}
			}
		}	// if( scan )

	}
	return TRUE;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MAX_ARRAY 40

void CAIAggroNormal::CallHelper( const MoverProp* pMoverProp ) 
{
	CMover* pMover = GetMover();
	D3DXVECTOR3 vPos = pMover->GetPos();
	int anCountMonster[ 5 ];
	int nCountPlayer = 0;

	ZeroMemory( anCountMonster, sizeof( anCountMonster ) );

	CMover* pTarget = NULL;
	CParty* pParty = NULL;
	BOOL bParty = FALSE;

	CObj* pObj;

	CMover* apMonster[ MAX_ARRAY ][ 5 ];
	CMover* apPlayer[ MAX_ARRAY ];

	///////////////////////////////////////////////////////

	// Collect monsters matching the condition.
	int nRange = 20;
	switch( pMoverProp->m_nHelpRangeMul )
	{
	case 0: nRange = pMoverProp->m_nAttackFirstRange / 2;	break;
	default: nRange = pMoverProp->m_nAttackFirstRange * pMoverProp->m_nHelpRangeMul;	break;	// Multiple of the sight range.
	}

	FOR_LINKMAP( pMover->GetWorld(), vPos, pObj, nRange / MPU, CObj::linkDynamic, pMover->GetLayer() )
	{
		if( pObj != pMover && pObj->GetType() == OT_MOVER )
		{
			// FOR_LINKMAP itself is slow, so this loop was put inside.
			for( int i = 0; i < pMoverProp->m_nCallHelperMax; i++ )
			{
				int nCallHelperIdx = pMoverProp->m_nCallHelperIdx[ i ];
				UNREFERENCED_PARAMETER( nCallHelperIdx );

				int nCallHelperNum = pMoverProp->m_nCallHelperNum[ i ];
				// When calling anyone, or the option to call only the same race, is it the same index?
				// And.............
				if( (pMoverProp->m_bHelpWho == 1 || (pMoverProp->m_bHelpWho == 2 && pObj->GetIndex() == pMover->GetIndex())) &&
					( anCountMonster[ i ] < nCallHelperNum || nCallHelperNum == 0 )	)	
				{
					apMonster[ anCountMonster[ i ] ][ i ] = (CMover*)pObj;
					anCountMonster[ i ]++;
					if( anCountMonster[ i ] >= MAX_ARRAY ) 
						goto NEXT;
				}
			}
		}
	}
	END_LINKMAP
NEXT:
	// Whether party is possible 
	pTarget = prj.GetMover( m_dwIdTarget );
	for( int i = 0; i < pMoverProp->m_nCallHelperMax; i++ )
		bParty |= pMoverProp->m_bCallHelperParty[ i ] ? TRUE : FALSE;

	if( bParty && IsValidObj( (CObj*)pTarget ) )
	{
		pParty = g_PartyMng.GetParty( pTarget->m_idparty );
		// If it is definitely a party, collect the party members into apPlayer.
		if( pParty )
		{
			FOR_LINKMAP( pMover->GetWorld(), vPos, pObj, 20 / MPU, CObj::linkPlayer, pMover->GetLayer() )
			{
				if( pObj->GetType() == OT_MOVER && ((CMover*)pObj)->IsPlayer() && pParty->IsMember( ((CMover*)pObj)->m_idPlayer ) )
				{
					apPlayer[ nCountPlayer++ ] = (CMover*)pObj;
					if( nCountPlayer >= MAX_ARRAY )
						goto NEXT2;
				}
			}
			END_LINKMAP
		}
	}
NEXT2:
	for( int i = 0; i < pMoverProp->m_nCallHelperMax; i++ )
	{
		if( pParty  )
		{
			if( nCountPlayer )
			{
				for( int j = 0; j < anCountMonster[ i ]; j++ )
				{
					// Randomly assign a target to each monster. 
					CMover* pNewTarget = (CMover*)apPlayer[ rand() % nCountPlayer ];
					if( pNewTarget )
					{
						apMonster[ j ][ i ]->PostAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
					}
				}
			}
		}
		else
		{ 
			for( int j = 0; j < anCountMonster[ i ]; j++ )
			{
				apMonster[ j ][ i ]->PostAIMsg( AIMSG_SETSTATE, STATE_RAGE, m_dwIdTarget );
			}
		}
	}
}

DWORD CAIAggroNormal::GetAtkMethod_Far()
{
	CMover* pMover = GetMover();
//	MoverProp* pMoverProp = pMover->GetProp();
	DWORD dwRandom = xRandom( 100 );

	// Critical hit check succeeded!
	int nDeathblow = (int)( pMover->GetHitPointPercent() / 4.5f );
	if( nDeathblow )
	{
		if( !xRandom( nDeathblow ) )
			return 3;
	}

	switch( pMover->m_dwBelligerence )
	{
	case BELLI_MELEE2X:
		if( dwRandom < 50 )
			return 1;
		return 2;
		break;
	case BELLI_MELEE:
		if( dwRandom < 30 )
			return 1;
		return 2;
		break;
	case BELLI_RANGE:
		if( dwRandom < 20 )
			return 1;
		return 2;
	}
	return 1;
}
DWORD CAIAggroNormal::GetAtkMethod_Near()
{
	CMover* pMover = GetMover();
//	MoverProp* pMoverProp = pMover->GetProp();
	DWORD dwRandom = xRandom( 100 );
	int nDeathblow = (int)( pMover->GetHitPointPercent() / 4.5f );
	if( nDeathblow )
	{
		if( !xRandom( nDeathblow ) )
			return 3;
	}

	switch( pMover->m_dwBelligerence )
	{
	case BELLI_MELEE2X:
		if( dwRandom < 60 )
			return 1;
		return 2;
		break;
	case BELLI_MELEE:
		if( dwRandom < 80 )
			return 1;
		return 2;
		break;
	case BELLI_RANGE:
		if( dwRandom < 50 )
			return 1;
		return 2;
		break;
	}
	return 1;
}
DWORD CAIAggroNormal::GetAtkRange( DWORD dwAtkMethod )
{
	PT_ITEM_SPEC pItemProp = GetAtkProp( dwAtkMethod );
#ifdef _DEBUG
	if( pItemProp == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "SkillProp->dwAtk%d is NULL. (%s)" ), dwAtkMethod, GetMover()->GetName() );
	}
#endif
	return pItemProp->dwAttackRange;
}

PT_ITEM_SPEC CAIAggroNormal::GetAtkProp( DWORD dwAtkMethod )
{
	return g_xSpecManager->GetSpecItem( GetAtkItemId( dwAtkMethod ) );
}

DWORD CAIAggroNormal::GetAtkItemId( DWORD dwAtkMethod )
{
	CMover* pMover = GetMover();
	switch( dwAtkMethod )
	{ 
	case 1:
		return pMover->GetProp()->dwAtk1;
	case 2:
		return pMover->GetProp()->dwAtk2;
	case 3:
		return pMover->GetProp()->dwAtk3;
	}
	return 0;
}

void CAIAggroNormal::DoAttack( DWORD dwAtkMethod, CMover* pTarget )
{
	CMover* pMover = GetMover();
	if( IsInvalidObj( pMover ) || dwAtkMethod == 0 )	
		return;

	DWORD dwAtkItem = GetAtkItemId( dwAtkMethod );
	PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( dwAtkItem );
	if( pItemProp == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s %d %d" ), pMover->GetName(), dwAtkMethod, dwAtkItem );
		return;
	}
	
	if( pItemProp->dwAttackRange == AR_RANGE || pItemProp->dwAttackRange == AR_WAND )
	{
		// Ranged attacks are determined by getting the property from the attack item property of the selected attack method (dwAtkMethod), and judging it a long-range attack.
		// The server creates idSfx and registers it to itself. Later, when the client reports a hit to the server, it is compared with this to pass on the damage.
		int id = pMover->m_sfxHitArray.Add( 0, pTarget->GetId(), AF_GENERIC, 0 );	// This part seems like it should go inside DoAttackRange.
		DWORD dwItemID = dwAtkItem;
		if( dwItemID == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "Warning: dwAtk2 of %s is not specified" ), pMover->GetName() );

		if( pMover->DoAttackRange( pTarget, dwItemID, id ) != 1 )
			pMover->m_sfxHitArray.RemoveSfxHit( id, FALSE );	// Removed again what was added with sfxHitArray.Add. 
	}
	else
	{
		// Special attacks cannot get info from the property, so they are decided by the attack method (dwAtkMethod).
		// The special attack routine may also perform a short-range attack internally.
		DWORD dwItemID = dwAtkItem;
		if( dwItemID == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "Warning: %s attack %d is not specified" ), pMover->GetName(), dwAtkMethod );
		if( dwAtkMethod == 3 )
			pMover->DoAttackSP( pTarget, dwItemID );
		else
		{
			pMover->DoAttackMelee( pTarget, OBJMSG_ATK1 );
// 			int nError = pMover->SendActMsg( OBJMSG_ATK1, pTarget->GetId(), 0, 0 );
// 			if( nError > 0 ) 
// 				g_xWSUserManager->AddMeleeAttack( pMover, OBJMSG_ATK1, pTarget->GetId(), 0, MAKELONG( 0, (WORD)nError ) );
// 			else
// 				nError = -1;		// Set for placing a breakpoint.
		}
	}

	m_tmAttack	= TIMEGETTIME + s_tmAttack;		// Chases for s_tmAttack sec after attacking.
}

//
// When the attack chance returns after the attack delay ends.
// This is the new November version code. Do not code the old version here~ -xuzhu-
BOOL CAIAggroNormal::SubAttackChance( const AIMSG & /*msg*/, CMover *pTarget )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	int		nTargetJob = 0;
	if( pTarget->IsPlayer() )
		nTargetJob = pTarget->GetJob();		// Target's job.
	
	BOOL bAttack = TRUE;
	D3DXVECTOR3	vTargetTo = pTarget->GetPos() - pMover->GetPos();	
	
//	BOOL bRangeAttack = (pProp->m_bRangeAttack[ nTargetJob ] & 0x7F) ? TRUE : FALSE;	// Is there a ranged attack AI?

	if( pProp->m_bRecvCond )	// Is there a recovery AI
	{
		if( pMover->GetHitPointPercent( 100 ) <= pProp->m_nRecvCondMe )	// Has HP dropped to m_nRecvCondMe% or below?
		{
			if( pMover->GetManaPoint() > 0 )
			{
				// Recover HP by m_nHow%
				int nHP = (int)(pMover->GetMaxHitPoint() * (pProp->m_nRecvCondHow / 100.0f));	
				pMover->IncHitPoint( nHP );
				
				g_xWSUserManager->AddCreateSfxObj( pMover, XI_INDEX( 62, XI_GEN_CURE01 ), pMover->GetPos().x, pMover->GetPos().y, pMover->GetPos().z );	
				if( pProp->m_nRecvCondMP > 0 )		
				{
					// Consume mana.
					int nMP = pProp->m_nRecvCondMP;			
					pMover->IncManaPoint( -nMP );
				} 
				else
				{
					// If specified as 0, consume all.
					int nMP = pMover->GetMaxManaPoint();	
					pMover->IncManaPoint( -nMP );
				}
				bAttack = FALSE;		// If recovered, attack on the next turn.
			}
		}
		m_tmAttackDelay = TIMEGETTIME + SEC( 3 );	// Attack chance again after 3 seconds.
	}

	if( bAttack )
	{
		GetAggroMng()->SumFirstTargetAggro( *GetMover(), pTarget->GetId() );

		if( m_bRangeAttack )
			m_dwAtkMethod = GetAtkMethod_Far();		// Set attack method 
		else
			m_dwAtkMethod = GetAtkMethod_Near();		// Set attack method 

		DWORD dwAtkRange = GetAtkRange( m_dwAtkMethod );
		// If ranged attack is selected?
		if( dwAtkRange == AR_RANGE || dwAtkRange == AR_WAND )
		{
			// Judge valid distance
			FLOAT fRange = (float)(pProp->m_bRangeAttack[ nTargetJob ] & 0x7F);
			fRange += 1.0f;		// Just fire if within about +1 meter of range.
			if( IsInRange( vTargetTo, fRange ) == TRUE )		// Has it approached up to the attack distance specified by the AI?
			{
				DoAttack( m_dwAtkMethod, (CMover*)pTarget );	// Attack
				m_tmAttackDelay	= TIMEGETTIME + SEC( 3 );		// Long-range state. Set 3 second attack delay.
			}
		} 
		else
		{
			FLOAT fRange = pMover->GetAttackRange( dwAtkRange );
			if( pMover->IsRangeObj( pTarget, fRange ) )
			{
				DoAttack( m_dwAtkMethod, pTarget );		//  Attack
				m_bGoTarget = TRUE;  // <- what is this doing? 
				// If attacked, reset the attack delay.
				int nDelay = (int)pProp->dwReAttackDelay - SEC( 1 )  + xRandom( SEC( 2 ) );
				m_tmAttackDelay		= TIMEGETTIME + nDelay;
				FLTRACE_LOG( PROGRAM_NAME, _T( "AtkDelay:%d" ), (int)nDelay );
			}
		}
		// Melee attacks are handled in ARRIVAL. Wouldn't handling it here be fine too?
	}
	
	return TRUE;
}


//
// Select attack method according to AI.
//
// return : 0:melee 1:ranged
int CAIAggroNormal::SelectAttackType( CMover *pTarget )
{
	int nAttackType = 0;

	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	
	int		nTargetJob = 0;
	int		nRange = pProp->m_bRangeAttack[ nTargetJob ] & 0x7F;
	
	if( pTarget->IsPlayer() )		nTargetJob = pTarget->GetJob();		// Target's job.

	BOOL bRange = ( pProp->m_bRangeAttack[ nTargetJob ] ) ? TRUE : FALSE;	// If the AI has a distance, a ranged AI exists.
	BOOL bMelee = (BOOL)pProp->m_bMeleeAttack;								// Whether the AI also has a melee attack.


	if( bRange && bMelee )		// Has both ranged/melee
	{
		D3DXVECTOR3	vDist = pTarget->GetPos() - pMover->GetPos();	// Distance to the target.
		FLOAT		fDistSq = D3DXVec3LengthSq( &vDist );

		int nHalfRange = nRange / 2;		// Half of the range.
		if( fDistSq < (nHalfRange * nHalfRange) )	// If too close to keep distance.
			nAttackType = 0;	// Use melee attack.
		else
			nAttackType = 1;	// There is room in distance, so ranged attack.
	} else
	if( bRange && bMelee == FALSE )		// Has ranged only
	{
		nAttackType = 1;
	} else
	if( bRange == FALSE && bMelee )		// Has melee only
	{
		nAttackType = 0;
	}

	return nAttackType;
}

// Try summoning when SummonAI exists, every xx seconds.
void CAIAggroNormal::SubSummonProcess( CMover * /*pTarget*/ )
{
	if( TIMEGETTIME - m_tmSummon < SEC(10) )		// Try summoning once every 20 seconds.
		return;

	m_tmSummon = TIMEGETTIME;

	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	// Summon AI
	if( pProp && pProp->m_nSummProb )	// If there is a value, there is a summon AI.
	{
		for( std::vector<OBJID>::iterator it = m_vecIdSummon.begin(); it!=m_vecIdSummon.end(); )
		{
			CMover *pZako = prj.GetMover( (*it) );
			if( IsValidObj(pZako) && pZako->IsLive() )	// Must also check whether those guys are alive.
				it++;
			else
				it = m_vecIdSummon.erase( it );
		}
		
		if( pProp->m_nSummNum > (int)( m_vecIdSummon.size() ) )
		{
			if( (int)( xRandom(100) ) < pProp->m_nSummProb )	// Try summoning.
			{
				D3DXVECTOR3 vLocal, vPos;
				CObj* pObj	= CreateObj( D3DDEVICE, OT_MOVER, (DWORD)pProp->m_nSummID );
				if( NULL == pObj )	
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Summon failed %d" ), pProp->m_nSummID );
					return;
				}
				vLocal.x = 1.5f - xRandomF( 3.0f );		// Create randomly around the boss.
				vLocal.y = 0;
				vLocal.z = 1.5f - xRandomF( 3.0f );
				vPos = pMover->GetPos();
				vPos += vLocal;
				pObj->SetPos( vPos );
				pObj->InitMotion( MTI_STAND );
				pObj->UpdateLocalMatrix();
				((CMover*)pObj)->m_bActiveAttack = TRUE;	// Summon minions as aggressive type.
				((CMover*)pObj)->AddItToGlobalId();
				if( pWorld->ADDOBJ( pObj, FALSE, pMover->GetLayer() ) == TRUE )
				{
					m_vecIdSummon.push_back( ((CMover *)pObj)->GetId() );
					g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_SUMMON );
				}
				else
				{
					SAFE_DELETE( pObj );
				}
			}
		}
	}
}




BOOL CAIAggroNormal::MoveProcessRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	
	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;
	
	CMover* pTarget = ScanTargetAndSetTarget( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) ? 160 : 15, 
		pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao ); 

	DWORD dwAIState = pMover->m_dwAIInterfaceState;

	if( IsValidObj( pTarget ) == FALSE || ((CMover*)pTarget)->IsDie() || pTarget->GetWorld() != pMover->GetWorld() )	
	{
		GetAggroMng()->RemoveMover( /**GetMover(),*/ m_dwIdTarget );

//		int nAttackFirstRange	= pProp->m_nAttackFirstRange;

		CMover* pTarget	= NULL;
		if( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) )
			pTarget = ScanTargetAndSetTarget( 160/*, m_dwIdTarget, m_uParty*/ );
		else
			pTarget = ScanTargetAndSetTarget( 15/*, m_dwIdTarget, m_uParty*/ );

		if( pTarget	== NULL )
		{
			if( dwAIState == STATE_STAND )
				DoReturnToBegin();	// SetTarget( NULL_ID, 0 );
			SendAIMsg( AIMSG_SETSTATE, dwAIState );
			return TRUE;
		}
		else
		{
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pTarget->GetId() );
			return TRUE;
		}
	}

	if( pTarget->IsRegionAttr( RA_SAFETY ) && pProp->dwClass != RANK_GUARD )	// Inside target safe zone
	{
		DoReturnToBegin();
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}

	if( pMover->IsFlyingNPC() != ((CMover*)pTarget)->m_pActMover->IsFly() )	// If this is not flying type and the opponent is flying
	{
		if( dwAIState == STATE_STAND )
			DoReturnToBegin();
		
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}

	if( TIMEGETTIME > m_tmAttack )	// Has it been 20 seconds since last able to attack?
	{
		m_tmAttack	= TIMEGETTIME + s_tmAttack;	// Reset timer
		// Calculate distance between the coordinates 5 seconds ago and now.
		D3DXVECTOR3 vDist = pMover->GetPos() - m_vOldPos;
		vDist.y	= 0;	// The distance can be huge if it moved slightly sideways but jumped up a mountain. That is why it was done this way.
		if( IsInRange( vDist, 2.0f ) )	// If it did not get beyond 2 meters, it means it is stuck somewhere.
		{
			if( pMover->GetSpeed( pMover->m_pActMover->m_fSpeed ) > 0 )		// Must not warp while magically immobilized.
			{
				D3DXVECTOR3 vTarget	= pTarget->GetPos();
				pMover->SetPos( vTarget );	// If stuck, warp straight to the target.
				g_xWSUserManager->AddSetPos( pMover, pMover->GetPos() );
			} 
		} 
		m_vOldPos = pMover->GetPos();	// Save the current coordinates.
	}

	D3DXVECTOR3	vTargetTo = pTarget->GetPos() - pMover->GetPos();	

	// If 40 meters away from the last hit position, return to the spawn position.
	// If 40 + 15 OR 45 meters away from the spawn position, return to the spawn position.
	D3DXVECTOR3 v1	= pMover->GetPos() - m_vPosBegin;
	
	FLOAT fRange	= RANGE_MOVE;
	if( pMover->IsFlyingNPC() )
		fRange	*= 3.0F;
	
	if( IsInRange( v1, RANGE_RETURN_TO_BEGIN + fRange ) == FALSE && !CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) )
	{
		DoReturnToBegin();
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	if( m_vPosDamage == D3DXVECTOR3( 0, 0, 0 ) )	// Right after searching for enemies as aggressive monster
		m_vPosDamage	= pMover->GetPos();

	D3DXVECTOR3 v2	= pMover->GetPos() - m_vPosDamage;
	if( IsInRange( v2, RANGE_RETURN_TO_BEGIN ) == FALSE	&& !CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() )	)
	{
		DoReturnToBegin();
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	else if( pTarget->GetType() == OT_MOVER && ((CMover *)pTarget)->IsMode( TRANSPARENT_MODE ) )		// If the target being chased becomes invisible 
	{
		if( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) )
		{
			CMover* pNewTarget = ScanTargetAndSetTarget( 160/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
			if( pNewTarget	)
			{
				SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
				return TRUE;
			}
		}

		if( dwAIState == STATE_STAND )
			DoReturnToBegin();	// SetTarget( NULL_ID, 0 )// Give up the target.
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	else
	{
		m_bRangeAttack = SelectAttackType( pTarget );		// Select attack method according to AI.

		if( m_bRangeAttack )	// Decided on ranged attack.
		{
			int nTargetJob = pTarget->GetJob();
			if( nTargetJob < 0 )	nTargetJob = 0;		// Must check because it is initialized to -1 by default.
			if( nTargetJob >= MAX_JOB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Range violation %d" ), nTargetJob );
				nTargetJob = 0;
			}

			FLOAT	fRange = (FLOAT)(pProp->m_bRangeAttack[ nTargetJob ] & 0x7F);		// Range
			BOOL	bKeepRange = (pProp->m_bRangeAttack[ nTargetJob ] & 0x80) ? TRUE : FALSE;	// Is the top 1 bit on?
			FLOAT	fDist = D3DXVec3Length( &vTargetTo );		// Distance to the enemy.
			if( bKeepRange )
			{
				if( fabs(fDist - fRange) < 1.0f )	// If the difference between enemy distance and range is within 1 meter, no need to move further.
				{
					if( pMover->IsEmptyDest() == FALSE )	// Moving.
						MoveToDst( pMover->GetPos() );		// Move to current position - same command as stop on the server. On the client, move to the server's position.
				} else
				{
					// Keep the distance of fRange ...
					if( fDist < fRange )	
					{
						FLOAT fAngle = GetDegreeX( pMover->GetPos(), pTarget->GetPos() );	// Swapping the dest, src parameter positions gives the opposite direction.
						D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, 10 );
						MoveToDst( vDst );		// Run in the opposite direction to widen the distance.
					} else
						MoveToDst( pTarget->GetId() );	// Distance to target is farther than range, so close in.
				}
			} else
			// not keepRange
			{
				if( fDist < fRange )		// If within range, stay in place.
				{
					if( pMover->IsEmptyDest() == FALSE )	// Moving.
						MoveToDst( pMover->GetPos() );		// Move to current position - same command as stop on the server. On the client, move to the server's position.
				} else
					MoveToDst( pTarget->GetId() );	// If outside range, approach the target.
			}
		} else
		// Melee
		{
			MoveToDst( pTarget->GetId() );		// Melee always approaches the target.
		}

		if( pProp->m_nSummProb )			// Is there a Summon AI?
			SubSummonProcess( pTarget );	// Try summoning
		
		// Attack chance.
		if( TIMEGETTIME > m_tmAttackDelay )
		{
			if( SubAttackChance( msg, pTarget ) == FALSE )
				return FALSE;
		}
	}
	return TRUE;
}

BOOL CAIAggroNormal::MoveProcessRagePatrol( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	
	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;
	
	CMover* pTarget = ScanTargetAndSetTarget( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) ? 160 : 15, 
		pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao ); 

	DWORD dwAIState = pMover->m_dwAIInterfaceState;

	if( IsValidObj( pTarget ) == FALSE )
	{
		GetAggroMng()->RemoveMover( /**GetMover(),*/ m_dwIdTarget );

		DoReturnToBegin();	// SetTarget( NULL_ID, 0 );
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	
	if( ((CMover*)pTarget)->IsDie() )	// The opponent died.
	{
		DoReturnToBegin();	// SetTarget( NULL_ID, 0 );
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}

	if( pMover->IsFlyingNPC() == FALSE && ((CMover*)pTarget)->m_pActMover->IsFly() )	// If this is not flying type and the opponent is flying
	{
		DoReturnToBegin();
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}

	if( TIMEGETTIME > m_tmAttack )	// Has it been 20 seconds since last able to attack?
	{
		m_tmAttack = TIMEGETTIME + s_tmAttack;		// Reset timer
		// Calculate distance between the coordinates 5 seconds ago and now.
		D3DXVECTOR3 vDist = pMover->GetPos() - m_vOldPos;
		vDist.y = 0;					// The distance can be huge if it moved slightly sideways but jumped up a mountain. That is why it was done this way.
		if( IsInRange( vDist, 2.0f ) )	// If it did not get beyond 2 meters, it means it is stuck somewhere.
		{
			if( pMover->GetSpeed( pMover->m_pActMover->m_fSpeed ) > 0 )		// Must not warp while magically immobilized.
			{
				D3DXVECTOR3 vTarget = pTarget->GetPos();
				pMover->SetPos( vTarget );		// If stuck, warp straight to the target.
				g_xWSUserManager->AddSetPos( pMover, pMover->GetPos() );
			} 
		} 
		else
		{
			m_tmReturnToBegin = TIMEGETTIME;			// When returning again, start measuring time. For x seconds, keep going without counterattacking even when hit.
			DoReturnToBegin();
			SendAIMsg( AIMSG_SETSTATE, dwAIState );
			return TRUE;
		}
		m_vOldPos = pMover->GetPos();	// Save the current coordinates.
	}

	D3DXVECTOR3	vTargetTo = pTarget->GetPos() - pMover->GetPos();	
	// If the opponent is somewhere unattackable, give up the attack and go back.
	if( IsInRange( vTargetTo, RANGE_CANCEL ) == FALSE )
	{
		DoReturnToBegin();	// SetTarget( NULL_ID, 0 );	// Give up the target.
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	else if( pTarget->GetType() == OT_MOVER && ((CMover *)pTarget)->IsMode( TRANSPARENT_MODE ) )		// If the target being chased becomes invisible 
	{
		if( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) )
		{
			GetAggroMng()->RemoveMover( /**GetMover(),*/ pTarget->GetId() );
			CMover * pNewTarget = ScanTargetAndSetTarget( 160/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
			if( pNewTarget	)
			{
				SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
				return TRUE;
			}
		}

		DoReturnToBegin();	// SetTarget( NULL_ID, 0 );	// Give up the target.
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		return TRUE;
	}
	else
	{
		m_bRangeAttack = SelectAttackType( pTarget );		// Select attack method according to AI.

		if( m_bRangeAttack )	// Decided on ranged attack.
		{
			int nTargetJob = pTarget->GetJob();
			if( nTargetJob < 0 )	nTargetJob = 0;		// Must check because it is initialized to -1 by default.
			if( nTargetJob >= MAX_JOB )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "Range violation %d" ), nTargetJob );
				nTargetJob = 0;
			}

			FLOAT	fRange = (FLOAT)(pProp->m_bRangeAttack[ nTargetJob ] & 0x7F);		// Range
			BOOL	bKeepRange = (pProp->m_bRangeAttack[ nTargetJob ] & 0x80) ? TRUE : FALSE;	// Is the top 1 bit on?
			FLOAT	fDist = D3DXVec3Length( &vTargetTo );		// Distance to the enemy.
			if( bKeepRange )
			{
				if( fabs(fDist - fRange) < 1.0f )	// If the difference between enemy distance and range is within 1 meter, no need to move further.
				{
					if( pMover->IsEmptyDest() == FALSE )	// Moving.
						MoveToDst( pMover->GetPos() );		// Move to current position - same command as stop on the server. On the client, move to the server's position.
				} else
				{
					// Keep the distance of fRange ...
					if( fDist < fRange )	
					{
						FLOAT fAngle = GetDegreeX( pMover->GetPos(), pTarget->GetPos() );	// Swapping the dest, src parameter positions gives the opposite direction.
						D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, 10 );
						MoveToDst( vDst );		// Run in the opposite direction to widen the distance.
					} else
						MoveToDst( pTarget->GetId() );	// Distance to target is farther than range, so close in.
				}
			} else
			// not keepRange
			{
				if( fDist < fRange )		// If within range, stay in place.
				{
					if( pMover->IsEmptyDest() == FALSE )	// Moving.
						MoveToDst( pMover->GetPos() );		// Move to current position - same command as stop on the server. On the client, move to the server's position.
				} else
					MoveToDst( pTarget->GetId() );	// If outside range, approach the target.
			}
		} else
		// Melee
		{
			MoveToDst( pTarget->GetId() );		// Melee always approaches the target.
		}

		if( pProp->m_nSummProb )			// Is there a Summon AI?
			SubSummonProcess( pTarget );	// Try summoning
		
		// Attack chance.
		if( TIMEGETTIME > m_tmAttackDelay )
		{
			if( SubAttackChance( msg, pTarget ) == FALSE )
				return FALSE;
		}
	}
	return TRUE;
}

BOOL CAIAggroNormal::StateRagePatrol( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
	if( IsInvalidObj(pMover) )	return FALSE;

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		if( msg.dwParam2 != NULL_ID )
		{
			CMover* pTarget	= prj.GetMover( msg.dwParam2 );
			if( IsValidObj( pTarget ) )
				SetTarget( msg.dwParam2, pTarget->m_idparty );
		}
		m_tmAttack = TIMEGETTIME + s_tmAttack;
		m_tmAttackDelay = TIMEGETTIME; // Initialize the attack delay. Otherwise the first attack is delayed.
		SetStop( 0 ); // Setting to 0 ends the stopped state immediately so attacking becomes possible. 
		              // In the stopped state, it must be maintained for a certain time, which may prevent attacking.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )		// Clear the target and return to idle mode.
		SetTarget( NULL_ID, 0 );
		SendAIMsg( AIMSG_SETSTATE, STATE_PATROL );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRagePatrol( msg );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		if( IsMove() && m_bGoTarget == FALSE )
		{
			if( xRandom( 2 ) == 0 )		// 50% chance to hit the attacker.
			{
				// Set the target to the attacker 
				MoveToDst( msg.dwParam1 );
			}
			m_bGoTarget = TRUE;
		}
		MoverProp* pMoverProp = pMover->GetProp();
//		int nHPPercent = pMover->GetHitPointPercent( 100 );
		
		// If current HP percent is lower than the Call HP percent, call allies.
		if( pMoverProp->m_bHelpWho )	// If there is Help AI.
		{
			if( TIMEGETTIME - m_tmHelp > pMoverProp->m_tmUnitHelp )	// The initial m_tmHelp is 0, so help is called.
			{
				if( m_bCallHelper == FALSE )
				{
					CallHelper( pMoverProp );
					g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_HELPER );
					m_tmHelp = TIMEGETTIME;
					if( pMoverProp->m_tmUnitHelp == 0 )		// If 0, call only once and never again.
						m_bCallHelper = TRUE;
				}
			}
		}
		else
			m_bCallHelper = FALSE;

		m_vPosDamage	= pMover->GetPos();

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		{
			CMover * pNewTarget = ScanTargetAndSetTarget( 15/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
			if( pNewTarget	)
			{
				SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
				return TRUE;
			}
			else
			{
				DoReturnToBegin();
				SetTarget( NULL_ID, 0 );
			}
		}
		FLTRACE_LOG( PROGRAM_NAME, _T( "TARGET CLEARED" ) );
		SendAIMsg( AIMSG_SETSTATE, STATE_PATROL );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_BEGINMOVE )
		m_bGoTarget = FALSE; 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )
	return TRUE;
}

BOOL CAIAggroNormal::StateRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();
//	MoverProp *pProp	= pMover->GetProp();
	if( IsInvalidObj(pMover) )	return FALSE;

	DWORD dwAIState = pMover->m_dwAIInterfaceState;

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
		if( msg.dwParam2 != NULL_ID )
		{
			CMover* pTarget	= prj.GetMover( msg.dwParam2 );
			if( IsValidObj( pTarget ) )
				SetTarget( msg.dwParam2, pTarget->m_idparty );
		}
		m_tmAttack = TIMEGETTIME + s_tmAttack;
		m_tmAttackDelay = TIMEGETTIME; // Initialize the attack delay. Otherwise the first attack is delayed.
		SetStop( 0 ); // Setting to 0 ends the stopped state immediately so attacking becomes possible. 
		              // In the stopped state, it must be maintained for a certain time, which may prevent attacking.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )		// Clear the target and return to idle mode.
		CMover * pNewTarget = ScanTargetAndSetTarget( 15/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
		if( pNewTarget )
		{
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
			return TRUE;
		}
		else
		{
			DoReturnToBegin();
			SetTarget( NULL_ID, 0 );
			SendAIMsg( AIMSG_SETSTATE, dwAIState );
		}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRage( msg );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		if( IsMove() && m_bGoTarget == FALSE )
		{
			if( xRandom( 2 ) == 0 )		// 50% chance to hit the attacker.
			{
				// Set the target to the attacker 
				MoveToDst( msg.dwParam1 );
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
			if( TIMEGETTIME - m_tmHelp > pMoverProp->m_tmUnitHelp )	// The initial m_tmHelp is 0, so help is called.
			{
				if( m_bCallHelper == FALSE )
				{
					CallHelper( pMoverProp );
					g_xWSUserManager->AddDlgEmoticon( pMover, DLGEMOT_HELPER );
					m_tmHelp = TIMEGETTIME;
					if( pMoverProp->m_tmUnitHelp == 0 )		// If 0, call only once and never again.
						m_bCallHelper = TRUE;
				}
			}
		}
		else
			m_bCallHelper = FALSE;

		m_vPosDamage	= pMover->GetPos();

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		MoveToRandom( STATE_RAGE );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
//	OnMessage( AIMSG_DSTDAMAGE ) 
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		{
			CMover * pNewTarget = ScanTargetAndSetTarget( 15/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
			if( pNewTarget )
			{
				SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
				return TRUE;
			}
			else
			{
				DoReturnToBegin();
				SetTarget( NULL_ID, 0 );
			}
		}
		SendAIMsg( AIMSG_SETSTATE, dwAIState );


	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_BEGINMOVE )
		m_bGoTarget = FALSE; 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )

	///////////////////////////////////////////////////////////////////////////////////////////////////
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

BOOL CAIAggroNormal::MoveProcessRunaway()
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();

	// Skip movement processing when in damage state or dead 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL))
		return FALSE;

	DWORD dwAIState = pMover->m_dwAIInterfaceState;

	MoverProp *pProp = pMover->GetProp();
	CCtrl * pTarget = ScanTargetAndSetTarget( CInstanceDungeonHelper::GetInstance()->IsInstanceDungeon( pWorld->GetID() ) ? 160 : 15, 
		pProp->m_nScanJob, pProp->m_dwScanQuestId, pProp->m_dwScanItemIdx, pProp->m_nScanChao ); 

	// Is the target invalid?
	if( IsValidObj( pTarget ) == FALSE )
	{
		GetAggroMng()->RemoveMover( /**GetMover(),*/ m_dwIdTarget );
		SetTarget( NULL_ID, 0 );
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
	}
	else
	// Has the stop wait time ended?
	if( IsEndStop()  )
	{
		CMover* pMoverTarget = (CMover*)pTarget;
		DWORD dwAttackRange = pMoverTarget->GetActiveHandItemProp()->dwAttackRange;
		FLOAT fRange = pMoverTarget->GetAttackRange( dwAttackRange ) * 1.7f;

		// If within 20 meters (nearby) of me, run away!
		if( IsInRange( pTarget->GetPos() - pMover->GetPos(), fRange ) == TRUE )
		{
			// Change the angle with a 5 degree width. The larger the width, the more zigzag the movement.
			pMover->AddAngle( (float)( 20 - xRandom( 40 ) ) );
			// After taking the angle, find the coordinates on its extension line.
			FLOAT fAngle = pMover->GetAngle();
			D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, fRange );
			MoveToDst( vDst );
		}
		if( m_bTargetNoMovePos == FALSE )
		{
			// Here, HP is replenished every certain rest time.
			if( ::TIMEGETTIME > pMover->m_dwTickRecovery )	// .
			{
				pMover->m_dwTickRecovery = ::TIMEGETTIME + NEXT_TICK_RECOVERY;
				pMover->IncHitPoint( pMover->GetHPRecovery() );
				// Try a counterattack when health is 80% or more.
				if( pMover->GetHitPointPercent( 100 ) >= 50 )
					SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );
			}
		}
	}
	return TRUE;
}

BOOL CAIAggroNormal::StateRunaway( const AIMSG & msg )
{
	CMover* pMover = GetMover();
//	CWorld* pWorld = GetWorld();

	DWORD dwAIState = pMover->m_dwAIInterfaceState;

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
			m_bFirstRunaway = TRUE; // Is this the first time fleeing?
		}
		else
		{
			SendAIMsg( AIMSG_SETSTATE, dwAIState );
		}
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRunaway();
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 
		if( m_bTargetNoMovePos == TRUE && m_bFirstRunaway == FALSE )
			SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, NULL_ID );

		m_vPosDamage	= pMover->GetPos();

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
		// Start fleeing in the opposite direction of the current one 
		// Change the angle with a 5 degree width. The larger the width, the more zigzag the movement.
		pMover->AddAngle( (float)( 180 + ( 20 - xRandom( 40 ) ) ) );
		// After taking the angle, find the coordinates on its extension line.
		FLOAT fAngle = pMover->GetAngle();
		D3DXVECTOR3 vDst = pMover->GetPos() + VelocityToVec( fAngle, 5 );
		MoveToDst( vDst );
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
	///////////////////////////////////////////////////////////////////////////////////////////////////
//	OnMessage( AIMSG_DSTDAMAGE ) 
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		{
			CMover * pNewTarget = ScanTargetAndSetTarget( 15/*, m_dwIdTarget, m_uParty*/ );	// Scan within a 50 meter range.
			if( pNewTarget )
			{
				SendAIMsg( AIMSG_SETSTATE, STATE_RAGE, pNewTarget->GetId() );
				return TRUE;
			}
			else
			{
				SetTarget( NULL_ID, 0 );
			}
		}
		SendAIMsg( AIMSG_SETSTATE, dwAIState );
		
	OnMessage( AIMSG_ARRIVAL )
		m_bFirstRunaway = FALSE;
		MoverProp* pMoverProp = pMover->GetProp();
		if( pMoverProp->m_dwRunawayDelay )
			SetStop( pMover->GetProp()->m_dwRunawayDelay + xRandom( SEC( 1 ) ) ); // + xRandom is to give a slight variable difference.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )

	return TRUE;
}

void	CAIAggroNormal::SetTarget( OBJID dwIdTarget, u_long uParty )
{
	m_dwIdTarget	= dwIdTarget;

	m_uParty	= uParty;
	if( dwIdTarget == NULL_ID )
		GetMover()->SetSpeedFactor( 1.0F );
}

CMover *	CAIAggroNormal::ScanTargetAndSetTarget( int nRangeMeter, int nJobCond, DWORD dwQuest, DWORD dwItem, int nChao )
{
	CMover * pTarget = CAIAggroInterface::ScanTargetByContidion( nRangeMeter, nJobCond, dwQuest, dwItem, nChao );
	if( pTarget )			
		SetTarget( pTarget->GetId(), pTarget->m_idparty );
	else					
		SetTarget( NULL_ID, 0 );

	return pTarget;
}

#endif