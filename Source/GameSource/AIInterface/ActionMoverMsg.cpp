#include "stdafx.h"
#include "ActionMover.h"
#include "ErrorCode.h"
#include "party.h"

#ifdef __CLIENT
	#include "../Neuz/DPClient.h"
#endif
#ifdef	__WORLDSERVER
	#include "../WorldServer/user.h"
	#include "..\AIInterface\AIInterface.h"
	#include "../AIInterface/FLFSM.h"
#endif	

#include "CreateMonster.h"		//sun: 12, // __NEW_ITEMCREATEMON_SERVER

extern	CPartyMng	g_PartyMng;

#ifdef __CLIENT
	extern	CDPClient	g_DPlay;
#endif 

//
//	Action Message Process
//	Receives and processes action messages.
//	In charge of handling the moment a certain action occurs.
//	For optimization, do not process again if the state is already set
//
int		CActionMover::ProcessActMsg( CMover* pMover,  OBJMSG dwMsg, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5 )
{
	CModelObject* pModel = (CModelObject*)pMover->m_pModel;
#ifdef KEYBOARD_SET
	float fDirectT = 0.0f;
	if ( dwMsg == OBJMSG_LFORWARD2 || dwMsg == OBJMSG_RFORWARD2 )	fDirectT = -45.0f;
	else if ( dwMsg == OBJMSG_LBACKWARD || dwMsg == OBJMSG_RBACKWARD )	fDirectT = 45.0f;
#endif	// KEYBOARD_SET

	switch( dwMsg )
	{
	// Peace mode, stand in place!
	case OBJMSG_STAND:
#ifdef __Y_INTERFACE_VER3
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) || (GetMoveState() == OBJSTA_LMOVE) || (GetMoveState() == OBJSTA_RMOVE) )	// Stand in place when moving forward/backward.
#else //__Y_INTERFACE_VER3
#ifdef KEYBOARD_SET
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) || (GetMoveState() == OBJSTA_LMOVE) || (GetMoveState() == OBJSTA_RMOVE) )	// Stand in place when moving forward/backward.
#else
		if( (GetMoveState() == OBJSTA_FMOVE) || (GetMoveState() == OBJSTA_BMOVE) )	// Stand in place when moving forward/backward.
#endif
#endif //__Y_INTERFACE_VER3
		{
			ResetState( OBJSTA_MOVE_ALL );
			m_vDelta.x = m_vDelta.z = 0;
			if( pMover->IsFlyingNPC() )
			{
				m_vDelta.y = 0;
				pMover->SetAngleX(0);
			}
		}

		if( GetMoveState() == OBJSTA_STAND )	
			return 0;
		if( GetMoveState() == OBJSTA_PICKUP )	
			return 0;
		if( IsActJump() )		
			return -1;
		if( IsActAttack() )		
			return -2;
		if( IsActDamage() )		
			return -3;
		if( IsDie() )			
			return -4;
		if( IsAction() )		
			return 0;
//#ifdef __CLIENT
		// Code that attempted to attach wings to the cape		2016.07.11
//		if ( pMover->m_pCloakWing )
//				pMover->m_pCloakWing->m_fFrameCurrent	= 0;
//#endif
		SetMoveState( OBJSTA_STAND );
		pMover->SetMotion( MTI_STAND );
		RemoveStateFlag( OBJSTAF_ETC );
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
			ResetState( OBJSTA_MOVE_ALL );		
			m_vDelta.x = m_vDelta.z = 0;
			if( pMover->IsFlyingNPC() )
			{
				m_vDelta.y = 0;
				pMover->SetAngleX(0);
			}
		}

	//	pMover->ClearDest();
		return 0;	// Done this way in ControlGround to match the return value, since it calls STOP when there is no key input.
		break;

	case OBJMSG_SITDOWN:
		if( GetStateFlag() & OBJSTAF_SIT )	return 0;		// Return if already in sitting mode - check directly with state, not with a flag.

		if( nParam3 == 0 )
		{
			if( IsActJump() )	return 0;
			if( IsActAttack() )	return 0;
			if( IsActDamage() )	return 0;
			if( IsAction() )	return 0;
#ifdef __CLIENT
			if( pMover->IsActiveMover() && (pMover->m_dwReqFlag & REQ_USESKILL) )	return 0;		// Must not act until the useskill response comes from the server.
#endif	// __CLIENT
		}

		AddStateFlag( OBJSTAF_SIT );
		SendActMsg( OBJMSG_STOP );
		pMover->SetMotion( MTI_SIT, ANILOOP_CONT );		// Start sit motion
		SetMoveState( OBJSTA_SIT );
		break;

	case OBJMSG_STANDUP:
		if( (GetStateFlag() & OBJSTAF_SIT) == 0 )	return 0;	

		if( nParam3 == 0 )
		{
			if( IsActJump() )	return 0;
			if( IsActAttack() )	return 0;
			if( IsActDamage() )	return 0;
			if( IsAction() )	return 0;
#ifdef __CLIENT
			if( pMover->IsActiveMover() && (pMover->m_dwReqFlag & REQ_USESKILL) )	return 0;		// Must not act until the useskill response comes from the server.
#endif	// __CLIENT
		}

		SetMoveState( OBJSTA_SIT );
		AddStateFlag( OBJSTAF_SIT );
		pMover->SetMotion( MTI_GETUP, ANILOOP_CONT );
		break;

	case OBJMSG_PICKUP:
		if( IsSit() )		return 0;
		if( IsAction() )	return 0;
		if( IsActJump() )	return 0;
		if( IsActAttack() )	return 0;
		if( IsActDamage() )	return 0;
#ifdef __CLIENT
		if( pMover->IsActiveMover() )
		{
			if( pMover->m_dwReqFlag & REQ_USESKILL )	return 0;		// Must not act until the useskill response comes from the server.
			if( pMover->m_dwReqFlag & REQ_MOTION )		return 0;	// Actions prohibited until the motion response comes from the server.
		}
#endif	// __CLIENT
		if( GetMoveState() == OBJSTA_PICKUP )	return 0;	// Do not execute additionally if already picking up.

		SetMoveState( OBJSTA_PICKUP );
		pMover->SetMotion( MTI_PICKUP, ANILOOP_1PLAY, MOP_FIXED );
		break;

	case OBJMSG_COLLECT:
		//if( IsSit() )		return 0;
		//if( IsAction() )	return 0;
		//if( IsActJump() )	return 0;
		//if( IsActAttack() )	return 0;
		//if( IsActDamage() )	return 0;
		//SetState( OBJSTA_ACTION_ALL, OBJSTA_COLLECT );
		//pMover->SetMotion( MTI_COLLECT, ANILOOP_LOOP, MOP_FIXED );
		//pMover->RemoveInvisible();
		
		// (Gathering)
		ClearState();
		ResetState( OBJSTA_ACTION_ALL );
		SetState( OBJSTA_ACTION_ALL, OBJSTA_COLLECT );
		pMover->m_dwFlag |= MVRF_NOACTION;
		pMover->SetMotion( MTI_COLLECT, ANILOOP_LOOP, MOP_FIXED );
		pMover->RemoveInvisible();
		break;

	case OBJMSG_STUN:
		SetState( OBJSTA_ACTION_ALL, OBJSTA_STUN );		// Stun can be applied in any state, so always set the state.
		pMover->m_dwFlag |= MVRF_NOACTION;				// Switch to action-prohibited state.
		pMover->m_wStunCnt = (short)nParam1;			// How long it stays in the stun state.

		if( GetState() == OBJSTA_STAND )
		{
			pMover->SetMotion( MTI_GROGGY, ANILOOP_LOOP, MOP_FIXED );		// If in a standing state doing nothing, play the stun motion.
		}
		break;

	case OBJMSG_FALL:
		if( IsActJump() )	return 0;

		// If invincible, return here.
		if( pMover->m_dwMode & MATCHLESS_MODE )		
			return 0;
		
		pMover->m_dwFlag |= MVRF_NOACTION;				// Switch to action-prohibited state.
		if( GetState() != OBJSTA_DMG_FLY )
		{
			SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_FLY );
			pMover->SetMotion( MTI_DMGFLY, ANILOOP_LOOP, MOP_FIXED );
		}
		break;

	// Move forward!
	case OBJMSG_TURNMOVE:
//		if( GetMoveState() == OBJSTA_FMOVE && (int)pMover->GetAngle() == nParam1 )	return 0;	// If in forward state and the angle is the same, invalidate the message 
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.

		//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT )	return 0;

		if( GetState() & OBJSTA_DMG_FLY_ALL )	// Cancel if in flying motion
			return 0;
		
		if( IsActAttack() )		return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;

		pMover->SetAngle( (float)nParam1 );
		if( pMover->IsFlyingNPC() )
			pMover->SetAngleX( (float)nParam2 );

		SendActMsg( OBJMSG_STOP_TURN );
		SendActMsg( OBJMSG_FORWARD );
		break;

	case OBJMSG_TURNMOVE2:
		if( GetMoveState() == OBJSTA_FMOVE && (int)pMover->GetAngle() == nParam1 )	return 0;	// If in forward state and the angle is the same, invalidate the message
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

		if( IsAction() )	return 0;

		if( GetState() & OBJSTA_DMG_FLY_ALL )	// Cancel if in flying motion
			return 0;

		if( IsActJump() )		return -1;	// If jumping or attacking, invalidate the message
		if( IsActAttack() )		return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;

		pMover->SetAngle( (float)nParam1 );
		if( pMover->IsFlyingNPC() )
			pMover->SetAngleX( (float)nParam2 );

		SendActMsg( OBJMSG_STOP_TURN );
		SendActMsg( OBJMSG_BACKWARD );
		break;

//#ifdef __Y_INTERFACE_VER3		//05
#ifdef	KEYBOARD_SET
	case OBJMSG_LFORWARD2:
	case OBJMSG_LBACKWARD:
	case OBJMSG_LFORWARD:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		//if( GetMoveState() == OBJSTA_LMOVE )	return 0;	// Do not process additionally if already in forward state
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

#ifdef __CLIENT
		{	// Keyboard movement change
		FLOAT fT = -g_Neuz.m_camera.m_fRotx;
		fT += ( 90.0f + fDirectT );
		if( fT > 360.0f )
			fT -= 360.0f;
		pMover->SetAngle(fT);
		}
#endif

		SetMoveState( OBJSTA_LMOVE );
		if( IsStateFlag( OBJSTAF_WALK ) )	// Walking mode
		{
			pMover->SetMotion( MTI_WALK );		// Walk in combat mode
		} 
		else
		{
			if( pMover->SetMotion( MTI_RUN ) )
				pModel->SetMotionBlending( TRUE );
		}
		break;
	case OBJMSG_RFORWARD2:
	case OBJMSG_RBACKWARD:
	case OBJMSG_RFORWARD:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		//if( GetMoveState() == OBJSTA_RMOVE )	return 0;	// Do not process additionally if already in forward state
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
#ifdef __CLIENT
		{	// Keyboard movement change
		FLOAT fT = -g_Neuz.m_camera.m_fRotx;
		fT -= ( 90.0f + fDirectT );
		if( fT < 0.0f )
			fT += 360.0f;
		pMover->SetAngle(fT);
		}
#endif
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

		SetMoveState( OBJSTA_RMOVE );
		if( IsStateFlag( OBJSTAF_WALK ) )	// Walking mode
		{
			pMover->SetMotion( MTI_WALK );		// Walk in combat mode
		} 
		else
		{
			if( pMover->SetMotion( MTI_RUN ) )
				pModel->SetMotionBlending( TRUE );
		}
		break;
#endif
//#endif //__Y_INTERFACE_VER3			//05
//	case OBJMSG_KFORWARD:
	case OBJMSG_FORWARD:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( dwMsg == OBJMSG_FORWARD && GetMoveState() == OBJSTA_FMOVE )				return 0;	// Do not process additionally if already in forward state
		
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

#ifdef __CLIENT
#ifdef	KEYBOARD_SET
		if ( !g_pPlayer->IsMode( OLD_KEYBOARD_MODE ) )
		{
			FLOAT fT = -g_Neuz.m_camera.m_fRotx;
			pMover->SetAngle(fT); 
		}
#endif
#endif
		SetMoveState( OBJSTA_FMOVE );
		if( IsStateFlag( OBJSTAF_WALK ) )	// Walking mode
		{
			pMover->SetMotion( MTI_WALK );	
		} 
		else
		{
			if( pMover->SetMotion( MTI_RUN ) )
				pModel->SetMotionBlending( TRUE );
		}

		pMover->OnActFMove();
		break;

	case OBJMSG_STOP_RUN:
#ifdef __CLIENT
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( GetMoveState() == OBJSTA_STOP_RUN )	return 0;	// Do not process additionally if already in forward state
		if( IsSit() )		return 0;						// Is it OK to return 0?.
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;	// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

		SetMoveState( OBJSTA_STOP_RUN );
#endif
		break;
	
	// Move backward!
	case OBJMSG_BACKWARD:
		if( IsActJump() )	return -1;	// if jump, x
		if( IsActAttack() )	return -2;	// Canceled if in attack motion.
		if( IsActDamage() )	return -3;

#ifdef __CLIENT
#ifdef	KEYBOARD_SET
		if ( !g_pPlayer->IsMode( OLD_KEYBOARD_MODE ) )
		{	// Keyboard movement change
			FLOAT fT = -g_Neuz.m_camera.m_fRotx;
			fT += 180.0f;
			if( fT > 360.0f )
				fT -= 360.0f;
			pMover->SetAngle(fT);
		}
#endif
#endif

		if( GetMoveState() == OBJSTA_BMOVE )	return 0;
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( IsAction() )	return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

		// Keyboard movement change
#ifdef KEYBOARD_SET		// This is the backing-away motion.
		if ( pMover->IsMode( OLD_KEYBOARD_MODE ) )
		{
			pMover->SetMotion( MTI_WALK );
		}
		else	
		{
			if( IsStateFlag( OBJSTAF_WALK ) )	// Walking mode
			{
				pMover->SetMotion( MTI_WALK );	
			} 
			else
			{
				if( pMover->SetMotion( MTI_RUN ) )
					pModel->SetMotionBlending( TRUE );
			}
		}
#else
		pMover->SetMotion( MTI_WALK );
#endif
		SetMoveState( OBJSTA_BMOVE );

		break;

	// Turn left/right!
	case OBJMSG_LTURN:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( GetTurnState() == OBJSTA_LTURN )	return 0;
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( IsAction() )	return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

		SetTurnState( OBJSTA_LTURN );
		break;

	case OBJMSG_RTURN:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( GetTurnState() == OBJSTA_RTURN )	return 0;
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( IsAction() )	return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT )	return 0;

		SetTurnState( OBJSTA_RTURN );
		break;

	case OBJMSG_STOP_TURN:
		if( GetTurnState() == 0 )		return 0;		// If there is no turn state already, do not process
		SetTurnState( 0 );		// Stop turning
		break;

	// Raise the pitch. Used only for flying mobs.
	case OBJMSG_LOOKUP:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( GetTurnState() == OBJSTA_LOOKUP )	return 0;
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( IsAction() )	return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT )	return 0;

		SetLookState( OBJSTA_LOOKUP );
		break;

	case OBJMSG_LOOKDOWN:
		if( IsActJump() )	return -1;
		if( IsActAttack() )	return -2;
		if( GetDmgState() == OBJSTA_DMG )	// If it is a command during being hit, clear the hit state.
			ResetState( OBJSTA_DMG_ALL );
		else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
			return -3;
		if( GetTurnState() == OBJSTA_LOOKDOWN )	return 0;
		if( IsSit() )		return 0;		// Is it OK to return 0?.
		if( IsAction() )	return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT )	return 0;

		SetLookState( OBJSTA_LOOKDOWN );
		break;

	case OBJMSG_STOP_LOOK:
		if( GetLookState() == 0 )		return 0;
		SetLookState( 0 );		// Stop look
		break;

		// Jump
	case OBJMSG_JUMP:
		if( IsActJump() )		return 0;
		if( IsActAttack() )		return -2;
		if( IsActDamage() )		return -3;
		if( IsSit() )			return 0;		// Is it OK to return 0?.
		if( IsAction() )		return 0;
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
		if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

#ifdef __CLIENT
		if( pMover->IsActiveMover() )
		{
			if( pMover->m_dwReqFlag & REQ_USESKILL )	return 0;	// Must not jump until the useskill response comes from the server.
			if( pMover->m_dwReqFlag & REQ_MOTION )		return 0;	// Jumping prohibited until the motion response comes from the server.
		}
#endif	// __CLIENT

		SendActMsg( OBJMSG_STOP_TURN );
		SetJumpState( OBJSTA_SJUMP1 );
		if( (GetState() & OBJSTA_COLLECT)== 0 ) pMover->SetMotion( MTI_JUMP1, ANILOOP_1PLAY );
		pModel->SetMotionBlending( FALSE );
		break;

	// Wand attack
	case OBJMSG_ATK_MAGIC1:	// Attack 1
		{
			if( IsAction() )	return 0;
			if( IsSit() )		// Release if it was in sitting state
				ResetState( OBJSTA_MOVE_ALL );
			if( GetState() & OBJSTA_ATK_ALL )	return 0;		// Cancel if already performing an attack motion.
			if( pMover->m_dwFlag & MVRF_NOATTACK )	return -1;		// If in attack-prohibited state, just return.
			if( pMover->IsMode( NO_ATTACK_MODE ) ) return -1;

			CMover* pHitObj	= prj.GetMover( nParam1 );
			if( IsInvalidObj( pHitObj ) )	return -1;
			if( pHitObj->IsDie() )	return -1;
#ifdef __WORLDSERVER
			if( !g_eLocal.GetState( EVE_STEAL ) )
			{
				if( pMover->IsSteal( pHitObj ) )	// If trying to steal pHitObj, ignore this attack.
					return -1;
			}
#endif
			if( IsActDamage() )
				ResetState( OBJSTA_DMG_ALL );
			if( IsStateFlag( OBJSTAF_COMBAT ) == FALSE )
				SendActMsg( OBJMSG_MODE_COMBAT );
		
			SendActMsg( OBJMSG_STOP_TURN );
			SendActMsg( OBJMSG_STAND );
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_MAGIC1 );
			pMover->SetMotion( MTI_ATK1, ANILOOP_1PLAY );		// There is no wand motion, so the attack motion is used instead.
			pHitObj->SetJJim( pMover );
			pMover->m_nAtkCnt = 1;		// Start count.
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
		}
		break;

		// Range attack
	case OBJMSG_ATK_RANGE1:	// Attack 1
		{
			if( IsAction() )	return 0;
			if( pMover->m_dwFlag & MVRF_NOATTACK )	return -1;		// If in attack-prohibited state, just return.
			if( pMover->IsMode( NO_ATTACK_MODE ) ) return -1;
			if( IsSit() )		// Release if it was in sitting state
				ResetState( OBJSTA_MOVE_ALL );
			if( GetState() & OBJSTA_ATK_ALL )	return 0;		// Cancel if already performing an attack motion.

			CMover* pHitObj		= prj.GetMover( nParam1 );
			if( IsValidObj( pHitObj ) == FALSE )
				return -1;
			if( pHitObj->IsDie() )
				return -1;

			m_idTarget = (DWORD)nParam1;		// Attack target.

#ifdef __WORLDSERVER
			if( !g_eLocal.GetState( EVE_STEAL ) )
			{
				if( pMover->IsSteal( pHitObj ) )	// If trying to steal pHitObj, ignore this attack.
					return -1;
			}
#endif
			if( GetDmgState() == OBJSTA_DMG )	// If it is an attack command during being hit, clear the hit state.
				ResetState( OBJSTA_DMG_ALL );
			else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
				return -1;
			if( IsStateFlag( OBJSTAF_COMBAT ) == FALSE )
				SendActMsg( OBJMSG_MODE_COMBAT );

			int nUseMotion = nParam2;
//			SendActMsg( OBJMSG_STOP_TURN );
//			SendActMsg( OBJMSG_STAND );
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_RANGE1 );
			pMover->SetMotion( nUseMotion, ANILOOP_1PLAY );		// There is no wand motion, so the attack motion is used instead.
			pHitObj->SetJJim( pMover );			// When an attack starts, mark on the target that I have claimed it.
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
			pMover->m_nAtkCnt = 1;		// Start count.
		}
		break;

		// Attack - return value -2 completely ignores the command received from the client.
	case OBJMSG_ATK1:	// Attack 1
	case OBJMSG_ATK2:	// Attack 2
	case OBJMSG_ATK3:	// Attack 3
	case OBJMSG_ATK4:	// Attack 4
	case OBJMSG_ATK5:	// Attack 4
		{
			if( IsAction() )
				return 0;
			if( pMover->m_dwFlag & MVRF_NOATTACK )
				return -2;		// If in attack-prohibited state, just return.
			if( pMover->IsMode( NO_ATTACK_MODE ) )
				return -2;

#ifdef __CLIENT
			if( pMover->IsActiveMover() )
#endif
			{
				// Default is a right-hand check ( for wands )
				FLItemElem* pItemElem = pMover->GetWeaponItem();
				if( pItemElem && (pItemElem->GetProp()->dwItemKind3 == IK3_WAND || pItemElem->GetProp()->dwItemKind3 == IK3_BOW ) )
#ifdef __ADDWEAPON_CROSSBOW16
					if( pItemElem->GetProp()->dwItemKind3 == IK3_CROSSBOW )
#endif //__ADDWEAPON_CROSSBOW16
					return -2;
			}

			CMover* pHitObj		= prj.GetMover( nParam1 );
			if( IsValidObj( (CObj*)pHitObj ) == FALSE )
				return( -1 );

			m_idTarget = (DWORD)nParam1;		// Attack target.
#ifdef __WORLDSERVER
			if( !g_eLocal.GetState( EVE_STEAL ) )
			{
				if( pMover->IsSteal( pHitObj ) )	// If trying to steal pHitObj, ignore this attack.
					return -2;
			}
#endif
			if( pHitObj->m_pActMover->IsDie() )	
				return( -1 );
			if( GetState() & OBJSTA_ATK_ALL )	
				return( 0 );	// Return if already attacking
			if( IsSit() )		// Release if it was in sitting state
				ResetState( OBJSTA_MOVE_ALL );
			if( GetDmgState() == OBJSTA_DMG )	// If it is an attack command during being hit, clear the hit state.
				ResetState( OBJSTA_DMG_ALL );
			else if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
				return -3;

			if( IsStateFlag( OBJSTAF_COMBAT ) == FALSE )
				SendActMsg( OBJMSG_MODE_COMBAT );

			SendActMsg( OBJMSG_STOP_TURN );	// Stop turning when attacking
			SendActMsg( OBJMSG_STAND );

			DWORD dwOption = MOP_SWDFORCE | MOP_NO_TRANS;
			
//			if( pMover->IsPlayer() )	Monsters should also get the attack speed..
			{
				pMover->m_fAniSpeed = pMover->GetAttackSpeed();
			}
			
			switch( dwMsg )
			{
				case OBJMSG_ATK1:
					SetState( OBJSTA_ATK_ALL, OBJSTA_ATK1 );
					pMover->SetMotion( MTI_ATK1, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
					break;
				case OBJMSG_ATK2:	
					SetState( OBJSTA_ATK_ALL, OBJSTA_ATK2 );
					pMover->SetMotion( MTI_ATK2, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
					break;
				case OBJMSG_ATK3:	
					SetState( OBJSTA_ATK_ALL, OBJSTA_ATK3 );
					pMover->SetMotion( MTI_ATK3, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
					break;
				case OBJMSG_ATK4:	
					SetState( OBJSTA_ATK_ALL, OBJSTA_ATK4 );
					pMover->SetMotion( MTI_ATK4, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
					break;
				case OBJMSG_ATK5:	
					SetState( OBJSTA_ATK_ALL, OBJSTA_ATK5 );
					pMover->SetMotion( MTI_ATK5, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
					break;
			}

			pMover->SetAngle( GetDegree( pHitObj->GetPos(), m_pMover->GetPos() ) );
			pHitObj->SetJJim( pMover );

			pMover->m_nAtkCnt = 1;		// Start count.
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
			m_objidHit	= (OBJID)nParam1;	// Target ID.
			return 1;
		}
		break;

	// Special attacks of monsters.
	case OBJMSG_SP_ATK1:
	case OBJMSG_SP_ATK2:
		{
			CMover* pHitObj		= prj.GetMover( nParam1 );
			//nParam2;		// Weapon used for the special attack. Usually a monster, so a virtual item is passed in.
			int		nUseMotion	= nParam3;		// Motion to use.
			if( IsValidObj( (CObj*)pHitObj ) == FALSE )	return( -1 );
			if( pHitObj->m_pActMover->IsDie() )	return( -1 );
			if( GetState() & OBJSTA_ATK_ALL )	return( 0 );	// Return if already attacking
			if( pMover->m_dwFlag & MVRF_NOATTACK )	return 0;		// If in attack-prohibited state, just return.
			if( GetDmgState() == OBJSTA_DMG )	// If it is an attack command during being hit, clear the hit state.
				ResetState( OBJSTA_DMG_ALL );
			else
			if( GetState() & OBJSTA_DMG_ALL )	// Cancel all other hit motions
				return -3;
			if( IsStateFlag( OBJSTAF_COMBAT ) == FALSE )
				SendActMsg( OBJMSG_MODE_COMBAT );

			SendActMsg( OBJMSG_STOP_TURN );	// Stop turning when attacking
			SendActMsg( OBJMSG_STAND );

			DWORD dwOption = MOP_SWDFORCE /*| MOP_NO_TRANS*/;	// Since it is a monster, I made the attack motion also use motion transition.
			SetState( OBJSTA_ATK_ALL, OBJSTA_SP_ATK1 );
			pMover->SetMotion( nUseMotion, ANILOOP_1PLAY, dwOption );		// Set motion on first message input
			pMover->SetAngle( GetDegree( pHitObj->GetPos(), m_pMover->GetPos() ) );
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
			return 1;
		}
		break;

	// Warriors' melee combat skills
	case OBJMSG_MELEESKILL:
		{
			if( IsAction() )
			{
				return -2;	
			}
			if( pMover->m_dwFlag & MVRF_NOATTACK )
			{
				return -2;		// If in attack-prohibited state, just return.
			}
			CMover* pHitObj		= prj.GetMover( nParam2 );
			if( IsValidObj( pHitObj ) == FALSE )
			{
				return -2;
			}
#ifdef __WORLDSERVER
			if( GetState() & OBJSTA_ATK_RANGE1 )
				ResetState( OBJSTA_ATK_RANGE1 );
			if( GetState() & OBJSTA_ATK_ALL )
			{
				//	BEGIN20120425 Removed the part that returned when a skill use arrived while in attack state
//				return -2;	// Return if already attacking. On the server, let's not have it ignored.
				//	END20120425
			}
#endif
			pMover->m_dwMotion = static_cast< DWORD >( -1 );	// For the remaining cases, to keep it simple, clear everything and just run the skill.
			ClearState();				// Clear the state and set it again,.

			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_MELEESKILL );			// Set melee combat skill state.
			DWORD dwMotion = (DWORD)nParam1;
			int	nLoop = ANILOOP_1PLAY;

			int	nSkill = pMover->GetActParam( 0 );
			if( nSkill == SKILL_INDEX( 138, SI_BLD_DOUBLESW_SILENTSTRIKE ) || nSkill == SKILL_INDEX( 204, SI_ACR_YOYO_COUNTER ) )
				nLoop = ANILOOP_CONT;

#ifdef __CLIENT			
			if( pMover->HasBuffByIk3( IK3_TEXT_DISGUISE ) )
				dwMotion = MTI_ATK1;
#endif

#ifdef __ADDWEAPON_CROSSBOW16
			//gmpbigsun(20100908) : For crossbow, motion+200; the motion offset value should be pulled from data but there is none
			PT_ITEM_SPEC pItemProp = pMover->GetActiveHandItemProp();
			if( pItemProp != NULL )
			{
				if( pItemProp->nDestData1[0] == 100 )
					dwMotion += 200;
			}
#endif //__ADDWEAPON_CROSSBOW16

			pMover->SetMotion( dwMotion, nLoop, MOP_SWDFORCE | MOP_NO_TRANS | MOP_FIXED );		// Start the corresponding motion animation.
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
			m_nMotionHitCount = 0;
		}
		break;

	// Mages' magic skills.
	case OBJMSG_MAGICSKILL:
	case OBJMSG_MAGICCASTING:
		{
			if( IsAction() )	return -2;
			if( pMover->m_dwFlag & MVRF_NOATTACK )	return -2;		// If in attack-prohibited state, just return.
			CMover* pHitObj		= prj.GetMover( nParam2 );
			if( IsValidObj( pHitObj ) == FALSE )	return -2;
#ifdef __WORLDSERVER
			if( GetState() & OBJSTA_ATK_ALL )	return -2;	// Return if already attacking
#endif  

			pMover->m_dwMotion = static_cast< DWORD >( -1 );	
			ClearState();				// Clear the state and set it again.

			m_nCastingTime	= nParam3 * 4;	// ProcessAction is called the same number of times on server/client, so using SEC1 is not appropriate.

//sun: 10th Succession System	Neuz, World, Trans
			m_dwCastingEndTick = (DWORD)( GetTickCount() + nParam3 * 66.66F );
			m_nCastingTick	= (int)( nParam3 * 66.66F );
			m_nCastingSKillID = nParam4;
			if( m_nCastingTime > 0 )	// Only when there is a casting time...
			{
				m_nCount	= 0;	// The total casting time must be the sum of motion 1 + motion 2, so the counter is initialized here.
				SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_CASTING1 );			// Starting from casting -> firing motion.
			}
			else
				SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_MAGICSKILL );			// Firing motion only.

#ifdef __CLIENT
			if( dwMsg == OBJMSG_MAGICSKILL && pMover->HasBuffByIk3( IK3_TEXT_DISGUISE ) )
				nParam1 = MTI_ATK1;
#endif

			pMover->SetMotion( nParam1, ANILOOP_1PLAY, MOP_SWDFORCE | MOP_NO_TRANS | MOP_FIXED );		// Start the corresponding motion animation.
			pMover->OnAttackStart( pHitObj, dwMsg );			// Attack start handler.
			m_nMotionHitCount = 0;
		}
		break;

	//-------------------- Got hit.
	case OBJMSG_DAMAGE:
	case OBJMSG_DAMAGE_FORCE:	// Hit by a strong attack. Sent flying.
		{
			CMover* pAttacker = PreProcessDamage( pMover, (OBJID)nParam2, nParam4, nParam5 );
			if( pAttacker == NULL )
				return 0;

			if( dwMsg == OBJMSG_DAMAGE_FORCE )			// When it came in as a strong attack
			{
				if( pMover->CanFlyByAttack() == FALSE )	// If it is in a state where it cannot be sent flying.
					dwMsg = OBJMSG_DAMAGE;				// Change to normal damage.
			}

			// Returns the actual damage dealt.
			int nDamage = _ProcessMsgDmg( dwMsg, pAttacker, (DWORD)nParam1, nParam3, nParam4, nParam5 );

#ifdef __WORLDSERVER
			if( pAttacker->IsPlayer() && CCreateMonster::GetInstance()->IsAttackAble( static_cast<FLWSUser*>(pAttacker), pMover ) )
#endif // __WORLDSERVER
				pMover->PostAIMsg( AIMSG_DAMAGE, pAttacker->GetId(), nDamage );

#if defined __WORLDSERVER && defined __AGGRO16
			//else if( pAttacker->IsMonster() == TRUE )
			else
				pAttacker->PostAIMsg( AIMSG_DSTDAMAGE, pMover->GetId(), nDamage );
#endif //__WORLDSERVER __AGGRO16

			return nDamage;
		}
		break;

	// Called the moment HP becomes 0
	case OBJMSG_DIE:
	{
		if( IsSit() )						// Release if it was in sitting state
			ResetState( OBJSTA_MOVE_ALL );
		
		ClearState();						// When dying, let's clear everything else that was being done.
		m_vDelta.x = m_vDelta.z = 0;		// If dead, clear the delta value.

		pMover->RemoveInvisible();
#ifdef __WORLDSERVER
		pMover->PostAIMsg( AIMSG_DIE, nParam2 );
#endif
		CMover *pAttacker = (CMover *)nParam2;	
		if( pAttacker )
		{
			if( pMover->IsPlayer() && pAttacker->IsPlayer() )	// The one that died and the one that killed are players, and
			{
#ifdef __WORLDSERVER
				if( pMover->m_nDuel == 1 && pMover->m_idDuelOther == pAttacker->GetId() )	// If the two were dueling
				{
					pMover->ClearDuel();
					pAttacker->ClearDuel();
					((FLWSUser*)pMover)->AddSetDuel( pMover );
					((FLWSUser*)pAttacker)->AddSetDuel( pAttacker );
				}
				else if( pMover->m_nDuel == 2 && pMover->m_idDuelParty == pAttacker->m_idparty )
				{
					pMover->m_nDuelState	= 300;		
					CMover *pMember;
					CParty* pParty	= g_PartyMng.GetParty( pMover->m_idparty );

					if( pParty )
					{
						for( int i = 0; i < pParty->m_nSizeofMember; i ++ )
						{
							pMember = (CMover *)g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
							if( IsValidObj( pMember ) )
								((FLWSUser*)pMember)->AddSetDuel( pMover );
						}
					}

					CParty* pParty2		= g_PartyMng.GetParty( pMover->m_idDuelParty );
					if( pParty2 )
					{
						for( int i = 0; i < pParty2->m_nSizeofMember; i ++ )
						{
							pMember = (CMover *)g_xWSUserManager->GetUserByPlayerID( pParty2->m_aMember[i].m_uPlayerId );
							if( IsValidObj( pMember ) )
								((FLWSUser*)pMember)->AddSetDuel( pMover );
						}
					}
				}
#endif	// __WORLDSERVER
			}

			if( pAttacker->IsNPC() )	// The attacker is a mob.
			{	// If the attacker of the mob that hit me is me, clear it before dying.
				if( pAttacker->m_idAttacker == pMover->GetId() )	// If the one who hit the attacked mob is me, release the steal check.
				{
					pAttacker->m_idAttacker = NULL_ID;
					pAttacker->m_idTargeter = NULL_ID;
				}
			}
		}
		
		switch( nParam1 )
		{
#ifdef __BS_DEATH_ACTION
		case OBJMSG_DAMAGE:
		case OBJMSG_DAMAGE_FORCE:
		{
			int rAngle = 0;
			int rPower = 0;
			int nCase = rand() % 6;
			if( nCase < 3 )
			{
				rAngle = -2;
				rPower = 10 + rand() % 50;
			}
			else if( nCase < 4 )
			{
				rAngle = 10;
				rPower = 10 + rand() % 50;
			}
			else if( nCase < 5 )
			{
				rAngle = 50;
				rPower = 10 + rand() % 50;
			}
			else
			{
				rAngle = rand() % 30;
				rPower = rand() % 200;
			}
			
			if( OBJMSG_DAMAGE_FORCE == nParam1 )
				rPower += 50;
		
			CMover *pAttacker = (CMover *)nParam2;
			SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_FLY );
			pMover->SetMotion( MTI_DMGFLY, ANILOOP_CONT );
			if( pAttacker )
			{
				float faddPower = rPower * 0.01f;
				float faddAngle = (float)( rAngle );

				DoDamageFly( pAttacker->GetAngle(), 100.0f + faddAngle, 0.05f + faddPower );	// Send flying in the direction the attacker is facing.
			}
		}
		break;
#else
		case OBJMSG_DAMAGE_FORCE:	// If it died from a strong attack, fly away and die
			{
				CMover *pAttacker = (CMover *)nParam2;
				SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_FLY );
				pMover->SetMotion( MTI_DMGFLY, ANILOOP_CONT );
				if( pAttacker )
					DoDamageFly( pAttacker->GetAngle(), 145.0f, 0.25f );	// Send flying in the direction the attacker is facing.
			}
			break;
		case OBJMSG_DAMAGE:		// If it died from normal damage, just collapse and die
#endif
		default:	
			SetState( OBJSTA_DMG_ALL, OBJSTA_DEAD );
			pMover->SetMotion( MTI_DIE1, ANILOOP_CONT );
			break;

		}

		if( !pMover->IsPlayer() )	// If it is a monster.
		{
#ifdef __WORLDSERVER			
			m_nDeadCnt	= 60*3;	// Default - disappears after 3 seconds.
			MoverProp *pProp = pMover->GetProp();
			if( pProp )
			{
				/*
				if( pProp->dwSourceMaterial != NULL_ID || pProp->dwClass == RANK_MATERIAL )	// If it is a resource mob..
				{
					if( pProp->dwHoldingTime == NULL_ID )
						FLERROR_LOG( PROGRAM_NAME, _T( "%s has MoverProp::dwHoldingTime value of -1" ), pMover->GetName() );
					m_nDeadCnt = (int)(60.0f * (pProp->dwHoldingTime / 1000.0f));
					if( pProp->dwHoldingTime < 10000 )		// When 10 seconds or less
						FLERROR_LOG( PROGRAM_NAME, _T( "dwHoldingTime : %d %s" ), pProp->dwHoldingTime, pMover->GetName() );
					pMover->m_nCollectOwnCnt = PROCESS_COUNT * 40;
					CMover *pAttacker = (CMover *)nParam2;	
					if( pAttacker )
						pMover->m_idCollecter = pAttacker->GetId();		// The attacker becomes the owner.
					
				}
				{
					if( pProp->dwSourceMaterial == NULL_ID && pProp->dwClass == RANK_MATERIAL )	// Resource mob but no resource value
						FLERROR_LOG( PROGRAM_NAME, _T( "OBJMSG_DIE : %s %d" ), pMover->GetName(), pProp->dwSourceMaterial );
					if( pProp->dwSourceMaterial != NULL_ID && pProp->dwClass != RANK_MATERIAL )	// Not a resource mob but has a resource value.
						FLERROR_LOG( PROGRAM_NAME, _T( "OBJMSG_DIE 2 : %s %d" ), pMover->GetName(), pProp->dwSourceMaterial );
				}
				*/
			}
#endif // WorldServer
		}
		break;
	}
		
	case OBJMSG_APPEAR:
		SetState( OBJSTA_ACTION_ALL, OBJSTA_APPEAR );
		pMover->SetMotion( MTI_APPEAR2, ANILOOP_1PLAY, MOP_FIXED | MOP_NO_TRANS );
		break;

	//---- Mode switch ------------------------
	case OBJMSG_MODE_COMBAT:
		if( GetStateFlag() & OBJSTAF_COMBAT )	return 0;		// Return if already in combat mode
		if( IsActJump() )	return 0;
		if( IsActAttack() )	return 0;
		if( IsActDamage() )	return 0;
		if( IsSit() )		return 0;
		if( IsAction() )	return 0;

		AddStateFlag( OBJSTAF_COMBAT );	// Since it is "change to combat mode" and not "stand in combat mode", the stand command is not generated.
		pMover->m_dwMotion = static_cast< DWORD >( -1 );	// Done this way because the same motion was requested so the motion does not change...
		pMover->SetMotion( MTI_STAND );
		break;

	case OBJMSG_MODE_PEACE:
		if( (GetStateFlag() & OBJSTAF_COMBAT) == 0 )	return 0;
		if( IsActJump() )	return 0;
		if( IsActAttack() )	return 0;
		if( IsActDamage() )	return 0;
		if( IsSit() )		return 0;
		if( IsAction() )	return 0;

		RemoveStateFlag( OBJSTAF_COMBAT );
		pMover->m_dwMotion = static_cast< DWORD >( -1 );
		pMover->SetMotion( MTI_STAND );
		break;

	case OBJMSG_MODE_WALK:
		if( IsSit() )		return 0;
		if( IsAction() )	return 0;
		if( GetStateFlag() & OBJSTAF_WALK )	return 0;		// Return if already in walking mode

		AddStateFlag( OBJSTAF_WALK );
		break;

	case OBJMSG_MODE_RUN:
		if( IsSit() )		return 0;
		if( IsAction() )	return 0;
		if( (GetStateFlag() & OBJSTAF_WALK) == 0 )	return 0;		// 

		RemoveStateFlag( OBJSTAF_WALK );
		break;

	case OBJMSG_MODE_FLY:
	{
		if( nParam3 == 0 )
		{
			if( IsSit() )		
				return 0;
			
			if( IsAction() )	
				return 0;
			
			if( IsActAttack() )	
				return 0;
			
			if( pMover->m_dwFlag & MVRF_NOMOVE )	
				return 0;		// If in movement-prohibited state, just return.
			
			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)	
				return 0;
			
			CWorld* pWorld	= pMover->GetWorld();
			if( pWorld )
			{
				int nAttr = pMover->GetWorld()->GetHeightAttribute( pMover->GetPos().x, pMover->GetPos().z );		// Read the attributes of the position to move to.
				if( nAttr == HATTR_NOFLY )		// Cannot ride in a no-fly zone.
					return 0;
			}
		}

		AddStateFlag( OBJSTAF_FLY );
		PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( nParam1 );
		if( pItemProp )
		{
			if( pMover->m_nFuel == -1 )		// If it is the initial value
				pMover->m_nFuel = (int)pItemProp->dwFFuelReMax;	// Set the broom's maximum fuel amount.
			// Must set only when -1, so that the fuel is not reset even if the broom is changed halfway through use.
		}

		ClearState();

#ifdef __CLIENT
		if( m_pMover == CMover::GetActiveMover() )
		{
			m_pMover->GetWorld()->SetObjFocus( NULL );	// Clear existing targeting right before flying.
			g_Neuz.m_camera.Unlock();
			g_WndMng.m_pWndTaskBar->OnCancelSkill();	// Cancel skill bar use right before flying.
			g_DPlay.SendPlayerBehavior();
		}
#endif

		CModel* pModel = prj.m_modelMng.LoadModel( D3DDEVICE, OT_ITEM, (DWORD) nParam1 );
		if( pModel )
		{
			CModelObject* pModelObject = (CModelObject*)pModel;
			if( pModelObject->m_pBone )
			{
				CString strMotion = pModelObject->GetMotionFileName( _T("stand") );
				FLASSERT( strMotion != _T("") );
				pModelObject->LoadMotion( strMotion );
			}
		}
		else
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Rider LoadModel error %d" ), nParam1 );
		}

		m_pMover->SetRide( pModel, (DWORD) nParam1 );

		break;
	}

	case OBJMSG_MOTION:		// Simple motion play
		{
			if( IsSit() )		return 0;
			if( IsAction() )	return 0;
			if( IsActJump() )	return 0;
			if( IsActAttack() )	return 0;
			if( IsActDamage() )	return 0;
			if( pMover->m_dwFlag & MVRF_NOMOVE )	
				return 0;		// If in movement-prohibited state, just return.
//sun: 10th Succession System	Neuz, World, Trans
			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return 0;

			AddStateFlag( OBJSTAF_ETC );		// Simple motion play state
			m_nMotionEx = nParam1;				// Motion index
			int nPlayMode = nParam2;			// Looping mode.
			if( m_nMotionEx != -1 )
				pMover->SetMotion( m_nMotionEx, nPlayMode, MOP_FIXED/* | MOP_SWDFORCE*/ );

			pMover->RemoveInvisible();
		}
		break;

	// Normal action.
	case OBJMSG_RESURRECTION:		// Resurrection.
		ClearState();
		SetState( OBJSTA_DMG_ALL, OBJSTA_RESURRECTION );
		pMover->SetMotion( MTI_ASS_RESURRECTION, ANILOOP_1PLAY, MOP_FIXED );
		break;

	case OBJMSG_SLEEPING:
		SetState( OBJSTA_ACTION_ALL, OBJSTA_SLEEPING );
		pMover->m_dwFlag |= MVRF_NOACTION;
		pMover->m_dwSleepingDuration = (DWORD)nParam1;

		if( GetState() == OBJSTA_STAND )
		{
			pMover->SetMotion( MTI_GROGGY, ANILOOP_LOOP, MOP_FIXED ); // For now, same motion as stun...
		}
		break;

#if	defined(_DEBUG) && defined(__CLIENT)
	case OBJMSG_TEMP:
		{
			for( int i = 0; i < 1; i++ )
			{

				CMover* pObj = new CMover;
				D3DXVECTOR3 vPos = pMover->GetPos();
				pObj->SetPos( vPos );
				pObj->SetIndex( g_Neuz.m_pd3dDevice, OBJECT_INDEX( 20, MI_AIBATT1 ), TRUE );
				pObj->SetMotion( 0 );
				if( g_WorldMng.Get()->AddObj( pObj, TRUE ) == FALSE )
				{
					SAFE_DELETE( pObj );
				}
			}
		}
		break;
		
	case OBJMSG_TEMP2:	// When only viewing attack motions for debugging.
		if( CMover::GetActiveMover()->IsAuthHigher( AUTH_GAMEMASTER ) )	// When it is a GM account
		{
			CObj *pObj = pMover->GetWorld()->GetObjFocus();
			g_DPlay.SendCorrReq( pObj );
			g_DPlay.SendError( FE_GENERAL, 0 );
		}
		break;
	
	case OBJMSG_TEMP3:
		{
		}
		break;
#endif // defined(_DEBUG) && defined(__CLIENT)
		
	}
	return 1;
}


/*

  p0 + tD0 = -e0

  t = -( p0 + e0 ) / d0

void	Test( RECT r, Point p, Point.d )
{
	Point t;	// Intersection point

	tx = (p0 + 
	
}

*/

// return: pointer of the attacker
CMover* CActionMover::PreProcessDamage( CMover* pMover, OBJID idAttacker, BOOL bTarget, int nReflect )
{
	//sun: 10th Succession System	Neuz, World, Trans
	if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_SETSTONE )
		return NULL;

	CCtrl* pCtrl = prj.GetCtrl( idAttacker );	// Attacker
	if( IsValidObj( pCtrl ) == FALSE )
		return NULL;

	CMover* pAttacker = NULL;
	if( pCtrl->GetType() == OT_MOVER )
		pAttacker = (CMover*)pCtrl; 
	else
		return NULL;

	// Invincibility check
#ifdef __WORLDSERVER
	if( ( pAttacker->m_pFSM == NULL )		
		|| ( ( pAttacker->m_pFSM != NULL && pAttacker->m_pFSM->GetOptionalFlags().bIgnoreMatchless == FALSE ) ) 
		)
#endif //__WORLDSERVER
	{
		if( pMover->m_dwMode & MATCHLESS_MODE )		// If invincible, return here.
			return NULL;
	}

	if( pMover->IsNPC() )						// If the one being hit is an NPC and
	{
		MoverProp *pProp = pMover->GetProp();
		if( pProp && pProp->bKillable != 1 )	// If it is something that cannot be killed, return here.
			return NULL;
	}

#ifdef __WORLDSERVER
	HITTYPE ht = pAttacker->GetHitType( pMover, bTarget, nReflect );
	if( ht == HITTYPE_FAIL )
		return 0;
#endif

	pAttacker->RemoveInvisible();
	return pAttacker;
}