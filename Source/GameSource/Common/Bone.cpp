#include "stdafx.h"
#include <stdio.h>
#include "model.h"
#include "Bone.h"


CBonesMng		g_BonesMng;

////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////
CBones :: CBones()
{
	Init();
}

CBones :: ~CBones()
{
	Destroy();
}

void	CBones :: Init( void )
{
	m_nID = 0;
	memset( m_szName, 0, sizeof(m_szName) );
	m_nMaxBone = 0;
	m_pBones = NULL;
	m_nRHandIdx = m_nLHandIdx = m_nRArmIdx = m_nLArmIdx = 0;

	D3DXMatrixIdentity( &m_mLocalRH );
	D3DXMatrixIdentity( &m_mLocalLH );
	D3DXMatrixIdentity( &m_mLocalShield );
	D3DXMatrixIdentity( &m_mLocalKnuckle );

	memset( m_vEvent, 0, sizeof(m_vEvent) );
//	memset( m_pEventParent, 0, sizeof(m_pEventParent) );
	memset( m_nEventParentIdx, 0, sizeof(m_nEventParentIdx) );

}

void	CBones :: Destroy( void )
{
	SAFE_DELETE_ARRAY( m_pBones );
	Init();
}

//
//  Find the bone with the given nID among the bones
//
/*
BONE	*CBones :: FindBone( int nID )
{
	int		i;
	BONE	*pBone = m_pBones;

	i = m_nMaxBone;
	while( i-- )
	{
		if( pBone->m_nID == nID )	return pBone;
		pBone ++;
	}
	
	return NULL;
}
*/

//
//
//
int		CBones :: LoadBone( LPCTSTR szFileName )
{
	int		nNumBone = 0;
	int		i = 0;
	int		nLen = 0;
	int		nVer = 0;

	CResFile resFp;
	BOOL bRet = resFp.Open( MakePath( DIR_MODEL, szFileName ), "rb" );	
	if( bRet == FALSE )		
		return	FAIL;

	resFp.Read( &nVer, 4, 1 );		// version
	if( nVer < VER_BONE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Version of %s is %d.  Latest version is %d" ), szFileName, nVer, VER_BONE );
		resFp.Close();
		return FAIL;
	}

	// Added reading of ID.
	resFp.Read( &m_nID, 4, 1 );

	if( strlen( szFileName ) > sizeof(m_szName) )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s : file name is too long" ), szFileName );
		resFp.Close();
		return FAIL;
	}

	// Copy file name
	FLStrcpy( m_szName, _countof( m_szName ), szFileName );

	resFp.Read( &nNumBone, 4, 1 );			// Read bone count
	m_nMaxBone = nNumBone;
	m_pBones = new BONE[ nNumBone ];			// Allocate as many as the bone count
	memset( m_pBones, 0, sizeof(BONE) * nNumBone );		// zero clear

	for( i = 0; i < nNumBone; i ++ )
	{
		resFp.Read( &nLen, 4, 1 );		// Length including null
		resFp.Read( m_pBones[i].m_szName,		nLen, 1 );		// Store bone node name
		resFp.Read( &m_pBones[i].m_mTM,			sizeof(D3DXMATRIX), 1 );			// World(Object) TM
		resFp.Read( &m_pBones[i].m_mInverseTM,	sizeof(D3DXMATRIX), 1 );			// Inv NODE TM
		resFp.Read( &m_pBones[i].m_mLocalTM,		sizeof(D3DXMATRIX), 1 );			// LocalTM
		resFp.Read( &m_pBones[i].m_nParentIdx,	4, 1 );								// parent bone index
		if( _strcmpi( m_pBones[i].m_szName + 6, "r hand") == 0 )	// If the parent name is R Hand...
			m_nRHandIdx = i;
		if( _strcmpi( m_pBones[i].m_szName + 6, "l hand") == 0 )	// If the parent name is L Hand...
			m_nLHandIdx = i;
		if( _strcmpi(m_pBones[i].m_szName + 6, "l forearm") == 0 )	// If the parent name is L ForeArm...
			m_nLArmIdx = i;
		if( _strcmpi(m_pBones[i].m_szName + 6, "r forearm") == 0 )	// If the parent name is R ForeArm...
			m_nRArmIdx = i;
	}

	resFp.Read( &m_bSendVS, 4, 1 );
	
	// Matrix of the right-hand weapon grip position
	resFp.Read( &m_mLocalRH, sizeof(D3DXMATRIX), 1 );
	resFp.Read( &m_mLocalShield, sizeof(D3DXMATRIX), 1 );
	resFp.Read( &m_mLocalKnuckle, sizeof(D3DXMATRIX), 1 );
	
	// Version with m_vEvent added.
//	int		nParentIdx[4];
	if( nVer == 5 )
	{
		resFp.Read( m_vEvent, sizeof(D3DXVECTOR3) * 4, 1 );
		resFp.Read( m_nEventParentIdx, sizeof(int) * 4, 1 );
	} else
	if( nVer >= 6 )
	{
		resFp.Read( m_vEvent, sizeof(D3DXVECTOR3) * MAX_MDL_EVENT, 1 );
		resFp.Read( m_nEventParentIdx, sizeof(int) * MAX_MDL_EVENT, 1 );
	}

	if( nVer == 7 )
	{
		resFp.Read( &m_mLocalLH, sizeof(D3DXMATRIX), 1 );
	}

	// Allocate as a pointer.
//	for( i = 0; i < 4; i ++ )
//	{
//		m_pEventParent[i] = &m_pBones[ nParentIdx[i] ];
//	}

	resFp.Close();

	// Set the parent pointer
	for( i = 0; i < nNumBone; i ++ )
	{
		if( m_pBones[i].m_nParentIdx == -1 )			// If there is no parent, the parent pointer is null
			m_pBones[i].m_pParent = NULL;
		else
			m_pBones[i].m_pParent = &m_pBones[ m_pBones[i].m_nParentIdx ];
	}

	return SUCCESS;
}







////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////
CBonesMng :: CBonesMng()
{
}

CBonesMng :: ~CBonesMng()
{
	Destroy();
}


void	CBonesMng :: Init( void )
{
}

void	CBonesMng :: Destroy( void )
{
//sun: 12, // __LEAK_0827
	for( std::map<std::string, CBones*>::iterator i = m_mapBones.begin(); i != m_mapBones.end(); ++i )
		SAFE_DELETE( i->second );
	m_mapBones.clear();
}

// When a bone file Load request comes in, read the file and load it into memory.
// When loading, duplicates return the pointer of the bone that was already loaded.
// Put a unique ID at the start of the file so lookups use the ID instead of the file name.
CBones *CBonesMng :: LoadBone( LPCTSTR szFileName )
{
//sun: 12, // __LEAK_0827
	char sFile[MAX_PATH]	= { 0,};
	FLStrcpy( sFile, _countof( sFile ), szFileName );
	FLStrLowercase( sFile, _countof( sFile ) );

	std::map<std::string, CBones*>::iterator i	= m_mapBones.find( sFile );
	if( i != m_mapBones.end() )
		return i->second;
	// If it was not already loaded, actually read the data.
	CBones* pBones	= new CBones;
	if( pBones->LoadBone( szFileName ) == FAIL )
	{
		SAFE_DELETE( pBones );
		return NULL;
	}
	bool bResult	= m_mapBones.insert( std::map<std::string, CBones*>::value_type( sFile, pBones ) ).second;
	if( bResult == false )
	{
		SAFE_DELETE( pBones );
		return NULL;
	}

	return pBones;
}

////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////
CMotionMng		g_MotionMng;


CMotionMng :: CMotionMng()
{
}

CMotionMng :: ~CMotionMng()
{
	Destroy();
}

void	CMotionMng :: Init( void )
{
}

void	CMotionMng :: Destroy( void )
{
//sun: 12, // __LEAK_0827
	for( std::map<std::string, CMotion*>::iterator i = m_mapMotions.begin(); i != m_mapMotions.end(); ++i )
		SAFE_DELETE( i->second );
	m_mapMotions.clear();
}

//
//
//
CMotion *CMotionMng :: LoadMotion( LPCTSTR szFileName )
{
//sun: 12, // __LEAK_0827
	char sFile[MAX_PATH]	= { 0,};
	FLStrcpy( sFile, _countof( sFile ), szFileName );
	FLStrLowercase( sFile, _countof( sFile ) );

	std::map<std::string, CMotion*>::iterator i	= m_mapMotions.find( sFile );
	if( i != m_mapMotions.end() )
		return i->second;

	// If it was not already loaded, actually read the data.
	CMotion* pMotion	= new CMotion;
	if( pMotion->LoadMotion( szFileName ) == FAIL )
	{
		SAFE_DELETE( pMotion );
		FLERROR_LOG( PROGRAM_NAME, _T("LoadMotion error %s"), szFileName );
		return NULL;
	}
	bool bResult	= m_mapMotions.insert( std::map<std::string, CMotion*>::value_type( sFile, pMotion ) ).second;
	if( bResult == false )
	{
		SAFE_DELETE( pMotion );
		return NULL;
	}
	return pMotion;
}


////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////

CMotion :: CMotion()
{
	Init();
}

CMotion :: ~CMotion()
{
	Destroy();
}

void	CMotion :: Init( void )
{
	m_pMotion = NULL;
	m_pPath = NULL;
	m_pBoneFrame = NULL;
	m_fPerSlerp = 0.5f;
	m_nMaxEvent = 0;
	m_pBoneInfo = NULL;
	memset( m_vEvent, 0, sizeof(m_vEvent) );
	m_pAttr = NULL;
	m_pBoneInfo = NULL;
}

void	CMotion :: Destroy( void )
{
	int		i;

	SAFE_DELETE_ARRAY( m_pAttr );
	SAFE_DELETE_ARRAY( m_pMotion );
	SAFE_DELETE_ARRAY( m_pPath );
	if( m_pBoneFrame )
	{
		for( i = 0; i < m_nMaxBone; i ++ )
			m_pBoneFrame[i].m_pFrame = NULL;
	}
	SAFE_DELETE_ARRAY( m_pBoneFrame );
	SAFE_DELETE_ARRAY( m_pBoneInfo );

	Init();
}

//
//
//
int		CMotion :: LoadMotion( LPCTSTR szFileName )
{
	int		nNumBone = 0;
	int		nNumFrame = 0;
//	int		nNumSize;
//	int		i, j;
	int		nVer = 0;

	CResFile resFp;
	BOOL bRet = resFp.Open( MakePath( DIR_MODEL, szFileName ), "rb" );
	if( bRet == FALSE )	
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s : not found" ), szFileName );
		resFp.Close();
		return FAIL;
	}

	resFp.Read( &nVer, 4, 1 );		// version
	if( nVer != VER_MOTION )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Version of %s is %d.  Latest version is %d" ), szFileName, nVer, VER_MOTION );
		resFp.Close();
		return FAIL;
	}

	// Added reading of ID.
	resFp.Read( &m_nID, 4, 1 );

	if( strlen( szFileName ) > sizeof(m_szName) )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s : file name is too long" ), szFileName );
		resFp.Close();
		return FAIL;
	}

	// Copy file name
	FLStrcpy( m_szName, _countof( m_szName ), szFileName );
	
	resFp.Read( &m_fPerSlerp, sizeof(float), 1 );		// 
	resFp.Seek( 32, SEEK_CUR );		// reserved

	resFp.Read( &nNumBone, 4, 1 );			// Read bone count
	resFp.Read( &nNumFrame, 4, 1 );		// Read animation frame count
	m_nMaxFrame = nNumFrame;
	m_nMaxBone = nNumBone;

	if( nNumFrame <= 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s read MaxFrame = %d" ), szFileName, nNumFrame );
		resFp.Close();
		return FAIL;
	}

	// path 
	int nTemp;
	resFp.Read( &nTemp, 4, 1 );	// Is there path info?
	if( nTemp )
	{
		m_pPath = new D3DXVECTOR3[ nNumFrame ];
		resFp.Read( m_pPath, sizeof(D3DXVECTOR3) * nNumFrame, 1 );		// Read nNumFrame frames in one go.
	}

	//
	// Read TM_Animation data.
	ReadTM( &resFp, nNumBone, nNumFrame );
	
	// Read frame attributes.
	resFp.Read( m_pAttr, sizeof(MOTION_ATTR) * nNumFrame, 1 );

	resFp.Read( &m_nMaxEvent, 4, 1 );	// Store event coordinates
	if( m_nMaxEvent > 0 )
		resFp.Read( m_vEvent, sizeof(D3DXVECTOR3) * m_nMaxEvent, 1 );
	

	resFp.Close();

//\tm_vPivot = m_pMotion[0].m_vPos;\t\t\t// Receives the POS value of Bip01.  It is the reference coordinate of the pelvis.

	return SUCCESS;
}

//
//  Reads the core part of Motion. Can be called standalone from outside.
//
void	CMotion :: ReadTM( CResFile *file, int nNumBone, int nNumFrame )
{
	int		nNumSize = 0;
	int		nFrame = 0;
	int		i = 0;

	m_nMaxBone = nNumBone;		// Not needed if called from LoadMotion(), but needed if ReadTM is ever called separately.
	m_nMaxFrame = nNumFrame;

	//--- Read skeleton structure info.
	m_pBoneInfo = new BONE[ nNumBone ];			// Allocate as many as the bone count
	memset( m_pBoneInfo, 0, sizeof(BONE) * nNumBone );		// zero clear
	
	int		nLen;
	for( i = 0; i < nNumBone; i ++ )
	{
		file->Read( &nLen, 4, 1 );
		if( nLen > 32 )		
			FLERROR_LOG( PROGRAM_NAME, _T( "%s bonename is too long" ), m_szName );

		file->Read( m_pBoneInfo[i].m_szName,	nLen, 1 );		// bone node name
		file->Read( &m_pBoneInfo[i].m_mInverseTM,	sizeof(D3DXMATRIX), 1 );			// Inv NODE TM
		file->Read( &m_pBoneInfo[i].m_mLocalTM,		sizeof(D3DXMATRIX), 1 );			// LocalTM
		file->Read( &m_pBoneInfo[i].m_nParentIdx,	4, 1 );								// parent bone index
	}
	
	// Set the parent pointer
	for( i = 0; i < nNumBone; i ++ )
	{
		if( m_pBoneInfo[i].m_nParentIdx == -1 )			// If there is no parent, the parent pointer is null
			m_pBoneInfo[i].m_pParent = NULL;
		else
			m_pBoneInfo[i].m_pParent = &m_pBoneInfo[ m_pBoneInfo[i].m_nParentIdx ];
	}
	

	file->Read( &nNumSize, 4, 1 );			// Read frame size - memory pool size
	//--- Read motion.
	m_pMotion		= new TM_ANIMATION[ nNumSize ];		// Memory pool
	m_pBoneFrame	= new BONE_FRAME[ nNumBone ];
	m_pAttr			= new MOTION_ATTR[ nNumFrame ];
	memset( m_pAttr, 0, sizeof(MOTION_ATTR) * nNumFrame );	// It was nNumSize, but nNumFrame seems to be correct.
	TM_ANIMATION	*p = m_pMotion;
	int		nCnt = 0;
	
	// Loop over the number of bones
	for( i = 0; i < nNumBone; i ++ )
	{
		file->Read( &nFrame, 4, 1 );
		if( nFrame == 1 )		// If 1, the current bone has frames
		{
			m_pBoneFrame[i].m_pFrame = p;
			file->Read( m_pBoneFrame[i].m_pFrame, sizeof(TM_ANIMATION) * nNumFrame, 1 );		// Read in one go.
			p += nNumFrame;
			nCnt += nNumFrame;
//			for( j = 0; j < nNumFrame; j ++ )
//			{
//				file->Read( &(p->m_mAniTM), sizeof(D3DXMATRIX), 1 );
//				file->Read( &(p->m_qRot), sizeof(D3DXQUATERNION), 1 );
//				file->Read( &(p->m_vPos), sizeof(D3DXVECTOR3), 1 );
//				p ++;
//				nCnt ++;
//			}
		} else			// The current bone has no frames
		{
			file->Read( &(m_pBoneFrame[i].m_mLocalTM), sizeof(D3DXMATRIX), 1 );			// If there are no frames, read only LocalTM
			m_pBoneFrame[i].m_pFrame = NULL;
			// It was put into m_mLocalTM, so it does not need to go into the memory pool.
		}
	}
	
	if( nCnt != nNumSize )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s : frame size error" ), m_szName );
	}	
}

//
// Bone animation
// 
void	CMotion :: AnimateBone( D3DXMATRIX *pmUpdateBone, CMotion *pMotionOld, float fFrameCurrent, int nNextFrame, int nFrameOld, BOOL bMotionTrans, float fBlendWeight )
{
	int		i;
	BONE	*pBone = m_pBoneInfo;		// Start pointer of this model's bones.
	TM_ANIMATION	*pFrame = NULL;					// Current frame
	TM_ANIMATION	*pNext = NULL;					// Next frame
	TM_ANIMATION	*pFrameOld = NULL;				// Frame of the previous motion
//	D3DXMATRIX	*pMatBone = m_mUpdateBone;
	D3DXMATRIX	*pMatBones = pmUpdateBone;			// Start pointer of the update matrix list
	int			nCurrFrame;
	float		fSlp;
	D3DXQUATERNION		qSlerp;
	D3DXVECTOR3			vSlerp;
	BONE_FRAME	*pBoneFrame = NULL;
	BONE_FRAME	*pBoneFrameOld = NULL;		// Bone hierarchy
	D3DXMATRIX	m1, m2;

	if( pMotionOld == NULL )	// Only prevents a null reference error when doing pMotionOld->
		pMotionOld = this;

	// When there is an animation motion
	i = m_nMaxBone;
	// Slerp calculation for interpolation.
	nCurrFrame = (int)fFrameCurrent;				// Strip the decimal part, keep only the integer part..
	fSlp = fFrameCurrent - (float)nCurrFrame;	// Get only the decimal part
	/////////////////////////////

//	int	nNextFrame = GetNextFrame();
	pBoneFrame	  = m_pBoneFrame;
	pBoneFrameOld = pMotionOld->m_pBoneFrame;		// Bone hierarchy of the previous motion
	// Loop over the bone count
	while( i-- )
	{
		if( pBoneFrameOld->m_pFrame )
			pFrameOld = &pBoneFrameOld->m_pFrame[nFrameOld];		// For now set it to 0.  The nCurrFrame of the previous motion must also be remembered.
		else
			pFrameOld = NULL;		// For now set it to 0.  The nCurrFrame of the previous motion must also be remembered.
		if( pBoneFrame->m_pFrame )		// When this bone has frames
		{
			pFrame = &pBoneFrame->m_pFrame[ nCurrFrame ];		// Get the current frame pointer
			pNext  = &pBoneFrame->m_pFrame[ nNextFrame ];		// Get the next frame pointer

			D3DXQuaternionSlerp( &qSlerp, &pFrame->m_qRot, &pNext->m_qRot, fSlp );	// Get the interpolated quaternion
			D3DXVec3Lerp( &vSlerp, &pFrame->m_vPos, &pNext->m_vPos, fSlp );		// Get the interpolated Pos vector

			if( bMotionTrans )	// Do we need to blend with the previous motion
			{
				float	fBlendSlp = fBlendWeight;
				if( pFrameOld )
				{
					D3DXQuaternionSlerp( &qSlerp, &pFrameOld->m_qRot, &qSlerp, fBlendSlp );	// Blend the previous motion and the current frame
					D3DXVec3Lerp( &vSlerp, &pFrameOld->m_vPos, &vSlerp, fBlendSlp );		// Get the interpolated Pos vector
				} else
				{
					D3DXQUATERNION	qLocal;
					D3DXVECTOR3		vLocal;
					D3DXMATRIX		*pmLocalTM = &pBoneFrameOld->m_mLocalTM;
					D3DXQuaternionRotationMatrix( &qLocal, pmLocalTM );
					vLocal.x = pmLocalTM->_41;
					vLocal.y = pmLocalTM->_42;
					vLocal.z = pmLocalTM->_43;
					D3DXQuaternionSlerp( &qSlerp, &qLocal, &qSlerp, fBlendSlp );	// Blend the previous motion and the current frame
					D3DXVec3Lerp( &vSlerp, &vLocal, &vSlerp, fBlendSlp );		// Get the interpolated Pos vector
				}
			}

			// Calculate matAniTM
			// Build the translation matrix
			D3DXMatrixTranslation( &m1,	 vSlerp.x,  vSlerp.y,  vSlerp.z );
		
			// Build the rotation matrix from the quaternion-interpolated rotation key
			D3DXMatrixRotationQuaternion( &m2, &qSlerp );
			m2 *= m1;		// Translation matrix X rotation matrix = animation matrix

			if( pBone->m_pParent )
				m2 *= pMatBones[ pBone->m_nParentIdx ];		// If there is no parent it is the root, and multiplying by the identity matrix is unnecessary, so it was omitted.
//				else
//\t\t\t\t\tm2 = m2 * *pmWorld;  // This part was omitted.  mCenter is the identity matrix.
			
			// WorldTM = LocalTM * ParentTM;
			// Store the final transformed world matrix in a member so Render() can call SetTransform.
		} else
		// When this bone has no frames.
		{
			if( bMotionTrans )	// Do we need to blend with the previous motion
			{
				float	fBlendSlp = fBlendWeight;
				D3DXQUATERNION	qLocal;
				D3DXVECTOR3		vLocal;
				D3DXMATRIX		*pmLocalTM = &pBoneFrame->m_mLocalTM;
				D3DXQuaternionRotationMatrix( &qLocal, pmLocalTM );
				vLocal.x = pmLocalTM->_41;
				vLocal.y = pmLocalTM->_42;
				vLocal.z = pmLocalTM->_43;	// Extract the LocalTM of the current frame as a quaternion and a vector.

				if( pFrameOld )
				{
					D3DXQuaternionSlerp( &qSlerp, &pFrameOld->m_qRot, &qLocal, fBlendSlp );	// Blend the previous motion and the current frame
					D3DXVec3Lerp( &vSlerp, &pFrameOld->m_vPos, &vLocal, fBlendSlp );		// Get the interpolated Pos vector
				} else
				{
					D3DXQUATERNION	qLocal2;
					D3DXVECTOR3		vLocal2;
					D3DXMATRIX		*pmLocalTM2 = &pBoneFrameOld->m_mLocalTM;
					D3DXQuaternionRotationMatrix( &qLocal2, pmLocalTM2 );
					vLocal2.x = pmLocalTM2->_41;
					vLocal2.y = pmLocalTM2->_42;
					vLocal2.z = pmLocalTM2->_43;
					D3DXQuaternionSlerp( &qSlerp, &qLocal2, &qLocal, fBlendSlp );	// Blend the previous motion and the current frame
					D3DXVec3Lerp( &vSlerp, &vLocal2, &vLocal, fBlendSlp );		// Get the interpolated Pos vector
				}
				D3DXMatrixTranslation( &m1,	 vSlerp.x,  vSlerp.y,  vSlerp.z );
			
				// Build the rotation matrix from the quaternion-interpolated rotation key
				D3DXMatrixRotationQuaternion( &m2, &qSlerp );
				m2 *= m1;			// Translation matrix X rotation matrix = animation matrix
			} else
				m2 = pBoneFrame->m_mLocalTM;

			if( pBone->m_pParent )
				m2 *= pMatBones[ pBone->m_nParentIdx ];
//				else
//					m2 = m2 * *pmWorld;
		}

		*pmUpdateBone = m2;		// Final world transform matrix of this bone

		pBoneFrame ++;
		pBoneFrameOld ++;
		pBone ++;					// bone ++
		pmUpdateBone ++;			// bone transform matrix ++
	}
}

