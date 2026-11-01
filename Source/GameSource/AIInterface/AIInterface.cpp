#include "stdafx.h"
#include "AIInterface.h"

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "../worldserver/FLMapGrid.h"
#include "../worldserver/LinkMap.h"
#endif	// __CLIENT


BEGIN_AISTATE_MAP( CAIInterface, CAIInterface )
END_AISTATE_MAP()

CAIInterface::CAIInterface()
#if defined __WORLDSERVER && defined __AGGRO16
:m_HasAggro( FALSE )
#endif
{
	m_pStateFunc = NULL;

	m_pObj = NULL;
	m_uParty	= 0;	//sun: 9,	//__AI_0509
}
CAIInterface::CAIInterface( CObj* pObj ) 
#if defined __WORLDSERVER && defined __AGGRO16
:m_HasAggro( FALSE )
#endif
{ 
	m_pObj = pObj;
	m_pStateFunc = NULL;
	m_uParty	= 0;	//sun: 9,	//__AI_0509
}

CAIInterface::~CAIInterface()
{
}



FUNCAISTATE CAIInterface::GetAIStateFunc( DWORD dwState)
{
	const STATEMAP* lpCurrentStateMap = GetStateMap();
	const STATEMAP_ENTRIES* lpEntries = lpCurrentStateMap->lpStateMapEntries;
	// Find the matching message starting from the lower object. 
	while( lpCurrentStateMap->lpBaseStateMap->lpStateMapEntries != lpEntries )
	{
		int i = 0;
		while(  lpEntries[ i ].pStateFunc )
		{
			if( lpEntries[ i ].dwAIStateId == dwState )
			{
				return lpEntries[ i ].pStateFunc;
			}
			i++;
		}
		// Not found! Change the pointer to the parent object.
		lpCurrentStateMap = lpCurrentStateMap->lpBaseStateMap;
		lpEntries = lpCurrentStateMap->lpStateMapEntries;
	}
	return NULL;
}


void CAIInterface::RouteMessage()
{
	AIMSG msg;

	while( !m_MsgQueue.empty() )
	{
		msg	= m_MsgQueue.front();
		m_MsgQueue.pop();
		if( msg.dwMessage == AIMSG_SETSTATE )
		{
			msg.dwMessage	= AIMSG_INIT;
			m_pStateFunc	= GetAIStateFunc( msg.dwParam1 );
		}
		if( m_pStateFunc )
			( this->*( m_pStateFunc ) ) ( msg );
	}
	if( m_pStateFunc )
	{
		msg.dwMessage	= AIMSG_PROCESS;
		msg.dwParam1	= 0;
		msg.dwParam2	= 0;
		( this->*( m_pStateFunc ) ) ( msg );
	}
}

void CAIInterface::SendAIMsg( DWORD dwMessage, DWORD dwParam1, DWORD dwParam2 )
{
	AIMSG msg;
	msg.dwMessage	= dwMessage;
	msg.dwParam1	= dwParam1;
	msg.dwParam2	= dwParam2;
	if( dwMessage == AIMSG_SETSTATE )
	{
		msg.dwMessage	= AIMSG_INIT;
		m_pStateFunc	= GetAIStateFunc( dwParam1 );
	}
	if( m_pStateFunc )
		( this->*( m_pStateFunc ) ) ( msg );
}

void CAIInterface::PostAIMsg( DWORD dwMessage, DWORD dwParam1, DWORD dwParam2 )
{
	//sun: 9,	//__AI_0509
	switch( dwMessage )
	{
	case AIMSG_ARRIVAL:
		{
			AIMSG msg;
			msg.dwMessage	= dwMessage;
			msg.dwParam1	= dwParam1;
			msg.dwParam2	= dwParam2;
			m_MsgQueue.push( msg );
			break;
		}
	default:	SendAIMsg( dwMessage, dwParam1, dwParam2 );	break;
	}
}


//sun: 9,	//__AI_0509
CMover* CAIInterface::ScanTargetNext( CObj* pObjCenter, int nRange, OBJID dwIdTarget, u_long uParty )
{
	// When the target is gone, search for party members nearby satisfying the attack condition.
	// Ignore if the previous target had no party, or is a guard
	if( uParty == 0 || nRange <= 0 || GetMover()->GetProp()->dwClass == RANK_GUARD )
		return NULL;

	FLTRACE_LOG( PROGRAM_NAME, _T( "ScanTargetNext" ) );
	CObj* pObj;
	D3DXVECTOR3 vPos	= pObjCenter->GetPos();
	D3DXVECTOR3 vDist;
	CMover *pTarget	= NULL;

	BOOL bFlyMob	= GetMover()->IsFlyingNPC();
	float fRadius	= (float)( nRange * nRange );

	FOR_LINKMAP( pObjCenter->GetWorld(), vPos, pObj, nRange, CObj::linkPlayer, GetMover()->GetLayer() )
	{
		pTarget	= (CMover *)pObj;
		if( pTarget->IsLive() && pTarget->GetId() != dwIdTarget ) 
		{
			if( bFlyMob == pTarget->IsFly() || bFlyMob == FALSE  )
			{
				vDist	= pTarget->GetPos() - vPos;				
				if( D3DXVec3LengthSq( &vDist ) < fRadius && pTarget->m_idparty == uParty )
				{
					if( pTarget->IsMode( TRANSPARENT_MODE ) == FALSE )
						if( pTarget->HasBuffByIk3( IK3_TEXT_DISGUISE ) == FALSE )
							return pTarget;
				}
			}
		}
	}
	END_LINKMAP
		return NULL;
}


// Among those entering within nRangeMeter radius around pObjCenter, pick the first one caught/
// nJobCond : monitor only that job. No job check.
CMover* CAIInterface::ScanTarget( CObj* pObjCenter, int nRangeMeter, int nJobCond, DWORD dwQuest, DWORD dwItem, int nChao )
{
	CObj* pObj;
	D3DXVECTOR3 vPos = pObjCenter->GetPos();
	D3DXVECTOR3 vDist;
	CMover *pTarget = NULL;
	int nAble = 0;
	BOOL bCondScan = FALSE;
	if( nJobCond || dwQuest || dwItem || nChao )
		bCondScan = TRUE;

	BOOL bGuard = ( GetMover()->GetProp()->dwClass == RANK_GUARD );
	BOOL bFlyMob = GetMover()->IsFlyingNPC();

	float fRadius = (float)( nRangeMeter * nRangeMeter );	// Distance 

	FOR_LINKMAP( pObjCenter->GetWorld(), vPos, pObj, nRangeMeter, CObj::linkPlayer, GetMover()->GetLayer() )
	{
		FLASSERT( pObj->GetType() == OT_MOVER && ((CMover *)pObj)->IsPlayer() );
		pTarget = (CMover *)pObj;

		// If it is not a condition scan, always possible.
		nAble = 0;
		// If it is a condition scan, only those matching the prop are possible.
		if( bCondScan == TRUE && pTarget->IsLive() ) 
		{
			// 1. Check job condition    
			if( nJobCond == 0 )
				nAble++;
			else if( nJobCond == JOB_ALL || pTarget->GetJob() == nJobCond )		// JOB_ALL : all jobs
				nAble++;
			// 2. Check item condition  
			if( dwItem == 0 )
				nAble++;
			else if( pTarget->GetItemNum( dwItem ) != 0 )	
				nAble++;
			// 3. Check quest condition 
			if( dwQuest == 0 )
				nAble++;
			else if( pTarget->GetQuest( dwQuest ) != NULL )
				nAble++;	
			//4. Check chaotic (PK) condition  
			if( nChao == 0 )
				nAble++;
			else
			{
				// 100 = chaotic user, 101 = non-chaotic
				if( nChao == 100 )
				{
					//sun: 8, // __S8_PK
					if( pTarget->IsChaotic() )
						//!					if( pTarget->IsGuardReactionChao() )
						nAble++;
				}
				else if( nChao == 101 )
				{
					//sun: 8, // __S8_PK
					if( !pTarget->IsChaotic() )
						//!					if( pTarget->IsGuardReactionNormal() )
						nAble++;
				}
			}
		}
		if( nAble == 4 )
		{
			// Guards always attack			
			// Flying mobs attack only flying players, ground mobs attack only ground players - 1. true true  2. false false

			if( bGuard || bFlyMob == pTarget->IsFly() )		
			{
				vDist = pTarget->GetPos() - vPos;				
				if( D3DXVec3LengthSq( &vDist ) < fRadius )	// If the distance between two objects is within range 
				{
					if( pTarget->IsMode( TRANSPARENT_MODE ) == FALSE )
					{
						if( pTarget->HasBuffByIk3( IK3_TEXT_DISGUISE ) == FALSE )
						{
							if( pTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) == FALSE )				//@ This is hard coding... is something needed to indicate stealth status?
								return pTarget;
						}
					}
				}
			}
		}
	}
	END_LINKMAP
		return NULL;
}

// Pick the strongest (by level) within the radius.
CMover* CAIInterface::ScanTargetStrong( CObj* pObjCenter, FLOAT fRangeMeter  )
{
	CObj *pObj;
	CObj *pObjMax = NULL;	// Pointer to the strongest.
	D3DXVECTOR3 vPos = pObjCenter->GetPos();
	D3DXVECTOR3 vDist;

	// Diameter 
	FLOAT fRadius = fRangeMeter * fRangeMeter;

	FOR_LINKMAP( pObjCenter->GetWorld(), vPos, pObj, (int)( fRangeMeter / MPU ), CObj::linkPlayer, GetMover()->GetLayer() )
	{
		vDist = pObj->GetPos() - vPos;	// Vector between the two coordinates
		float fDistSq = D3DXVec3LengthSq( &vDist );		// Distance Sq between the two objects
		if( fDistSq < fRadius )	
		{
			if(  !( ((CMover*)pObj)->IsMode( TRANSPARENT_MODE ) ) )
			{
				if( pObjMax )
				{
					if( ((CMover *)pObj)->GetLevel() > ((CMover *)pObjMax)->GetLevel() )		// Found a stronger one.
						pObjMax = pObj;
				} else
					pObjMax = pObj;

			}
		}
	}
	END_LINKMAP

		return (CMover *)pObjMax;
}

// Find and kill the overhealing assist within the radius.
CMover* CAIInterface::ScanTargetOverHealer( CObj* pObjCenter, FLOAT fRangeMeter  )
{
#ifndef __CLIENT
	CObj *pObj;
	D3DXVECTOR3 vPos = pObjCenter->GetPos();
	D3DXVECTOR3 vDist;

	// Diameter 
	FLOAT fRadius = fRangeMeter * fRangeMeter;

	FOR_LINKMAP( pObjCenter->GetWorld(), vPos, pObj, (int)( fRangeMeter / MPU ), CObj::linkPlayer, GetMover()->GetLayer() )
	{
		vDist = pObj->GetPos() - vPos;	// Vector between the two coordinates
		float fDistSq = D3DXVec3LengthSq( &vDist );		// Distance Sq between the two objects
		if( fDistSq < fRadius )	
		{
			if(  !( ((CMover*)pObj)->IsMode( TRANSPARENT_MODE ) ) )
			{
				CMover *pMover = (CMover *)pObj;

				if( pMover->IsPlayer() )
					if( ((FLWSUser *)pMover)->m_nOverHeal > 0 )		// Found the overhealer.
						return pMover;
			}
		}
	}
	END_LINKMAP
#endif	// __CLIENT
		return NULL;
}

//--------------------------------------------------------------------------------------------------------------------------------------//

#if defined __WORLDSERVER && defined __AGGRO16

CAIAggroInterface::CAIAggroInterface( CObj * pMover, const DWORD dwAggroID ) 
: CAIInterface( pMover )
, m_pAggro( new FLAggro( dwAggroID ) )
{
	Init();
	m_HasAggro = TRUE;
}

CAIAggroInterface::~CAIAggroInterface()
{
	delete m_pAggro;
}

FLAggro * CAIAggroInterface::GetAggroMng()
{
	return m_pAggro;//.get();		//&m_AggroMng;
}

void CAIAggroInterface::Init()
{
	GetAggroMng()->Clear();
	//m_AggroMng.Clear();
}


CMover * CAIAggroInterface::ScanTargetByContidion( const int nRangeMeter, const int nJobCond, DWORD dwQuest, const DWORD dwItem, const int nChao )
{
	// Aggro Max
	CMover * pTarget	= NULL;

	OBJID aggroOBJID;
	if( GetAggroMng() != NULL && GetAggroMng()->GetMaxAggro( aggroOBJID ) == TRUE )
	{
		CMover * pAggroTarget	= prj.GetMover( aggroOBJID );
		//if( IsValidObj( static_cast< CObj * >( static_cast< CCtrl * >( pAggroTarget ) ) ) == FALSE ||
		//if( IsValidObj( ( CObj * )pAggroTarget ) == FALSE ||
		if( IsValidObj( (CObj*)pAggroTarget ) == FALSE ||
			pAggroTarget->GetWorld()->GetID() != GetWorld()->GetID() ||
			pAggroTarget->IsDie() == TRUE ||
			pAggroTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) == TRUE )
		{
			GetAggroMng()->RemoveMover( /**GetMover(),*/ aggroOBJID );
		}
		else
		{
			pTarget				= pAggroTarget;
			return pTarget;
		}
	}

	const int jobCond			= GetMover()->m_bActiveAttack ? JOB_ALL : nJobCond;

	pTarget = CAIInterface::ScanTarget( GetMover(), nRangeMeter, jobCond, dwQuest, dwItem, nChao );
	if( pTarget != NULL )
	{
		GetAggroMng()->SumFirstTargetAggro( *GetMover(), pTarget->GetId() );
	}
	else
	{
		Init();
	}

	return pTarget;
}

void CAIAggroInterface::SendAIMsg( DWORD dwMessage, DWORD dwParam1 /*= 0*/, DWORD dwParam2 /*= 0 */ )
{
	///Handles aggro-related behavior. Unrelated to STATE_.
	if( GetAggroMng() != NULL )
	{
		switch( dwMessage )
		{
		case AIMSG_INIT_TARGETCLEAR:		
		case AIMSG_DSTDIE:	
			{
				const OBJID objid = ( OBJID )dwParam1;
				GetAggroMng()->RemoveMover( /**GetMover(),*/ objid );
				if( GetAggroMng()->Size() == 0 )
				{
					Init();		
				}
			}
			break;
		case AIMSG_DSTDAMAGE:
			{
				__noop;
			}
			break;

		case AIMSG_DAMAGE:
			{
				const OBJID objid = ( OBJID )dwParam1;
				//const int nDamage		= ( dwParam2 == 0 ); ? 1 : ( int )dwParam2;
				const int nDamage		= dwParam2;
				if( nDamage <= 0 )
					break;

				if( GetAggroMng()->SumFirstAttackerAggro( *GetMover(), objid ) == FALSE )
					GetAggroMng()->SumAttackAggro( *GetMover(), objid, nDamage );
			}
			break;
		case AIMSG_INIT:
			//case AIMSG_INIT_TARGETCLEAR:
		case AIMSG_TIMEOUT:
		case AIMSG_DIE:	
		case AIMSG_EXIT:
			{
				Init();
			}
			break;
		default:
			int i = 0;		//for breakpoint
			UNREFERENCED_PARAMETER( i );
			__noop;
			break;
		}
	}

	CAIInterface::SendAIMsg( dwMessage, dwParam1, dwParam2 );
}

#endif