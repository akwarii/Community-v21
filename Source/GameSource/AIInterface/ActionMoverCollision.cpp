#include "stdafx.h"
#include "ActionMover.h"


BOOL CanCollisionFly( CMover* pMover )
{
#ifdef __CLIENT
	if( CObj::m_bCollision && (pMover->IsActiveMover() || pMover->IsEmptyDest()) )
		return TRUE;
#else
	if( pMover->IsNPC() || pMover->IsEmptyDest() )
		return TRUE;
#endif
	return FALSE;
}

//
//
//
BOOL CActionMover::ProcessCollisionFly( D3DXVECTOR3 *pPos )
{
	if( m_fAccPower == 0.0f && m_vDeltaAccu == D3DXVECTOR3( 0.0f, 0.0f, 0.0f ) )	// Stopped state?
		return FALSE;

	CMover*		pMover = m_pMover;
	D3DXVECTOR3	vStart = *pPos;
	D3DXVECTOR3 vDelta = m_vDeltaAccu;
	CWorld*		pWorld = GetWorld();

	pMover->SetIAObjLink( NULL );
	vStart.y += 0.5f;				// vStart ground coordinate + 0.5 = broom height
	
	BOOL fResult = FALSE;
	if( CanCollisionFly( pMover) )
	{
		D3DXVECTOR3 vDir = m_vDeltaAccu;
	#ifdef __WORLDSERVER
		vDir *= 0.25f;
	#endif
		float fLen = D3DXVec3Length( &vDir );		// First get the length of the movement direction vector.
		if( fLen > 0.001f )
		{
			FLOAT fR = 1.0f;
			if( fLen < 0.65f )							// If this length is shorter than 0.65f
			{
				fR = 0.65f / fLen;						// Calculate how many times smaller it is
				vDir *= fR;								// and stretch the vector by that much.
			}
			fResult	= pWorld->ProcessCollisionReflection( &vDelta, vStart, vDir, 0 );
			if( fResult )	
			{
				vDelta /= fR;
				vDelta *= 0.7f;
				m_vDelta = vDelta;
			}
		}
	}

	// 1. Add y axis
	pPos->y += vDelta.y;

	// 2. Add x axis
	pPos->x += vDelta.x;
	pWorld->ClipX( pPos->x );
	int nAttr = pWorld->GetHeightAttribute( pPos->x, pPos->z );		// Read the attributes of the position to move to.
	switch( nAttr )
	{
	case HATTR_NOMOVE:	// Movement prohibited.
		pPos->x -= vDelta.x;		// If the place to move to is a no-movement zone, subtract the coordinates back
		break;
	}

	// 3. Add z axis
	pPos->z += vDelta.z;
	pWorld->ClipZ( pPos->z );
	if( pWorld->m_bFly )
		nAttr = pWorld->GetHeightAttribute( pPos->x, pPos->z );		
	else
		nAttr = HATTR_NOFLY;

	switch( nAttr )
	{
	case HATTR_NOMOVE:	// Movement prohibited.
		pPos->z -= vDelta.z;		// If the place to move to is a no-movement zone, subtract the coordinates back
		break;
	case HATTR_DIE:		// Die when entering this area.
		pMover->DoDie( NULL );
		break;
	case HATTR_NOFLY:	// Flying prohibited - flying mode is automatically released.
		pPos->x -= vDelta.x;
		pPos->z -= vDelta.z;		// If the place to move to is a no-movement zone, subtract the coordinates back
		pPos->y -= vDelta.y;
		pMover->UnequipRide();
		break;
	}

	m_fCurrentHeight = pWorld->GetFullHeight( D3DXVECTOR3(pPos->x, pPos->y + 1.0f, pPos->z) );

	if( pPos->y > pWorld->m_fMaxHeight )
		pPos->y = pWorld->m_fMaxHeight;
	else
	{
		LPWATERHEIGHT pWaterHeight = pWorld->GetWaterHeight( *pPos );
		if( pWaterHeight && pWaterHeight->byWaterTexture == WTYPE_CLOUD && m_fCurrentHeight == 0.0f )	
		{
			if( pPos->y < pWorld->m_fMinHeight )		
				pPos->y = pWorld->m_fMinHeight;
		}
		else
		{
			if( pPos->y < m_fCurrentHeight )		
			{
				pPos->y = m_fCurrentHeight;
				fResult = TRUE;
			}
		}
	}

	return fResult;
}


//
//
//
BOOL CActionMover::ProcessCollisionGround( D3DXVECTOR3 *pPos )
{
	CMover*			pMover = m_pMover;
//	CModelObject	*pModel = (CModelObject *)pMover->m_pModel;
	D3DXVECTOR3		vDelta = m_vDeltaAccu;
	BOOL			fResult = FALSE;
	CWorld*			pWorld = GetWorld();

	if( m_bMove )	
	{
		D3DXVECTOR3	vKneePos, vDeltaXZ ;
		
		vKneePos = *pPos;	
		vKneePos.y += 0.4f;		// Knee height
		vDeltaXZ = vDelta;	
		vDeltaXZ.y = 0;			// Take only the horizontal component from the movement vector


		//gmpbigsun : collision test-------------------------------------------------------------------------------
		float COLL_TEST_DIR = 6.5f;

#ifdef __BS_ADJUST_COLLISION

		if( pMover == g_pPlayer )		//If it is the player character
		{
			COLL_TEST_DIR = 30.0f;

			DWORD dwMoveState = GetMoveState( );

#ifdef KEYBOARD_SET	
				if ( pMover->IsMode( OLD_KEYBOARD_MODE ) )
				{
					if( OBJSTA_FMOVE == dwMoveState )	
					{
						if( !IsStateFlag( OBJSTAF_WALK ) ) 
							COLL_TEST_DIR = 8.0f;
					}
				}
				else
				{
					if ( (dwMoveState == OBJSTA_FMOVE)
					|| (dwMoveState == OBJSTA_BMOVE) 
					|| (dwMoveState == OBJSTA_LEFT)
					|| (dwMoveState == OBJSTA_RIGHT)
					|| (dwMoveState == OBJSTA_LMOVE)
					|| (dwMoveState == OBJSTA_RMOVE) ) 
					{
						if( !IsStateFlag( OBJSTAF_WALK ) ) 
							COLL_TEST_DIR = 8.0f;
					}
				}
#else
			if( OBJSTA_FMOVE == dwMoveState )	
			{
				if( !IsStateFlag( OBJSTAF_WALK ) ) 
					COLL_TEST_DIR = 8.0f;
			}
#endif	// KEYBOARD_SET	
		}
#endif

		vDeltaXZ *= COLL_TEST_DIR;
	#ifdef __X15
		vDeltaXZ /= 4.0f;		// When the server runs at 15 frames, vDeltaXZ also becomes 4 times larger. So it must be reduced.
	#endif
	
		// Given the current position and movement vector,
		// check for collision with the background and calculate the changed movement vector.
		BOOL bColl	= TRUE;
		if( pMover->IsNPC() && (pMover->GetIndex() >= OBJECT_INDEX( 720, MI_PET_LAWOLF ) && pMover->GetIndex() <= OBJECT_INDEX( 749, MI_PET_LASTINDEX )) )
		{
			bColl = FALSE;		// Pure pets that have not used a transformation item do not do collision checks with objects.
		}

//sun: 9,	//__AI_0509
		if( pMover->IsNPC() && ( pMover->GetSpeedFactor() > 1.9F || pMover->m_dwAIInterface == AII_PET ) )	// If recalling
		{
			// Perform collision checks when a force like knockback is applied
			if( pMover->m_pActMover->m_vDeltaE.x == 0 && pMover->m_pActMover->m_vDeltaE.y == 0 && pMover->m_pActMover->m_vDeltaE.z == 0 )
				bColl = FALSE;
		}

#ifdef __CLIENT
		if( pMover->GetId() == NULL_ID )	//sun: 9, 9-10th pet // If it is an object created only on the client,
			bColl	= FALSE;
#endif	// __CLIENT

		bColl = TRUE;

		if( CObj::m_bCollision && bColl ) 
		{
			float fLen = D3DXVec3Length( &vDeltaXZ );		// First get the length of the movement direction vector.
			if( fLen != 0.0f )
			{	/*
				FLOAT fR = 1.0f;
				if( fLen < 0.65f )							// If this length is shorter than 0.65f
				{
					fR = 0.65f / fLen;						// Calculate how many times smaller it is
					vDeltaXZ *= fR;							// Stretch the vector by that much.
				}*/
#ifdef __LAYER_1015
				fResult	= pWorld->ProcessCollision( &vDeltaXZ, vKneePos, vDeltaXZ, 0, pMover->GetLayer() );
#else	// __LAYER_1015
				fResult	= pWorld->ProcessCollision( &vDeltaXZ, vKneePos, vDeltaXZ, 0 );
#endif	// __LAYER_1015
				//vDeltaXZ /= fR;								// After the collision calculation is done, restore the vector length.
			}
		}

	#ifdef __X15
		vDeltaXZ *= 4.0f;	
	#endif
		vDeltaXZ /= COLL_TEST_DIR;

#ifdef __BS_CONSOLE
		if( pMover == g_pPlayer )
			vDeltaXZ *= gConsole()->_fSpeedMul;
#endif

	//sun: 11, collision issue fix
		if(fResult && (D3DXVec3Length(&vDeltaXZ) > 0.15f))
		{
			vDeltaXZ.y = m_vDeltaAccu.y = m_vDelta.y = 0;
			m_vDelta.x = vDeltaXZ.x;
			m_vDelta.z = vDeltaXZ.z;
		}
	
		BOOL bCollision = FALSE;

		// Add x axis
		pPos->x += vDeltaXZ.x;
		pWorld->ClipX( pPos->x );
		int nAttr = pWorld->GetHeightAttribute( pPos->x, pPos->z );		// Read the attributes of the position to move to.
		switch( nAttr )
		{
		case HATTR_NOWALK:	// Walking prohibited
		case HATTR_NOMOVE:	// Movement prohibited.
			if( pMover->GetIAObjLink() == NULL )	// While riding a ship, ground attributes are ignored.
			{
				pPos->x -= vDeltaXZ.x;		// If the place to move to is a no-movement zone, subtract the coordinates back
				bCollision = TRUE;
			}
			break;
		}

		// Add z axis
		pPos->z += vDeltaXZ.z;
		pWorld->ClipZ( pPos->z );	
		nAttr = pWorld->GetHeightAttribute( pPos->x, pPos->z );		// Read the attributes of the position to move to.
		switch( nAttr )	
		{
		case HATTR_NOWALK:	// Walking prohibited
		case HATTR_NOMOVE:	// Movement prohibited.
			if( pMover->GetIAObjLink() == NULL )
			{
				pPos->z -= vDeltaXZ.z;
				bCollision = TRUE;
			}
			break;
		case HATTR_DIE:		// Die when entering this area. - die must be checked after both x and z have been added.
			pMover->DoDie( NULL );
			break;
		}
		
	#ifdef __WORLDSERVER
		if( bCollision )
			pMover->PostAIMsg( AIMSG_COLLISION );
	#endif
	} // if( m_bMove )

	// Correction (post-processing) after adding coordinates
	if( GetDmgState() == OBJSTA_DISAPPEAR )		// No terrain collision check while dying and fading away.
		return fResult;

	if( vDelta.y < 0.0f )		// Coordinate went down
	{
		if( m_bGround == 1 )	// The state of simply standing on the ground (m_bGround == 1) needs no additional collision check.
			return fResult;

		// Draw a line downward from the character's head, and if something is hit, calculate and apply a slide with an appropriate value.
		// If nothing is hit it is floating in the air, so just do pPos->y += delta.y and calculate with the h value.
		// However, the slide calculation applies only when the surface is tilted beyond a certain angle. Otherwise all slopes would be slippery and unclimbable.
		// Slide is added only when it actually touches the ground.

		D3DXVECTOR3 vSlide( 0.0f, 0.0f, 0.0f );		// slide vector
		CObj *pObjColl = NULL;
		FLOAT h = pWorld->ProcessUnderCollision( &vSlide, &pObjColl, D3DXVECTOR3( pPos->x, pPos->y + 1.0f, pPos->z ) );
		m_fCurrentHeight = h;

		pPos->y += vDelta.y;
		
		BOOL bLanding = FALSE;
		if( GetJumpState() == OBJSTA_SJUMP3 )	// When in descending motion state
		{
 			if( pPos->y < h )	// When it touches the ground
				bLanding = TRUE;
		} 
		else	
		{
			// State where only the coordinate was going down ( going down a slope, or fell while walking )
			if( pPos->y - 0.25f > h )		// If it is still higher than the ground even after checking xx points further below the soles of the feet
			{
				if( vDelta.y < -0.1f )		// Descending motion only when the falling speed is greater than 0.x. A slight fall just lowers the coordinate.
				{
					//sun: 11, Gathering system
					if( (GetState() & OBJSTA_COLLECT)== 0 )
						if( pMover->IsPlayer() && !( GetDmgState() & OBJSTA_DMG_FLY_ALL ) )			//Monsters have no descent animation
							SetJumpState( OBJSTA_SJUMP3 );		// Switch to descent state

					pMover->OnActDrop();				// Event call
				}
			} 
			else				// If there is ground within 0.25 below the feet, just attach the soles.
				bLanding = TRUE;
		} 
		
		if( bLanding )			// Landing?
		{
			BOOL bReturn	= pMover->IsNPC() && pMover->GetSpeedFactor() > 1.9F;
			if( vSlide.y
				&& !bReturn
				)
			{
				*pPos = vSlide;
				m_bGround = 2;	// Touched the ground but is sliding.
			#ifdef __WORLDSERVER
				pMover->PostAIMsg( AIMSG_COLLISION );
			#endif
			} 
			else
			{
				pPos->y = h;
				m_bGround = 1;	// Not sliding.
			}

			if( pObjColl )
			{
				if( pObjColl->GetType()	== OT_SHIP )	// If the object landed on is a SHIP
					pMover->OnActIALanding( pObjColl, *pPos );
				else
					pMover->SetIAObjLink( NULL );
			} 
			else
				pMover->SetIAObjLink( NULL );	// If landed but not on an object, it is considered to have gotten off the IA.
			
			m_vDelta.y = 0;
		}
	} 
	else if( vDelta.y > 0 )			// Coordinate went up
	{
		FLOAT h = 65535.0f;			// Ceiling height at the pPos position

		D3DXVECTOR3 vTmp = *pPos;
		vTmp.y			+= 1.5f;
		if( pMover->IsPlayer() )
		{
			h = pWorld->GetOverHeightForPlayer( vTmp, pMover );
		}
		else
		{
			h = pWorld->GetOverHeight( vTmp, pMover );
		}
			
		pPos->y += vDelta.y;		// Add momentum
		if( pPos->y + 1.5f > h )	// If the head touches the ceiling
		{
			pPos->y = h - 1.5f ;	// Correct y coordinate
			m_vDelta.y = -0.01f;	// Stop ascending
			fResult = TRUE;			// Collision
		}
	}
	
	return fResult;
}

