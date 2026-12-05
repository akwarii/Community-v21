#include "StdAfx.h"
#include "ActionMover.h"

#ifdef __CLIENT
#include "../Neuz/DPClient.h"
extern	CDPClient	g_DPlay;
#endif

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "..\AIInterface\AIInterface.h"

#endif	// __WORLDSERVER




//
//	Action Message Process
//	Receives and processes action messages.
//	In charge of handling the moment a certain action occurs.
//	For optimization, do not process again if the state is already set
//	For broom flight
//
int		CActionMover::ProcessActMsgFly(  CMover* pMover, OBJMSG dwMsg, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5 )
{
	PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( m_pMover->m_dwRideItemIdx );

	switch( dwMsg )
	{
	// Peace mode, broom waits in place
	case OBJMSG_STAND:
		{
#ifdef __Y_INTERFACE_VER3
			if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) || (GetMoveState() == OBJSTA_LMOVE) || (GetMoveState() == OBJSTA_RMOVE) )	// Stand in place when moving forward/backward.
#else //__Y_INTERFACE_VER3
			if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) )	// Stand in place when moving forward/backward.
#endif //__Y_INTERFACE_VER3
			{
				ResetState( OBJSTA_MOVE_ALL );
			}
			if( GetMoveState() == OBJSTA_STAND )	return 0;	// Cancel if already idle
			if( IsActAttack() )		return -2;	// Cancel if in attack motion state
			if( IsActTurn() )		return 0;
			if( pItemProp == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %d" ), m_pMover->m_dwRideItemIdx );
			}

			SetMoveState( OBJSTA_STAND );	// Set state

			BOOL ret = FALSE;
			if( pItemProp != NULL )
			{
				ret = pMover->SetMotion( pItemProp->dwUseMotion + MTA_FSTAND1, ANILOOP_LOOP, MOP_FIXED );		// Set animation
			}

			if( ret == TRUE )
			{
				if( pMover->m_pRide )
					pMover->m_pRide->m_fFrameCurrent	= 0;
			}
		}
		break;

	case OBJMSG_STOP:
	case OBJMSG_ASTOP:
#ifdef __Y_INTERFACE_VER3
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) || (GetMoveState() == OBJSTA_LMOVE) || (GetMoveState() == OBJSTA_RMOVE) )	// Stand in place when moving forward/backward.
#else //__Y_INTERFACE_VER3
#ifdef KEYBOARD_SET
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) || (GetMoveState() == OBJSTA_LMOVE) || (GetMoveState() == OBJSTA_RMOVE) )	// Stand in place when moving forward/backward.
#else
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) )	// Stand in place when moving forward/backward.
#endif	// KEYBOARD_SET
#endif //__Y_INTERFACE_VER3
		{
			pMover->ClearDest();				// Clear target coordinates.
			SendActMsg( OBJMSG_ACC_STOP );		// Stop acceleration
			ResetState( OBJSTA_MOVE_ALL );
		}
		break;

		// Move forward!
	case OBJMSG_FORWARD:
		if( GetMoveState() == OBJSTA_FMOVE )	return 0;// Do not process additionally if already in forward state
		SetMoveState( OBJSTA_FMOVE );		//
		if( IsActTurn() )	break;
		if( GetState() & OBJSTA_ATK_ALL )
			return 1;

		if( pItemProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
		}

		else
		{
			pMover->SetMotion( pItemProp->dwUseMotion + MTA_FRUNNING1, ANILOOP_LOOP, MOP_FIXED );	// For now, all are used as idle motion
		}
		break;

	// Turn left/right!
	case OBJMSG_LTURN:
		{
			FLOAT fTurnAngle = (FLOAT) nParam1 / 100.0f;
			if( GetTurnState() == OBJSTA_LTURN && m_fTurnAngle == fTurnAngle )	return 0;

			m_fTurnAngle = fTurnAngle;
			SetTurnState( OBJSTA_LTURN );
			if( GetState() & OBJSTA_ATK_ALL )	return 0;

			if( pItemProp == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
			}

			else if( pItemProp != NULL && fTurnAngle > 1.0f )
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FLTURN1, ANILOOP_LOOP, MOP_FIXED );
			}
		}
		break;

	case OBJMSG_RTURN:
		{
			FLOAT fTurnAngle = (FLOAT) nParam1 / 100.0f;
			if( GetTurnState() == OBJSTA_RTURN && m_fTurnAngle == fTurnAngle )	return 0;
			m_fTurnAngle = fTurnAngle;
			SetTurnState( OBJSTA_RTURN );
			if( GetState() & OBJSTA_ATK_ALL )	return 0;	// No turn motion while attacking.
			if( pItemProp == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
			}
			else if( pItemProp != NULL && fTurnAngle > 1.0f )
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FRTURN1, ANILOOP_LOOP, MOP_FIXED );
			}
		}
		break;
	case OBJMSG_STOP_TURN:
		if( GetTurnState() == 0 )		return 0;		// If there is no turn state already, do not process
		m_fTurnAngle = 0.0f;
		SetTurnState( 0 );		// Stop turning
		if( GetState() & OBJSTA_ATK_ALL )	return 0;
		if( pItemProp == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
		}
		else
		{
			if( GetMoveState() == OBJSTA_FMOVE )
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FRUNNING1, ANILOOP_LOOP, MOP_FIXED );
			}
			else
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FSTAND1, ANILOOP_LOOP, MOP_FIXED );
			}
		}
		break;
	// Raise or lower the nose up and down
	case OBJMSG_LOOKUP:
		if( GetLookState() == OBJSTA_LOOKUP )	return 0;
		SetTurnState( OBJSTA_LOOKUP );
		break;
	case OBJMSG_LOOKDOWN:
		if( GetLookState() == OBJSTA_LOOKDOWN )	return 0;
		SetLookState( OBJSTA_LOOKDOWN );
		break;
	case OBJMSG_STOP_LOOK:
		if( GetLookState() == 0 )		return 0;
		SetLookState( 0 );		// Stop look
		break;

	// Attack
	case OBJMSG_ATK1:	// Attack 1
		{
			if( (GetState() & OBJSTA_ATK_ALL) == OBJSTA_ATK1 )	// Return if already attacking
				return 0;
			m_objidHit	= (OBJID)nParam1;	// Target ID.
			CMover* pHitObj	= prj.GetMover( m_objidHit );
			if( IsInvalidObj( pHitObj ) || pHitObj->IsDie() )	// Cancel if the target is invalid or dead
				return -2;

#ifdef __CLIENT
			if( pMover->IsActiveMover() && pMover->IsRangeObj( pHitObj, 3.0f ) == FALSE )	return 0;	// Swing only when within x meters.
#endif
#ifdef __WORLDSERVER
			if( !g_eLocal.GetState( EVE_STEAL ) )
			{
				if( pMover->IsSteal( pHitObj ) )	// If trying to steal pHitObj, ignore this attack.
					return -2;
			}
#endif

			AddStateFlag( OBJSTAF_COMBAT );	// Switch to combat mode.
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK1 );
			if( pItemProp != NULL )
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FATK1, ANILOOP_1PLAY, MOP_NO_TRANS | MOP_SWDFORCE | MOP_FIXED );		// Set motion on first message input
			}
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
			}
			pHitObj->SetJJim( pMover );
			pMover->RemoveInvisible();

#ifdef __CLIENT
			if( pMover->IsActiveMover() )
				g_DPlay.SendMeleeAttack2( OBJMSG_ATK1, m_objidHit, 0, 0 );
#endif
		}

		break;
	case OBJMSG_ATK_MAGIC1:	// Attack 1
		{
			if( IsAction() )	return 0;
			if( GetState() & OBJSTA_ATK_ALL )	return 0;		// Cancel if already performing an attack motion.
			if( pItemProp == NULL )
				FLERROR_LOG( PROGRAM_NAME, _T( "ItemProp is NULL in ProcessActMsgFly() %u" ), m_pMover->m_dwRideItemIdx );
			CMover* pHitObj		= prj.GetMover( nParam1 );
			if( IsInvalidObj( pHitObj ) )	return -1;

#ifdef __WORLDSERVER
			if( !g_eLocal.GetState( EVE_STEAL ) )
			{
				if( pMover->IsSteal( pHitObj ) )	// If trying to steal pHitObj, ignore this attack.
					return -2;
			}
#endif
			if( IsActDamage() )
				ResetState( OBJSTA_DMG_ALL );
			AddStateFlag( OBJSTAF_COMBAT );	// Switch to combat mode.

			SendActMsg( OBJMSG_STOP_TURN );
			SendActMsg( OBJMSG_STAND );
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_MAGIC1 );
			if( pItemProp != NULL )
			{
				pMover->SetMotion( pItemProp->dwUseMotion + MTA_FATK1, ANILOOP_1PLAY, MOP_NO_TRANS | MOP_SWDFORCE | MOP_FIXED );		//
			}
			pHitObj->SetJJim( pMover );
			pMover->RemoveInvisible();

		}
		break;


	// Jump
	case OBJMSG_JUMP:
		break;
	case OBJMSG_DAMAGE:
		{
			CMover* pAttacker = PreProcessDamage( pMover, (OBJID)nParam2, nParam4, nParam5 );
			if( pAttacker == NULL )
				return 0;

			int nDamage = _ProcessMsgDmg( dwMsg, pAttacker, (DWORD)nParam1, nParam3, nParam4, nParam5 );
			pMover->PostAIMsg( AIMSG_DAMAGE, pAttacker->GetId(), nDamage );	//sun: __METEONYKER_0608
			pAttacker->RemoveInvisible();
			return nDamage;
		}
		break;
	case OBJMSG_DIE:
	#ifdef __WORLDSERVER
		pMover->PostAIMsg( AIMSG_DIE, nParam2 );
	#endif
		SendActMsg( OBJMSG_STAND );	// Stand in place when dying
		ResetState( OBJSTA_TURN_ALL );	// Remove turn when dying.
		SetState( OBJSTA_DMG_ALL, OBJSTA_DEAD );

		m_vDelta.x = m_vDelta.z = 0;		// If dead, clear the delta value.
		{
			CMover *pAttacker = (CMover *)nParam2;
			if( pAttacker )
			{
				if( pMover->IsPlayer() && pAttacker->IsPlayer() )	// The one that died and the one that killed are players, and
				{
					if( pMover->m_nDuel == 1 && pMover->m_idDuelOther == pAttacker->GetId() )	// If the two were dueling
					{
						pMover->m_nDuel		= 0;	// If either one dies, release duel mode
						pAttacker->m_nDuel	= 0;

						FLTRACE_LOG( PROGRAM_NAME, _T( "m_nDuel		= 0		// OBJMSG_DIE	// ProcessActMsgFly" ) );

						pMover->m_idDuelOther = NULL_ID;
						pAttacker->m_idDuelOther = NULL_ID;
					}
				}
			}
		}

		pMover->SetMotion( MTI_DIE1, ANILOOP_CONT );
		if( !pMover->IsPlayer() )
		{
		#ifdef __WORLDSERVER
			m_nDeadCnt	= 60*3;	// 5 sec
		#endif // WorldServer
		}
		break;

	case OBJMSG_ACC_START:
// Flight fuel
		AddStateFlag( OBJSTAF_ACC );
		break;
	case OBJMSG_ACC_STOP:
		RemoveStateFlag( OBJSTAF_ACC );
		break;

	case OBJMSG_MODE_GROUND:
		if( nParam3 == 0 )
		{
			CWorld* pWorld	= pMover->GetWorld();
			if( pWorld )
			{
				int nAttr = pMover->GetWorld()->GetHeightAttribute( pMover->GetPos().x, pMover->GetPos().z );		// Read the attributes of the position to move to.
				if( nAttr == HATTR_NOWALK )		// Cannot get off in a no-walking zone.
					return 0;
			}
		}
		RemoveStateFlag( OBJSTAF_FLY );
		RemoveStateFlag( OBJSTAF_ACC );		// Stop acceleration.
		ClearState();

		pMover->SetAngleX(0);
#ifdef __CLIENT
		if( pMover->IsActiveMover() )	{
			if( g_WndMng.m_pWndWorld )	{
				g_WndMng.m_pWndWorld->SetMouseMode( 0 );		// When flight mode is released, release FPS mode
				g_WndMng.m_pWndWorld->m_fRollAng = 0;
			}
			g_Neuz.m_camera.Lock();
			g_DPlay.SendPlayerBehavior();
		}
#endif
		m_pMover->SetRide( NULL );
		break;
	case OBJMSG_MODE_TURBO_ON:		// Turbo mode state.
		if( GetStateFlag() & OBJSTAF_TURBO )		return 0;		// Already running
		if( pMover->m_tmAccFuel <= 0 )	return 0;				// Cannot turbo without acceleration fuel.
		AddStateFlag( OBJSTAF_TURBO );
		break;
	case OBJMSG_MODE_TURBO_OFF:		// Release turbo mode.
		if( (GetStateFlag() & OBJSTAF_TURBO) == 0 )		return 0;		// Already released
		RemoveStateFlag( OBJSTAF_TURBO );
		break;


	case OBJMSG_TURNMOVE:
	{
		if( IsActAttack() )	return -2;
		if( IsActDamage() )	return -3;
		SendActMsg( OBJMSG_STOP_TURN );
		SendActMsg( OBJMSG_ACC_START );
		pMover->SetAngle( (float)nParam1 );
		pMover->SetAngleX( (float)nParam2 );

		{
			float fAng	= D3DXToRadian( nParam1 );
			float fAngX		= D3DXToRadian( nParam2 );
			float f		= m_fDistance * 0.2f;
			float fDist	= cosf( fAngX ) * f;
			m_vDelta.x		= sinf( fAng ) * fDist;
			m_vDelta.z		= -cosf( fAng ) * fDist;
			m_vDelta.y		= -sinf( fAngX ) * ( f * cosf( fAngX ) );
		}
		break;
	}
	case OBJMSG_TEMP2:	// When only viewing attack motions for debugging.
#ifdef __CLIENT
		if( CMover::GetActiveMover()->IsAuthHigher( AUTH_GAMEMASTER ) )	// When it is a GM account
		{
			CObj *pObj = pMover->GetWorld()->GetObjFocus();
			g_DPlay.SendCorrReq( pObj );
		}
#endif
		break;

	}
	return 1;
}
