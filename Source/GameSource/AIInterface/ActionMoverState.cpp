#include "stdafx.h"
#include "ActionMover.h"
#include "..\Common\ParticleMng.h"

#ifdef __CLIENT
#include "Sfx.h"
#include "../Neuz/DPClient.h"
extern	CDPClient	g_DPlay;
#endif // CLIENT

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "../WorldServer/FLEventArenaGlobal.h"
#include "..\AIInterface\AIInterface.h"
#endif

#include "honor.h"		//sun: 13, Master

#include "party.h"
extern	CParty g_Party;


#include "../Common/FLSkillSystem.h"

//
//	State process
//	Avoid calling pMover->SetMotion here if possible
//
void	CActionMover::ProcessState( CMover* pMover,  DWORD dwState, float fSpeed )
{
	int nParam = 0;
	FLOAT fTheta = D3DXToRadian( pMover->GetAngle() );
	CModelObject* pModel = (CModelObject*)pMover->m_pModel;

#ifdef KEYBOARD_SET
	if ( !pMover->IsMode( OLD_KEYBOARD_MODE ) && ( dwState == OBJSTA_BMOVE || dwState == OBJSTA_LEFT || dwState == OBJSTA_RIGHT || dwState == OBJSTA_LMOVE || dwState == OBJSTA_RMOVE ) )
		dwState = OBJSTA_FMOVE;
#endif

	switch( dwState )
	{
	// Idle in place
	case OBJSTA_STAND:
		if( GetState() == OBJSTA_STAND )		// Perform the standing motion only while standing
		{
			if( GetStateFlag() & OBJSTAF_ETC )
			{
#ifdef __CLIENT
				switch( pModel->m_nLoop )
				{
				case ANILOOP_1PLAY:
					if( pModel->IsEndFrame() )
						RemoveStateFlag( OBJSTAF_ETC );
					break;
				case ANILOOP_CONT:
				case ANILOOP_LOOP:
					if( pMover->IsActiveMover() && g_WndMng.m_pWndWorld->m_bLButtonDown )		// Released on mouse click.
					{
						if( pModel->IsEndFrame() )
							RemoveStateFlag( OBJSTAF_ETC );
					}
					break;
				}
#else // client
				if( pModel->IsEndFrame() )
					RemoveStateFlag( OBJSTAF_ETC );
#endif // not client
			} 
			else
			{
				if( pModel->IsEndFrame() )
				{
					if( pMover->IsStateMode( STATE_BASEMOTION_MODE ) )
					{
						pMover->SetMotion( MTI_STAND );		// Standing in peace mode
					}
					else
					{
						if( xRandom( 5000 ) < 2 )
							pMover->SetMotion( MTI_IDLE2, ANILOOP_1PLAY ); // idle2 action 
						else
						if( xRandom( 2000 ) < 2 )
							pMover->SetMotion( MTI_IDLE1, ANILOOP_1PLAY ); // idle2 action 
						else
							pMover->SetMotion( MTI_STAND );		// Standing in peace mode
					}
				}
			}
		}

		if( m_bGround && m_vDelta.y <= 0 )		// Stop if STAND comes in while on the ground; not in Ground state while ascending.
		{
			m_vDelta.x = m_vDelta.z = 0;
		}
		break;

#ifdef __Y_INTERFACE_VER3		
		// Forward-left
	case OBJSTA_LMOVE:
		{
			if( pMover->m_dwFlag & MVRF_NOMOVE )	
				break;		// If movement is prohibited, just return.
//sun: 10th Succession system	Neuz, World, Trans
			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)	break;

			FLOAT fT = pMover->GetAngle();
			fT += 90.0f;
			if( fT > 360.0f )
				fT -= 360.0f;

			fT = D3DXToRadian(fT);

			if( IsStateFlag( OBJSTAF_WALK ) )		// Walking mode
			{				
				m_vDelta.x	= sinf( fT ) * (fSpeed/4.0f);
				m_vDelta.z	= -cos( fT ) * (fSpeed/4.0f);

				if( GetState() != OBJSTA_LMOVE )	break;		// Motion only plays while moving forward
				if( IsStateFlag( OBJSTAF_COMBAT ) )	// Combat mode
					pMover->SetMotion( MTI_WALK );		// Walk in combat mode
				else
					pMover->SetMotion( MTI_WALK );		// Just walk
			}
			else
			{
				if( pMover->m_dwTypeFlag & OBJTYPE_FLYING )
				{
					FLOAT fAngXZ = pMover->GetAngle();
					FLOAT fAngH  = pMover->GetAngleX();
					AngleToVector( &m_vDelta, fAngXZ, -fAngH, fSpeed );
				}
				else
				{
					m_vDelta.x = sinf(fT) * fSpeed;
					m_vDelta.z = -cosf(fT) * fSpeed;
				}

				if( GetState() != OBJSTA_LMOVE )	break;		// Motion only plays while moving forward
				pMover->SetMotion( MTI_RUN );
			}
#ifdef __CLIENT		
			if( pMover->IsNPC() )
				if( pModel->IsAttrHit() )
					GetWorld()->m_pCamera->SetQuake( 15 );
#endif // CLIENT
		}
		break;

		// Forward-right
	case OBJSTA_RMOVE:
		{
			if( pMover->m_dwFlag & MVRF_NOMOVE )	
				break;		// If movement is prohibited, just return.

//sun: 10th Succession system	Neuz, World, Trans
			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)	break;

			FLOAT fT = pMover->GetAngle();
			fT -= 90.0f;
			if( fT < 0 )
				fT += 360.0f;

			fT = D3DXToRadian(fT);			
			
			if( IsStateFlag( OBJSTAF_WALK ) )		// Walking mode
			{
				m_vDelta.x = sinf(fT) * (fSpeed/4.0f);		// Walking....
				m_vDelta.z = -cosf(fT) * (fSpeed/4.0f);
				
				if( GetState() != OBJSTA_RMOVE )	break;		// Motion only plays while moving forward
				if( IsStateFlag( OBJSTAF_COMBAT ) )	// Combat mode
					pMover->SetMotion( MTI_WALK );		// Walk in combat mode
				else
					pMover->SetMotion( MTI_WALK );		// Just walk
			}
			else
			{
				if( pMover->m_dwTypeFlag & OBJTYPE_FLYING )
				{
					FLOAT fAngXZ = pMover->GetAngle();
					FLOAT fAngH  = pMover->GetAngleX();
					AngleToVector( &m_vDelta, fAngXZ, -fAngH, fSpeed );
				}
				else
				{
					m_vDelta.x = sinf(fT) * fSpeed;
					m_vDelta.z = -cosf(fT) * fSpeed;
				}

				if( GetState() != OBJSTA_RMOVE )		break;		// Motion only plays while moving forward
				pMover->SetMotion( MTI_RUN );
			}
#ifdef __CLIENT	
			if( pMover->IsNPC() )
				if( pModel->IsAttrHit() )
					GetWorld()->m_pCamera->SetQuake( 15 );
#endif // CLIENT
		}
		break;
#endif //__Y_INTERFACE_VER3

	// Forward
	case OBJSTA_FMOVE:
		{
			if( pMover->m_dwFlag & MVRF_NOMOVE )	
				break;		// If movement is prohibited, just return.
//sun: 10th Succession system	Neuz, World, Trans
			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			break;

			if( IsStateFlag( OBJSTAF_WALK ) )		// Walking mode
			{
				if( pMover->m_dwTypeFlag & OBJTYPE_FLYING )
				{
					FLOAT fAngXZ = pMover->GetAngle();
					FLOAT fAngH  = pMover->GetAngleX();
					AngleToVector( &m_vDelta, fAngXZ, -fAngH, fSpeed/4.0f );
				}
				else
				{
					m_vDelta.x = sinf(fTheta) * (fSpeed/4.0f);		// Walking....
					m_vDelta.z = -cosf(fTheta) * (fSpeed/4.0f);
				}
				if( GetState() != OBJSTA_FMOVE )		break;		// Motion only plays while moving forward
				if( IsStateFlag( OBJSTAF_COMBAT ) )	// Combat mode
					pMover->SetMotion( MTI_WALK );		// Walk in combat mode
				else
					pMover->SetMotion( MTI_WALK );		// Just walk
			}
			else
			{
				if( pMover->m_dwTypeFlag & OBJTYPE_FLYING )
				{
					FLOAT fAngXZ = pMover->GetAngle();
					FLOAT fAngH  = pMover->GetAngleX();
					AngleToVector( &m_vDelta, fAngXZ, -fAngH, fSpeed );
				}
				else
				{
					m_vDelta.x = sinf(fTheta) * fSpeed;
					m_vDelta.z = -cosf(fTheta) * fSpeed;
				}
				
#ifdef KEYBOARD_SET	
				if ( pMover->IsMode( OLD_KEYBOARD_MODE ) )
				{
					if( GetState() != OBJSTA_FMOVE )	break;
					
				}
				else
				{
					if ( ( GetState() != OBJSTA_FMOVE )
					&& (GetState() != OBJSTA_BMOVE) 
					&& (GetState() != OBJSTA_LEFT)
					&& (GetState() != OBJSTA_RIGHT)
					&& (GetState() != OBJSTA_LMOVE)
					&& (GetState() != OBJSTA_RMOVE) ) 
					break;
				}
#else
				if( GetState() != OBJSTA_FMOVE )	 break;		// Motion only plays while moving forward
#endif					
				
							
				pMover->SetMotion( MTI_RUN );
			}
#ifdef __CLIENT		
			if( pMover->IsNPC() )
				if( pModel->IsAttrHit() )
					GetWorld()->m_pCamera->SetQuake( 15 );
#endif // CLIENT
		}
		break;

	// Run in place
#ifdef __CLIENT
	case OBJSTA_STOP_RUN:
		if( IsActDamage() )	break;
		m_vDelta.x = 0.0f;
		m_vDelta.z = 0.0f;
		if( GetState() != OBJSTA_STOP_RUN )		break;
		pMover->SetMotion( MTI_RUN );
		break;
#endif //__CLIENT
		
	// Backward
	case OBJSTA_BMOVE:
		if( IsActDamage() )	break;
		m_vDelta.x =  sinf(fTheta) * (-fSpeed/5.0f);
		m_vDelta.z = -cosf(fTheta) * (-fSpeed/5.0f);
		if( GetState() != OBJSTA_BMOVE )		break;		// Motion only plays while moving forward
		if( IsStateFlag( OBJSTAF_COMBAT ) )		
			pMover->SetMotion( MTI_BACK );	// Walk in combat mode
		else
			pMover->SetMotion( MTI_BACK );			// Just walk
		break;
	// Horizontal movement
	//case OBJSTA_LEFT:
	//case OBJSTA_RIGHT:
	//	break;
	// In sitting motion.
	case OBJSTA_SIT:
		if( pMover->m_dwMotion == MTI_SIT )		// Sitting down
		{
			if( pModel->IsEndFrame() )		// Sit motion finished.
			{
				pMover->SetMotion( MTI_SITSTAND, ANILOOP_LOOP );
#ifdef __CLIENT
				if( g_Party.IsMember( pMover->m_idPlayer) && g_Party.m_dwModeTime[PARTY_STRETCHING_MODE] )
				{
					D3DXVECTOR3 v = pMover->GetPos();
					
					SkillProp* pSkillProp = prj.GetPartySkill( SKILL_INDEX( 7, ST_STRETCHING ) );
					
					CSfx *pSfx = CreateSfx( g_Neuz.m_pd3dDevice, pSkillProp->dwSfxObj, v, pMover->GetId() );	// Create sfx above the head.
					
					if( pSfx )
						pSfx->SetScale( D3DXVECTOR3(1.0f, 1.0f, 1.0f) );
				}
#endif	// __CLIENT
			}
		}
		else if( pMover->m_dwMotion == MTI_GETUP )		// Standing up
		{
			if( pModel->IsEndFrame() )
			{
				ResetState( OBJSTA_MOVE_ALL );		// End of sitting state
			}
		}
		else if( pMover->m_dwMotion != MTI_SITSTAND )
		{
			pMover->SetMotion( MTI_SITSTAND, ANILOOP_LOOP );	// In case of an error.
		}
		break;

	case OBJSTA_PICKUP:
		if( pModel->IsEndFrame() )
		{
			ResetState( OBJSTA_MOVE_ALL );
		}
		break;

	case OBJSTA_COLLECT:
		/*
		if( pMover->IsNPC() )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "OBJSTA_COLLECT : a monster entered collecting %s" ), pMover->GetName() );
			break;
		}
 #ifdef __WORLDSERVER
		if( pMover->OnActCollecting() == TRUE || IsMove() )		// When the collect motion ends / when moving while collecting.
		{
			ResetState( OBJSTA_ACTION_ALL );			// Release
			g_xWSUserManager->AddHdr( (FLWSUser *)pMover, SNAPSHOTTYPE_STOP_COLLECT );	// Collecting finished.
		}
 #elif defined(__CLIENT)
		pMover->OnActCollecting();
 #endif
		*/
		// The motion repeats until the condition ends.
		break;

	case OBJSTA_STUN:
		if( pMover->m_dwMotion != MTI_GROGGY )		// When the groggy motion is not playing
			if( (GetState() & (~OBJSTA_ACTION_ALL)) != OBJSTA_NOT_STAND )		// When idle doing nothing, put it back to the groggy motion.
				pMover->SetMotion( MTI_GROGGY, ANILOOP_LOOP, MOP_FIXED );

		if( (pMover->GetAdjParam( DST_CHRSTATE ) & CHS_STUN) == 0 )		// If the stun state has ended
		{
			pMover->m_wStunCnt = 0;						// Release stun count.
			if( ( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_SLEEPING ) == 0 )
			{
				pMover->m_dwFlag &= (~MVRF_NOACTION);		// Also release the action prohibition
				ResetState( OBJSTA_ACTION_ALL );			// Also release the action state.
			}
		}
		break;

	case OBJSTA_SLEEPING:
		if( pMover->m_dwMotion != MTI_GROGGY )
		{
			if( (GetState() & (~OBJSTA_ACTION_ALL)) != OBJSTA_NOT_STAND )
			{
				pMover->SetMotion( MTI_GROGGY, ANILOOP_LOOP, MOP_FIXED );
			}
		}
		if( (pMover->GetAdjParam( DST_CHRSTATE ) & CHS_SLEEPING) == 0 )
		{
			pMover->m_dwSleepingDuration = 0;
			if( ( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_STUN ) == 0 )
			{
				pMover->m_dwFlag &= (~MVRF_NOACTION);
				ResetState( OBJSTA_ACTION_ALL );
			}
		}
		break;
		
	case OBJSTA_APPEAR:  // Appearance scene.
		if( pModel->IsEndFrame() )
		{
#ifdef __WORLDSERVER
			pMover->PostAIMsg( AIMSG_END_APPEAR );		// Notify that the appearance scene animation has ended.
#endif
			ResetState( OBJSTA_ACTION_ALL );
		}
		break;

		// Turn left/right
	case OBJSTA_LTURN:
		if( IsActAttack() )		break;
		pMover->AddAngle( 4 );
//		{
//			if( pMover->m_dwFlag & MVRF_NOMOVE )	
//				break;		// If movement is prohibited, just return.
////sun: 10th Succession system	Neuz, World, Trans
//			if( pMover->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)	break;
//
//			FLOAT fT = pMover->GetAngle();
//			FLOAT fT2 = g_Neuz.m_camera.m_fRotx;
//
//			if(fT2>180.0f)
//			{
//				fT2 = 180.0f - (fT2-180.0f);
//			}
//			else
//			{
//				fT2 = 180.0f + (180.0f-fT2);
//			}
//			//FLOAT fT2 = pMover->GetAngle() - g_Neuz.m_camera.m_fRotx;
//			//fT = pMover->GetAngle() + fT2;
//			fT += 90.0f;
//			if( fT > 360.0f )
//				fT -= 360.0f;
//			pMover->SetAngle( fT2 );
//
//			fT = D3DXToRadian(fT2);
//
//			if( IsStateFlag( OBJSTAF_WALK ) )		// Walking mode
//			{				
//				m_vDelta.x	= sinf( fT ) * (fSpeed/4.0f);
//				m_vDelta.z	= -cos( fT ) * (fSpeed/4.0f);
//
//				if( GetState() != OBJSTA_LMOVE )	break;		// Motion only plays while moving forward
//				if( IsStateFlag( OBJSTAF_COMBAT ) )	// Combat mode
//					pMover->SetMotion( MTI_WALK );		// Walk in combat mode
//				else
//					pMover->SetMotion( MTI_WALK );		// Just walk
//			}
//			else
//			{
//				if( pMover->m_dwTypeFlag & OBJTYPE_FLYING )
//				{
//					FLOAT fAngXZ = pMover->GetAngle();
//					FLOAT fAngH  = pMover->GetAngleX();
//					AngleToVector( &m_vDelta, fAngXZ, -fAngH, fSpeed );
//				}
//				else
//				{
//					m_vDelta.x = sinf(fT) * fSpeed;
//					m_vDelta.z = -cosf(fT) * fSpeed;
//				}
//
//				//if( GetState() != OBJSTA_LMOVE )	break;		// Motion only plays while moving forward
//				pMover->SetMotion( MTI_RUN );
//			}
//#ifdef __CLIENT		
//			if( pMover->IsNPC() )
//				if( pModel->IsAttrHit() )
//					GetWorld()->m_pCamera->SetQuake( 15 );
//#endif // CLIENT
//		}
		

		
		
		break;
	case OBJSTA_RTURN:
		if( IsActAttack() )		break;
		pMover->AddAngle( -4 );
		break;
	// Pitch up
	case OBJSTA_LOOKUP:
		if( IsActAttack() )		break;
		if( pMover->GetAngleX() > -45.0f )
			pMover->AddAngleX( -1 );
		break;

	case OBJSTA_LOOKDOWN:
		if( IsActAttack() )		break;
		if( pMover->GetAngleX() < 45.0f )
			pMover->AddAngleX( 1 );
		break;
		
	// Jump - take-off
	case OBJSTA_SJUMP1:
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			break;		// If movement is prohibited, just return.
		SetJumpState( OBJSTA_SJUMP2 );
		m_vDelta.y = 0.2f + (pMover->GetParam( DST_JUMPING, 0 ) / 1000.0f);
		if( (GetState() & OBJSTA_COLLECT)== 0 )
		{
			pMover->SetMotion( MTI_JUMP2, ANILOOP_CONT );	// Switch to ascending motion
		}
		pModel->SetMotionBlending( FALSE );
		break;

	// Jump - ascend
	case OBJSTA_SJUMP2:
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			break;		// If movement is prohibited, just return.
		if( (GetState() & OBJSTA_COLLECT)== 0 )
		{
			pMover->SetMotion( MTI_JUMP2, ANILOOP_CONT );	// Switch to ascending motion
		}
		if( m_vDelta.y <= 0 )		// If it started falling down, switch to descending
		{
			SetJumpState( OBJSTA_SJUMP3 );
			if( (GetState() & OBJSTA_COLLECT)== 0 ) pMover->SetMotion( MTI_JUMP3, ANILOOP_CONT );
			pModel->SetMotionBlending( FALSE );
		}
		break;

	// Jump - descend
	case OBJSTA_SJUMP3:
		if( pMover->m_dwFlag & MVRF_NOMOVE )	
			break;		// If movement is prohibited, just return.
		if( (GetState() & OBJSTA_DMG_ALL) == 0 || (GetState() & OBJSTA_COLLECT)== 0 )			// Switch to descending motion only when not taking damage.
		{
			if( TRUE == pMover->SetMotion( MTI_JUMP3, ANILOOP_CONT ) )	// Switch to descending motion
				pModel->SetMotionBlending( FALSE );
		}
		if( m_bGround )		// If it touched the ground, move to landing state
		{
			SetJumpState( OBJSTA_SJUMP4 );	// Landing - change it the same way as SetAction( OBJMSG_JUMP4 );
			pMover->OnActLanding();			// Call landing handler.
			if( GetState() & OBJSTA_DMG_ALL)	break;		// No landing motion if in damage state.
			if( TRUE == pMover->SetMotion( MTI_JUMP4, ANILOOP_1PLAY ) )	// Switch to landing motion
			{
				pModel->SetMotionBlending( FALSE );		// It looks natural not to blend the landing motion.
			}
		}
		break;

	// Jump - land
	case OBJSTA_SJUMP4:
		//if( pMover->m_dwFlag & MVRF_NOMOVE )	break;		// If movement is prohibited, just return.
		ResetState( OBJSTA_JUMP_ALL );
		if( pModel->IsEndFrame() || ( GetState() & OBJSTA_DMG_ALL ) )	// If the landing motion is finished or it was taking damage, release the landing state and finish.
		{
			ResetState( OBJSTA_JUMP_ALL );
#ifdef __CLIENT
			// OnActLanding() moved from // chipi_2012/09/12
			//if( pMover->IsActiveMover() )
			//	g_DPlay.SendPlayerBehavior();
#endif // __CLIENT
			break;
		}
//sun: 13, Master
#ifdef __WORLDSERVER
#ifndef __MAINSERVER
		if(!pMover->IsPlayer())
			FLERROR_LOG( PROGRAM_NAME, _T( "processstate1()AddHonorListAck()" ) );
#endif // __MAINSERVER
		if(pMover->IsPlayer() )
            ((FLWSUser*)pMover)->SetHonorAdd(HS_JUMP,HI_COUNT_CHECK);
#endif	// __WORLDSERVER
		break;

	//--------- Attack ---------------------------
	case OBJSTA_ATK1:
	case OBJSTA_ATK2:
	case OBJSTA_ATK3:
	case OBJSTA_ATK4:
	case OBJSTA_ATK5:
		ProcessStateAttackMelee( dwState, nParam );
		break;
		
	case OBJSTA_SP_ATK1:
	case OBJSTA_SP_ATK2:
		ProcessStateAttackSP( dwState, nParam );
		break;

	//--------- Magic ---------------------------
	case OBJSTA_ATK_MAGIC1:
		ProcessStateAttackMagic( dwState, nParam );
		break;

	//--------- Ranged physical attack ------------------
	case OBJSTA_ATK_RANGE1:
		ProcessStateAttackRange( dwState, nParam );
		break;
		
	case OBJSTA_ATK_MELEESKILL:
		ProcessStateMeleeSkill( dwState, nParam );
		break;

	case OBJSTA_ATK_CASTING1:
	case OBJSTA_ATK_CASTING2:
		ProcessStateMagicCasting( dwState, nParam );
		break;

	case OBJSTA_ATK_MAGICSKILL:
		ProcessStateMagicSkill( dwState, nParam );
		break;
		
	//----------- Damage -------------------------
	case OBJSTA_DMG:
		if( pModel->IsEndFrame() )	
		{
			ResetState( OBJSTA_DMG_ALL );
		}
		break;

	case OBJSTA_DMG_FLY:
		if( m_bGround )
		{
			if( (GetState() & OBJSTA_STUN) )
			{
				ResetState( OBJSTA_DMG_FLY );			// Also release the action state.
				break;
			}
			
			if( m_vDelta.y == 0 )	// m_bGround is also 1 when first rising, so only touching the ground while descending is valid!
			{
				m_vDelta.x = m_vDelta.z = 0;	// When it falls, just remove the speed.
				m_vDeltaE.x = m_vDelta.x;	// Friction is calculated automatically for m_vDeltaE.
				m_vDeltaE.z = m_vDelta.z;
				m_vDelta.y = 0.04f;
				SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_DIE );	
				pMover->SetMotion( MTI_DMGDIE, ANILOOP_CONT );		// Thud! Lying down after falling
				break;
			}
		}
		break;

	// Sliding after thudding onto the ground
	case OBJSTA_DMG_DIE:
		m_vDelta.x = 0;
		m_vDelta.z = 0;
		
		if( pModel->IsEndFrame() )		// When the frame ends, it is lying dead. The motion continues as the current motion.
		{
			if( pMover->m_nHitPoint > 0 )	// If HP remains after falling to the ground 
			{
				SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_LIVE );	// get up again
				pMover->SetMotion( MTI_DMGLIVE, ANILOOP_1PLAY );	// Getting-up motion
			} 
			else
			{
				SetState( OBJSTA_DMG_ALL, OBJSTA_DEAD );		// If there is no HP, die immediately.
			}
		}
		break;

	// Falling down and getting up state - treated as taking damage.
	case OBJSTA_DMG_LIVE:
		if( pModel->IsEndFrame() )
		{
			pMover->m_dwFlag &= (~MVRF_NOACTION);		// Also release the action prohibition
			ResetState( OBJSTA_DMG_ALL );	// Clear when the frame ends.
			ResetState( OBJSTA_ATK_ALL );
		}
		break;

	case OBJSTA_DEAD:	// Lying dead state
		if( pModel->m_nLoop != ANILOOP_CONT )	// Patched this as a workaround for the lying-dead-forever issue, hahaha
			pModel->m_nLoop = ANILOOP_CONT;

		pMover->m_dwFlag &= (~MVRF_NOACTION);		// Also release the action prohibition
 #ifdef __WORLDSERVER
		// On the client, object removal comes separately, so this part need not run.
		if( !pMover->IsPlayer() ) 
		{
			m_nDeadCnt--;
			/*
			if( pMover->IsResourceMonster() )		// Is it a monster with resources
			{				
				if( pMover->m_nResource == 0 )		// Are the resources used up
				{
					if( m_nDeadCnt > 10800 - 200 )	// It just appeared, so if resources are already used up, something is wrong.
						FLERROR_LOG( PROGRAM_NAME, _T( "OBJSTA_DEAD:%d %s" ), m_nDeadCnt, pMover->GetName() );
					m_nDeadCnt = 0;			// If the resources are used up, it must disappear now~
				}
			}
			*/
			if( m_nDeadCnt <= 0 )
			{
				SetState( OBJSTA_DMG_ALL, OBJSTA_DISAPPEAR );	// Switch to disappearing state
				m_nCount = 0;
			}
		} 
 #endif // WORLDSERVER

#ifdef __CLIENT
		if( pMover->IsNPC() )
		{
			if( pModel->IsAttrQuake() )	// Thud on death.
			{
				if( pMover->GetProp()->dwClass == RANK_MATERIAL )
					GetWorld()->m_pCamera->SetQuake( 60, 1.0f );
				else
					GetWorld()->m_pCamera->SetQuake( 15 );
			}
		}
#endif	// __CLIENT
		break;

	case OBJSTA_DISAPPEAR:	// Disappearing state
#ifndef __CLIENT
		if( m_nCount > FRAME_PER_SEC )	// Disappears after 1 second
//		if( m_nCount++ > SEC1 )
		{
			pMover->Delete();
		}
#endif	//__CLIENT
		break;

	case OBJSTA_RESURRECTION:		// Resurrecting.
		if( pModel->IsEndFrame() )
		{
			ResetState( OBJSTA_DMG_ALL );

#ifdef	__WORLDSERVER
			if( g_pEventArenaGlobal->IsArenaChannel() )
			{
				g_pEventArena->OnPlayerResurrection( pMover );
			}
#endif
		}
		break;
	}
}

//
//	Warriors' melee combat skills....
//

void	CActionMover::ProcessStateMeleeSkill( DWORD /*dwState*/, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject *pModel = (CModelObject *)pMover->m_pModel;

	int nSkill = pMover->GetActParam(0);

	if( nSkill == SKILL_INDEX( 204, SI_ACR_YOYO_COUNTER ) )	// Siren Strike is an exception.
	{
	}
	else if( nSkill == SKILL_INDEX( 138, SI_BLD_DOUBLESW_SILENTSTRIKE ) )	// Siren Strike is an exception.
	{
		if( pModel->IsEndFrame() )
		{
			ResetState( OBJSTA_ATK_ALL );
			return;
		}
	} 
	else
	{
		if( pModel->m_fFrameCurrent >= (pModel->m_nFrameMax * 0.65f) )	// Use a different method than this when canceling motions!!!!!!!!!!!!!!!!!!!!!
		{
			pModel->m_bEndFrame = TRUE;		// The animation was interrupted midway, so this must be set to TRUE.
			ResetState( OBJSTA_ATK_ALL );
			return;
		}
	}

	if( (g_nProcessCnt & 3) == 0 )
	{
		if( m_nShootCnt > 0 )			// If continuous fire is set
		{
			g_cSkillSystem->OnMeleeSkill( pMover, 0 );	// fire again
			m_nShootCnt--;				// Decrease the count by one.
		}
	}
	

	if( pModel->m_nPause > 0 )
	{
		pModel->m_nPause --;
	} 
	else
	{
		if( pModel->IsAttrHit() )	// Is there a hit attribute in the current frame?
		{
			if( nSkill == SKILL_INDEX( 138, SI_BLD_DOUBLESW_SILENTSTRIKE ) )	// Siren Strike is an exception.
			{
				D3DXVECTOR3 vForce;
				AngleToVectorXZ( &vForce, pMover->GetAngle(), 0.75f );		// Set the forward charging force.
				SetExternalForce( vForce );
			} 
			else if( nSkill == SKILL_INDEX( 152, SI_BIL_KNU_BELIALSMESHING ) )	// Belial Smashing also moves forward.
			{
				D3DXVECTOR3 vForce;
				AngleToVectorXZ( &vForce, pMover->GetAngle(), 0.35f );		// Set the forward charging force.
				SetExternalForce( vForce );
			}

			g_cSkillSystem->OnMeleeSkill( pMover, 0, m_nMotionHitCount );	// Call the mover's handler.
			m_nMotionHitCount++;

#ifdef __CLIENT			
			pModel->m_nPause = 4;	// Frame stop - stop only on the client.
#endif

			if( pMover->GetAct() != OBJACT_USESKILL )	
				return;	// Switched to another command after skill use before the hit point. This situation must not happen.

			int		nSkill = pMover->GetActParam(0);
			OBJID	idTarget = pMover->GetActParam(1);
			UNREFERENCED_PARAMETER( idTarget );

			DWORD	dwLevel = pMover->GetActParam(3);

			SkillProp* pSkillProp = NULL;
			AddSkillProp* pAddSkillProp = NULL;
			BOOL bRet = pMover->GetSkillProp( &pSkillProp, &pAddSkillProp, nSkill, dwLevel, "ProcessStateMeleeSkill" );
			if( bRet == FALSE )
				return;
			
			if( pAddSkillProp->nSkillCount > 0 )		// For magic skills, when there is a projectile count.
			{
				m_nShootCnt = pAddSkillProp->nSkillCount;		// Fire in turn once every xx frames after the casting fire motion.
				m_nShootCnt --;		// One was already fired here, so it is right to subtract one.
			}
		}
	}
}

//
//	During mages' magic attack motions....
//

// During casting motion.
void	CActionMover::ProcessStateMagicCasting( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject *pModel = (CModelObject *)pMover->m_pModel;
	
	if( dwState == OBJSTA_ATK_CASTING1 )	// Raising the arm
	{
		if( pModel->IsEndFrame() )	// If the animation has ended, next.
		{
			pMover->SetMotion( pMover->m_dwMotion + 1, ANILOOP_LOOP, MOP_SWDFORCE | MOP_NO_TRANS | MOP_FIXED );		// To the next motion
//			m_nCount = 0;
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_CASTING2 );
		}
	} 
	else if( dwState == OBJSTA_ATK_CASTING2 )	// In cast time delay
	{
//		if( ++m_nCount >= m_nCastingTime )
		if( m_nCount >= ( m_nCastingTime ) )
		{
			int dwMotion = pMover->m_dwMotion + 1;
		#ifdef __CLIENT
			if( pMover->HasBuffByIk3( IK3_TEXT_DISGUISE ) )
				dwMotion = MTI_ATK1;
		#endif
			pMover->SetMotion( dwMotion, ANILOOP_1PLAY, MOP_SWDFORCE | MOP_NO_TRANS | MOP_FIXED );		// To the next motion
			SetState( OBJSTA_ATK_ALL, OBJSTA_ATK_MAGICSKILL );
		}
	}

#if defined(__CLIENT)
	pModel->m_SparkInfo.m_bUsed  = TRUE;
	pModel->m_SparkInfo.m_v3Color.x = 0.0f;
	pModel->m_SparkInfo.m_v3Color.y = 2.0f;
	pModel->m_SparkInfo.m_v3Color.z = 2.0f;
	pModel->m_SparkInfo.m_nCnt = 0;
	pModel->m_SparkInfo.m_fLerp= 1.0f;
	
	AngleToVectorXZ( &pModel->m_SparkInfo.m_v3SparkDir, pMover->GetAngle(), -1.0f );
#endif //defined(__CLIENT)
}


// New version. - During magic fire motion.
void	CActionMover::ProcessStateMagicSkill( DWORD /*dwState*/, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject* pModel = (CModelObject *)pMover->m_pModel;

	if( pModel->IsEndFrame() )	// If the animation has ended, release the state
	{
		ResetState( OBJSTA_ATK_ALL );
		return;
	}

	if( (g_nProcessCnt & 3) == 0 )
	{
		if( m_nShootCnt > 0 )		// If continuous fire is set
		{
			g_cSkillSystem->OnMagicSkill( pMover, 0 );	// fire again
			m_nShootCnt--;		// Decrease the count by one.
		}
	}

	if( pModel->IsAttrHit() )	// Is there a hit point in the current frame?
	{
		g_cSkillSystem->OnMagicSkill( pMover, 0, m_nMotionHitCount );	// Call the mover's handler.
		m_nMotionHitCount++;
		
		if( pMover->GetAct() != OBJACT_USESKILL )	
			return;	// Switched to another command after skill use before the hit point. This situation must not happen.

		int		nSkill = pMover->GetActParam(0);
		OBJID	idTarget = pMover->GetActParam(1);
		UNREFERENCED_PARAMETER( idTarget );

		DWORD	dwLevel = pMover->GetActParam(3);
		
		SkillProp* pSkillProp = NULL;
		AddSkillProp* pAddSkillProp = NULL;
		BOOL bRet = pMover->GetSkillProp( &pSkillProp, &pAddSkillProp, nSkill, dwLevel, "ProcessStateMagicSkill" );
		if( bRet == FALSE )
			return;
		
		if( pAddSkillProp->nSkillCount > 0 )		// For magic skills, when there is a projectile count.
		{
			m_nShootCnt = pAddSkillProp->nSkillCount;		// Fire in turn once every xx frames after the casting fire motion.
			m_nShootCnt --;		// One was already fired here, so it is right to subtract one.
		}
		
	}
}

//
//		Attack action processing
//
void	CActionMover::ProcessStateAttackMelee( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject* pModel = (CModelObject *)pMover->m_pModel;

	switch( dwState )
	{
	case OBJSTA_ATK1:
	case OBJSTA_ATK2:
	case OBJSTA_ATK3:
	case OBJSTA_ATK4:
	case OBJSTA_ATK5:
		// Release the attack state when the attack motion ends
		if( pMover->IsPlayer() )
		{
			int		nReqLevel = 0;		// Level required to move on to the next combo hit.
			OBJMSG	dwNextMsg = OBJMSG_ATK2;

			switch( dwState )
			{
			case OBJSTA_ATK1:	nReqLevel = 2;		dwNextMsg = OBJMSG_ATK2;	break;
			case OBJSTA_ATK2:	nReqLevel = 8;		dwNextMsg = OBJMSG_ATK3;	break;
			case OBJSTA_ATK3:	nReqLevel = 12;		dwNextMsg = OBJMSG_ATK4;	break;
			case OBJSTA_ATK4:	nReqLevel = 15;		dwNextMsg = OBJMSG_ATK5;	break;
			case OBJSTA_ATK5:	nReqLevel = 999;	dwNextMsg = OBJMSG_ATK1;	break;
			}
			if( pModel->IsEndFrame() )		// The animation has ended. Whether to move on to the combo or not.
			{
#ifdef __WORLDSERVER					
				m_objidHit = NULL_ID;
#endif
				ResetState( OBJSTA_ATK_ALL );
#ifdef __CLIENT
				if( GetMover()->IsActiveMover() )
				{
					if( (pMover->GetLevel() >= nReqLevel) && ((m_dwCtrlMsg & CTRLMSG_LDOWN) || ((CWndWorld *)g_WndMng.m_pWndWorld)->m_bAutoAttack) )	// Next combo hit is possible if job level is X or higher
					{
						PT_ITEM_SPEC pItemProp = pMover->GetActiveHandItemProp();
						if( pItemProp && pItemProp->dwItemKind3 == IK3_YOYO )
						{
							if( dwState == OBJSTA_ATK2 || dwState == OBJSTA_ATK3 || dwState == OBJSTA_ATK4 || dwState == OBJSTA_ATK5 )
								break;
						}

						CMover* pHitObj	= prj.GetMover( m_objidHit );
						if( IsValidObj( (CObj*)pHitObj ) &&		// If the next skill is reserved, end here.
							g_WndMng.m_pWndWorld->GetNextSkill() == NEXTSKILL_NONE
							&& pMover->IsRangeObj( pHitObj, pMover->GetAttackRange( pItemProp != NULL ? pItemProp->dwAttackRange : AR_SHORT ) ) == TRUE )	// Check whether within attackable range.
						{
							
							pMover->DoAttackMelee( pHitObj, dwNextMsg, 0 );
							//int nError	= SendActMsg( dwNextMsg, m_objidHit, MAKELONG( 0, 0 ), MAKELONG( 0, 0 ) );
							//if( nError > 0 )	
							//{
// 								PT_ITEM_SPEC pHandItemProp		= pMover->GetActiveHandItemProp();
// 								FLOAT fVal	= pHandItemProp? pHandItemProp->fAttackSpeed: 0.0F;
							//	g_DPlay.SendMeleeAttack ( dwNextMsg, m_objidHit, MAKELONG( 0, 0 ), MAKELONG( 0, (WORD)nError )/*, fVal*/ );
							//}
							
						}
						else
							m_objidHit = NULL_ID;
					}
				}
#endif	// CLIENT
			}
		} 
		else	
		// monster
		{
#ifdef __CLIENT
			if( pMover->m_dwIndex == OBJECT_INDEX( 164, MI_CLOCKWORK1 ) )
			{
				if( dwState == OBJSTA_ATK3 )
				{
					if( (pMover->m_dwFlag & MVRF_LASERCHARGE) == 0 )	// The laser charging effect has not been created yet.
					{
						// Energy-gathering effect at the forehead.
						CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1611, XI_NPCSP1DIRAMP ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );			
						if( pSfx )
						{
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
					}
				}
			}
			else if( pMover->m_dwIndex == OBJECT_INDEX( 165, MI_BIGMUSCLE ) )
			{
			}
			else if( pMover->m_dwIndex == OBJECT_INDEX( 166, MI_KRRR ) || pMover->m_dwIndex == OBJECT_INDEX( 1554, MI_KRRR2 ) )
			{
			}
			else if( pMover->m_dwIndex == OBJECT_INDEX( 167, MI_MUSHMOOT ) || pMover->m_dwIndex == OBJECT_INDEX( 1552, MI_MUSHMOOT2 ) )
			{
				if( dwState == OBJSTA_ATK3 )
				{
					if( (pMover->m_dwFlag & MVRF_LASERCHARGE) == 0 )	// The laser charging effect has not been created yet.
					{
						// Energy-gathering effect at the forehead.
						CSfxMushmootCharge *pSfx = (CSfxMushmootCharge*)CreateSfx( D3DDEVICE, XI_INDEX( 1747, XI_SKILL_MUSHMOOT_CHARGE ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );
						if( pSfx )
						{
							pSfx->m_nEventPos = 0;
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
					}
				}
				else if( dwState == OBJSTA_ATK4 )
				{
					if( (pMover->m_dwFlag & MVRF_LASERCHARGE) == 0 )	// The laser charging effect has not been created yet.
					{
						CSfxMushmootCharge *pSfx = NULL;
						// Energy-gathering effect at the forehead.
						pSfx = (CSfxMushmootCharge*)CreateSfx( D3DDEVICE, XI_INDEX( 1747, XI_SKILL_MUSHMOOT_CHARGE ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );			
						if( pSfx )
						{
							pSfx->m_nEventPos = 1;
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
						pSfx = (CSfxMushmootCharge*)CreateSfx( D3DDEVICE, XI_INDEX( 1747, XI_SKILL_MUSHMOOT_CHARGE ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );			
						if( pSfx )
						{
							pSfx->m_nEventPos = 2;
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
						pSfx = (CSfxMushmootCharge*)CreateSfx( D3DDEVICE, XI_INDEX( 1747, XI_SKILL_MUSHMOOT_CHARGE ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );			
						if( pSfx )
						{
							pSfx->m_nEventPos = 3;
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
						pSfx = (CSfxMushmootCharge*)CreateSfx( D3DDEVICE, XI_INDEX( 1747, XI_SKILL_MUSHMOOT_CHARGE ), pMover->GetPos(), pMover->GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );			
						if( pSfx )
						{
							pSfx->m_nEventPos = 4;
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
							pMover->m_dwFlag |= MVRF_LASERCHARGE;
						}
					}
				}
			}	
#endif // Client
			if( pMover->m_dwFlag & MVRF_HITCONT )
				pMover->OnAttackMeleeContinue( dwState );

			if( pModel->IsEndFrame() )
			{
				pMover->OnEndMeleeAttack( dwState );
				pMover->m_dwFlag &= (~MVRF_HITCONT);		// Release the flag if the animation has ended.
				pMover->m_dwFlag &= (~MVRF_LASERCHARGE);	// Release the flag if the animation has ended.
				m_objidHit	= NULL_ID;
				ResetState( OBJSTA_ATK_ALL );
#ifdef __CLIENT
				extern CPartsLaser g_Laser;
				g_Laser.m_bActive = FALSE;		// Release the laser when the animation ends (workaround)
#endif
				pMover->m_pActMover->m_nMotionHitCount = 0;
			}
		}
		
		if( pModel->m_nPause > 0 )
		{
#ifdef __CLIENT
			CMover* pHitObj	= prj.GetMover( m_idTarget );

			D3DXVECTOR3 vDist = pMover->GetPos() - CMover::GetActiveMover()->GetPos();
			float fDistSq = D3DXVec3LengthSq( &vDist );
			if( pHitObj && pMover->IsPlayer() && fDistSq < 32.0f * 32.0f )		// Do not create particles for distant ones.
			{
				int i;
				D3DXVECTOR3	vPos = pHitObj->GetPos();

				D3DXVECTOR3 vLocal;
				AngleToVectorXZ( &vLocal, pMover->GetAngle(), 1.0f );		// Create a particle 1 meter away in the motion direction.
				vLocal += pMover->GetPos();
				vPos = vLocal;

				vPos.y += 0.7f;
				D3DXVECTOR3 vVel;
				float	fAngXZ, fAngH;
				float	fSpeed;
				float	fDist;
				float	fMoverAngle = pMover->GetAngle();
				CParticles *pParticles = NULL;

				int nOption = 0;
				int nEffLevel = 0;
				if( pMover->IsActiveMover() )
				{
					FLItemElem *pItemElem = pMover->GetWeaponItem();
					if( pItemElem )
						nOption = pItemElem->GetAbilityOption();
				} else
				{	// Other players have fake items, so take the value from here.
					nOption = pMover->m_aEquipInfo[PARTS_RWEAPON].nOption & 0xFF;
				}

				if( nOption == 10 )
					nEffLevel = 5;
				else if( nOption == 9 )
					nEffLevel = 4;
				else if( nOption == 8 )
					nEffLevel = 3;
				else if( nOption == 7 )
					nEffLevel = 2;
				else if( nOption >= 4 )	// 4 ~ 6
					nEffLevel = 1;
				else 
					nEffLevel = 0;
					
				for( i = 0; i < 1; i ++ )
				{
					fAngXZ = xRandomF(360);
					
					fAngXZ = D3DXToRadian( fAngXZ );
					fAngH = 15.0f + xRandomF(45);
					fAngH = D3DXToRadian( fAngH );
					fSpeed = (0.1f + xRandomF(0.03f));// / 1.0f;
					
					fDist = cosf(-fAngH) * fSpeed;
					vVel.x = sinf(fAngXZ) * fDist;
					vVel.z = -cosf(fAngXZ) * fDist;
					vVel.y = -sinf(-fAngH) * fSpeed;
					if( g_Option.m_bSFXRenderOff != TRUE )
					{
						if( nEffLevel == 5 )
						{
							pParticles = g_ParticleMng.CreateParticle( nEffLevel + xRandom(6), vPos, vVel, CMover::GetActiveMover()->GetPos().y );
						} else
							pParticles = g_ParticleMng.CreateParticle( nEffLevel, vPos, vVel, CMover::GetActiveMover()->GetPos().y );
					}
					if( pParticles )
						pParticles->m_bGravity = TRUE;
				}
			}
#endif // CLIENT
		
		// When the pose count ends, start being pushed back
		// 2006.09.16 raiders blocked. Reason: m_fAccAng of CActionMover is an unused variable
			--pModel->m_nPause; 
//			if( --pModel->m_nPause == 0 )		
//			{
//				if( pHitObj )
//					pHitObj->m_pActMover->m_fAccAng = pMover->GetAngle();				// Pushed in the direction the attacker is facing
//			}
		// Pause > 0 
		}
		else
		{
#if defined(__CLIENT)
			PT_ITEM_SPEC pItemProp = pMover->GetActiveHandItemProp();

			// Unlike a normal melee basic attack, the yoyo
			// fires a projectile based on the Quake (shake) effect
			// and the actual effect processing (damage, effects) is handled in the hit attribute.
			if( pMover->IsPlayer() && pItemProp && pItemProp->dwItemKind3 == IK3_YOYO && pModel->IsAttrQuake() )
			{
				CMover* pHitObj	= prj.GetMover( m_idTarget );
				if( IsInvalidObj(pHitObj) )
					break;

				DWORD dwSfxObj = pItemProp->dwSfxObj2;
				
				if( dwSfxObj == NULL_ID )	
					break;
				
				D3DXVECTOR3 vPos;
				D3DXVECTOR3 vLocal;
				D3DXVECTOR3 vPosSrc   = pMover->GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // Arbitrarily raise the fire point. Workaround 
				D3DXVECTOR3 vPosDest  = pHitObj->GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // Arbitrarily raise the target point. Workaround 
				
				CSfx* pSfx = NULL;
				
				if( pMover->m_dwMotion == MTI_ATK1 )
				{
					pModel->GetHandPos( &vPos, PARTS_RWEAPON, pMover->GetMatrixWorld() );
					pSfx = CreateSfxYoYo( D3DDEVICE, dwSfxObj, vPos, pMover->GetId(), vPosDest );	
					((CSfxItemYoyoAtk*)pSfx)->MakePath(PARTS_RWEAPON);					
				}
				else
				if( pMover->m_dwMotion == MTI_ATK2 )
				{
					pModel->GetHandPos( &vPos, PARTS_LWEAPON, pMover->GetMatrixWorld() );
					pSfx = CreateSfxYoYo( D3DDEVICE, dwSfxObj, vPos, pMover->GetId(), vPosDest );	
					((CSfxItemYoyoAtk*)pSfx)->MakePath(PARTS_LWEAPON);
				}
			}
#endif //__CLIENT

			if( pModel->IsAttrHit() )	// Is there a hit attribute in the current frame?
			{
				pMover->m_dwFlag |= MVRF_HITCONT;
				
				CMover* pHitObj	= prj.GetMover( m_idTarget );
				if( IsValidObj( (CObj*)pHitObj ) && pHitObj->IsLive() )
				{
					// Call handler.
					pMover->OnAttackMelee( dwState, pHitObj );
				}
			} // is hitattr ?

#if defined(__CLIENT)
			if( pModel->IsAttrQuake() )
			{
				if( pMover->m_dwIndex == OBJECT_INDEX( 165, MI_BIGMUSCLE ) || 
					pMover->m_dwIndex == OBJECT_INDEX( 166, MI_KRRR ) || 
					pMover->m_dwIndex == OBJECT_INDEX( 1554, MI_KRRR2 ) ||
					pMover->m_dwIndex == OBJECT_INDEX( 167, MI_MUSHMOOT ) ||
					pMover->m_dwIndex == OBJECT_INDEX( 1552, MI_MUSHMOOT2 ) ||
					pMover->m_dwIndex == OBJECT_INDEX( 1565, MI_GIANTTREEK1 )
					)
					pMover->GetWorld()->m_pCamera->SetQuake( 60, 0.7f );	
			}
#endif // defined(__CLIENT)
			
		}
		break;
	}
}

//
//		During special attack motion.
//
void	CActionMover::ProcessStateAttackSP( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject	*pModel = (CModelObject *)pMover->m_pModel;
	
	switch( dwState )
	{
	case OBJSTA_SP_ATK1:
	case OBJSTA_SP_ATK2:
		if( pModel->IsEndFrame() )
		{
			ResetState( OBJSTA_ATK_ALL );
		}
		if( pModel->IsAttrHit() )			// Is there a hit attribute in the current frame? 
		{
			pMover->OnAttackSP();		// Call the mover's special attack handler.
		}
		break;
	}
}


//
//		Wand attack motion
//
void	CActionMover::ProcessStateAttackMagic( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject	*pModel = (CModelObject *)pMover->m_pModel;
	
	switch( dwState )
	{
	case OBJSTA_ATK_MAGIC1:
		if( pModel->IsEndFrame() )
			ResetState( OBJSTA_ATK_ALL );

		if( pModel->IsAttrHit() )			// Is there a hit attribute in the current frame? 
		{
			pMover->OnAttackMagic();		// Call the mover's wand attack handler.
		}
		break;
	}
}


//
//		Ranged attack motion
//
void	CActionMover::ProcessStateAttackRange( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject	*pModel = (CModelObject *)pMover->m_pModel;
	
	switch( dwState )
	{
	case OBJSTA_ATK_RANGE1:
		// Release the state when the motion ends
		if( pModel->IsEndFrame() )
		{
			ResetState( OBJSTA_ATK_ALL );
		}
		if( pModel->IsAttrHit() )			// Is there a hit attribute in the current frame? 
		{
			pMover->m_dwFlag |= MVRF_HITCONT;	
			CMover* pHitObj	= prj.GetMover( m_idTarget );

			if( IsValidObj( (CObj*)pHitObj ) && pHitObj->IsLive() )
				pMover->OnAttackRange();
		}
		break;
	}

}

