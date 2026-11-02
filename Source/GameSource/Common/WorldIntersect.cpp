#include "stdafx.h"

#include "housing.h"	//sun: 13, Housing system

#include "GuildHouse.h"



#ifdef __WORLDSERVER
#include "../worldserver/FLMapGrid.h"
#include "../worldserver/LinkMap.h"

#endif //__WORLDSERVER

//
//	Calculate the terrain height at the vPos point.  Includes both terrain and background objects.
//
FLOAT CWorld::GetFullHeight( const D3DXVECTOR3& vPos )
{
	static D3DXVECTOR3 vDir( 0.0f, -2000.0f, 0.0f );	// 2000 downward
	D3DXVECTOR3 vEnd = vPos + vDir;
	D3DXVECTOR3 vIntersect;
	FLOAT fDist, fDistMin = 4194304.0f;

	CObj* pObj;
	CObj* pMinObj = NULL;
	CModel* pModel;
	int nRange = 0;

	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		pModel = pObj->m_pModel;
		if( pModel->IsTouchOBB_Line( vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
		{
			vIntersect -= vPos;							// Vector relative to vPos
			fDist = D3DXVec3LengthSq( &vIntersect );	// Relative distance
			if( fDist < fDistMin )						// A closer one may exist, so single out the closest object.
			{
				fDistMin = fDist;
				pMinObj = pObj;
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP
	
	
	if( pMinObj )	// Is there a closest object hit by the ray	
	{
		pModel = pMinObj->m_pModel;
		// Detailed check with ray and triangles
	#ifdef __CPU_UTILDOWN_060502
		D3DXVECTOR3	*pTris[3];
		((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTris, vPos, vEnd, pMinObj->GetMatrixWorld(), &fDist );
		if( *pTris )
		{
			D3DXVECTOR3 v = vPos + fDist * vDir;

#if 0		//gmpbigsun: The code below is the correct method but hurts performance, so the cost is too high to cover designers' mistakes
			//gmpbigsun( 20110729 ) : Even if the closest object is found, if it is lower than the ground, the ground height must be returned.
			float fLandHeight = GetLandHeight( vPos.x, vPos.z );

			if( v.y < fLandHeight )
				return fLandHeight;
#endif

			return v.y;
		}
	#else
		D3DXVECTOR3 *pTri = pModel->IntersectRayTri( vPos, vDir, pMinObj->GetMatrixWorld(), &vIntersect, &fDist );
		if( pTri )
			return vIntersect.y;
	#endif
	}
	return GetLandHeight( vPos.x, vPos.z );
}

//sun: 13, Housing system
#ifdef __CLIENT
// Find an object with the given name in the map where the current character is located
CObj *CWorld::GetObjByName(TCHAR* ObjName)
{
	CObj* pObj;
	if(g_pPlayer)
	{
		//FOR_LINKMAP( this, g_pPlayer->m_vPos, pObj, 0, CObj::linkStatic, nDefaultLayer )
		FOR_LINKMAP_COLLISION( this, g_pPlayer->m_vPos, pObj, 0, CObj::linkStatic, nDefaultLayer )
		{
			char* pString = ((CModelObject *)pObj->m_pModel)->GetObject3D()->m_szFileName;
			if( strcmp(ObjName, pString) == 0 )
			{
				return pObj;
			}
		}
		END_LINKMAP_COLLISION
		//END_LINKMAP
	}
	
	return NULL;
}

void CWorld::ForceTexture(LPDIRECT3DTEXTURE9 pNewTex)
{
	for( int i = 0; i < m_nLandWidth * m_nLandHeight; i++)
	{
		if(m_apLand[ i ]) m_apLand[ i ]->ForceTexture(pNewTex);
	}

}


BOOL	CWorld::ProcessObjCollision(D3DXVECTOR3 vPos, CObj* pTargetObj, CObj* pWallObj)
{
	// gmpbigsun: This function is a collision detection function dedicated to housing
	CObj	*pObj	= NULL;

	if( TestOBBIntersect( &pWallObj->m_OBB, &pTargetObj->m_OBB ) )  // Failing the collision with a wall means leaving the room..
	{
		if( TestTriIntersect( pWallObj, pTargetObj ) )
			return TRUE;
	}
	else
		return TRUE;		// out of room


	// Test object intersection per polygon
	int nRange = OLD_MPU / m_iMPU;					// gmpbigsun: If MPU is 4 or less, the range values must be corrected.
	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkDynamic, 0 )
	{
		if( pObj->GetType() == OT_CTRL )
		{
			if( ((CCtrl*)pObj)->GetId( ) != GuildHouse->m_dwSelectedObjID )		//gmpbigsun: Hmm, in the case of reinstallation, the copy bypasses collision with the original
			{
				if(pObj != pTargetObj)
				{
					// Test between object OBBs
					if(TestOBBIntersect(&pObj->m_OBB, &pTargetObj->m_OBB))
						return TRUE;
				}
			}
		}
	}
	END_LINKMAP
	
// 	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, 0)
// 	{
// 		if(pWallObj == pObj)
// 		{
// 			// pWallObj is a special box wrapping the entire wall, so failing collision means being outside the room
// 			if(TestOBBIntersect(&pObj->m_OBB, &pTargetObj->m_OBB))
// 			{
// 				if(TestTriIntersect(pObj, pTargetObj))
// 						return TRUE;	
// 			}
// 			else	
// 				return TRUE;
// 		}
// 	}
// 	END_LINKMAP

	return FALSE;
}

BOOL	CWorld::TestTriIntersect(CObj* pWallObj, CObj* pTargetObj)
{
	//gmpbigsun(20101021): Replaced SimpleTriIntersect->TriIntersect_BBOX
	if( ((CModelObject*)pWallObj->m_pModel)->GetObject3D()->TriIntersect_BBOX(pWallObj->GetMatrixWorld(), pTargetObj, pTargetObj->GetMatrixWorld()))
		return TRUE;

	// old codes
	//GMOBJECT* pTargetGm;

	//if(((CModelObject*)pTargetObj->m_pModel)->GetObject3D()->m_CollObject.m_Type != GMT_ERROR)
	//{
	//	// If there is a collision object, use the collision object
	//	pTargetGm = &((CModelObject*)pTargetObj->m_pModel)->GetObject3D()->m_CollObject;
	//}
	//else
	//	pTargetGm = ((CModelObject*)pTargetObj->m_pModel)->GetObject3D()->GetGMOBJECT();

	//if( ((CModelObject*)pWallObj->m_pModel)->GetObject3D()->SimpleTriIntersect(pWallObj->GetMatrixWorld(), pTargetGm, pTargetObj->GetMatrixWorld()))
	//return TRUE;
	
	return FALSE;

}

BOOL	CWorld::TestOBBIntersect(BBOX* BoxA, BBOX* BoxB)
{
	float		fReal[3][3];
	float		ra, rb, t;
	long		i, k;
	D3DXVECTOR3 vDist = BoxB->Center - BoxA->Center;	// Line between the two boxes
	float		fTrans[3]; 

 	for( i = 0; i < 3; ++i )			//If there is no backface, Extent becomes negative. It would be better to fix it at export time...
 	{
		if( BoxA->Extent[i] < 0 )
 			BoxA->Extent[i] = -( BoxA->Extent[i] );
		if( BoxB->Extent[i] < 0 )
 			BoxB->Extent[i] = -( BoxB->Extent[i] );
 	}

	for( i = 0; i < 3; ++i)	fTrans[i] = D3DXVec3Dot(&vDist, &BoxA->Axis[i]);
	//Compute the rotation matrix
	for( i=0 ; i<3 ; i++ )
		for( k=0 ; k<3 ; k++ )
		{
			fReal[i][k] = D3DXVec3Dot(&BoxA->Axis[i], &BoxB->Axis[k]); 
		}
	
	//Compute the basis vectors of box A
	for( i=0 ; i<3 ; i++ )
	{
		ra = BoxA->Extent[i];
		rb = BoxB->Extent[0]*fabs(fReal[i][0]) + BoxB->Extent[1]*fabs(fReal[i][1]) + BoxB->Extent[2]*fabs(fReal[i][2]);
		t = fabs( fTrans[i] );
		if( t > ra + rb )	return FALSE;
	}

	//Compute the basis vectors of box B
	for( k=0 ; k<3 ; k++ )
	{
		ra = BoxA->Extent[0]*fabs(fReal[0][k]) + BoxA->Extent[1]*fabs(fReal[1][k]) + BoxA->Extent[2]*fabs(fReal[2][k]);
		rb = BoxB->Extent[k];
		t = fabs( fTrans[0]*fReal[0][k] + fTrans[1]*fReal[1][k] + fTrans[2]*fReal[2][k] );
		if( t > ra + rb )	return FALSE;
	}

	//Compute the cross products
	ra = BoxA->Extent[1]*fabs(fReal[2][0]) + BoxA->Extent[2]*fabs(fReal[1][0]);
	rb = BoxB->Extent[1]*fabs(fReal[0][2]) + BoxB->Extent[2]*fabs(fReal[0][1]);
	t = fabs( fTrans[2]*fReal[1][0] - fTrans[1]*fReal[2][0] );

	if( t > ra + rb )	return FALSE;

	//L = A0 x B1
	ra = BoxA->Extent[1]*fabs(fReal[2][1]) + BoxA->Extent[2]*fabs(fReal[1][1]);
	rb = BoxB->Extent[0]*fabs(fReal[0][2]) + BoxB->Extent[2]*fabs(fReal[0][0]);
	t = fabs( fTrans[2]*fReal[1][1] - fTrans[1]*fReal[2][1] );

	if( t > ra + rb )	return FALSE;

	//L = A0 x B2
	ra = BoxA->Extent[1]*fabs(fReal[2][2]) + BoxA->Extent[2]*fabs(fReal[1][2]);
	rb = BoxB->Extent[0]*fabs(fReal[0][1]) + BoxB->Extent[1]*fabs(fReal[0][0]);
	t = fabs( fTrans[2]*fReal[1][2] - fTrans[1]*fReal[2][2] );

	if( t > ra + rb )	return FALSE;

	//L = A1 x B0
	ra = BoxA->Extent[0]*fabs(fReal[2][0]) + BoxA->Extent[2]*fabs(fReal[0][0]);
	rb = BoxB->Extent[1]*fabs(fReal[1][2]) + BoxB->Extent[2]*fabs(fReal[1][1]);
	t = fabs( fTrans[0]*fReal[2][0] - fTrans[2]*fReal[0][0] );

	if( t > ra + rb )	return FALSE;

	//L = A1 x B1
	ra = BoxA->Extent[0]*fabs(fReal[2][1]) + BoxA->Extent[2]*fabs(fReal[0][1]);
	rb = BoxB->Extent[0]*fabs(fReal[1][2]) + BoxB->Extent[2]*fabs(fReal[1][0]);
	t = fabs( fTrans[0]*fReal[2][1] - fTrans[2]*fReal[0][1] );

	if( t > ra + rb )	return FALSE;

	//L = A1 x B2
	ra = BoxA->Extent[0]*fabs(fReal[2][2]) + BoxA->Extent[2]*fabs(fReal[0][2]);
	rb = BoxB->Extent[0]*fabs(fReal[1][1]) + BoxB->Extent[1]*fabs(fReal[1][0]);
	t = fabs( fTrans[0]*fReal[2][2] - fTrans[2]*fReal[0][2] );

	if( t > ra + rb )	return FALSE;

	//L = A2 x B0
	ra = BoxA->Extent[0]*fabs(fReal[1][0]) + BoxA->Extent[1]*fabs(fReal[0][0]);
	rb = BoxB->Extent[1]*fabs(fReal[2][2]) + BoxB->Extent[2]*fabs(fReal[2][1]);
	t = fabs( fTrans[1]*fReal[0][0] - fTrans[0]*fReal[1][0] );

	if( t > ra + rb )	return FALSE;

	//L = A2 x B1
	ra = BoxA->Extent[0]*fabs(fReal[1][1]) + BoxA->Extent[1]*fabs(fReal[0][1]);
	rb = BoxB->Extent[0] *fabs(fReal[2][2]) + BoxB->Extent[2]*fabs(fReal[2][0]);
	t = fabs( fTrans[1]*fReal[0][1] - fTrans[0]*fReal[1][1] );

	if( t > ra + rb )	return FALSE;

	//L = A2 x B2
	ra = BoxA->Extent[0]*fabs(fReal[1][2]) + BoxA->Extent[1]*fabs(fReal[0][2]);
	rb = BoxB->Extent[0]*fabs(fReal[2][1]) + BoxB->Extent[1]*fabs(fReal[2][0]);
	t = fabs( fTrans[1]*fReal[0][2] - fTrans[0]*fReal[1][2] );

	if( t > ra + rb )	return FALSE;

	// No matching separating axis at all~

	return TRUE;
}
#endif // __CLIENT


//
//	Calculate the height directly below vPos.  If nothing is hit directly below, always use the ground height.
//
FLOAT CWorld::GetUnderHeight( const D3DXVECTOR3 &vPos )
{
	static D3DXVECTOR3 vDir( 0.0f, -1000.0f, 0.0f );	
	D3DXVECTOR3 vEnd = vPos + vDir;
	Segment3 segment( vPos, vEnd );

	CObj* pObj;
	CObj* pMinObj = NULL;
	CModel* pModel;

	int nRange = 0;
	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )

	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
	//	if( pObj != NULL )			//@@@@@@@@@@@@@@@@@
		{

		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			pMinObj = pObj;		// Return immediately once found - done this way for speed...
			goto LP1;
		}
		}
	}
	END_LINKMAP_COLLISION

	//END_LINKMAP

LP1:
	if( pMinObj )	// Is there a closest object hit by the ray	
	{
		FLOAT fDist;
		pModel = pMinObj->m_pModel;
		// Detailed check with ray and triangles
		D3DXVECTOR3	*pTri[3];
		((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pMinObj->GetMatrixWorld(), &fDist );
		if( *pTri )
		{
			D3DXVECTOR3 vIntersect = vPos + fDist * vDir;
			return vIntersect.y;
		}
	}
	return GetLandHeight( vPos.x, vPos.z );
}

FLOAT	CWorld::GetItemHeight( const D3DXVECTOR3 & vPos )
{
	D3DXVECTOR3 vDir( 0.0f, -3.0f, 0.0f );
	D3DXVECTOR3 vIntersect;
	float fMaxY	= -65535.0f;
	D3DXVECTOR3 vOut( 0.0f, 0.0f, 0.0f );
	CObj* pObj;
	CModel* pModel;
	int nRange = 0;

	D3DXVECTOR3 vEnd( vPos + vDir );
	Segment3 segment( vPos, vEnd );
	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		pModel	= pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
			{
				if( vIntersect.y > fMaxY )
					fMaxY = vIntersect.y;	// Use the highest value among colliding polygons.... this made it very slow.
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP
	if( fMaxY != -65535.0f )
		return fMaxY;
	return GetLandHeight( vPos );
}

FLOAT CWorld::GetOverHeightForPlayer( D3DXVECTOR3 &vPos, CObj* /*pExceptionObj*/ )
{
	//suntodo: Problem found: even when multiple objects collide with the vertical vector, only the last hit object is checked.
	//gmpbigsun( 20110406 ) : Detect multiple objects, then return the closest y coordinate.
	
	static D3DXVECTOR3 vDir( 0.0f, 1.0f, 0.0f );
	D3DXVECTOR3 vIntersect, vEnd;
	FLOAT fDist;

	CObj* pObj;
//	CObj* pMinObj = NULL;
	CModel* pModel;
	int nRange = 0;
	vEnd = vPos + vDir;
	Segment3 segment( vPos, vEnd );
	Segment3 point( vPos, vPos );

//	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
//	{
//		pModel = pObj->m_pModel;
//		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
//		{
//			if( pModel->TestIntersectionOBB_Line( point, pObj ) == TRUE )
//			{
//				pMinObj = pObj;
//			}
//			else
//			{
//				pMinObj = pObj;
//				goto LP1;
//			}
//		}
//	}
//	END_LINKMAP
//LP1:
//	if( pMinObj )	// Is there a closest object hit by the ray
//	{
//		pModel = pMinObj->m_pModel;
//		// Detailed check with ray and triangles
//		D3DXVECTOR3	*pTri[3];
//		((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pMinObj->GetMatrixWorld(), &fDist );
//		if( *pTri )
//		{
//			vIntersect = vPos + fDist * vDir;
//			return vIntersect.y;
//		}
//	}

	float fLastY = 65535.0f;
	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Detailed check with ray and triangles
			D3DXVECTOR3	*pTri[3];
			((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pObj->GetMatrixWorld(), &fDist );
			if( *pTri )
			{
				vIntersect = vPos + fDist * vDir;
				if( vIntersect.y < fLastY )
					fLastY = vIntersect.y;
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP

	return fLastY;
}

//
//	Calculate the height directly above vPos
//
FLOAT CWorld::GetOverHeight( D3DXVECTOR3 &vPos, CObj* /*pExceptionObj*/ )
{
	static D3DXVECTOR3 vDir( 0.0f, 1.0f, 0.0f );	
	D3DXVECTOR3 vIntersect, vEnd;
	FLOAT fDist;

	CObj* pObj;
	CObj* pMinObj = NULL;
	CModel* pModel;
	int nRange = 0;
	vEnd = vPos + vDir;
	Segment3 segment( vPos, vEnd );

	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			pMinObj = pObj;		// Return immediately once found
			goto LP1;
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP

LP1:
	if( pMinObj )	// Is there a closest object hit by the ray
	{
		pModel = pMinObj->m_pModel;
		// Detailed check with ray and triangles
		D3DXVECTOR3	*pTri[3];
		((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pMinObj->GetMatrixWorld(), &fDist );
		if( *pTri )
		{
			vIntersect = vPos + fDist * vDir;
			return vIntersect.y;
		}
	}
	return 65535.0f;	// If nothing is hit, set to the maximum
}

//
//	Takes the movement vector vPos-vDir, checks collision with the background,
//	computes the post-processing and passes it to pOut.
//
#ifdef __LAYER_1015
BOOL	CWorld::ProcessCollision( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vDir, int nSlideCnt, int nLayer )
#else	// __LAYER_1015
BOOL	CWorld::ProcessCollision( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vDir, int nSlideCnt )
#endif	// __LAYER_1015
{
	int nRange = 0;
	CObj	*pObj = NULL;
	CModel	*pModel = NULL;
	D3DXVECTOR3	vEnd, vIntersect, vSlide;
	
	vEnd = vPos + vDir;		// Convert the ray to a line segment.
	Segment3 segment( vPos, vEnd );
	
	*pOut = vDir;

	//Collision is only done with OT_CTRL among dynamic objects.
	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkDynamic, nLayer )
	{
		if( pObj->GetType() == OT_CTRL ) 
		{
			// Test of line segment against object OBB.
			pModel = pObj->m_pModel;
			if( pModel->TestIntersectionOBB_Line( segment, pObj, FALSE ) == TRUE )
			{
//sun: 13, Housing system
				BOOL IsColl;

				if(GetID() == WI_WORLD_MINIROOM)
					IsColl = ((CModelObject *)pModel)->GetObject3D()->SlideVectorXZ2( &vSlide, &vIntersect, vPos, vEnd, pObj->GetMatrixWorld());
				else
					IsColl = ((CModelObject *)pModel)->GetObject3D()->SlideVectorXZ2( &vSlide, &vIntersect, vPos, vEnd, pObj->GetMatrixWorld(), 0);

				if(IsColl == TRUE)
				{
					// If something collided in the travel direction, loop once more. Recursively.
					D3DXVECTOR3 vE = vIntersect + vSlide;		// Slid end point.
					*pOut = vSlide;
					if( ++nSlideCnt <= 1 )
					{
#ifdef __LAYER_1015
						int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt, nLayer );	// Check once more with the vector from the collision point to the slid point.
#else	//__LAYER_1015
						int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt );	// Check once more with the vector from the collision point to the slid point.
#endif	// __LAYER_1015
						if( r )
						{
							pOut->x = pOut->y = pOut->z = 0;	// If hit twice, do not advance.
						}
					}
					return 1;
				}
			}
		}
	}
	END_LINKMAP
		
		
 	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of line segment against object OBB.
		pModel = pObj->m_pModel;
		
		//sun!!
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Test intersection of line segment and triangle.  If it intersects, compute the slide vector, and
			// if it does not intersect, just return FALSE.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorXZ2( &vSlide, &vIntersect, vPos, vEnd, pObj->GetMatrixWorld() ) == TRUE )
			{
				//D3DXVECTOR3 vE = vIntersect + vSlide;
				*pOut = vSlide;
			//sun: 11, Collision issue fix
				if( (++nSlideCnt <= 1) && ((D3DXVec3Length(&vDir) < 3.0f)) )
				{
#ifdef __LAYER_1015
					int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt, nLayer );	// Check once more with the vector from the collision point to the slid point.
#else	// __LAYER_1015
					int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt );	// Check once more with the vector from the collision point to the slid point.
#endif	// __LAYER_1015
					if( r )	// Check once more with the vector from the collision point to the slid point.
					{
						pOut->x = pOut->y = pOut->z = 0;	// If hit twice, do not advance.
					}
				}
				else if( nSlideCnt <= 1 )
				{	
#ifdef __LAYER_1015
					int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt, nLayer );	// Check once more with the vector from the collision point to the slid point.
#else	// __LAYER_1015
					int r = ProcessCollision( pOut, vPos, vSlide, nSlideCnt );	// Check once more with the vector from the collision point to the slid point.
#endif	// __LAYER_1015
					if( r )	// Check once more with the vector from the collision point to the slid point.
					{
						pOut->x = pOut->y = pOut->z = 0;	// If hit twice, do not advance.
					}
				}

				return 2;
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP
		
	return FALSE;
}


//
//	Takes the movement vector vPos-vDir, checks collision with the background,
//	computes the post-processing and passes it to pOut.
//
BOOL	CWorld::ProcessCollisionReflection( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vDir, int nRecusCnt )
{
	int nRange = 0;
	CObj	*pObj = NULL;
	CModel	*pModel = NULL;
	D3DXVECTOR3	vEnd, vIntersect, vN, v1;
	D3DXMATRIX mTM;
	FLOAT	fDist;
	D3DXVECTOR3	*pTri[3];

	vEnd = vPos + vDir;		// Convert the ray to a line segment.
	Segment3 segment( vPos, vEnd );

	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of line segment against object OBB.
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Test intersection of line segment and triangle.  The result is output into pTri.
			((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pObj->GetMatrixWorld(), &fDist );
			if( *pTri )
			{
				// (2*(-D dot N)) * N + D
				v1 = *pTri[1] - *pTri[0];
				vN = *pTri[2] - *pTri[0];
				D3DXVec3Cross( &vN, &v1, &vN );
				mTM = pObj->GetMatrixWorld();
				mTM._41 = mTM._42 = mTM._43 = 0;
				D3DXVec3TransformCoord( &vN, &vN, &mTM );	// If mTM has scale, the normal grows too, so Normalize must be done later.
				D3DXVec3Normalize( &vN, &vN );
				
				v1.x = -vDir.x;	v1.y = -vDir.y;	v1.z = -vDir.z;	// -D
				FLOAT fLenN = D3DXVec3Dot( &v1, &vN );			// -D dot N
				vN *= (fLenN * 2.0f);							// (-D dot N) * 2  N must be a unit vector at this time.
				*pOut = vDir + vN;								// Final reflection vector.

				if( nRecusCnt++ < 3 )
					ProcessCollisionReflection( pOut, vPos, *pOut, nRecusCnt );
				
				return TRUE;
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP

	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkAirShip, nDefaultLayer )
	{
		// Test of line segment against object OBB.
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Test intersection of line segment and triangle.  The result is output into pTri.
			((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pObj->GetMatrixWorld(), &fDist );
			if( *pTri )
			{
				// (2*(-D dot N)) * N + D
				v1 = *pTri[1] - *pTri[0];
				vN = *pTri[2] - *pTri[0];
				D3DXVec3Cross( &vN, &v1, &vN );
				mTM = pObj->GetMatrixWorld();
				mTM._41 = mTM._42 = mTM._43 = 0;
				D3DXVec3TransformCoord( &vN, &vN, &mTM );	// If mTM has scale, the normal grows too, so Normalize must be done later.
				D3DXVec3Normalize( &vN, &vN );
				
				v1.x = -vDir.x;	v1.y = -vDir.y;	v1.z = -vDir.z;	// -D
				FLOAT fLenN = D3DXVec3Dot( &v1, &vN );			// -D dot N
				vN *= (fLenN * 2.0f);							// (-D dot N) * 2  N must be a unit vector at this time.
				*pOut = vDir + vN;								// Final reflection vector.

				if( nRecusCnt++ < 3 )
					ProcessCollisionReflection( pOut, vPos, *pOut, nRecusCnt );
				
				return TRUE;
			}
		}
	}
	END_LINKMAP

	return FALSE;
}


// Scan the triangle coordinates in the 3x3 grid area around the coordinate to find the triangle colliding with vDir.
D3DXVECTOR3 *FindTouchLandTri( D3DXVECTOR3 *pTris, int nMaxTri, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vDir, FLOAT *pfDist )
{
	int		i;
	D3DXVECTOR3	*pv0, *pv1, *pv2;
	D3DXVECTOR3	v1, v2;
	FLOAT	fDist;
	BOOL	bRet;
	
	for( i = 0; i < nMaxTri; i ++ )
	{
		pv0 = pTris++;		
		pv1 = pTris++;		
		pv2 = pTris++;
		
		bRet = IsTouchRayTri( pv0, pv1, pv2, &vPos, &vDir, &fDist );
		if( bRet && fDist >= 0.0f )	// Do not check back-facing faces.
		{
			*pfDist = fDist;
			return pv0;
		}
	}
	
	return NULL;
}


// bSkipTrans: skip objects that become semi-transparent.  bWithTerrain: include terrain in the check.
//
//	Checks collision between a line and nearby objects and calculates the intersection point.
// Note: search targets are only objects entering the view frustum.
// Do not use this for camera collision. Since the camera is vPos, the objects belonging to the frustum keep changing.
//
BOOL	CWorld::IntersectObjLine( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd, BOOL bSkipTrans, BOOL bWithTerrain, BOOL bWithObject )
{
#ifndef __CLIENT
	UNREFERENCED_PARAMETER( bSkipTrans ); 	UNREFERENCED_PARAMETER( bWithObject );
#endif


	D3DXVECTOR3	vDir;
#ifdef __CLIENT
	if( bWithObject )
	{
		CObj* pObj;
		CObj* pNonCullObjs[ 10000 ];
		CObj **pList = m_aobjCull;
		int nNonCullNum = 0;
		for( int i = 0; i < m_nObjCullSize; i++ )
		{
			pObj = *pList++;
			if( pObj )
			{
				if( pObj->GetType() == OT_OBJ || pObj->GetType() == OT_CTRL )
				{
					if( pObj->IsCull() == FALSE /*&& pObj->GetModel()->m_pModelElem->m_dwDistant <= 1*/ ) 
					{
						if( nNonCullNum >= 10000 )
						{
							FLERROR_LOG( PROGRAM_NAME, _T( "Out of range." ) );
							break;
						}
						if( bSkipTrans && pObj->m_pModel->m_pModelElem->m_bTrans )	// Objects that become semi-transparent are excluded from checking.
							continue;
						pNonCullObjs[ nNonCullNum++ ] = pObj;
					}
				}
			}
		}
		
		int ObjSortNearToFar( const VOID* arg1, const VOID* arg2 );
		qsort( pNonCullObjs, nNonCullNum, sizeof(CObj*), ObjSortNearToFar ); 

		CModel	*pModel = NULL;
		D3DXVECTOR3	vIntersect;
		FLOAT fDist;
		Segment3 segment( vPos, vEnd );

		for( int i = nNonCullNum - 1; i >= 0; i-- )
		{
			pObj = (CObj*)pNonCullObjs[ i ];
			pModel = pObj->m_pModel;
			BOOL bCollObj = TRUE;
			if( pObj->GetType() == OT_CTRL )	bCollObj = FALSE;
			if( pModel->TestIntersectionOBB_Line( segment, pObj, bCollObj ) == TRUE )
			{
				D3DXVECTOR3	*pTri[3];
				((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pObj->GetMatrixWorld(), &fDist, bCollObj );
				if( *pTri )
				{
					if( pOut )
					{
						vDir = vEnd - vPos;
						*pOut = vPos + fDist * vDir;
					}
					return TRUE;
				}
			}
		}
	} // bWithObject
#endif // CLIENT

	BOOL bRet = FALSE;
	
	if( bWithTerrain )		// Terrain is checked too.
	{
		vDir = vEnd - vPos;		// Get the ray.
		D3DXVec3Normalize( &vDir, &vDir );
		FLOAT fDist = IntersectRayTerrain2( vPos, vDir );
		if( fDist )
		{
			*pOut = vPos + (vDir * fDist);
			bRet = TRUE;
		}
	}

	return bRet;
}



//
// Search objects within a certain radius around vPos
// Use this for camera collision.
// CLIENT only

#ifdef __CLIENT
BOOL	CWorld::IntersectObjLine2( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd, BOOL bSkipTrans, BOOL bWithTerrain, BOOL bWithObject )
{
	BOOL bRet = FALSE;

	int nRange = 0;
	CObj	*pObj = NULL;
	CModel	*pModel = NULL;
	D3DXVECTOR3	vDir, vIntersect;
	FLOAT fDist;
	BOOL bAble = TRUE;
	Segment3 segment( vPos, vEnd );

//sun: 12, // __CAM_FAST_RECOVER
	bool			bIsCol    = false;
	D3DXVECTOR3		vTempEnd  = vEnd;
	float			fShortest = 0.0f;

	if(m_nLandWidth < 4) nRange = 5;
	nRange = 5;
	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		bAble = TRUE;
		if( bSkipTrans && pObj->m_pModel->m_pModelElem->m_bTrans )	// Objects that become semi-transparent are excluded from checking.
			bAble = FALSE;
		
		if( bAble )
		{
			// Test of line segment against object OBB.
			pModel = pObj->m_pModel;
			if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
			{
				D3DXVECTOR3	*pTri[3];
				((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vTempEnd, pObj->GetMatrixWorld(), &fDist);
				if( *pTri )
				{
					if( pOut )
					{
						vDir = vTempEnd - vPos;
						if(bIsCol)
						{
							if(fDist < fShortest)
								fShortest = fDist;
							*pOut = vPos + fShortest * vDir;
							segment.Direction = vTempEnd;
						}
						else
						{
							*pOut = vPos + fDist * vDir;
							segment.Direction = vTempEnd;
							fShortest = fDist;
							bIsCol = true;
						}
					}
				}
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP
	
	if(bIsCol) return TRUE;

	// Kang: Client code used for camera collision, so set the layer value to 0
	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkDynamic, nTempLayer )
	{
		if( pObj->GetType() == OT_CTRL ) 
		{
			bAble = TRUE;
			if( bSkipTrans && pObj->m_pModel->m_pModelElem->m_bTrans )	// Objects that become semi-transparent are excluded from checking.
				bAble = FALSE;
			
			if( bAble )
			{
				// Test of line segment against object OBB.
				pModel = pObj->m_pModel;
				if( pModel->TestIntersectionOBB_Line( segment, pObj, FALSE ) == TRUE )
				{
					D3DXVECTOR3	*pTri[3];		// Control objects do not use collision meshes.
					((CModelObject *)pModel)->GetObject3D()->FindTouchTriLine( pTri, vPos, vEnd, pObj->GetMatrixWorld(), &fDist, TRUE);
					if( *pTri )
					{
						if( pOut )
						{
							vDir = vEnd - vPos;
							*pOut = vPos + fDist * vDir;
						}
						return TRUE;
					}
				}
			}
		}
	}
	END_LINKMAP
	
	if( bWithTerrain )		// Terrain is checked too.
	{
		vDir = vEnd - vPos;		// Get the ray.
		D3DXVec3Normalize( &vDir, &vDir );
		FLOAT fDist = IntersectRayTerrain2( vPos, vDir );
		if( fDist )
		{
			*pOut = vPos + (vDir * fDist);
			bRet = TRUE;
		}
	}

	return bRet;
}
#else
BOOL	CWorld::IntersectObjLine2( D3DXVECTOR3 * /*pOut*/, const D3DXVECTOR3 &/*vPos*/, const D3DXVECTOR3 &/*vEnd*/, BOOL /*bSkipTrans*/, BOOL /*bWithTerrain*/, BOOL /*bWithObject*/ )
{
	return FALSE;
}
#endif	// __CLIENT

// Check the floor colliding with the given ray. - Used for laser attacks.
FLOAT CWorld::IntersectRayTerrain2( const D3DXVECTOR3 &vPickRayOrig, const D3DXVECTOR3 &vPickRayDir )
{
#ifdef __CLIENT	
	D3DXVECTOR3 vPickRayAdd ;
	D3DXVECTOR3 vPickRayCur;
	D3DXVECTOR3 vLength;
	D3DXVECTOR3 v1, v2, v3, v4;
	D3DXVECTOR3 _v1, _v2, _v3, _v4;
	BOOL bTriangle1 = FALSE;
	D3DXVECTOR3 vecIntersect;
	FLOAT fDist;               // Ray-Intersection Parameter Distance
	FLOAT fNearDist = m_fFarPlane;                    
	
	vPickRayCur = vPickRayOrig;
	vPickRayAdd = vPickRayDir;
	vPickRayAdd.x *= (FLOAT)MPU * 2;
	vPickRayAdd.z *= (FLOAT)MPU * 2;
	vPickRayAdd.y *= (FLOAT)MPU * 2;
	
	FLOAT fFarPlane = m_fFarPlane;
	fFarPlane /= 2;
	do 
	{
		vPickRayCur += vPickRayAdd;
		if( VecInWorld( vPickRayCur ) )
		{
			CLandscape* pLand = GetLandscape( vPickRayCur );
			if( pLand  && pLand->isVisibile() )
			{
				for( int z = -MPU; z <= MPU; z += MPU )
				{
					for( int x = -MPU; x <= MPU; x += MPU )
					{
						int tempx = (int)( vPickRayCur.x - x );
						int tempy = (int)( vPickRayCur.z - z );
						v1=D3DXVECTOR3( (FLOAT)( tempx       ), GetLandHeight( ( FLOAT ) tempx      , ( FLOAT ) tempy       ), (FLOAT)( tempy       ) );
						v2=D3DXVECTOR3( (FLOAT)( tempx + MPU ), GetLandHeight( ( FLOAT ) tempx + MPU, ( FLOAT ) tempy       ), (FLOAT)( tempy       ) );
						v3=D3DXVECTOR3( (FLOAT)( tempx       ), GetLandHeight( ( FLOAT ) tempx      , ( FLOAT ) tempy + MPU ), (FLOAT)( tempy + MPU ) );
						v4=D3DXVECTOR3( (FLOAT)( tempx + MPU ), GetLandHeight( ( FLOAT ) tempx + MPU, ( FLOAT ) tempy + MPU ), (FLOAT)( tempy + MPU ) );
						if( IntersectTriangle( v1, v2, v3, vPickRayOrig, vPickRayDir, &vecIntersect, &fDist ) ) 
						{
							if( fDist < fNearDist ) { fNearDist = fDist; bTriangle1 = TRUE; }
						}
						else
							if( IntersectTriangle( v2, v4, v3, vPickRayOrig, vPickRayDir, &vecIntersect, &fDist ) ) 
							{
								if( fDist < fNearDist ) {	fNearDist = fDist; bTriangle1 = TRUE; }
							}
					}
				}
			}
		}
		vLength = vPickRayOrig - vPickRayCur;
	} while( D3DXVec3LengthSq( &vLength ) < (fFarPlane * fFarPlane) );
	if( bTriangle1 )
		return fNearDist;
#else // CLIENT
	D3DXVECTOR3 vTri[6];
	FLOAT	x, z;
	int		i, j;
	FLOAT	fDist = 0, fMinDist = 65535.0f;
	BOOL	bRet = FALSE; 

	x = vPickRayOrig.x;		z = vPickRayOrig.z;

	for( i = -10; i < 10; i ++ )
	{
		for( j = -10; j < 10; j ++ )
		{
			if( GetLandTri2( x + (m_iMPU * j), z + (m_iMPU * i), vTri ) )
			{
				bRet = IsTouchRayTri( &vTri[0], &vTri[1], &vTri[2], &vPickRayOrig, &vPickRayDir, &fDist );
				if( bRet && fDist >= 0 )
				{
					if( fDist < fMinDist )
					{
						fMinDist = fDist;
					}
				}
				bRet = IsTouchRayTri( &vTri[3], &vTri[4], &vTri[5], &vPickRayOrig, &vPickRayDir, &fDist );
				if( bRet && fDist >= 0 )
				{
					if( fDist < fMinDist )
					{
						fMinDist = fDist;
					}
				}
			}
		}
	}

	if( fDist )
		return fMinDist;

#endif // not CLIENT

	return 0;
}

#ifdef __SLIDE_060502

// fCosine : -0.19080 == cos(101)
//           -0.37864 == cos(112)
BOOL CanSlide( const D3DXVECTOR3& v0, const D3DXVECTOR3& v1, const D3DXVECTOR3& v2,
				 float fCosine, D3DXVECTOR3* pOut )
{
	// 1. Compute normal
	D3DXVECTOR3	u = v1 - v0;		
	D3DXVECTOR3	v = v2 - v0;

	D3DXVECTOR3 vN;
	D3DXVec3Cross( &vN, &u, &v );					
	D3DXVec3Normalize( &vN, &vN );

	// 2. Compute the slide vector only for faces tilted beyond a certain angle
	D3DXVECTOR3	vDir( 0.0f, -1.0f, 0.0f );		
	if( D3DXVec3Dot( &vN, &vDir ) > fCosine )
	{
		vDir.y = -0.2f;									// Sliding speed
		CalcSlideVec( pOut, vDir, vN );					// Compute slide vector
		return TRUE;
	}
	else
		return FALSE;
}

//
// Gravity-direction collision check and slide handling.
// Find the triangle colliding with the gravity-direction line, get that point's coordinates, and also the coordinates after Slide calculation.
FLOAT CWorld::ProcessUnderCollision( D3DXVECTOR3 *pOut, CObj **ppObj, const D3DXVECTOR3 &vPos )
{
	D3DXVECTOR3		vDir( 0.0f, -1.5f, 0.0f );	// Character height (1.5)
	D3DXVECTOR3		vIntersect;
	float			fMaxY = -65535.0f;			
	D3DXVECTOR3		vOut( 0.0f, 0.0f, 0.0f );	
	CObj*			pObj;
	CModel*			pModel;
	int				nRange = 0;

	D3DXVECTOR3 vEnd( vPos + vDir );
	Segment3 segment( vPos, vEnd );
//sun: 13, Housing system

	if(GetID() == WI_WORLD_MINIROOM || IsWorldGuildHouse() )
	{
		FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkDynamic, nDefaultLayer )
		{

			// Test of ray (vPos-vDir) against object OBB.
			pModel = pObj->m_pModel;
			if( pObj->GetType() == OT_CTRL ) 
			{
				if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
				{
					// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
					if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
					{
						if( vIntersect.y > fMaxY )
						{
							fMaxY = vIntersect.y;	// Use the highest value among colliding polygons.... this made it very slow.
							*pOut = vOut;
							*ppObj = pObj;			// Collided object.
						}
					}
				}
			}
		}
		END_LINKMAP
	}
	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
			{
				if( vIntersect.y > fMaxY )
				{
					fMaxY = vIntersect.y;	// Use the highest value among colliding polygons.... this made it very slow.
					*pOut = vOut;
					*ppObj = pObj;			// Collided object.
				}
			}
		}
	}
	END_LINKMAP

	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkAirShip, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
			{
				if( vIntersect.y > fMaxY )
				{
					fMaxY = vIntersect.y;	// Use the highest value among colliding polygons.... this made it very slow.
					*pOut = vOut;
					*ppObj = pObj;			// Collided object.
				}
			}
		}
	}
	END_LINKMAP

	// Find the collision point of the vertical vector and terrain.
	FLOAT fDist;
	D3DXVECTOR3 vLandTri[3];
	GetLandTri( vPos.x, vPos.z, vLandTri );		// Read the heightmap triangle at the current position
	BOOL b = IsTouchRayTri( &vLandTri[0], &vLandTri[1], &vLandTri[2], &vPos, &vDir, &fDist );
	
#ifdef _DEBUG
	if( b == FALSE )
		FLERROR_LOG( PROGRAM_NAME, _T( "D3DXIntersectTri x:%f z:%f" ), vPos.x, vPos.z );
#endif
	vIntersect.x = vPos.x;
	vIntersect.y = (vPos.y + fDist * vDir.y);		// Intersection of the vertical ray and terrain triangle - this is also used as height.
	vIntersect.z = vPos.z;

	if( fMaxY > vIntersect.y )  // If there is an intersection above the terrain?
	{		
		if( pOut->y )			// Cannot slide below the terrain.
		{
			if( pOut->y < vIntersect.y )
				pOut->y = vIntersect.y;
		}
	}
	else
	{
		*pOut = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
		fMaxY = vIntersect.y;
	
		// Sliding on terrain - slides only when tilted 112 degrees or more.
		if( CanSlide( vLandTri[0], vLandTri[1], vLandTri[2], -0.37864f, &vDir ) )	 // -0.37864f = cos(112) 
		{
			D3DXVECTOR3 vTris[3 * 9 * 2];							// 54 triangles
			int nCount = GetLandTris( vPos.x, vPos.z, vTris ) / 3;	// Read the 9 grid triangles around vPos.
			// Check whether any triangle on the slide-direction side of the intersection collides...
			D3DXVECTOR3* p = FindTouchLandTri( vTris, nCount, vIntersect, vDir, &fDist );	
			if( p )
				*pOut = vIntersect + vDir * fDist;
			else
				*pOut = vIntersect + vDir;
		}
	}

	return fMaxY;
}

#else // !__SLIDE_060502

//
// Gravity-direction collision check and slide handling.
// Find the triangle colliding with the gravity-direction line, get that point's coordinates, and also the coordinates after Slide calculation.
// pType : type of the collided object. OT_OBJ or OT_SHIP.
FLOAT CWorld::ProcessUnderCollision( D3DXVECTOR3 *pOut, CObj **pObjColl, const D3DXVECTOR3 &vPos )
{
	D3DXVECTOR3 vDir( 0.0f, -1.5f, 0.0f );	// Character height (1.5) +	margin (0.5)
	D3DXVECTOR3 vIntersect, vEnd;
	float	fMaxY = -65535.0f;	// For finding the highest position among collided coordinates...
	D3DXVECTOR3 vOut( 0, 0, 0 );		// Final value to pass to *pOut.

	CObj* pObj;
	CObj* pMinObj = NULL;
	CModel* pModel;
	int nRange = 0;
	//return GetLandHeight( vPos.x, vPos.z );
	vEnd = vPos + vDir;
	int		nCount = 0;
	Segment3 segment( vPos, vEnd );

//sun: 13, Housing system

	if(GetID() == WI_WORLD_MINIROOM || IsWorldGuildHouse() )
	{
		FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkDynamic, nDefaultLayer )
		{

			// Test of ray (vPos-vDir) against object OBB.
			pModel = pObj->m_pModel;
			if( pObj->GetType() == OT_CTRL ) 
			{
				if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
				{
					// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
					if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
					{
						if( vIntersect.y > fMaxY )
						{
							fMaxY = vIntersect.y;	// Use the highest value among colliding polygons.... this made it very slow.
							*pOut = vOut;
							*pObjColl = pObj;			// Collided object.
						}
					}
				}
			}
		}
		END_LINKMAP
	}

	//FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	FOR_LINKMAP_COLLISION( this, vPos, pObj, nRange, CObj::linkStatic, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		nCount ++;
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
			{
				if( vIntersect.y > fMaxY )
				{
					fMaxY = vIntersect.y;	// // Use the highest value among colliding polygons.... this made it very slow.
					*pOut = vOut;
					*pObjColl = pObj;	// Collided object.
				}
			}
		}
	}
	END_LINKMAP_COLLISION
	//END_LINKMAP

	FOR_LINKMAP( this, vPos, pObj, nRange, CObj::linkAirShip, nDefaultLayer )
	{
		// Test of ray (vPos-vDir) against object OBB.
		nCount ++;
		pModel = pObj->m_pModel;
		if( pModel->TestIntersectionOBB_Line( segment, pObj ) == TRUE )
		{
			// Find the triangle intersecting the gravity-direction line, find the intersection (height), then receive the sliding vector in vOut.
			if( ((CModelObject *)pModel)->GetObject3D()->SlideVectorUnder( &vOut, vPos, vEnd, pObj->GetMatrixWorld(), &vIntersect ) == TRUE )
			{
				if( vIntersect.y > fMaxY )
				{
					fMaxY = vIntersect.y;	// // Use the highest value among colliding polygons.... this made it very slow.
					*pOut = vOut;
					*pObjColl = pObj;	// Collided object.
				}
			}
		}
	}
	END_LINKMAP

	D3DXVECTOR3	v1, v2;
	// Read the heightmap triangle at the current position
	// Find the intersect point with the vertical vector (height) and compute the slide.
	// 
	D3DXVECTOR3 pTri[3 * 9 * 2];		// 54 triangles
	FLOAT	fDist;
	FLOAT	vx, vz;

	// Find the floor normal
	vx = vPos.x;	vz = vPos.z;
	GetLandTri( vx, vz, pTri );
	v1 = pTri[1] - pTri[0];		// Start normal computation.
	v2 = pTri[2] - pTri[0];
	D3DXVec3Cross( &v1, &v1, &v2 );		// Compute the floor normal.
	D3DXVec3Normalize( &v1, &v1 );		// Convert to a unit vector

	// Find the collision point of the vertical vector and the floor surface.
	BOOL b = IsTouchRayTri( &pTri[0], &pTri[1], &pTri[2], &vPos, &vDir, &fDist );
	vIntersect.x = vx;
	vIntersect.z = vz;
	vIntersect.y = (vPos.y + fDist * vDir.y); + 0.01f;		// Intersection of the vertical ray and floor triangle - this is also used as height.
	
	
	v2.x = v2.z = 0;	v2.y = -1.0f;	// This must be a unit vector.
	// -0.19080f == cos(101)   -0.37864 == cos(112)
	D3DXVECTOR3 *p = NULL, vTemp9;
	int nMaxTri = 0;
	if( D3DXVec3Dot( &v1, &v2 ) > -0.37864f )	// dot > cos(theta): apply slide only to faces tilted beyond a certain angle. Both vectors must be normals.
	{
		v2.y = -0.2f;
		CalcSlideVec( &vOut, v2, v1 );		// Compute slide vector
		vTemp9 = vOut;
		nMaxTri = GetLandTris( vx, vz, pTri ) / 3;	// Read the 9 grid triangles around vPos.
		p = FindTouchLandTri( pTri, nMaxTri, vIntersect, vOut, &fDist );	// Check whether any triangle on the slide-direction side of the intersection collides...
		if( p )
			vOut = vIntersect + vOut * fDist;
		else
			vOut = vIntersect + vOut;
	}

	if( vIntersect.y > fMaxY )
	{
		fMaxY = vIntersect.y;
		*pOut = vOut;
	}

	return fMaxY;
}

#endif // not __SLIDE_060502