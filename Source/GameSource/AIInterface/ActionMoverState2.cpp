#include "stdafx.h"
#include "ActionMover.h"
#include "..\Common\ParticleMng.h"
#ifdef __CLIENT
#include "..\Common\TailEffectMng.h"
#include "../Neuz/DPClient.h"
#endif
#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "../WorldServer/DPCoreClient.h"
#endif


const float FRIC_AIR = 0.011f;		// Friction coefficient during flight


#ifdef __CLIENT
extern	CDPClient	g_DPlay;
extern int			g_nFlySpeed;
extern int			g_nDrift;

void CreateFlyParticle( CMover *pMover, float fAngX, int nType )
{
	FLOAT fAngXZ, fAngH, fDist, fSpeed;
	D3DXVECTOR3 vVel;
	//D3DXVECTOR3 vPos = pMover->GetPos();
	D3DXVECTOR3 vPos = pMover->GetScrPos();
	if( nType == 0 )
		vPos.y += 0.8f;
	
	fAngXZ = pMover->GetScrAngle();
	fAngXZ += 180.0f; 
	fAngXZ = D3DXToRadian( fAngXZ );
	
	vPos.x += (xRandom(100) / 100.0f) - 0.50f;
	vPos.y += (xRandom(100) / 100.0f) - 0.50f;
	vPos.z += (xRandom(100) / 100.0f) - 0.50f;
	
	for( int i = 0; i < 2; i ++ )
	{
		fAngXZ = (float)(-45.0f + xRandomF(90));
		fAngXZ += pMover->GetScrAngle();
		fAngXZ += 180.0f;
		
		fAngXZ = D3DXToRadian( fAngXZ );
		fAngH = (float)(fAngX + xRandomF(10));
		fAngH = D3DXToRadian( fAngH );
		fSpeed = xRandomF(0.02f);
		
		fDist = cosf(-fAngH) * fSpeed;
		vVel.x = sinf(fAngXZ) * fDist;
		vVel.z = -cosf(fAngXZ) * fDist;
		vVel.y = -sinf(-fAngH) * fSpeed;
		if( nType == 1 ) // For Nimbus cloud.
			g_ParticleMng.CreateParticle( 10 + xRandom(3), vPos, vVel, CMover::GetActiveMover()->GetPos().y + 0.5f );
		else
			g_ParticleMng.CreateParticle( 2 + xRandom(3), vPos, vVel, CMover::GetActiveMover()->GetPos().y + 0.5f );
	}
	
}

void CActionMover::ProcessFlyParticle( float fLenSq )
{
	CMover *pMover = m_pMover;

	// No particles in GM transparent mode.
	if( (pMover->IsMode( TRANSPARENT_MODE ) ) == 0 )
	{
		PT_ITEM_SPEC pRideProp = g_xSpecManager->GetSpecItem( m_pMover->m_dwRideItemIdx );		// Property of the vehicle currently ridden.
		// Flight particle processing.
		if( fLenSq > 0.01f )
		{
			if( (pMover->IsActiveMover() && g_Neuz.m_camera.m_fZoom > 2.0f) || pMover->IsActiveMover() == FALSE )		// Above a certain speed, particles start coming out of the tail.
			{
				int nType = 0;
				if( pRideProp && pRideProp->dwID == ITEM_INDEX( 5800, II_RID_RID_BOR_RIDINGCLOUD ) )
					nType = 1;
				CreateFlyParticle( pMover, pMover->GetScrAngleX(), nType );
			}
		}
		
		if( fLenSq > 0.001f  )
		{
			if( (pMover->IsActiveMover() && g_Neuz.m_camera.m_fZoom > 1.0f) || pMover->IsActiveMover() == FALSE )
			{
				if( pRideProp && pRideProp->dwItemKind3 == IK3_BOARD )		// Only boards have a tail.
				{
					if( m_pTail )
					{
						if( pRideProp->dwID == ITEM_INDEX( 5800, II_RID_RID_BOR_RIDINGCLOUD ) ) // When it is Nimbus cloud
						{
							if( m_pTail->GetType() != 2 )	// If the tail was created and it is not for Nimbus cloud
								m_pTail->ChangeTexture( D3DDEVICE, "etc_Tail2.bmp", 2 );
						} else
						{
							if( m_pTail->GetType() != 1 )	// If the tail was created and it is not for a normal board 
								m_pTail->ChangeTexture( D3DDEVICE, "etc_Tail1.bmp", 1 );	// Replace the texture for a normal board.
						}

							
					}
					if( m_pTail == NULL )	// If not yet allocated, allocate it.
					{
						if( pRideProp->dwID == ITEM_INDEX( 5800, II_RID_RID_BOR_RIDINGCLOUD ) ) // Nimbus cloud...
						{
							m_pTail = (CTailEffectBelt*)g_TailEffectMng.AddEffect( g_Neuz.m_pd3dDevice, "etc_Tail2.bmp", 2 );
						}
						else
						{
							m_pTail = (CTailEffectBelt*)g_TailEffectMng.AddEffect( g_Neuz.m_pd3dDevice, "etc_Tail1.bmp", 1 );
						}
					}
					D3DXVECTOR3	vPos1, vPos2;
					D3DXVECTOR3	vLocal;
					FLOAT		fAngXZ = pMover->GetScrAngle();
					FLOAT		fAngH  = pMover->GetScrAngleX();
					
					AngleToVectorXZ( &vLocal, fAngXZ, -1.0f );

					fAngXZ -= 90.0f;
					if( fAngXZ < 0 )
						fAngXZ += 360.0f;
					AngleToVector( &vPos1, fAngXZ, -fAngH, 0.5f );
					vPos1 += pMover->GetScrPos();

					vPos1 += vLocal;
				
					fAngXZ = pMover->GetScrAngle();
					fAngH  = pMover->GetScrAngleX();
					
					AngleToVectorXZ( &vLocal, fAngXZ, -1.0f );

					fAngXZ += 90.0f;
					if( fAngXZ > 360.0f )
						fAngXZ -= 360.0f;
					AngleToVector( &vPos2, fAngXZ, -fAngH, 0.5f );
					vPos2 += pMover->GetScrPos();
					vPos2 += vLocal;
						
					if( m_pTail )
						m_pTail->CreateTail( vPos1, vPos2 );
				}
			}
		}
	} // When not in transparent mode
}		

void CActionMover::ProcessFlyTracking()
{
	CMover* pMover = m_pMover;

	// Auto-tracking mode. Only g_pPlayer runs it.
	if( pMover->IsActiveMover() && (pMover->m_dwFlag & MVRF_TRACKING) )
	{
		static float s_fTurnAcc = 0, s_fTurnAccH = 0;
		{
			CMover *pTarget = prj.GetMover( pMover->m_idTracking );		// Target to track.
			if( pTarget )
			{
				D3DXVECTOR3	vDist = pTarget->GetPos() - pMover->GetPos();		// Vector to the target with me as origin.
				FLOAT fAngXZ, fAngH;
				
				xGetDegree( &fAngXZ, &fAngH, vDist );		// Get the angle to the target.
				// South is 0 degrees. Clockwise down to -180, counterclockwise up to +180
				// Ignore 3 degrees or less.
				FLOAT fMoverAng = pMover->GetAngle();
				if( fMoverAng > 180.0f )	// Changed the coordinate system to +,- for easier calculation.
					fMoverAng -= 360.0f;
				FLOAT fSubAng = fAngXZ - fMoverAng;
				if( fSubAng > 180.0f )
					fSubAng -= 360.0f;
				else if( fSubAng < -180.0f )
					fSubAng += 360.0f;
				
				if( fSubAng < -3.0f )		// Must turn right.
					s_fTurnAcc = -2.5f;
				else 
				if( fSubAng > 3.0f )	// Must turn left.
					s_fTurnAcc = 2.5f;
				else
					s_fTurnAcc = 0;

				FLOAT fMoverAngX = pMover->GetAngleX();
				FLOAT fSubAngH = fAngH - fMoverAngX;
				if( fSubAngH > 180.0f )
					fSubAngH -= 360.0f;
				else if( fSubAngH < -180.0f )
					fSubAngH += 360.0f;

				if( fSubAngH < -3.0f )
					s_fTurnAccH = -1.5f;
				else
				if( fSubAngH > 3.0f )
					s_fTurnAccH = 1.5f;
				else
					s_fTurnAccH = 0;

				pMover->SetAngle( pMover->GetAngle() + s_fTurnAcc );
				pMover->SetAngleX( pMover->GetAngleX() + s_fTurnAccH );

				if( s_fTurnAcc || s_fTurnAccH )	// Send if the value changes.
					g_DPlay.PostPlayerAngle( TRUE );
			}
		}
	}
}
#endif // __CLIENT

void	CActionMover::ProcessFlyMove( void )
{
#ifdef __CLIENT	
	g_nDrift = 0;									// Clear drift flag 
#endif
	float fLenSq = D3DXVec3LengthSq( &m_vDelta );
	if( fLenSq == 0.0f && (GetStateFlag() & OBJSTAF_ACC ) == 0 )	  
		return;										// Return if in stopped state 

	CMover* pMover = m_pMover;
	FLOAT fAccPwr = m_fAccPower;

#ifdef __CLIENT
	ProcessFlyTracking();
#endif // client
	
	// Turbo mode processing 
	if( (GetStateFlag() & OBJSTAF_TURBO) && (GetStateFlag() & OBJSTAF_ACC) )		// Turbo mode & moving forward
	{
	#ifdef __WORLDSERVER
		pMover->m_tmAccFuel	=  (int)( pMover->m_tmAccFuel - (1000.0f / (float)FRAME_PER_SEC) );		// Reduce by 1/60
	#endif
		if( pMover->m_tmAccFuel <= 0 )				// When the acceleration fuel runs out
		{
			pMover->m_tmAccFuel = 0;
			SendActMsg( OBJMSG_MODE_TURBO_OFF );	// Stop turbo mode 
		#ifdef __WORLDSERVER
			g_xWSUserManager->AddSendActMsg( pMover, OBJMSG_MODE_TURBO_OFF );
		#endif
		}
		else
			fAccPwr *= 1.2f;						// If acceleration fuel remains, turbo mode
	}

#ifdef __CLIENT
	ProcessFlyParticle( fLenSq );
#endif

	// gmpbigsun( 20120802 ) : fix deceleration caused by friction at top speed
	BOOL bMaxSpeed = FALSE;

	// Inertia processing 
	if( fAccPwr > 0.0f )
	{
		// Create force vector
		FLOAT fAngX  = D3DXToRadian( pMover->GetAngleX() );		
		FLOAT fAng   = D3DXToRadian( pMover->GetAngle() );
		FLOAT fDist  = cosf(fAngX) * fAccPwr;		

		D3DXVECTOR3	vAcc;
		vAcc.x = sinf( fAng ) * fDist;
		vAcc.z = -cosf( fAng ) * fDist;
		vAcc.y = -sinf( fAngX ) * fAccPwr;

		// If the angle between the inertia vector and thrust vector is 50 degrees or less, rapid thrust
		if( fLenSq > 0.01f )
		{
			D3DXVECTOR3 vDeltaNorm, vAccNorm;
			D3DXVec3Normalize( &vDeltaNorm, &m_vDelta );
			D3DXVec3Normalize( &vAccNorm, &vAcc );
			float fDot = D3DXVec3Dot( &vDeltaNorm, &vAccNorm );	

			if( fDot < 0.633319f )					// Previous code: cosf(70.0f) is roughly 50 degrees 
			{
				vAcc *= 2.0f;						
				m_vDelta *= 0.985f;
			#ifdef __CLIENT
				g_nDrift = 1;
				
				if( ! ( pMover->IsMode( TRANSPARENT_MODE ) ) )		// Render only when not transparent.
				{	
					if( (g_nProcessCnt & 3) == 0 )
						CreateSfx( g_Neuz.m_pd3dDevice, XI_INDEX( 1005, XI_NAT_DUST_RUN ), pMover->GetPos() );
				}
			#endif
			}
		}
			
		fLenSq = D3DXVec3LengthSq( &m_vDelta );		// 1/60 sec speed
		float fMaxSpeed = 0.3f;
		if( GetStateFlag() & OBJSTAF_TURBO )		// In turbo mode, MAX speed is 1.1x
			fMaxSpeed *= 1.1f;
			
		if( fLenSq < (fMaxSpeed * fMaxSpeed) )		// Do not exceed a certain speed.
			m_vDelta += vAcc;						// Inertia vector += thrust vector
		else
			bMaxSpeed = TRUE;

	}


	if( FALSE == bMaxSpeed )
		m_vDelta *= (1.0f - FRIC_AIR);					// Reduction due to friction  

	// raiders - Avoid calculating small values for numerical stability.
	fLenSq = D3DXVec3LengthSq( &m_vDelta );
	if( m_fAccPower == 0.0f && fLenSq < 0.0002f * 0.0002f )		
	{
		fLenSq = 0;
		m_vDelta = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );		
		RemoveStateFlag( OBJSTAF_ACC );				// Release acceleration state 
	}

#ifdef __CLIENT
	if( pMover->IsActiveMover() )
	{
		float fSpeedTemp = (sqrt(fLenSq) * 60.0f) * 60.0f * 60.0f;
	//	g_nFlySpeed = (int)( (sqrt(fLenSq) * 60.0f) * 60.0f * 60.0f );
		g_nFlySpeed	= (int)( fSpeedTemp / 200.0f );
	}
#endif
}

//
//	State process
//	Avoid calling pMover->SetMotion here if possible
//	Broom flight mode
//
void	CActionMover::ProcessStateFly( CMover* pMover, DWORD dwState, float /*fSpeed*/ )
{
	int nParam = 0;
	float fAng = pMover->GetAngleX();
	CModelObject* pModel = (CModelObject*)pMover->m_pModel;

	PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( m_pMover->m_dwRideItemIdx );
	if( pItemProp == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s, m_dwRideItemIdx == %d" ), m_pMover->m_szName, m_pMover->m_dwRideItemIdx );
		return;
	}

	switch( dwState )
	{
	// Idle in place / stop
	case OBJSTA_STAND:
		m_fAccPower = 0;		// No more force is applied in idle/stop state.
		if( GetState() & OBJSTA_ATK_ALL )	break;
		if( GetState() & OBJSTA_TURN_ALL )	break;
		if( GetState() & OBJSTA_DMG_ALL )	break;
		{
			if( pMover->SetMotion( pItemProp->dwUseMotion + MTA_FSTAND1, ANILOOP_LOOP, MOP_FIXED ) == TRUE )		// Idle state
				if( pMover->m_pRide )	
					pMover->m_pRide->m_fFrameCurrent = 0;
		}
		break;

	// Forward
	case OBJSTA_FMOVE:
		// Get the thrust from the index of the item the mover is riding.
		m_fAccPower = pItemProp->fFlightSpeed * 0.75f;

		if( GetState() & OBJSTA_ATK_ALL )	break;
		if( GetState() & OBJSTA_TURN_ALL )	break;
		{
			if( pMover->SetMotion( pItemProp->dwUseMotion + MTA_FRUNNING1, ANILOOP_LOOP, MOP_FIXED ) == TRUE )		// Idle state
				if( pMover->m_pRide )		
					pMover->m_pRide->m_fFrameCurrent = 0;
		}
		break;

	// Turn left/right
	case OBJSTA_LTURN:
		{
			float fTurnAng = m_fTurnAngle;
			if( (GetStateFlag() & OBJSTAF_ACC) == 0 )		// Turns twice as fast when not accelerating.
				fTurnAng *= 2.5f;
			pMover->AddAngle( fTurnAng );
		}
		if( IsActAttack() )	break;
		pMover->SetMotion( pItemProp->dwUseMotion + MTA_FLTURN1, ANILOOP_LOOP, MOP_FIXED );
		break;

	case OBJSTA_RTURN:
		{
			float fTurnAng = m_fTurnAngle;
			if( (GetStateFlag() & OBJSTAF_ACC) == 0 )		// Turns twice as fast when not accelerating.
				fTurnAng *= 2.5f;
			pMover->AddAngle( -fTurnAng );
		}
		if( IsActAttack() )	break;
		pMover->SetMotion( pItemProp->dwUseMotion + MTA_FRTURN1, ANILOOP_LOOP, MOP_FIXED );
		break;

	case OBJSTA_LOOKUP:
		if( fAng > -45.0f )
			pMover->AddAngleX( -pItemProp->fFlightTBAngle );
		break;

	case OBJSTA_LOOKDOWN:
		if( fAng < 45.0f )
			pMover->AddAngleX( pItemProp->fFlightTBAngle );
		break;

	//--------- Attack ---------------------------
	case OBJSTA_ATK1:
	case OBJSTA_ATK2:
	case OBJSTA_ATK3:
	case OBJSTA_ATK4:
	case OBJSTA_ATK5:
		ProcessStateAttackMeleeFly( dwState, nParam );
		break;

	case OBJSTA_ATK_MAGIC1:		// Ranged wand attack.
		ProcessStateAttackMagic( dwState, nParam );
		break;

	//----------- Damage -------------------------
	case OBJSTA_DMG:
		if( pModel->IsEndFrame() )	
			ResetState( OBJSTA_DMG_ALL );
		break;

	case OBJSTA_DEAD:	// Lying dead state
#ifdef __WORLDSERVER
		if( !pMover->IsPlayer() ) 
		{
			m_nDeadCnt--;
			if( m_nDeadCnt < 0 )
			{
				SetState( OBJSTA_DMG_ALL, OBJSTA_DISAPPEAR );	// Switch to disappearing state
				m_nCount = 0;
			}
		}
#endif
		break;
	}
}

//
//		In-flight attack action processing
//
void	CActionMover::ProcessStateAttackMeleeFly( DWORD dwState, int /*nParam*/ )
{
	CMover* pMover = m_pMover;
	CModelObject	*pModel = (CModelObject *)pMover->m_pModel;
	
	switch( dwState )
	{
	case OBJSTA_ATK1:
		if( pModel->IsEndFrame() )
			ResetState( OBJSTA_ATK_ALL );

		if( pModel->m_nPause > 0 )
		{
			--pModel->m_nPause;
		} 
		else
		{
			if( pModel->IsAttrHit() )
			{
				CMover* pHitObj	= prj.GetMover( m_objidHit );
				if( IsInvalidObj( pHitObj ) || pHitObj->IsDie() )	// Cancel if the target is invalid or dead
					return;

				BOOL bSuccess = pHitObj->m_pActMover->SendDamage( AF_GENERIC, pMover->GetId() );
				if( bSuccess == FALSE )
					return;
#ifdef __CLIENT
				PT_ITEM_SPEC pItemProp = pMover->GetActiveHandItemProp();
				if( pItemProp != NULL )
				{
					D3DXVECTOR3 v = pMover->GetPos();
					PLAYSND( pItemProp->dwSndAttack1, &v );
				}
#endif

				if( GetMover()->IsPlayer() )
				{
					pModel->m_nPause = 5;	// Frame stop
				}
				else
				{
					pModel->m_nPause = 0;	// Monsters do not stop
					pHitObj->m_pModel->m_nPause = 0;
				}
					
			}
		}
		break;
	}
}
