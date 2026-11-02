#include "stdafx.h"

#include <stdio.h>
#include <dxerr9.h>
#include "Object3D.h"
#include "Material.h"
//#include "..\DirectX\dxutil.h"
#include "xUtil3D.h"
#include "ModelObject.h"
#include "../Common/SeasonEffect.h"

#ifdef __BS_TEST_MTE
#include "Console.h"
#endif


LPDIRECT3DTEXTURE9	g_pReflectMap = NULL;

LPDIRECT3DVERTEXDECLARATION9 g_pSkinVertexDeclaration;
LPDIRECT3DVERTEXDECLARATION9 g_pShadowVertexDeclaration;
LPDIRECT3DVERTEXSHADER9 g_pSkiningVS;
LPDIRECT3DVERTEXSHADER9 g_pShadowVS;
//DWORD	g_dwSkiningVS = 0xFFFFFFFF;

D3DXMATRIX	g_mReflect = D3DXMATRIX(  0.50f, 0.00f, 0.00f, 0.00f,
									  0.00f,-0.50f, 0.00f, 0.00f,
									  0.00f, 0.00f, 1.00f, 0.00f,
									  0.50f, 0.50f, 0.00f, 1.00f );

extern float s_fDiffuse[];
extern float s_fAmbient[];
extern D3DXVECTOR4 s_vLight;		// light vector
extern D3DXVECTOR4 s_vLightPos;		// light position
extern D3DXMATRIX s_mViewProj;		// 
extern D3DXMATRIX s_mView;		// 
extern D3DXMATRIX s_mProj;		// 
extern BOOL	s_bLight;
extern BOOL	s_bNight;
extern BOOL s_bFog;
extern BOOL s_bOutDoor;
extern float s_fFogStart;
extern float s_fFogEnd;


#ifndef	__WORLDSERVER
HRESULT		CreateSkinningVS( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName )
{
	HRESULT hr;
    LPD3DXBUFFER pCode;

    // Setup the vertex declaration
    D3DVERTEXELEMENT9 decl[] =
    {
        { 0,   0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_POSITION     , 0}, 
        { 0,  12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDWEIGHT  , 0}, 
        { 0,  20, D3DDECLTYPE_SHORT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDINDICES , 0}, 
        { 0,  24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_NORMAL       , 0}, 
        { 0,  36, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_TEXCOORD     , 0}, 
        D3DDECL_END()
    };
	
#ifdef	_DEBUG
	// skinning shader
    if( FAILED( hr = pd3dDevice->CreateVertexDeclaration( decl, &g_pSkinVertexDeclaration ) ) )
        return hr;
    // Create vertex shader from a file
    if( FAILED( hr = D3DXAssembleShaderFromFile( szFileName, NULL, NULL, 0, &pCode, NULL ) ) )
        return hr;
    if( FAILED( hr = pd3dDevice->CreateVertexShader( (DWORD*)pCode->GetBufferPointer(), &g_pSkiningVS ) ) )
    {
		SAFE_RELEASE( pCode );
        return hr;
    }
	SAFE_RELEASE( pCode );
#else
    if( FAILED( hr = pd3dDevice->CreateVertexDeclaration( decl, &g_pSkinVertexDeclaration ) ) )
        return hr;

	// Assemble the vertex shader file
	if( FAILED( hr = D3DXAssembleShaderFromResource(NULL, MAKEINTRESOURCE(IDR_DATA1), NULL, NULL, 0, &pCode, NULL ) ) )
		return hr;
	// Create the vertex shader
	if( FAILED( hr = pd3dDevice->CreateVertexShader( (DWORD*)pCode->GetBufferPointer(),
													&g_pSkiningVS ) ) ) 
	{
		SAFE_RELEASE( pCode );
		return hr;
	}
	SAFE_RELEASE( pCode );
#endif
	return S_OK;
}

HRESULT		CreateShadowVS( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName )
{
	HRESULT hr;
    LPD3DXBUFFER pCode;
	
    // Setup the vertex declaration
    D3DVERTEXELEMENT9 decl[] =
    {
        { 0,   0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_POSITION     , 0}, 
        { 0,  12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_NORMAL       , 0}, 
        { 0,  24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_TEXCOORD     , 0}, 
        D3DDECL_END()
    };
	
#ifdef	_DEBUG
	// Shadow shader
    if( FAILED( hr = pd3dDevice->CreateVertexDeclaration( decl, &g_pShadowVertexDeclaration ) ) )
        return hr;
    // Create vertex shader from a file
    if( FAILED( hr = D3DXAssembleShaderFromFile( szFileName, NULL, NULL, 0, &pCode, NULL ) ) )
        return hr;
    if( FAILED( hr = pd3dDevice->CreateVertexShader( (DWORD*)pCode->GetBufferPointer(), &g_pShadowVS ) ) )
    {
		SAFE_RELEASE( pCode );
        return hr;
    }
	SAFE_RELEASE( pCode );
#else
    if( FAILED( hr = pd3dDevice->CreateVertexDeclaration( decl, &g_pShadowVertexDeclaration ) ) )
        return hr;
	
	// Assemble the vertex shader file
	if( FAILED( hr = D3DXAssembleShaderFromResource(NULL, MAKEINTRESOURCE(IDR_DATA1), NULL, NULL, 0, &pCode, NULL ) ) )
		return hr;
	// Create the vertex shader
	if( FAILED( hr = pd3dDevice->CreateVertexShader( (DWORD*)pCode->GetBufferPointer(),
		&g_pShadowVS ) ) ) 
	{
		SAFE_RELEASE( pCode );
		return hr;
	}
	SAFE_RELEASE( pCode );
#endif
	return S_OK;
}


void	DeleteVertexShader( LPDIRECT3DDEVICE9 pd3dDevice )
{
    if( g_pSkiningVS )
        SAFE_RELEASE( g_pSkiningVS );
    if( g_pShadowVS )
        SAFE_RELEASE( g_pShadowVS );
	if( g_pSkinVertexDeclaration )
		SAFE_RELEASE( g_pSkinVertexDeclaration );
	if( g_pShadowVertexDeclaration )
		SAFE_RELEASE( g_pShadowVertexDeclaration );
}

LPDIRECT3DVERTEXBUFFER9		g_pd3d_ShadowVB;

HRESULT		CreateShadowMask( LPDIRECT3DDEVICE9 pd3dDevice, int nWidth, int nHeight )
{
	HRESULT	hr;

	hr = pd3dDevice->CreateVertexBuffer( 4 * sizeof(SHADOWMASK_VERTEX),
										 D3DUSAGE_WRITEONLY, D3DFVF_SHADOWMASKVERTEX,
										 D3DPOOL_MANAGED, &g_pd3d_ShadowVB, NULL );
	if( FAILED(hr) )
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to create vertex buffer" ) );

	SHADOWMASK_VERTEX *pVertex;
	hr = g_pd3d_ShadowVB->Lock(0, 4 * sizeof(SHADOWMASK_VERTEX), (void **)&pVertex, 0);
	if( FAILED(hr) )
		return hr;
	memset( pVertex, 0x00, 4 * sizeof(SHADOWMASK_VERTEX) );
	pVertex[0].x = 0.0f;	pVertex[0].y = 0.0f;
	pVertex[1].x = (float)nWidth; pVertex[1].y = 0.0f;
	pVertex[2].x = 0.0f; pVertex[2].y = (float)nHeight;
	pVertex[3].x = (float)nWidth; pVertex[3].y = (float)nHeight;
	
	pVertex[0].color = pVertex[1].color = pVertex[2].color = pVertex[3].color = 0x44000000;
	
	g_pd3d_ShadowVB->Unlock();
	
	return S_OK;
}

void	RenderShadowMask( LPDIRECT3DDEVICE9 pd3dDevice )
{
	pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);

	pd3dDevice->SetRenderState(D3DRS_STENCILFUNC,   D3DCMP_LESSEQUAL);
    pd3dDevice->SetRenderState(D3DRS_STENCILPASS,   D3DSTENCILOP_KEEP);
    pd3dDevice->SetRenderState(D3DRS_STENCILREF,    1);
	
	pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
	pd3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    pd3dDevice->SetRenderState(D3DRS_SRCBLEND,  D3DBLEND_SRCALPHA);
    pd3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	
	
	pd3dDevice->SetVertexShader( NULL );
	pd3dDevice->SetVertexDeclaration( NULL );
	pd3dDevice->SetFVF( D3DFVF_SHADOWMASKVERTEX );
	pd3dDevice->SetStreamSource(0, g_pd3d_ShadowVB, 0, sizeof(SHADOWMASK_VERTEX));

	pd3dDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);

	// reset
	pd3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	pd3dDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
    pd3dDevice->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    pd3dDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

void	DeleteShadowMask( void )
{
	SAFE_RELEASE( g_pd3d_ShadowVB );
}

#endif // !__WORLDSERVER
////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////
CObject3DMng		g_Object3DMng;

CObject3DMng :: CObject3DMng()
{
	Init();
}

CObject3DMng :: ~CObject3DMng()
{
	Destroy();
}

void	CObject3DMng :: Init( void )
{
	m_mapObject3D.clear();
}

// discard both device resources and memory.
void	CObject3DMng :: Destroy( void )
{
	for( std::map<std::string, CObject3D*>::iterator i = m_mapObject3D.begin(); i != m_mapObject3D.end(); ++i )
	{
		i->second->DeleteDeviceObjects();
		SAFE_DELETE( i->second );
	}

	Init();
}

HRESULT CObject3DMng :: InvalidateDeviceObjects()
{
	DeleteDeviceObjects();
	return  S_OK;
}

// discard device resources only.
HRESULT CObject3DMng :: DeleteDeviceObjects()
{
	for( std::map<std::string, CObject3D*>::iterator i = m_mapObject3D.begin(); i != m_mapObject3D.end(); ++i )
		i->second->DeleteDeviceObjects();

	return S_OK;
}

// find and delete the material that uses pTexture.
// if the texture is shared, check the use counter and delete only when it is 1..
int CObject3DMng::DeleteObject3D( CObject3D *pObject3D )
{
	if( !pObject3D )
		return FALSE;
	if( m_mapObject3D.size() == 0 )
		return FALSE;
	if( pObject3D->m_nUseCnt > 1 )
		pObject3D->m_nUseCnt--;
	else
	{
		m_mapObject3D.erase( pObject3D->m_szFileName );
		SAFE_DELETE( pObject3D );
		return TRUE;
	}
	return FALSE;
}



//
//
//
CObject3D		*CObject3DMng :: LoadObject3D( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName )
{
	char sFile[MAX_PATH]	= { 0,};
	FLStrcpy( sFile, _countof( sFile ), szFileName );
	FLStrLowercase( sFile, _countof( sFile ) );

	std::map<std::string, CObject3D*>::iterator i		= m_mapObject3D.find( sFile );
	if( i != m_mapObject3D.end() )
	{
		i->second->m_nUseCnt++;
		return i->second;
	}
	CObject3D* pObject3D	= new CObject3D;
	pObject3D->InitDeviceObjects( pd3dDevice );
	if( pObject3D->LoadObject( szFileName ) == FAIL )
	{
		SAFE_DELETE( pObject3D );
		return NULL;
	}
	pObject3D->m_nUseCnt	= 1;
	bool bResult	= m_mapObject3D.insert( std::map<std::string, CObject3D*>::value_type( sFile, pObject3D ) ).second;
	UNREFERENCED_PARAMETER( bResult );

	return pObject3D;
}

// check periodically and drop from memory those not used for a long time.
// do not use this on the server.
void CObject3DMng :: Process( void )
{
}




////////////////////////////////////////////////////////////////////////////////////
///////////////
///////////////
///////////////
///////////////
///////////////
///////////////
////////////////////////////////////////////////////////////////////////////////////


CObject3D :: CObject3D()
{
	Init();
}

CObject3D :: ~CObject3D()
{
	Destroy();
}

void	CObject3D :: Init( void )
{
	m_pGroup	  = &m_Group[0];
	memset( m_Group, 0, sizeof(m_Group) );
//	m_pObject	  = NULL;
//	_mUpdate	  = NULL;
	m_pmExternBone = m_pmExternBoneInv = NULL;
	m_pBaseBone	   = NULL;
	m_pBaseBoneInv = NULL;
	m_pMotion = NULL;
	memset( &m_CollObject, 0, sizeof(m_CollObject) );
	m_CollObject.m_Type = GMT_ERROR;
	m_nID = 0;
	m_nHavePhysique = FALSE;
//	m_nMaxObject = 0;
	m_nMaxBone = 0;
	m_bSendVS = 0;
	m_bLOD = 0;
	memset( m_szFileName, 0, sizeof(m_szFileName) );

	m_vForce1.x = m_vForce1.y = m_vForce1.z = 0;
	m_vForce2.x = m_vForce2.y = m_vForce2.z = 0;

	m_vForce3.x = m_vForce3.y = m_vForce3.z = 0;	// 9th refine related (additional sword glow feature)
	m_vForce4.x = m_vForce4.y = m_vForce4.z = 0;

	m_vBBMin.x = m_vBBMin.y = m_vBBMin.z = 65535.0;
	m_vBBMax.x = m_vBBMax.y = m_vBBMax.z = -65535.0;
	m_nMaxFace = 0;
	m_nNoTexture = 0;
	m_nNoEffect = 0;

	m_nMaxEvent = 0;
	memset( m_vEvent, 0, sizeof(m_vEvent) );

	m_fScrlU = m_fScrlV = 0.0f;

	m_nUseCnt = 0;	// initialize to 0 for now
	
	m_fAmbient[0] = 1.0f;
	m_fAmbient[1] = 1.0f;
	m_fAmbient[2] = 1.0f;

	m_nTextureEx = 0;
	m_pAttr = NULL;
#ifdef __YENV
	m_pNormalDecl	= NULL;
#endif //__YENV	

#ifdef __BS_EFFECT_LUA
	m_dwEffect_EX = 0;

	m_pMteData = NULL;
#endif;
}

void	CObject3D :: Destroy( void )
{
	int		i, j, k;

	for( j = 0; j < MAX_GROUP; j ++ )
	{
		GMOBJECT *pObject = m_Group[j].m_pObject;
		for( i = 0; i < m_Group[j].m_nMaxObject; i ++ )
		{
			SAFE_DELETE_ARRAY( pObject[i].m_pVertexList );
			SAFE_DELETE_ARRAY( pObject[i].m_pPhysiqueVertex );
			for( k = 0; k < pObject[i].m_nMaxMtrlBlk; k ++ )
			{
			#if !defined(__WORLDSERVER) 
				g_TextureMng.DeleteMaterial( pObject[i].m_pMtrlBlkTexture[k] );	// delete the texture that was in use. Do not delete if shared.
			#endif // !__WORLDSERVER

#ifdef __YENV
				if( g_Option.m_bSpecBump )
				{
					SAFE_RELEASE( pObject[i].m_pNormalTexture[k] );
					SAFE_RELEASE( pObject[i].m_pNoSpecTexture[k] );
				}
#endif //__YENV
			}
			SAFE_DELETE_ARRAY( pObject[i].m_pMtrlBlk );
			SAFE_DELETE_ARRAY( pObject[i].m_pMtrlBlkTexture );
			SAFE_DELETE_ARRAY( pObject[i].m_pFrame );

#ifdef __YENV
			SAFE_DELETE_ARRAY( pObject[i].m_pNormalTexture );		
			SAFE_DELETE_ARRAY( pObject[i].m_pNoSpecTexture );		
#endif //__YENV

			SAFE_DELETE_ARRAY( pObject[i].m_pVB );
			SAFE_DELETE_ARRAY( pObject[i].m_pIB );
			pObject[i].m_pIIB = NULL;		// IIB uses the same block as IB, so do not delete it.
		}
	}
	
	SAFE_DELETE_ARRAY( m_CollObject.m_pVertexList );
	SAFE_DELETE_ARRAY( m_CollObject.m_pPhysiqueVertex );
	SAFE_DELETE_ARRAY( m_CollObject.m_pMtrlBlk );
	SAFE_DELETE_ARRAY( m_CollObject.m_pMtrlBlkTexture );
	SAFE_DELETE_ARRAY( m_CollObject.m_pFrame );

	
	SAFE_DELETE_ARRAY( m_pAttr );
	
	SAFE_DELETE_ARRAY( m_CollObject.m_pVB );
	SAFE_DELETE_ARRAY( m_CollObject.m_pIB );
	m_CollObject.m_pIIB = NULL;		// IIB uses the same block as IB, so do not delete it.

	DeleteDeviceObjects();	// m_pObject[].m_pd3d_VB
	// to delete m_pObject, DeleteDeviceObjets() must be called first.

#ifdef __YENV
	SAFE_DELETE_ARRAY( m_CollObject.m_pNormalTexture );		
	SAFE_DELETE_ARRAY( m_CollObject.m_pNoSpecTexture );		
#endif //__YENV
	
	
	SAFE_DELETE_ARRAY( m_Group[0].m_pObject );		// it is a single contiguous memory pool, so deleting only [0] is enough.
	m_Group[1].m_pObject = NULL;
	m_Group[2].m_pObject = NULL;
	SAFE_DELETE_ARRAY( m_Group[0]._mUpdate );		// it is a single contiguous memory pool, so deleting only [0] is enough.
	m_Group[1]._mUpdate = NULL;
	m_Group[2]._mUpdate = NULL;
	// the collision mesh does not create d3d_VB, so DeleteDevice is not needed.
	SAFE_DELETE_ARRAY( m_pBaseBone );
	SAFE_DELETE( m_pMotion );

#ifdef __BS_EFFECT_LUA
	m_dwEffect_EX = 0;

	SAFE_DELETE( m_pMteData );
#endif;

	Init();
}

int		CObject3D :: GetMaxVertex( void )
{
	int		i, nMax = 0;
	for( i = 0; i < m_pGroup->m_nMaxObject; i ++ )
		nMax += m_pGroup->m_pObject[i].m_nMaxVertexList;
	return nMax;
}

int		CObject3D :: GetMaxFace( void )
{
	int		i, nMax = 0;
	for( i = 0; i < m_pGroup->m_nMaxObject; i ++ )
		nMax += m_pGroup->m_pObject[i].m_nMaxFaceList;
	return nMax;
}

int		CObject3D :: GetMaxMtrlBlk( void )
{
	int		i, nMax = 0;
	for( i = 0; i < m_pGroup->m_nMaxObject; i ++ )
		nMax += m_pGroup->m_pObject[i].m_nMaxMtrlBlk;
	return nMax;
}


//
//	create/recreate the vertex buffer.
//
HRESULT CObject3D::RestoreDeviceObjects( LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, D3DPOOL pool )
{
	int		i, j;
	GMOBJECT	*pObj;

	for( j = 0; j < MAX_GROUP; j ++ )
	{
		GMOBJECT	*pObject = m_Group[j].m_pObject;
		int			nMaxObject = m_Group[j].m_nMaxObject;
		for( i = 0; i < nMaxObject; i ++ )
		{
			pObj = &pObject[i];
			if( pObj->m_Type == GMT_SKIN )	
			{

				#ifdef __YENV
				if( pObj->m_bBump && g_Option.m_bSpecBump )
				{
					ExtractBuffers( GMT_SKIN, &ppd3d_VB[i], pObj );
				}
				#endif //__YENV

				// skin needs a separate vertex buffer, so receive the vertex buffer into the specified external pointer.
				CreateDeviceBuffer( pObj, &ppd3d_VB[i], pool );

			} else
			{
				if( pObj->m_pd3d_VB )	
					continue;

				#ifdef __YENV
				if( pObj->m_bBump && g_Option.m_bSpecBump )
					ExtractBuffers( GMT_NORMAL, NULL, pObj );
				#endif //__YENV

				CreateDeviceBuffer( pObj, NULL, pool );

			}
		}
		ppd3d_VB += m_Group[j].m_nMaxObject;
	}


	return S_OK;
}	

HRESULT CObject3D::InvalidateDeviceObjects()
{
	DeleteDeviceObjects();
	return  S_OK;
}	

HRESULT CObject3D::DeleteDeviceObjects()
{
	int		i, j;
	GMOBJECT	*pObj;
	
	for( j = 0; j < MAX_GROUP; j ++ )
	{
		GMOBJECT	*pObject = m_Group[j].m_pObject;
		int			nMaxObject = m_Group[j].m_nMaxObject;
		for( i = 0; i < nMaxObject; i ++ )
		{
			pObj = &pObject[i];
			SAFE_RELEASE( pObj->m_pd3d_VB );
			SAFE_RELEASE( pObj->m_pd3d_IB );
			
#ifdef __YENV
			if( g_Option.m_bSpecBump )
			{
				for( int k=0; k < pObj->m_nMaxMtrlBlk; k++ )
				{
					if( pObj->m_pNormalTexture )
						SAFE_RELEASE( pObj->m_pNormalTexture[k] );
					
					if( pObj->m_pNoSpecTexture )
						SAFE_RELEASE( pObj->m_pNoSpecTexture[k] );
				}
			}
#endif //__YENV
			
			
			// m_pTexture of MtrlBlk is not deleted here.
		}
	}

#ifdef __YENV	
	SAFE_RELEASE( m_pNormalDecl );		// vertex declaration
#endif //__YENV

	return  S_OK;
}	

int		g_MaxVB = 0;
//
//	create vertex buffer & index buffer.
//
HRESULT	CObject3D :: CreateDeviceBuffer( GMOBJECT *pObject, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, D3DPOOL pool )
{
#ifdef	__WORLDSERVER
	UNREFERENCED_PARAMETER( pObject );		UNREFERENCED_PARAMETER( ppd3d_VB );	UNREFERENCED_PARAMETER( pool );
	return S_OK;
#else
//	pool = D3DPOOL_MANAGED;
	
	HRESULT		hr;
	int			nVertexSize;
	DWORD		dwFVF;
	DWORD		dwUsage = D3DUSAGE_WRITEONLY;

	if( g_bUsableVS == FALSE && pObject->m_pPhysiqueVertex )	// if the vertex shader is not supported and the object needs skinning
		dwUsage |= D3DUSAGE_SOFTWAREPROCESSING;		// create as a software vertex buffer.

	nVertexSize = pObject->m_nVertexSize;
	dwFVF		= pObject->m_dwFVF;

	if( ppd3d_VB == NULL )		// if ppd3d_VB is null, use the internal... this->m_pd3d_VB.
	{
		// create vertexbuffer
		if( pObject->m_pd3d_VB == NULL )
		{
			// for Indexed Primitive
			g_MaxVB += (pObject->m_nMaxVB * nVertexSize);

	#ifdef __YENV_WITHOUT_BUMP
			hr = m_pd3dDevice->CreateVertexBuffer(  pObject->m_nMaxVB * nVertexSize,
													dwUsage, dwFVF,
													pool, &pObject->m_pd3d_VB, NULL );
	#else //__YENV_WITHOUT_BUMP
			hr = m_pd3dDevice->CreateVertexBuffer(  pObject->m_nMaxVB * nVertexSize,
				dwUsage, dwFVF,
				pool, &pObject->m_pd3d_VB, NULL );
	#endif //__YENV_WITHOUT_BUMP

			if( FAILED(hr) )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "1 %s Object3D vertex buffer creation failed (%s) : m_nMaxVB=%d, nVertexSize=%d, dwFVF=%d, dwUsage=%d, pool=%d %08x" ),
																		  m_szFileName, DXGetErrorString9(hr), pObject->m_nMaxVB, 
																		  nVertexSize, dwFVF, dwUsage, (int)pool, (int)m_pd3dDevice );

				// load the mesh through the Object3D manager and get its pointer.
				if( FAILED( hr = m_pd3dDevice->TestCooperativeLevel() ) )		// log an error if the device is poor.
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "%s CObject3D device failure %08x" ), m_szFileName, (int)hr );
				}
				int *p = NULL;
				*p = 1;
				return E_FAIL;
			}
			SendVertexBuffer( pObject, pObject->m_pd3d_VB );
		}
	} else
	{
		if( *ppd3d_VB == NULL )		// not allocated yet
		{
			// for Indexed Primitive
			g_MaxVB += (pObject->m_nMaxVB * nVertexSize);

	#ifdef __YENV_WITHOUT_BUMP
			hr = m_pd3dDevice->CreateVertexBuffer(  pObject->m_nMaxVB * nVertexSize,
													dwUsage, dwFVF,
													pool, ppd3d_VB, NULL );
	#else //__YENV_WITHOUT_BUMP
			hr = m_pd3dDevice->CreateVertexBuffer(  pObject->m_nMaxVB * nVertexSize,
				dwUsage, dwFVF,
				pool, ppd3d_VB, NULL );			
	#endif //__YENV_WITHOUT_BUMP

			if( FAILED(hr) )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "2 %s Object3D vertex buffer creation failed (%s) : m_nMaxVB=%d, nVertexSize=%d, dwFVF=%d, dwUsage=%d, pool=%d %08x" ),
																		  m_szFileName, DXGetErrorString9(hr), pObject->m_nMaxVB, 
																		  nVertexSize, dwFVF, dwUsage, (int)pool, (int)m_pd3dDevice );

				if( FAILED( hr = m_pd3dDevice->TestCooperativeLevel() ) )		// log an error if the device is poor.
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "%s CObject3D device failure %08x" ), m_szFileName, (int)hr );
				}
				int *p = NULL;
				*p = 1;
				return E_FAIL;
			}
			SendVertexBuffer( pObject, *ppd3d_VB );
		}
	}
	
	// create indexbuffer
	if( pObject->m_pd3d_IB == NULL )
	{
		g_MaxVB += (pObject->m_nMaxIB * sizeof(WORD));

		hr = m_pd3dDevice->CreateIndexBuffer(	pObject->m_nMaxIB * sizeof(WORD),
												dwUsage, D3DFMT_INDEX16,
												D3DPOOL_MANAGED, &pObject->m_pd3d_IB, NULL );
		if( FAILED(hr) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "%s Object3D index buffer creation failed (%s) : m_nMaxIB=%d" ),
													m_szFileName, DXGetErrorString9(hr), pObject->m_nMaxIB );
			int *p = NULL;
			*p = 1;
			return E_FAIL;
		}
		SendIndexBuffer( pObject );
	}
	
	
	return S_OK;
#endif // !__WORLDSERVER
}

// is szFileName an animation file?
int CObject3D::IsAnimateFile( LPCTSTR szFileName )
{
	CResFile resFp;

	BOOL bRet = resFp.Open( szFileName, "rb" );
	if( bRet == FALSE )	
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "IsAnimateFile : failed to read %s" ), szFileName );
		return FAIL;
	}
	char c0;
	int d0;
	char buff[64];
	D3DXVECTOR3 v;
	float f0;

	resFp.Read( &c0, 1, 1 );		// read file name string length.
	resFp.Read( buff, c0, 1 );	// read file name.
	resFp.Read( &d0, 4, 1 );		// version
	
	resFp.Read( &d0, 4, 1 );		// Serial ID
	resFp.Read( &v, sizeof(D3DXVECTOR3), 1 );		// coordinates of sword glow 1,2; let's do it this way for now.
	resFp.Read( &v, sizeof(D3DXVECTOR3), 1 );
	resFp.Read( &f0, sizeof(float), 1 );
	resFp.Read( &f0, sizeof(float), 1 );
	resFp.Seek( 16, SEEK_CUR );		// reserved
	
	resFp.Read( &v, sizeof(D3DXVECTOR3), 1 );		// representative bounding box
	resFp.Read( &v, sizeof(D3DXVECTOR3), 1 );
	resFp.Read( &f0, sizeof(float), 1 );		// per slerp
	resFp.Read( &d0, 4, 1 );					// number of ani frames. Save so that it is 0 if there is no animation.

	BOOL bAnimate = FALSE;
	if( d0 > 0 )			// is there a MaxFrame?
		bAnimate = TRUE;
	else
		bAnimate = FALSE;

	resFp.Close();

	return bAnimate;
}

//
//		Load Object
//
int		CObject3D :: LoadObject( LPCTSTR szFileName )
{
	int		nTemp = 0;
	int		nVer = 0;
	D3DXVECTOR3	vTemp;
	BOOL	bNormalObj = FALSE;

	CResFile resFp;

	BOOL bRet = resFp.Open( MakePath( DIR_MODEL, szFileName ), "rb" );
	if( bRet == FALSE )	
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read %s" ), szFileName );
		return FAIL;
	}
	Init();

	// copy file name
	char szName[MAX_PATH] = { 0, };
	FLStrcpy( m_szFileName, _countof( m_szFileName ), szFileName );
	FLStrLowercase( m_szFileName, _countof( m_szFileName ) );
//	strcpy( szName, GetFileName(szFileName) );
	GetFileName( szFileName, szName, _countof( szName ) );

	TCHAR buff[MAX_PATH] = { 0, };
	int cLen = 0;
	resFp.Read( &cLen, 1, 1 );		// read file name string length.
	resFp.Read( buff, cLen, 1 );	// read file name.
	for( int j = 0; j < cLen; j ++ )
		buff[j] = buff[j] ^ '\xcd';//(char)0xcd;	// decrypt

	if( cLen >= 64 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s file name is too long %d" ), szFileName, (int)cLen );
		return 0;
	}

	buff[cLen] = 0;	// append null at the end.
	if( _strcmpi( szName, buff ) != 0 )	// compare with the file name in the header and raise an error if different.
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Invalid file : %s, %s, %s" ), szFileName, szName, buff );
		return 0;
	}

	//--- common header section
	resFp.Read( &nVer, 4, 1 );		// version
	if( nVer < VER_MESH )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Version of %s is %d.  Latest version is %d" ), szFileName, nVer, VER_MESH );
		resFp.Close();
		return FAIL;
	}
		
	resFp.Read( &m_nID, 4, 1 );		// Serial ID
	resFp.Read( &m_vForce1, sizeof(D3DXVECTOR3), 1 );		// coordinates of sword glow 1,2; let's do it this way for now.
	resFp.Read( &m_vForce2, sizeof(D3DXVECTOR3), 1 );
//sun: 9th refine related (additional sword glow feature)
	if(nVer >= 22)
	{
		resFp.Read( &m_vForce3, sizeof(D3DXVECTOR3), 1 );		// coordinates of sword glow 3,4; let's do it this way for now.
		resFp.Read( &m_vForce4, sizeof(D3DXVECTOR3), 1 );
	}

	resFp.Read( &m_fScrlU, sizeof(float), 1 );
	resFp.Read( &m_fScrlV, sizeof(float), 1 );
	resFp.Seek( 16, SEEK_CUR );		// reserved

	resFp.Read( &m_vBBMin, sizeof(D3DXVECTOR3), 1 );		// representative bounding box
	resFp.Read( &m_vBBMax, sizeof(D3DXVECTOR3), 1 );
	resFp.Read( &m_fPerSlerp, sizeof(float), 1 );		// per slerp
	resFp.Read( &m_nMaxFrame, 4, 1 );					// number of ani frames. Save so that it is 0 if there is no animation.

	resFp.Read( &m_nMaxEvent, 4, 1 );	// event coordinates
	if( m_nMaxEvent > 0 )
		resFp.Read( m_vEvent, sizeof(D3DXVECTOR3) * m_nMaxEvent, 1 );

	resFp.Read( &nTemp, 4, 1 );
	if( nTemp )
	{
		m_CollObject.m_Type = GMT_NORMAL;
		LoadGMObject( &resFp, &m_CollObject );		// collision mesh
	}
	resFp.Read( &m_bLOD, 4, 1 );					// is there LOD?

	//--- if there is a built-in bone animation, there will be a bone count.  ex) Obj_balloon.o3d    parts_female.o3d, mvr_ostrich.o3d have separate bone files.
	resFp.Read( &m_nMaxBone, 4, 1 );

	if( m_nMaxBone > 0 )
	{
		m_pBaseBone = new D3DXMATRIX[ m_nMaxBone * 2 ];
		m_pBaseBoneInv = m_pBaseBone + m_nMaxBone;		// InverseTM is attached at the back.
		resFp.Read( m_pBaseBone,	   sizeof(D3DXMATRIX) * m_nMaxBone, 1 );		// default skeleton set 
		resFp.Read( m_pBaseBoneInv, sizeof(D3DXMATRIX) * m_nMaxBone, 1 );		// InverseTM set
		if( m_nMaxFrame > 0 )	// if there are bones and MaxFrame, it is considered to have animation.
		{
			m_pMotion = new CMotion;
			m_pMotion->ReadTM( &resFp, m_nMaxBone, m_nMaxFrame );		// read bone animation.
		}
		resFp.Read( &m_bSendVS, 4, 1 );		// is the bone count less than MAX_VS_BONE so it can be sent to the VS at once?
	}

	int nMaxGroup = (m_bLOD) ? MAX_GROUP : 1;	// if there is LOD, read all 3. Otherwise read only 1.
	LOD_GROUP *pGroup;
	int nPoolSize = 0;
	int nDebugSize = 0;
	resFp.Read( &nPoolSize, 4, 1 );		// memory pool size.
	GMOBJECT *pPool = new GMOBJECT[ nPoolSize ];	// memory pool.
	if( pPool == NULL )
		FLERROR_LOG( PROGRAM_NAME, _T( "Memory allocation failed:( %s ) %d" ), m_szFileName, nPoolSize );
	memset( pPool, 0, sizeof(GMOBJECT) * nPoolSize );
	for( int i = 0; i < nMaxGroup; i ++ )
	{
		pGroup = &m_Group[i];
		resFp.Read( &pGroup->m_nMaxObject, 4, 1 );		// geometry count

		pGroup->m_pObject = pPool;		// allocate memory pointers.
		pPool += pGroup->m_nMaxObject;

		nDebugSize += pGroup->m_nMaxObject;
		if( nDebugSize > nPoolSize )
			FLERROR_LOG( PROGRAM_NAME, _T( "Memory overflow %d, %d" ), nPoolSize, nDebugSize );

		memset( pGroup->m_pObject, 0, sizeof(GMOBJECT) * pGroup->m_nMaxObject );
		for( int j = 0; j < pGroup->m_nMaxObject; j ++ )
		{
			pGroup->m_pObject[j].m_nID = -1;
		}
		
		GMOBJECT	*pObject;
		int		nParentIdx;
		//BOOL	bAnimate = FALSE;
		int		nType;
		//------  Geometry Object
		for( int j = 0; j < pGroup->m_nMaxObject; j ++ )
		{
			pObject = &pGroup->m_pObject[j];

			resFp.Read( &nType, 4, 1 );	// Type
			pObject->m_Type = (GMTYPE)(nType & 0xffff);
			if( nType & 0x80000000 )
				pObject->m_bLight = TRUE;

			resFp.Read( &pObject->m_nMaxUseBone, 4, 1 );
			if( pObject->m_nMaxUseBone > 0 )
				resFp.Read( pObject->m_UseBone, sizeof(int) * pObject->m_nMaxUseBone, 1 );	// bone list used by the object
			
#if !defined(__YENV)
			if( pObject->m_Type == GMT_SKIN )
			{
				pObject->m_nVertexSize = sizeof(SKINVERTEX);
				pObject->m_dwFVF	   = D3DFVF_SKINVERTEX;
			} else
			{
				pObject->m_nVertexSize = sizeof(NORMALVERTEX);
				pObject->m_dwFVF	   = D3DFVF_NORMALVERTEX;
			}
#endif //__YENV

			resFp.Read( &pObject->m_nID, 4, 1 );	// Object ID
			resFp.Read( &nParentIdx, 4, 1 );			// parent idx
			pObject->m_nParentIdx = nParentIdx;		// backed up for save
			
			// if there is a parent, assign the parent pointer
			if( nParentIdx != -1 )
			{
				resFp.Read( &pObject->m_ParentType, 4, 1 );		// read parent type.
				// set the parent pointer
				switch( pObject->m_ParentType )
				{
				case GMT_BONE:		pObject->m_pParent = NULL;	break;		// if the parent is a bone, m_pParent is not used.
				case GMT_NORMAL:	pObject->m_pParent = &pGroup->m_pObject[ nParentIdx ];		break;	// if the parent is a normal object, assign its pointer.
					break;
				}
			}

			// LocalTM relative to the origin. If there is a parent, the origin becomes the parent.
			resFp.Read( &pObject->m_mLocalTM, sizeof(D3DXMATRIX), 1 );

			// load geometry
			LoadGMObject( &resFp, pObject );			// read Mesh section

#ifdef __YENV
			// set vertex buffer type to normal..
			// the size of the bump buffer changes when the ExtractBuffers function is called
			if( g_Option.m_bSpecBump )
				pObject->m_VBType = VBT_NORMAL;
#endif //__YENV
			
			if( pObject->m_Type == GMT_SKIN )
			{
#ifdef __YENV
				if( pObject->m_bBump && g_Option.m_bSpecBump )
				{
	#ifdef __YENV_WITHOUT_BUMP
					pObject->m_nVertexSize = sizeof(SKINVERTEX);
					pObject->m_dwFVF	   = D3DFVF_SKINVERTEX;
	#else //__YENV_WITHOUT_BUMP
					pObject->m_nVertexSize = sizeof(SKINVERTEX_BUMP);
					pObject->m_dwFVF	   = D3DFVF_SKINVERTEX_BUMP;
	#endif //__YENV_WITHOUT_BUMP
				}
				else
#endif //__YENV
				{
					pObject->m_nVertexSize = sizeof(SKINVERTEX);
					pObject->m_dwFVF	   = D3DFVF_SKINVERTEX;
				}
			} else
			{
#ifdef __YENV
				if( pObject->m_bBump && g_Option.m_bSpecBump )
				{
	#ifdef __YENV_WITHOUT_BUMP
					pObject->m_nVertexSize = sizeof(NORMALVERTEX);
					pObject->m_dwFVF	   = D3DFVF_NORMALVERTEX;
	#else //__YENV_WITHOUT_BUMP
					pObject->m_nVertexSize = sizeof(NORMALVERTEX_BUMP);
					pObject->m_dwFVF	   = D3DFVF_NORMALVERTEX_BUMP;
	#endif //__YENV_WITHOUT_BUMP
				}
				else
#endif //__YENV
				{
					pObject->m_nVertexSize = sizeof(NORMALVERTEX);
					pObject->m_dwFVF	   = D3DFVF_NORMALVERTEX;
				}
			}
			
			if( pObject->m_pPhysiqueVertex == NULL )	bNormalObj = TRUE;	// when there is at least one normal-type object.
			else										m_nHavePhysique = TRUE;		// becomes TRUE if there is at least one physique object.

			// load TM animation - 
			if( pObject->m_Type == GMT_NORMAL )	// skin has no m_pFrame at all.
			{
				if( m_nMaxFrame > 0 )	LoadTMAni( &resFp, pObject );			// TM Animation data section. If maxframe is 0, do not read at all.
			}

		}
	} // LOD_GROUP
	// expand into 8 vectors using the bounding box vMin, vMax values
//	SetBB( m_vBBVList, m_vBBMin, m_vBBMax );

	// create the matrix list for updates. - created if there is at least one normal-type object.
	if( bNormalObj == TRUE )
	{
		D3DXMATRIX *pmPool = new D3DXMATRIX[ nPoolSize ];
		for( int i = 0; i < nMaxGroup; i ++ )
		{
			m_Group[i]._mUpdate = pmPool;
			pmPool += m_Group[i].m_nMaxObject;
			for( int j = 0; j < m_Group[i].m_nMaxObject; j ++ )
				D3DXMatrixIdentity( &m_Group[i]._mUpdate[j] );
		}
	}

	// from version 21 onward, frame attributes are saved.
	if( nVer >= 21 )
	{
		int nAttr = 0;
		
		resFp.Read( &nAttr, 4, 1 );
		if( nAttr == m_nMaxFrame )		// check whether frame attributes exist
		{
			// read frame attributes.
			if(m_nMaxFrame > 0)
				m_pAttr	= new MOTION_ATTR[ m_nMaxFrame ];
			else
				m_pAttr = NULL;

			resFp.Read( m_pAttr, sizeof(MOTION_ATTR) * m_nMaxFrame, 1 );
		}
	}
	

	resFp.Close();

	return SUCCESS;
}


//
//	Save
//
int		CObject3D::SaveObject( LPCTSTR /*szFileName*/ )
{
/*
	FILE	*fp = fopen( szFileName, "wb" );
	int		nTemp;
	char	reserved[32];
	int		i;

	if( fp == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "% not found. Or check whether the file has been checked out!." ), szFileName );
		return FAIL;
	}
	// common header
	mem_set( reserved, 0, 32 );
	nTemp = VER_MESH;
	fwrite( &nTemp, 4, 1, fp );		// version
	fwrite( &m_nID, 4, 1, fp );		// Serial ID
	fwrite( &m_fScrlU, sizeof(float), 1, fp );
	fwrite( &m_fScrlV, sizeof(float), 1, fp );
	fwrite( reserved, 16, 1, fp );			// reserved

	fwrite( &m_vBBMin, sizeof(D3DXVECTOR3), 1, fp );	// bounding box
	fwrite( &m_vBBMax, sizeof(D3DXVECTOR3), 1, fp );
	fwrite( &m_fPerSlerp, sizeof(float), 1, fp );	// 

	fwrite( &m_nMaxFrame,	4, 1, fp );					// ani frame count, 0 if there is no animation

	fwrite( &m_nMaxObject, 4, 1, fp );	// geometry count

	GMOBJECT		*pObject;
	//------  Geometry Object
	for( i = 0; i < m_nMaxObject; i ++ )
	{
		pObject = &m_pObject[i];
		
		fwrite( &pObject->m_Type,	 4, 1, fp );	
		fwrite( &pObject->m_nID, 4, 1, fp );			// Object ID
		fwrite( &pObject->m_nParentIdx, 4, 1, fp );	// parent Idx

		fwrite( &pObject->m_mLocalTM, sizeof(D3DXMATRIX), 1, fp );	// LocalTM

		// save geometry
		SaveGMObject( fp, pObject );

		// save TM animation - save TMAni only for normal-type meshes
		SaveTMAni( fp, pObject );
	}

	fclose(fp);
*/
	return SUCCESS;
}

//
//  find nID in the GMOBJECT list and return its array index
/*int		CObject3D::Find( int nID )
{
	int		i;
	GMOBJECT	*pObject;
	for( i = 0; i < m_nMaxObject; i ++ )
	{
		pObject = &m_pObject[i];
		if( pObject->m_nID >= 0 && pObject->m_nID == nID )
			return i;
	}

	return -1;	// -1 if not found;
}*/


//
//		read GMOBJECT section
//
int		CObject3D::LoadGMObject( CResFile *file, GMOBJECT *pObject )
{
	DWORD	dwTemp;
	int		i;
	
	file->Read( &pObject->m_vBBMin, sizeof(D3DXVECTOR3), 1 );
	file->Read( &pObject->m_vBBMax, sizeof(D3DXVECTOR3), 1 );
	
	file->Read( &pObject->m_bOpacity,    4, 1 );
	file->Read( &pObject->m_bBump, 4, 1 );
	file->Read( &pObject->m_bRigid,		4, 1 );
	file->Seek( 28, SEEK_CUR );		// reserved
	
#ifdef __YENV_WITHOUT_BUMP
	pObject->m_bBump = TRUE;
#endif //__YENV_WITHOUT_BUMP

	// size of list
	file->Read( &pObject->m_nMaxVertexList,	4, 1 );		// vertex count
	file->Read( &pObject->m_nMaxVB,			4, 1 );		// vertex buffer size
	file->Read( &pObject->m_nMaxFaceList,	4, 1 );		// face count
	file->Read( &pObject->m_nMaxIB,		4, 1 );		// indexed index buffer count

	m_nMaxFace += pObject->m_nMaxFaceList;

	// allocate the vertex list and read it all at once for the vertex count
	// Vertex list
	if( pObject->m_Type == GMT_SKIN )	// this was already read in LoadObject().
	{
		pObject->m_pVertexList	= new D3DXVECTOR3[ pObject->m_nMaxVertexList ];
		SKINVERTEX *pVB			= new SKINVERTEX[ pObject->m_nMaxVB ];	// Indexed Vertex buffer -
		pObject->m_pVB = pVB;
//		pObject->_pVB			= new SKINVERTEX[ pObject->m_nMaxVB ];
	} else
	{
		pObject->m_pVertexList	= new D3DXVECTOR3[ pObject->m_nMaxVertexList ];
		NORMALVERTEX *pVB		= new NORMALVERTEX[ pObject->m_nMaxVB ];	// Indexed Vertex buffer

		pObject->m_pVB = pVB;
	}
	pObject->m_pIB  = new WORD[ pObject->m_nMaxIB + pObject->m_nMaxVB ];		// m_pIIB also uses WORD type, so allocate and use it together.
	pObject->m_pIIB = pObject->m_pIB + pObject->m_nMaxIB;

	file->Read( pObject->m_pVertexList, sizeof(D3DXVECTOR3) * pObject->m_nMaxVertexList, 1 );
	if( pObject->m_Type == GMT_SKIN )
		file->Read( pObject->m_pVB,  sizeof(SKINVERTEX) * pObject->m_nMaxVB, 1 );		// read vertex buffer
	else
		file->Read( pObject->m_pVB,  sizeof(NORMALVERTEX) * pObject->m_nMaxVB, 1 );		// read vertex buffer


	file->Read( pObject->m_pIB,  sizeof(WORD) * pObject->m_nMaxIB, 1 );			// read index buffer
	file->Read( pObject->m_pIIB, sizeof(WORD) * pObject->m_nMaxVB, 1 );

	file->Read( &dwTemp, 4, 1 );			// whether physique exists or not
	if( dwTemp )
	{
		// Physique
		pObject->m_pPhysiqueVertex = new int[ pObject->m_nMaxVertexList ];
		file->Read( pObject->m_pPhysiqueVertex, sizeof(int) * pObject->m_nMaxVertexList, 1 );	// read physique data equal to the vertex count

		// m_pVB holds the vertices transformed to world,
		// and _pVB holds them in bone-relative local space.
		// to handle intersect etc. of skinning objects, m_pVB must be used.
	}


	// Material
	D3DMATERIAL9	mMaterial;
	char			szBitmap[256];
	int				nLen;
	
//nt				nIdx = 0;
	int				bIsMaterial;
#if	!defined(__WORLDSERVER)
	MATERIAL		*mMaterialAry[16] = { 0 };
#endif

	file->Read( &bIsMaterial, 4, 1 );		// saved the Main MaxMaterial of the ASE. If this is 0, there is no material.
	pObject->m_bMaterial = bIsMaterial;				// back it up for saving later.
	if( bIsMaterial )
	{
		
		//mem_set( mMaterialAry, 0, sizeof(mMaterialAry) );
//		for( i = 0; i < 16; i ++ )	mMaterialAry[i] = NULL;
		
		file->Read( &pObject->m_nMaxMaterial, 4, 1 );				// read the number of materials used

		if( pObject->m_nMaxMaterial == 0 )	pObject->m_nMaxMaterial = 1;	// refer to the Save part of CASEMesh.

		for( i = 0; i < pObject->m_nMaxMaterial; i ++ )
		{
			file->Read( &mMaterial, sizeof(D3DMATERIAL9), 1 );
			file->Read( &nLen, 4, 1 );		// bitmap filename length; includes null
			if( nLen > sizeof(szBitmap) )		
				FLERROR_LOG( PROGRAM_NAME, _T( "%s texture file name is too long : length = %d" ), m_szFileName, nLen );
			file->Read( szBitmap, nLen, 1 );
			FLStrLowercase( szBitmap, _countof( szBitmap ) );		// convert to lowercase
			
			pObject->m_MaterialAry[i].m_Material = mMaterial;

			if( strlen(szBitmap)+1 > sizeof(pObject->m_MaterialAry[i].strBitMapFileName) )
				FLERROR_LOG( PROGRAM_NAME, _T( "Length of %s is too long" ), szBitmap );

			FLStrcpy( pObject->m_MaterialAry[i].strBitMapFileName, _countof( pObject->m_MaterialAry[i].strBitMapFileName ), szBitmap );
		#if	!defined(__WORLDSERVER)
			if( IsEmpty(szBitmap) == FALSE )
				mMaterialAry[i] = g_TextureMng.AddMaterial( m_pd3dDevice, &mMaterial, szBitmap );
		#endif
		}
	}

	// vertex buffer Material block
	file->Read( &pObject->m_nMaxMtrlBlk, 4, 1 );

	if( pObject->m_nMaxMtrlBlk >= 32 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Material count exceeded 32. %s" ), m_szFileName );
		return FAIL;
	}
	if( pObject->m_nMaxMtrlBlk > 0 )
	{
		pObject->m_pMtrlBlk = new MATERIAL_BLOCK[ pObject->m_nMaxMtrlBlk ];		// allocate and read the material block
		pObject->m_pMtrlBlkTexture = new LPDIRECT3DTEXTURE9[ pObject->m_nMaxMtrlBlk * 8 ];	// used together with extended textures (max 8). If none, it is just null.
		memset( pObject->m_pMtrlBlkTexture, 0, sizeof(LPDIRECT3DTEXTURE9) * (pObject->m_nMaxMtrlBlk * 8) );

		file->Read( pObject->m_pMtrlBlk, sizeof(MATERIAL_BLOCK) * pObject->m_nMaxMtrlBlk, 1 );
#ifndef __WORLDSERVER

#ifdef __YENV
		if( g_Option.m_bSpecBump )
		{
			// normal map	
			pObject->m_pNormalTexture = new LPDIRECT3DTEXTURE9[ pObject->m_nMaxMtrlBlk ];
			memset( pObject->m_pNormalTexture, 0, sizeof(LPDIRECT3DTEXTURE9) * (pObject->m_nMaxMtrlBlk) );

			// no-specular map	
			pObject->m_pNoSpecTexture = new LPDIRECT3DTEXTURE9[ pObject->m_nMaxMtrlBlk ];
			memset( pObject->m_pNoSpecTexture, 0, sizeof(LPDIRECT3DTEXTURE9) * (pObject->m_nMaxMtrlBlk) );
		}
#endif //__YENV
		
		
		for( i = 0; i < pObject->m_nMaxMtrlBlk; i ++ )
		{
			if( bIsMaterial )
			{
				if( mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ] )
				{
					pObject->m_pMtrlBlkTexture[i] = mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ]->m_pTexture;
						
			#ifdef __YENV
				#ifdef __YENV_WITHOUT_BUMP
					if( g_Option.m_bSpecBump )
				#else //__YENV_WITHOUT_BUMP
					if( pObject->m_pMtrlBlk[i].m_dwEffect & XE_BUMP && g_Option.m_bSpecBump )
				#endif //__YENV_WITHOUT_BUMP
					{
						char	szTexture[MAX_PATH], szFileExt[MAX_PATH];
						char	strFileName[64];
						//char*	strFileName = mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ]->strBitMapFileName;
						FLStrcpy( strFileName, _countof( strFileName ), mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ]->strBitMapFileName );		
					
						::GetFileTitle( strFileName, szTexture, _countof( strFileName ) );
						lstrcat( szTexture, "-n." );
						::GetFileExt( strFileName, szFileExt, _countof( strFileName ) );
						lstrcat( szTexture, szFileExt );
							
						if( IsEmpty(szTexture) == FALSE )
						{
							 CreateNormalMap( pObject->m_Type, m_pd3dDevice, &(pObject->m_pNormalTexture[i]), szTexture );
						}
					}

				#ifdef __YENV_WITHOUT_BUMP
					if( g_Option.m_bSpecBump )
				#else //__YENV_WITHOUT_BUMP
					// no-specular map
					if( pObject->m_pMtrlBlk[i].m_dwEffect & XE_BUMP && g_Option.m_bSpecBump )
				#endif //__YENV_WITHOUT_BUMP
					{
						char	szTexture[MAX_PATH], szFileExt[MAX_PATH];
						char	strFileName[64];
						FLStrcpy( strFileName, _countof( strFileName ), mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ]->strBitMapFileName );		
					//	char*	strFileName		= mMaterialAry[ pObject->m_pMtrlBlk[i].m_nTextureID ]->strBitMapFileName;
						
						::GetFileTitle( strFileName, szTexture, _countof( strFileName ) );
						lstrcat( szTexture, "-s." );
						::GetFileExt( strFileName, szFileExt, _countof( strFileName ) );
						lstrcat( szTexture, szFileExt );
	
						if( IsEmpty(szTexture) == FALSE )
						{
					#ifdef _DEBUG
							if( (_access( MakePath( DIR_MODELTEX, szTexture ), 0 )) != -1 )
								LoadTextureFromRes( m_pd3dDevice, MakePath( DIR_MODELTEX, szTexture ), &(pObject->m_pNoSpecTexture[i] ) );
					#else //_DEBUG
							char szSerchPath[MAX_PATH];
							GetCurrentDirectory( sizeof( szSerchPath ), szSerchPath );
							TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], name[ _MAX_FNAME ], ext[_MAX_EXT];
							_splitpath( szTexture, drive, dir, name, ext );
							
							TCHAR szFileName[ _MAX_PATH ];
							RESOURCE* lpRes;
							strcpy( szFileName, MakePath( DIR_MODELTEX, szTexture ) );
							strlwr( szFileName );
							
							if( CResFile::m_mapResource.Lookup( szFileName, (void*&) lpRes ) )
							{								
								LoadTextureFromRes( m_pd3dDevice, MakePath( DIR_MODELTEX, szTexture ), &(pObject->m_pNoSpecTexture[i] ) );
							}							
					#endif //_DEBUG
						}
					}
					
			#endif //__YENV
				}
//				if( (pObject->m_pMtrlBlk[i].m_nReflect & 0xfffffffe) == 0 )	// if there is no value in anything except the last 1 bit, it may be an old version.
//				{
//					// convert in this case.
//					if( pObject->m_pMtrlBlk[i].m_n2Side )			pObject->m_pMtrlBlk[i].m_nReflect |= XE_2SIDE;
//					if( pObject->m_pMtrlBlk[i].m_nOpacity )			pObject->m_pMtrlBlk[i].m_nReflect |= XE_OPACITY;
//					// XE_REFLECT already has its value in m_nReflect, so no need to set it separately.
//				}


			}
		}
#endif	// __WORLDSERVER
	}

	return SUCCESS;
}

//
//	TM Animation data load
//
int		CObject3D::LoadTMAni( CResFile *file, GMOBJECT *pObject )
{
	int	bFrame;
	file->Read( &bFrame, 4, 1 );
	if( bFrame == 0 )	return FAIL;	// do not read if there is no frame.

	pObject->m_pFrame = new TM_ANIMATION[ m_nMaxFrame ];
	file->Read( pObject->m_pFrame, sizeof(TM_ANIMATION) * m_nMaxFrame, 1 );

	return SUCCESS;
} 

//
// replace the szSrc texture with the szDest texture in the mesh.
//
//
void	CObject3D::ChangeTexture( LPCTSTR szSrc, LPCTSTR szDest )
{
#ifdef __WORLDSERVER
	UNREFERENCED_PARAMETER( szSrc );		UNREFERENCED_PARAMETER( szDest );
	return;
#else
	int		i, j, k;
	GMOBJECT	*pObject;
	char	szBuff[128];

	FLStrcpy( szBuff, _countof( szBuff ), szSrc );
	FLStrLowercase( szBuff, _countof( szBuff ) );
	TCHAR szBitMapFileName[ 16 ][ 128 ];
	for( k = 0; k < MAX_GROUP; k++ )
	{
		for( i = 0; i < m_Group[k].m_nMaxObject; i ++ )
		{
			pObject = &m_Group[k].m_pObject[i];

			// copy the file name for comparison. After the replacement, 
			// pObject->m_MaterialAry[ nID ].strBitMapFileNameits contents change, so the original string
			// needs to be saved temporarily for comparison.
			for( j = 0; j < pObject->m_nMaxMtrlBlk; j ++ )		// iterating over the material blocks
			{
				int nID = pObject->m_pMtrlBlk[j].m_nTextureID;
				FLStrcpy( szBitMapFileName[ j ], _countof( szBitMapFileName[ j ] ), pObject->m_MaterialAry[ nID ].strBitMapFileName );
			}
			for( j = 0; j < pObject->m_nMaxMtrlBlk; j ++ )		// iterating over the material blocks
			{
				int nID = pObject->m_pMtrlBlk[j].m_nTextureID;
				if( strcmp( szBitMapFileName[j], szBuff ) == 0 )	// if there is a file name equal to szSrc
				{
					MATERIAL	*pMtrl;
					D3DMATERIAL9	mMtrl;
					pMtrl = g_TextureMng.AddMaterial( m_pd3dDevice, &mMtrl, szDest );		// load it as szDest
					pObject->m_pMtrlBlkTexture[j] = pMtrl->m_pTexture;	// replace it with that
					FLStrcpy( pObject->m_MaterialAry[ nID ].strBitMapFileName, _countof( pObject->m_MaterialAry[ nID ].strBitMapFileName ), szDest );	// change the file name.
				}
			}
		}
	} // LOD_GROUP
#endif //!__WORLDSERVER
}

//
//	save GMOBJECT section
//
int		CObject3D::SaveGMObject( FILE * /*fp*/, GMOBJECT * /*pObject*/ )
{
	return SUCCESS;
}



//
//
//
int		CObject3D::SaveTMAni( FILE *fp, GMOBJECT *pObject )
{
	int		bFrame;
	if( pObject->m_pFrame )	bFrame = 1;
	else					bFrame = 0;
	fwrite( &bFrame, 4, 1, fp );
	if( bFrame == 0 )	return FAIL;	// do not write if there is no frame.

	if( m_nMaxFrame > 0 )
	{
		fwrite( pObject->m_pFrame, sizeof(TM_ANIMATION) * m_nMaxFrame, 1, fp );
	}

	return SUCCESS;
}

//static int	_nSlideCnt = 0;

//
// find the triangle intersecting the Line and calculate the Slide vector.
// Note: SlideVectorXZ must not be used on skinning objects.
// it is only for vectors moving in the XZ direction; in general situations use SlideVector().
// bCollObj : check with the collision mesh? (default)
//
int		CObject3D::SlideVectorXZ( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, BOOL bCollObj, int nSlideCnt )
{
	D3DXVECTOR3	*v1, *v2, *v3;
	D3DXVECTOR3	vInvPos, vInvEnd, vInvDir, vDir, vIntersect;
	D3DXVECTOR3 vA, vB, vN, vTemp;
	D3DXMATRIX	mTM, mInv;
	int		nMaxFace;
	GMOBJECT* pObject = &m_CollObject;		// collision check using the collision mesh.
//	GMOBJECT* pObject = m_Group[0].m_pObject;
	NORMALVERTEX *pVB;
	WORD		*pIB;
	int		j;
	FLOAT	fDist;
	BOOL	bRet;

	int i;
	LOD_GROUP *pGroup = &m_Group[0];
	int		nMaxObj = 1;
	if( bCollObj == FALSE )		// do not do the collision check with the collision mesh.
	{
		pObject = pGroup->m_pObject;
		nMaxObj = pGroup->m_nMaxObject;
		if( pGroup->_mUpdate == NULL )		
			return FAIL;
	}
	
	if( pObject->m_Type == GMT_ERROR )		return 0;

	for( i = 0; i < nMaxObj; i++ )
	{
		if( pObject->m_Type == GMT_SKIN )	
			FLERROR_LOG( PROGRAM_NAME, _T( "SlideVectorXZ: skin object found. Error %s" ), m_szFileName ); 
		nMaxFace = pObject->m_nMaxFaceList;
		pIB = pObject->m_pIB;
		pVB = (NORMALVERTEX*)(pObject->m_pVB);

		if( bCollObj == FALSE )
			mTM = pGroup->_mUpdate[i] * mWorld;
		else
			mTM = mWorld;

		pObject++;
		D3DXMatrixInverse( &mInv, NULL, &mTM );
		D3DXVec3TransformCoord( &vInvPos, &vPos, &mInv );	// transform the Line start point to Geometry space
		D3DXVec3TransformCoord( &vInvEnd, &vEnd, &mInv );	// transform the Line end point as well
		vInvDir = vInvEnd - vInvPos;
		for( j = 0; j < nMaxFace; j++ )
		{
			v1 = &pVB[ *pIB++ ].position;
			v2 = &pVB[ *pIB++ ].position;
			v3 = &pVB[ *pIB++ ].position;

//			FLOAT fU, fV;
//			bRet = D3DXIntersectTri( v1, v2, v3, &vInvPos, &vInvDir, &fU, &fV, &fDist );
			bRet = IsTouchRayTri( v1, v2, v3, &vInvPos, &vInvDir, &fDist );

			if( bRet && fDist >= 0.0f )	// do not check back-facing faces.
			{
				// to be exact, all faces should be checked and the closest one chosen, but
				// simplified under the assumption that there are no S-shaped curved faces.
				if( fDist < 1.0f )
				{
					// found a triangle touching the Line.
					vDir = vEnd - vPos;
					fDist *= 0.5f;
					vIntersect = vPos + fDist * vDir;	// calculate the intersection point.

					vA = *v2 - *v1;
					vB = *v3 - *v1;
					D3DXVec3Cross( &vN, &vA, &vB );		// get the normal of the collided face. Let's precompute this later.
					mInv = mTM;
					mInv._41 = mInv._42 = mInv._43 = 0;
					D3DXVec3TransformCoord( &vN, &vN, &mInv );	// restore the normal of the collided face back (mWorld).

					if( vN.x == 0 && vN.z == 0 )
						FLERROR_LOG( PROGRAM_NAME, _T( "The normal of the collided face is completely vertical" ) );

					vN.y = 0;	// remove the y component to convert it as if it were a normal of a vertical face
					D3DXVec3Normalize( &vN, &vN );		// convert to the final unit vector
					
					// Now vIntersect and vN are ready in world coordinates.
					vTemp = vEnd - vIntersect;		// intersection point - line end vector, called V
					CalcSlideVec( &vTemp, vTemp, vN );
//					vTemp += vIntersect;
//					*pOut = vTemp - vPos;
					*pOut = vTemp;

					vTemp += vPos;
					
					if( ++nSlideCnt < 3 )  // prevent infinite recursion
						SlideVectorXZ( pOut, vPos, vTemp, mWorld, bCollObj, nSlideCnt );		// why is the start point vPos here -.-;;;
					
//					nSlideCnt = 0;
					return 1;
				}
			}
		}
	}
//	_nSlideCnt = 0;
	return 0;
}

//
// version that does not make a recursive call in this function itself.
//
int		CObject3D::SlideVectorXZ2( D3DXVECTOR3 *pOut, D3DXVECTOR3 *pIntersect, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, BOOL bCollObj )
{
	D3DXVECTOR3	*v1, *v2, *v3;
	D3DXVECTOR3	vInvPos, vInvEnd, vInvDir, vDir, vIntersect;
	D3DXVECTOR3 vA, vB, vN, vTemp;
	D3DXMATRIX	mTM, mInv;
	int		nMaxFace;
	GMOBJECT* pObject = &m_CollObject;		// collision check using the collision mesh.
	NORMALVERTEX *pVB;
	WORD		*pIB;
	int		j;
	FLOAT	fDist;
	BOOL	bRet;

	int i;
	LOD_GROUP *pGroup = &m_Group[0];
	int		nMaxObj = 1;
	if( bCollObj == FALSE )		// do not do the collision check with the collision mesh.
	{
		pObject = pGroup->m_pObject;
		nMaxObj = pGroup->m_nMaxObject;
		if( pGroup->_mUpdate == NULL )		return FAIL;
	}

	
	if( pObject->m_Type == GMT_ERROR )		return 0;

	for( i = 0; i < nMaxObj; i++ )
	{
		if( pObject->m_Type == GMT_SKIN )	
			FLERROR_LOG( PROGRAM_NAME, _T( "SlideVectorXZ: skin object found. Error %s" ), m_szFileName ); 

		nMaxFace = pObject->m_nMaxFaceList;
		pIB = pObject->m_pIB;
		pVB = (NORMALVERTEX*)(pObject->m_pVB);
		if( bCollObj == FALSE )
			mTM = pGroup->_mUpdate[i] * mWorld;
		else
			mTM = mWorld;

		pObject++;
		D3DXMatrixInverse( &mInv, NULL, &mTM );
		D3DXVec3TransformCoord( &vInvPos, &vPos, &mInv );	// transform the Line start point to Geometry space
		D3DXVec3TransformCoord( &vInvEnd, &vEnd, &mInv );	// transform the Line end point as well
		vInvDir = vInvEnd - vInvPos;
		for( j = 0; j < nMaxFace; j++ )
		{
			v1 = &pVB[ *pIB++ ].position;
			v2 = &pVB[ *pIB++ ].position;
			v3 = &pVB[ *pIB++ ].position;

			bRet = IsTouchRayTri( v1, v2, v3, &vInvPos, &vInvDir, &fDist );
//sun: 11, collision issue fix
			if(bRet)
			{
				vDir = vEnd - vPos;
				float fDirLength = D3DXVec3Length(&vDir);
				// to be exact, all faces should be checked and the closest one chosen, but
				// simplified under the assumption that there are no S-shaped curved faces.
				if(fDirLength > 3.0f)
				{
					if( fabs(fDist) < fDirLength)
					{
						// found a triangle touching the Line.
						
	//					fDist *= 0.5f;
						if(fDist < 0.0f)
							vIntersect = vPos - fDist * vDir;	// calculate the intersection point.
						else 
							vIntersect = vPos + fDist * vDir;	// calculate the intersection point.
						vA = *v2 - *v1;
						vB = *v3 - *v1;
						D3DXVec3Cross( &vN, &vA, &vB );		// get the normal of the collided face. Let's precompute this later.
						mInv = mTM;
						mInv._41 = mInv._42 = mInv._43 = 0;
						D3DXVec3TransformCoord( &vN, &vN, &mInv );	// restore the normal of the collided face back (mWorld).

						if( vN.x == 0 && vN.z == 0 )
							FLERROR_LOG( PROGRAM_NAME, _T( "The normal of the collided face is completely vertical" ) );

						vN.y = 0;	// remove the y component to convert it as if it were a normal of a vertical face
						D3DXVec3Normalize( &vN, &vN );		// convert to the final unit vector
						
						// Now vIntersect and vN are ready in world coordinates.
						vTemp = vEnd - vIntersect;		// intersection point - line end vector, called V
						*pIntersect = vIntersect;		// store the intersection point
					
						vInvDir.x = -vDir.x;	vInvDir.y = -vDir.y;	vInvDir.z = -vDir.z;	// -D
						FLOAT fLenN = D3DXVec3Dot( &vInvDir, &vN );		// -D dot N
						vN *= (fLenN * 2.0f);							// (-D dot N) * 2  N must be a unit vector here.
						vTemp = vDir + vN;								// final reflection vector.
						D3DXVec3Scale(&vTemp, &vTemp, 0.2f);					
						
						*pOut = vTemp;		// let's change it to receive the slid vector as the result.
						
						return 1;
					}
				}
				else
				{
					if(fDist >= 0.0f)
					{
						if( fDist < 1.0f )
						{
							// found a triangle touching the Line.
							vDir = vEnd - vPos;
							vIntersect = vPos + fDist * vDir;	// calculate the intersection point.

							vA = *v2 - *v1;
							vB = *v3 - *v1;
							D3DXVec3Cross( &vN, &vA, &vB );		// get the normal of the collided face. Let's precompute this later.
							mInv = mTM;
							mInv._41 = mInv._42 = mInv._43 = 0;
							D3DXVec3TransformCoord( &vN, &vN, &mInv );	// restore the normal of the collided face back (mWorld).

							if( vN.x == 0 && vN.z == 0 )
								FLERROR_LOG( PROGRAM_NAME, _T( "The normal of the collided face is completely vertical" ) );

							vN.y = 0;	// remove the y component to convert it as if it were a normal of a vertical face
							D3DXVec3Normalize( &vN, &vN );		// convert to the final unit vector
							
							// Now vIntersect and vN are ready in world coordinates.
							vTemp = vEnd - vIntersect;		// intersection point - line end vector, called V
							*pIntersect = vIntersect;		// store the intersection point
							CalcSlideVec( &vTemp, vTemp, vN );
							
							*pOut = vTemp;		// let's change it to receive the slid vector as the result.
							
							return 1;
						}
					}
				}
				
			}
		}
	}
	return 0;
}


//
// find the triangle intersecting the Line and calculate the Slide vector.
// Note: SlideVector must not be used on skinning objects.
// dedicated function used when calculating floor sliding of the gravity vector.
// no recursion. - for speed -
//
#if defined( __SLIDE_060502 )

extern BOOL CanSlide( const D3DXVECTOR3& v0, const D3DXVECTOR3& v1, const D3DXVECTOR3& v2,
				 float fCosine, D3DXVECTOR3* pOut );

int	CObject3D::SlideVectorUnder( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, D3DXVECTOR3 *pIntersect )
{
	D3DXVECTOR3	*v1, *v2, *v3;
	D3DXVECTOR3	vInvPos, vInvEnd, vInvDir;
	D3DXMATRIX	mInv;
	FLOAT	    fDist;
	BOOL	    bRet;
	NORMALVERTEX *pVB;
	WORD		 *pIB;

	GMOBJECT* pObject = &m_CollObject;
	if( pObject->m_Type != GMT_NORMAL )
		return 0;

	pIB = pObject->m_pIB;
	pVB = (NORMALVERTEX*)(pObject->m_pVB);

	D3DXMatrixInverse( &mInv, NULL, &mWorld );
	D3DXVec3TransformCoord( &vInvPos, &vPos, &mInv );	// transform the Line start point to Geometry space
	D3DXVec3TransformCoord( &vInvEnd, &vEnd, &mInv );	// transform the Line end point as well
	vInvDir = vInvEnd - vInvPos;

	for( int j = 0; j < pObject->m_nMaxFaceList; ++j )
	{
		v1 = &pVB[ *pIB++ ].position;
		v2 = &pVB[ *pIB++ ].position;
		v3 = &pVB[ *pIB++ ].position;

		bRet = IsTouchRayTri( v1, v2, v3, &vInvPos, &vInvDir, &fDist );
		if( bRet && fDist >= 0.0f )	// do not check back-facing faces.
		{
			// to be exact, all faces should be checked and the closest one chosen, but
			// simplified under the assumption that there are no S-shaped curved faces.
			if( fDist < 1.0f )
			{
				// found a triangle touching the Line.
				D3DXVECTOR3 vDir = vEnd - vPos;
				*pIntersect = vPos + fDist * vDir;	// calculate the intersection point.

				// only slopes of 101 degrees or more slide.
				D3DXVECTOR3 vSlide;
				if( CanSlide( *v1, *v2, *v3, -0.19080f, &vSlide ) == FALSE )	// -0.19080f = cos(101)
				{
					*pOut = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
					return 1;
				}
				
				// get the slid coordinates.
				D3DXVec3TransformNormal( &vSlide, &vSlide, &mWorld );
				*pOut = *pIntersect + vSlide;
				return 1;
			}
		}
	}
	return 0;
}
#else // __SLIDE_060502

int		CObject3D::SlideVectorUnder( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, D3DXVECTOR3 *pIntersect )
{
	D3DXVECTOR3	*v1, *v2, *v3;
	D3DXVECTOR3	vInvPos, vInvEnd, vInvDir, vDir, vIntersect;
	D3DXVECTOR3 vA, vB, vN, vTemp;
	D3DXMATRIX	mTM, mInv;
	int		nMaxFace;
	GMOBJECT* pObject = &m_CollObject;
//	GMOBJECT* pObject = m_Group[0].m_pObject;
	NORMALVERTEX *pVB;
	WORD		*pIB;
	int		j;
	FLOAT	fDist;
	BOOL	bRet;

//	if( _mUpdate == NULL )		return FAIL;

	if( pObject->m_Type == GMT_ERROR )
		return 0;

//	for( i = 0; i < nMaxObj; i++ )
	{
		if( pObject->m_Type == GMT_SKIN )	
			FLERROR_LOG( PROGRAM_NAME, _T( "SlideVectorUnder: skin object found. Error %s" ), m_szFileName );

		nMaxFace = pObject->m_nMaxFaceList;
		pIB = pObject->m_pIB;
		pVB = (NORMALVERTEX*)(pObject->m_pVB);
		pObject++;
		mTM = mWorld;		// the tool does not use LocalTM.
//		mTM = m_Group[0].m_pObject[0].m_mLocalTM * mWorld;

		D3DXMatrixInverse( &mInv, NULL, &mTM );
		D3DXVec3TransformCoord( &vInvPos, &vPos, &mInv );	// transform the Line start point to Geometry space
		D3DXVec3TransformCoord( &vInvEnd, &vEnd, &mInv );	// transform the Line end point as well
		vInvDir = vInvEnd - vInvPos;
		for( j = 0; j < nMaxFace; j++ )
		{
			v1 = &pVB[ *pIB++ ].position;
			v2 = &pVB[ *pIB++ ].position;
			v3 = &pVB[ *pIB++ ].position;

			bRet = IsTouchRayTri( v1, v2, v3, &vInvPos, &vInvDir, &fDist );

			if( bRet && fDist >= 0.0f )	// do not check back-facing faces.
			{
				// to be exact, all faces should be checked and the closest one chosen, but
				// simplified under the assumption that there are no S-shaped curved faces.
				if( fDist < 1.0f )
				{
					// found a triangle touching the Line.
					vDir = vEnd - vPos;
					*pIntersect = vPos + fDist * vDir;	// calculate the intersection point.
	
					vA = *v2 - *v1;		// start normal calculation.
					vB = *v3 - *v1;
					D3DXVec3Cross( &vTemp, &vA, &vB );		// get the normal of the collided face. Let's precompute this later.
					D3DXVec3Normalize( &vN, &vTemp );		// convert to unit vector

					mInv = mTM;
					mInv._41 = mInv._42 = mInv._43 = 0;
					D3DXVec3TransformCoord( &vTemp, &vN, &mInv );	// restore the normal of the collided face back (mWorld).
					vN = vTemp;		// collision face normal.

					vDir.x = vDir.z = 0;	vDir.y = -1.0f;
					
					// apply slide only to faces tilted by more than a certain angle. Both vectors must be normalized.
					if( D3DXVec3Dot( &vN, &vDir ) < -0.19080f )		// -0.19080f = cos(101)
						return 1;
					vDir.y = -0.01f;

					// Now vIntersect and vN are ready in world coordinates.
					CalcSlideVec( &vTemp, vDir, vN );	// vector from the collision point to the slid part
					*pOut = *pIntersect + vTemp;
					return 1;
				}
			}
		}
	}
	return 0;
}
#endif // not __SLIDE_060502

//
// find and return the triangle intersecting the Line
// pTriOut : D3DXVECTOR3 *pTri[3]; start pointer.
// Note: do not use on skinning objects.
//
void CObject3D::FindTouchTriLine( D3DXVECTOR3 **pTriOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, FLOAT *pDist, BOOL bCollObj )
{
	D3DXVECTOR3	*v1, *v2, *v3;
	D3DXVECTOR3	vInvPos, vInvEnd, vInvDir, vDir;
	D3DXVECTOR3 vA, vB, vN, vTemp;
	D3DXMATRIX	mTM, mInv;
	int		nMaxFace;
	GMOBJECT* pObject = &m_CollObject;
	NORMALVERTEX *pVB;

	int i;
	LOD_GROUP *pGroup = &m_Group[0];
	int		nMaxObj = 1;
	if( bCollObj == FALSE )		// do not do the collision check with the collision mesh.
	{
		pObject = pGroup->m_pObject;
		nMaxObj = pGroup->m_nMaxObject;
		if( pGroup->_mUpdate == NULL )		
			return;
	}
	
	if( pObject->m_Type == GMT_ERROR )
	{
		*pTriOut = NULL;
		return;
	}

	WORD	*pIB;
	int		j;
	BOOL	bRet;

	for( i = 0; i < nMaxObj; i++ )
	{
		if( pObject->m_Type == GMT_SKIN )	
			FLERROR_LOG( PROGRAM_NAME, _T( "FindTouchTriLine: skin object found. Error %s" ), m_szFileName );

		nMaxFace = pObject->m_nMaxFaceList;
		pVB = (NORMALVERTEX*)(pObject->m_pVB);
		pIB	= pObject->m_pIB;
		pObject++;
		if( bCollObj == FALSE )
			mTM = pGroup->_mUpdate[i] * mWorld;
		else
			mTM = mWorld;		// the collision mesh has no LocalTM.

		D3DXMatrixInverse( &mInv, NULL, &mTM );
		D3DXVec3TransformCoord( &vInvPos, &vPos, &mInv );	// transform the Line start point to Geometry space
		D3DXVec3TransformCoord( &vInvEnd, &vEnd, &mInv );	// transform the Line end point as well
		vInvDir = vInvEnd - vInvPos;
		for( j = 0; j < nMaxFace; j++ )
		{
			v1 = &pVB[ *pIB++ ].position;
			v2 = &pVB[ *pIB++ ].position;
			v3 = &pVB[ *pIB++ ].position;

			bRet = IsTouchRayTri( v1, v2, v3, &vInvPos, &vInvDir, pDist );

			if( bRet && *pDist >= 0.0f )	// do not check back-facing faces.
			{
				// to be exact, all faces should be checked and the closest one chosen, but
				// simplified under the assumption that there are no S-shaped curved faces.
				if( *pDist < 1.0f )
				{
					// found a triangle touching the Line.
					// shouldn't these coordinates be multiplied by mTM before passing?
					pTriOut[0] = v1;
					pTriOut[1] = v2;
					pTriOut[2] = v3;
					return;
				}
			}
		}
	}

	*pTriOut = NULL;
}


#ifdef __CLIENT
// the triangle data intersected in intersectRayTri temporarily comes in here.
static D3DXVECTOR3	s_vLastPickTri[3];
D3DXVECTOR3 *GetLastPickTri( void )
{
	return s_vLastPickTri;
}
#endif // __CLIENT

// the capacity is large because skin objects need to recalculate bone-transformed vertices, and those transformed vertices go into vPool.
//static D3DXVECTOR3	_vPool[4096];
static D3DXVECTOR3	_vPool[5120];		//Basilisk 

//sun: 13, housing system

void	CObject3D::ComputeInterval(float fVV0,float fVV1,float fVV2,float fD0,float fD1,float fD2,float fD0D1,float fD0D2,float &fA,float &fB,float &fC,float &fX0,float &fX1)
{
	if(fD0D1 > 0.0f) 
	{ 
		fA = fVV2; fB = (fVV0 - fVV2) * fD2; fC = (fVV1 - fVV2) * fD2; fX0 = fD2 - fD0; fX1 = fD2 - fD1; 
	}
	else if(fD0D2 > 0.0f)
	{
		fA = fVV1; fB = (fVV0 - fVV1) * fD1; fC = (fVV2 - fVV1) * fD1; fX0 = fD1 - fD0; fX1 = fD1 - fD2;
	}
	else if(fD1 * fD2 > 0.0f || fD0 != 0.0f)
	{
		fA = fVV0; fB = (fVV1 - fVV0) * fD0; fC = (fVV2 - fVV0) * fD0; fX0 = fD0 - fD1; fX1 = fD0 - fD2;
	}
	else if(fD1 != 0.0f) 
	{
		fA = fVV1; fB = (fVV0 - fVV1) * fD1; fC = ( fVV2 - fVV1) * fD1; fX0 = fD1 - fD0; fX1 = fD1 - fD2;
	}
	else if(fD2 != 0.0f)
	{
		fA = fVV2; fB = (fVV0 - fVV2) * fD2; fC = (fVV1 - fVV2) * fD2; fX0 = fD2 - fD0; fX1 = fD2 - fD1;
	}
	else
	{
		return;
	}

}

//gmpbigsun(20101021): version corresponding to SimpleTriIntersect ( too slow, and all broken )
// perform collision checks between the target's BBOX and each triangle of this.
// this must use the collision mesh; for each triangle, create 3 lines and check collision against the target's BBOX.
BOOL	CObject3D::TriIntersect_BBOX( D3DXMATRIX mWorld, CObj* pTargetObj, D3DXMATRIX /*mTargetWorld*/)
{
	if( !pTargetObj )
		return FALSE;
	
	D3DXVECTOR3	v1, v2, v3;
	BBOX rBox = pTargetObj->m_OBB;
	int nMaxObj = m_Group[0].m_nMaxObject;
	int	nMax = 0;
	D3DXMATRIX	mTM;
	WORD* pIB = NULL;
	NORMALVERTEX* pVB = NULL;

	//collision mesh of the target
	GMOBJECT* pObj = &m_Group[0].m_pObject[0];

	if( m_CollObject.m_Type != GMT_ERROR )	// if there is no collision mesh, just proceed.
	{
		pObj = &m_CollObject;
		nMaxObj = 1;	// there is always exactly 1 collision mesh.
	}

	for( int i = 0; i < nMaxObj; ++i )
	{
		mTM = m_Group[0]._mUpdate[i] * mWorld;
		
		nMax = pObj->m_nMaxFaceList;
		pVB	= (NORMALVERTEX*)(pObj->m_pVB);
		pIB	= pObj->m_pIB;

		for( int j = 0; j < nMax; ++j )
		{
		 //transform from local coordinates to world coordinates..
			D3DXVec3TransformCoord( &v1, &pVB[ *pIB++ ].position, &mTM );
			D3DXVec3TransformCoord( &v2, &pVB[ *pIB++ ].position, &mTM );
			D3DXVec3TransformCoord( &v3, &pVB[ *pIB++ ].position, &mTM );

			Segment3 kSeg1( v1, v2 );
			Segment3 kSeg2( v2, v3 );
			Segment3 kSeg3( v3, v1 );

			if( IntrSegment3Box3_Test( kSeg1, rBox ) )		// line 1
				return TRUE;
			if( IntrSegment3Box3_Test( kSeg2, rBox ) )		// line 2
				return TRUE;
			if( IntrSegment3Box3_Test( kSeg3, rBox ) )		// line 3
				return TRUE;
		}

	}

	return FALSE;	
}

BOOL	CObject3D::SimpleTriIntersect(D3DXMATRIX mWorld, GMOBJECT* pTargetObj, D3DXMATRIX mTargetWorld)
{

	D3DXVECTOR3	v1, v2, v3, tv1, tv2, tv3;
	D3DXMATRIX	mTM;
	int			nMax, nMax2;
	int			nMaxObj = m_Group[0].m_nMaxObject;
	GMOBJECT*	pObj = &m_Group[0].m_pObject[0];
	WORD		*pIB, *pIB2;
	int			i, j, k;
	NORMALVERTEX *pVB, *pVB2;
	
	if( m_CollObject.m_Type != GMT_ERROR )	// if there is no collision mesh, just proceed.
	{
		pObj = &m_CollObject;
		nMaxObj = 1;	// there is always exactly 1 collision mesh.
	}

	// there should be no skin objects, so skip them... due to time constraints
	for( i = 0; i < nMaxObj; i++ )
	{
		
		mTM = m_Group[0]._mUpdate[i] * mWorld;
		
		nMax = pObj->m_nMaxFaceList;
		pVB	= (NORMALVERTEX*)(pObj->m_pVB);
		pIB	= pObj->m_pIB;
		for( j = 0; j < nMax; j++ )
		{
			// transform from local coordinates to world coordinates..
			D3DXVec3TransformCoord( &v1, &pVB[ *pIB++ ].position, &mTM );
			D3DXVec3TransformCoord( &v2, &pVB[ *pIB++ ].position, &mTM );
			D3DXVec3TransformCoord( &v3, &pVB[ *pIB++ ].position, &mTM );
			
			D3DXVECTOR3	vw1, vw2, vNormal;
			float		fD;
			// get the normal of the first polygon
			D3DXVec3Subtract(&vw1, &v2, &v1);
			D3DXVec3Subtract(&vw2, &v3, &v1);
			D3DXVec3Cross(&vNormal, &vw1, &vw2);
			// plane equation 1: N1.X+d1=0 
			fD = -D3DXVec3Dot(&vNormal, &v1);	// get the D value of the plane equation
			
			// extract polygons of the target object too..
			nMax2 = pTargetObj->m_nMaxFaceList;
			pVB2  = (NORMALVERTEX*)(pTargetObj->m_pVB);
			pIB2  = pTargetObj->m_pIB;
			for( k = 0; k < nMax2; k++ )
			{
				// Note! This assumes there is only one object.. otherwise it must be rewritten to loop over the object count and change the parameters
				// transform from local coordinates to world coordinates..
				float fdu0, fdu1, fdu2, ftdu0, ftdu1, ftdu2, fdu01, fdu02, ftdu01, ftdu02; 
				D3DXVECTOR3	vtw1, vtw2, vtNormal, vCross;
				float		fD2;
				// axis related
				float		fXLen, fYLen, fZLen, fCood1, fCood2, fCood3, ftCood1, ftCood2, ftCood3;

				D3DXVec3TransformCoord( &tv1, &pVB2[ *pIB2++ ].position, &mTargetWorld );
				D3DXVec3TransformCoord( &tv2, &pVB2[ *pIB2++ ].position, &mTargetWorld );
				D3DXVec3TransformCoord( &tv3, &pVB2[ *pIB2++ ].position, &mTargetWorld );
				
				// calculate for each vertex of the other polygon to determine which side it is on
				fdu0 = D3DXVec3Dot(&vNormal, &tv1) + fD;
				fdu1 = D3DXVec3Dot(&vNormal, &tv2) + fD;
				fdu2 = D3DXVec3Dot(&vNormal, &tv3) + fD;

				fdu01 = fdu0*fdu1;
				fdu02 = fdu0*fdu2;
				if(fdu01  > 0.0f && fdu02 > 0.0f) 
					continue;                    // if all signs are the same they are on the same side, so no intersection

				D3DXVec3Subtract(&vtw1, &tv2, &tv1);
				D3DXVec3Subtract(&vtw2, &tv3, &tv1);
				D3DXVec3Cross(&vtNormal, &vtw1, &vtw2);
				// plane equation 1: N1.X+d1=0 
				fD2 = -D3DXVec3Dot(&vtNormal, &tv1);	// get the D value of the plane equation

				// calculate for each vertex of the other polygon to determine which side it is on
				ftdu0 = D3DXVec3Dot(&vtNormal, &v1) + fD2;
				ftdu1 = D3DXVec3Dot(&vtNormal, &v2) + fD2;
				ftdu2 = D3DXVec3Dot(&vtNormal, &v3) + fD2;

				ftdu01 = ftdu0*ftdu1;
				ftdu02 = ftdu0*ftdu2;
				if(ftdu01  > 0.0f && ftdu02 > 0.0f) 
					continue;                    // if all signs are the same they are on the same side, so no intersection

				// get the direction of the intersection line 
				D3DXVec3Cross(&vCross,&vNormal,&vtNormal);

				// get the longest axis among the components of the intersection line
				fXLen = fabs(vCross.x);
				fYLen = fabs(vCross.y);
				fZLen = fabs(vCross.z);

				// project the two triangles onto that axis
				if(fYLen > fXLen && fYLen > fZLen) // y
				{
					fCood1 = v1.y;
					fCood2 = v2.y;
					fCood3 = v3.y;
					ftCood1 = tv1.y;
					ftCood2 = tv2.y;
					ftCood3 = tv3.y;
				}
				if(fZLen > fXLen && fZLen > fYLen) // z
				{
					fCood1 = v1.z;
					fCood2 = v2.z;
					fCood3 = v3.z;
					ftCood1 = tv1.z;
					ftCood2 = tv2.z;
					ftCood3 = tv3.z;
				}
				else								// x
				{
					fCood1 = v1.x;
					fCood2 = v2.x;
					fCood3 = v3.x;
					ftCood1 = tv1.x;
					ftCood2 = tv2.x;
					ftCood3 = tv3.x;
				}

				float a,b,c,x0,x1, d,e,f,y0,y1;
				float xx,yy,xxyy,tmp;
				float isect1[2], isect2[2];

				// calculate the interval of polygon 1
				ComputeInterval(fCood1,fCood2,fCood3,fdu0,fdu1,fdu2,fdu01,fdu02,a,b,c,x0,x1);

				// calculate the interval of polygon 2
				ComputeInterval(ftCood1,ftCood2,ftCood3,ftdu0,ftdu1,ftdu2,ftdu01,ftdu02,d,e,f,y0,y1);

				xx = x0 * x1;
				yy = y0 * y1;
				xxyy = xx * yy;

				tmp = a * xxyy;
				isect1[0] = tmp + b * x1 * yy;
				isect1[1] = tmp + c * x0 * yy;

				tmp = d * xxyy;
				isect2[0] = tmp + e * xx * y1;
				isect2[1] = tmp + f * xx * y0;

				if(isect1[0] > isect1[1])
				 tmp = isect1[0];
				 isect1[0] = isect1[1];
				 isect1[1] = tmp;
               
				if(isect2[0] > isect2[1])
				 tmp = isect2[0];
				 isect2[0] = isect2[1];
				 isect2[1] = tmp;

				if(isect1[1] < isect2[0] || isect2[1] < isect1[0]) continue;
			
				return TRUE;
			}
		}	
		pObj++;
	}
	
	return FALSE;
}

//
// return the start pointer of the triangle intersected by the ray.
//
D3DXVECTOR3 *CObject3D::IntersectRayTri( const D3DXVECTOR3 &vRayOrig, const D3DXVECTOR3 &vRayDir, const D3DXMATRIX &mWorld, 
											  D3DXVECTOR3* pvIntersect, FLOAT* /*pfDist*/, BOOL bColl )
{
	D3DXVECTOR3	*v1, *v2, *v3, *v4;
	D3DXVECTOR3	vInvRayOrig, vInvRayDir, vw1, vw2;
	D3DXMATRIX	mTM, mInv, *pBone, *pBoneInv;
	int		nMax;
	int		nMaxObj = m_Group[0].m_nMaxObject;
	GMOBJECT* pObj = &m_Group[0].m_pObject[0];
	WORD		*pIB, *pIIB;
	int		i, j, nVIdx;
	FLOAT	fDist, fMinDist = 65535.0f;
	BOOL	bRet, bFlag = FALSE;

	if( bColl )		// option to check with the collision mesh
	{
		if( m_CollObject.m_Type != GMT_ERROR )	// if there is no collision mesh, just proceed.
		{
			pObj = &m_CollObject;
			nMaxObj = 1;	// there is always exactly 1 collision mesh.
		}
	}

	for( i = 0; i < nMaxObj; i++ )
	{
		if( pObj->m_Type == GMT_SKIN )	
		{
			SKINVERTEX *pVB;
			mTM = /*_mUpdate[i] * */mWorld;
			D3DXMatrixInverse( &mInv, NULL, &mTM );
			D3DXVec3TransformCoord( &vInvRayOrig, &vRayOrig, &mInv );
			
			mInv._41 = 0;	mInv._42 = 0;	mInv._43 = 0;	// vRayDir has only a direction vector, so remove the position.
			D3DXVec3TransformCoord( &vInvRayDir, &vRayDir, &mInv );
			int *pPhysique = pObj->m_pPhysiqueVertex;
//			D3DXVECTOR3	*pVList = pObj->m_pVertexList;
			pIB	= pObj->m_pIB;
			pIIB = pObj->m_pIIB;
			pVB = (SKINVERTEX *)pObj->m_pVB;
			if( m_pmExternBone )	
			{
				pBone = m_pmExternBone;		// if there is an externally specified skeleton, use it
				pBoneInv = m_pmExternBoneInv;
			}
			else					
			{
				pBone = m_pBaseBone;		// otherwise use the default.
				pBoneInv = m_pBaseBoneInv;
			}
			nMax = pObj->m_nMaxVB;

			if( nMax > sizeof(_vPool) / sizeof(D3DXVECTOR3) )
				FLERROR_LOG( PROGRAM_NAME, _T( "Vertex buffer count is too large %d" ), nMax );

			int	matIdx;
			v4 = _vPool;
			for( j = 0; j < nMax; j ++ )
			{
				nVIdx = *pIIB++;
//				D3DXVec3TransformCoord( v4, &pVList[nVIdx], &pBone[ pPhysique[nVIdx] ] );
				matIdx = pPhysique[ nVIdx ];	// 2link is ignored and only one of them is used, so the calculation may not be exact.
				mTM = pBoneInv[ matIdx ] * pBone[ matIdx ];
				D3DXVec3TransformCoord( v4, &pVB[j].position, &mTM );
				v4 ++;
			}
			nMax = pObj->m_nMaxFaceList;
			v4 = _vPool;	// pVB
			for( j = 0; j < nMax; j++ )
			{
				v1 = &v4[ *pIB++ ];
				v2 = &v4[ *pIB++ ];
				v3 = &v4[ *pIB++ ];

				bRet = IsTouchRayTri( v1, v2, v3, &vInvRayOrig, &vInvRayDir, &fDist );
				if( bRet && fDist >= 0.0f )	// do not check back-facing faces (-).
				{
					if( fDist < fMinDist )	// find the closest distance from the ray origin.
					{
						fMinDist = fDist;
						bFlag = TRUE;
					#ifdef __CLIENT
						s_vLastPickTri[0] = *v1;	s_vLastPickTri[1] = *v2;	s_vLastPickTri[2] = *v3;
					#endif
					}
				}
			}
		} else
		{  // non-skin object
			NORMALVERTEX *pVB;
			mTM = m_Group[0]._mUpdate[i] * mWorld;
			D3DXMatrixInverse( &mInv, NULL, &mTM );
			D3DXVec3TransformCoord( &vInvRayOrig, &vRayOrig, &mInv );
			
			mInv._41 = 0;	mInv._42 = 0;	mInv._43 = 0;	// vRayDir has only a direction vector, so remove the position.
			D3DXVec3TransformCoord( &vInvRayDir, &vRayDir, &mInv );
			nMax = pObj->m_nMaxFaceList;
			pVB	= (NORMALVERTEX*)(pObj->m_pVB);
			pIB	= pObj->m_pIB;
			for( j = 0; j < nMax; j++ )
			{
				v1 = &pVB[ *pIB++ ].position;
				v2 = &pVB[ *pIB++ ].position;
				v3 = &pVB[ *pIB++ ].position;

				bRet = IsTouchRayTri( v1, v2, v3, &vInvRayOrig, &vInvRayDir, &fDist );

				if( bRet && fDist >= 0.0f )	// do not check back-facing faces (-).
				{
					if( fDist < fMinDist )	// find the closest distance from the ray origin.
					{
						fMinDist = fDist;
						bFlag = TRUE;
					#ifdef __CLIENT
						D3DXVec3TransformCoord( &s_vLastPickTri[0], v1, &m_Group[0]._mUpdate[i] );
						D3DXVec3TransformCoord( &s_vLastPickTri[1], v2, &m_Group[0]._mUpdate[i] );
						D3DXVec3TransformCoord( &s_vLastPickTri[2], v3, &m_Group[0]._mUpdate[i] );
					#endif	// __CLIENT
					}
				}
			}
		}
		pObj++;

	}
	if( bFlag )	// if a triangle was intersected at least once.
	{
		*pvIntersect = vRayOrig + fMinDist * vRayDir;		// calculate the collision point using the closest intersected distance.
		return _vPool;		// return that triangle's coordinates
	}
	
	return NULL;
}

#if !defined(__WORLDSERVER)
void	CObject3D::SetTexture( LPCTSTR szTexture )
{
	MATERIAL	*pMtrl;
	D3DMATERIAL9	mMtrl;

	pMtrl = g_TextureMng.AddMaterial( m_pd3dDevice, &mMtrl, szTexture );
	m_Group[0].m_pObject[0].m_pMtrlBlkTexture[0] = pMtrl->m_pTexture;
}
#else
void	CObject3D::SetTexture( LPCTSTR /*szTexture*/ )		{}
#endif

#if !defined(__WORLDSERVER)
void	CObject3D::SetTexture( LPDIRECT3DTEXTURE9 pTexture )
{
	m_Group[0].m_pObject[0].m_pMtrlBlkTexture[0] = pTexture;
}
#else
void	CObject3D::SetTexture( LPDIRECT3DTEXTURE9 /*pTexture*/ )		{}
#endif

#if !defined(__WORLDSERVER)
void	CObject3D::LoadTextureEx( int nNumEx, GMOBJECT *pObj, MATERIAL *pmMaterial[16] )
{

	int		i;
	char	szTexture[MAX_PATH];
	char	szFileExt[MAX_PATH];
	char	szNum[16];
	D3DMATERIAL9	mMaterial = { 0 };

	//memset( &mMaterial, 0, sizeof(mMaterial) );

	// load the extended texture by appending -et to the texture in use.
	for( i = 0; i < pObj->m_nMaxMaterial; i ++ )
	{
		if( IsEmpty( pObj->m_MaterialAry[i].strBitMapFileName ) )	continue;
		FLStrcpy( szTexture, _countof( szTexture ), pObj->m_MaterialAry[i].strBitMapFileName );		// mvr_bang.dds
//		strcpy( szTexture, ::GetFileTitle( pObj->m_MaterialAry[i].strBitMapFileName ) );	// mvr_bang
		GetFileTitle( pObj->m_MaterialAry[i].strBitMapFileName, szTexture, _countof( szTexture ) );	// mvr_bang
		FLStrcat( szTexture, _countof( szTexture ), "-et" );		// append -et.  mvr_bang-et.
		FLSPrintf( szNum, _countof( szNum ), "%02d.", nNumEx );	
		FLStrcat( szTexture, _countof( szTexture ), szNum );			// -et01 ~ 07
//		strcat( szTexture, ::GetFileExt( pObj->m_MaterialAry[i].strBitMapFileName ) );		// mvr_bang-et.dds
		GetFileExt( pObj->m_MaterialAry[i].strBitMapFileName, szFileExt, _countof( szFileExt ) );	// mvr_bang-et.dds
		FLStrcat( szTexture, _countof( szTexture ), szFileExt );

		if( IsEmpty(szTexture) == FALSE )
			pmMaterial[i] = g_TextureMng.AddMaterial( m_pd3dDevice, &mMaterial, szTexture );
	}

}
#else
void	CObject3D::LoadTextureEx( int /*nNumEx*/, GMOBJECT * /*pObj*/, MATERIAL * []/*pmMaterial[16]*/ )	{}
#endif // !__WORLDSERVER

// set the texture as the extended texture.
// by default the extended texture is not loaded, but when requested
// load the texture and replace the default pointer with that one.
#if !defined(__WORLDSERVER)
void	CObject3D::SetTextureEx( GMOBJECT *pObj, int nNumEx )
{

	LPDIRECT3DTEXTURE9	*pTextureEx;		// texture pointer in the material block
	int		i;
	
	int		nID;
	
	if( nNumEx >= 8 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "nNumEx = %d" ), nNumEx );
		return;
	}
	pTextureEx = pObj->m_pMtrlBlkTexture + (pObj->m_nMaxMtrlBlk * nNumEx);		// extension pointer.
	
//	if( bUse )
	if( 1 )
	{
		MATERIAL	*mMaterial[16] = { 0 };
		//mem_set( mMaterial, 0, sizeof(mMaterial) );
		
		if( pTextureEx[0] == NULL )		// the extended texture has never been loaded.
		{
			LoadTextureEx( nNumEx, pObj, mMaterial );		// load the extended texture.
			for( i = 0; i < pObj->m_nMaxMtrlBlk; i ++ )
			{
				nID = pObj->m_pMtrlBlk[i].m_nTextureID;
				if( mMaterial[ nID ] )
					pTextureEx[i] = mMaterial[ nID ]->m_pTexture;		// load the extended texture.
			}
		}
	}
	else
	{
		for( i = 0; i < pObj->m_nMaxMtrlBlk; i ++ )
			pTextureEx[i] = NULL;
	}
	
	m_nTextureEx = nNumEx;
}
#else
void	CObject3D::SetTextureEx( GMOBJECT * /*pObj*/, int /*nNumEx*/ )	{}
#endif

void	CObject3D :: ClearNormal( void )
{
/*	int		i;
	D3DXVECTOR3		n = D3DXVECTOR3( 0.0f, 1.0f, 0.0f );

	for( int j = 0; j < m_nMaxObject; j++ )
	{
		GMOBJECT* pObject = &m_pObject[j];
		if( pObject->m_Type == GMT_SKIN )
		{
			SKINVERTEX *pVB = (SKINVERTEX*)(pObject->m_pVB);
			for( i = 0; i < pObject->m_nMaxVB; i ++ )		pVB[i].normal = n;
		}
		else
		{
			NORMALVERTEX *pVB = (NORMALVERTEX*)(pObject->m_pVB);
			for( i = 0; i < pObject->m_nMaxVB; i ++ )		pVB[i].normal = n;
		}

		SendVertexBuffer( pObject, NULL );
	}
	*/
}

//
// Render must be called right after Animate().
// because the temporary buffer may be corrupted.
//
// skin 
//
#if !defined(__WORLDSERVER)
void	CObject3D::Animate( FLOAT fFrameCurrent, int nNextFrame )
{

	int		i;
	TM_ANIMATION	*pFrame = NULL;					// current frame
	TM_ANIMATION	*pNext = NULL;					// next frame
	D3DXQUATERNION	qSlerp;
	D3DXVECTOR3		vSlerp;
	int		nCurrFrame;
	float	fSlp;
	D3DXMATRIX	m1, m2;
	D3DXMATRIX *mUpdate = m_pGroup->_mUpdate;
	D3DXMATRIX *mParent;

	GMOBJECT	*pObj;
	int nMaxObj = m_pGroup->m_nMaxObject;
	for( i = 0; i < nMaxObj; i ++ )
	{
		pObj = &m_pGroup->m_pObject[i];
		if( pObj->m_ParentType == GMT_BONE )
		{
			if( m_pmExternBone )	mParent = m_pmExternBone;
			else					mParent = m_pBaseBone;
		} else
			mParent = m_pGroup->_mUpdate;
		if( m_nMaxFrame > 0 )	// when there are frames
		{
			if( pObj->m_pFrame )
			{
				// Slerp calculation for interpolation.
				nCurrFrame = (int)fFrameCurrent;			// drop the decimal part, integer part only..
				fSlp = fFrameCurrent - (float)nCurrFrame;	// take only the decimal part

				pFrame = &pObj->m_pFrame[ nCurrFrame ];		// get current frame pointer
				pNext  = &pObj->m_pFrame[ nNextFrame ];		// get next frame pointer

				D3DXQuaternionSlerp( &qSlerp, &pFrame->m_qRot, &pNext->m_qRot, fSlp );		// rotation interpolation
				D3DXVec3Lerp( &vSlerp, &pFrame->m_vPos, &pNext->m_vPos, fSlp );					// vector interpolation

				// calculate matAniTM
				// build translation matrix
				D3DXMatrixTranslation( &m1,	 vSlerp.x,  vSlerp.y,  vSlerp.z );
			
				// convert the quaternion-interpolated rotation key into a rotation matrix
				D3DXMatrixRotationQuaternion( &m2, &qSlerp );
				mUpdate[i] = m2 * m1;		// translation matrix X rotation matrix = anim matrix

				if( pObj->m_nParentIdx != -1 )
					mUpdate[i] *= mParent[ pObj->m_nParentIdx ];
//				else
//					mUpdate[i] *= *mCenter;		// the root is multiplied with center first.
					
			} else
			// when this object has no frames
			{
				if( pObj->m_nParentIdx != -1 )	// when there is a parent
					mUpdate[i] = pObj->m_mLocalTM * mParent[ pObj->m_nParentIdx ];
				else
					mUpdate[i] = pObj->m_mLocalTM;					// if there is no parent, it is the root.
//					mUpdate[i] = pObj->m_mLocalTM * *mCenter;		// if there is no parent, it is the root. the root is multiplied with center first.
			}
		} else
		// when there are no frames.
		{
			if( pObj->m_nParentIdx != -1 )
				mUpdate[i] = pObj->m_mLocalTM * mParent[ pObj->m_nParentIdx ];
			else
				mUpdate[i] = pObj->m_mLocalTM;		// if there is no parent, it is the root. 
//				mUpdate[i] = pObj->m_mLocalTM * *mCenter;		// if there is no parent, it is the root. the root is multiplied with center first.
		}

		// mUpdate[i]  final WorldTM
	}
}
#else
void	CObject3D::Animate( FLOAT /*fFrameCurrent*/, int /*nNextFrame*/ )
{

}
#endif // __WORLDSERVER

//
// skinning.
// after the bone animation finishes, multiply the skeleton with the local vertices to calculate the final vertex coordinates.
// mBones : matrices of the bones whose calculation is finished 
//
void	CObject3D::Skining( GMOBJECT * /*pObj*/, const D3DXMATRIX * /*mBones*/ )
{
/*
	D3DXVECTOR3	*vLocal, *vWorld;
	int			*pPhysique;
	int			nMax;

	// loop for the vertex count.
	// each vertex of the skin multiplies its own local coordinates by the final result matrix of the BONE it belongs to
	// to produce the final coordinates.
	vLocal	  = pObj->m_pVertexList;
	pPhysique = pObj->m_pPhysiqueVertex;
	nMax	  = pObj->m_nMaxVertexList;
	vWorld	  = pObj->_pVertexUpdate;
	while( nMax-- )
	{
		D3DXVec3TransformCoord( vWorld, vLocal, &mBones[ *pPhysique ] );		// for now only one affecting bone is used.
		// the normal must also be rotated here.
		vLocal ++;
		vWorld ++;
		pPhysique ++;
	}
*/
}

// executed after all bone transformations are done.
// recalculate physique vertices according to the bones and generate world coordinates
// copy the vertices generated in world coordinates into the vertex buffer
HRESULT		CObject3D::SetVertexBuffer( GMOBJECT * /*pObj*/ )
{
/*
	CUSTOMVERTEX	*_pVB = pObj->_pVB;			// temporary buffer for skinning
	WORD			*pIB;
	D3DXVECTOR3		*pVList;
	int				nMax = pObj->m_nMaxVB;		// 

	// only the WorldPos value needs to be updated, so 
	// copy only the WorldPos value calculated in Skining().
	pIB    = pObj->m_pIIB;
	pVList = pObj->_pVertexUpdate;
	while( nMax-- )
	{
		_pVB->position = pVList[ *pIB ];
		_pVB ++;
		pIB ++;
	}
*/
	return S_OK;
}

// send the vertex buffer updated by skinning to the d3d vertex buffer.
//
HRESULT CObject3D::SendVertexBuffer( GMOBJECT *pObj, LPDIRECT3DVERTEXBUFFER9 pd3d_VB )
{
//	LPDIRECT3DDEVICE9 pd3dDevice = m_pd3dDevice;
	HRESULT	hr;
	VOID*	pVertices;
	int		nMax;
	int		nVertexSize;
	
	nVertexSize = pObj->m_nVertexSize;
	
	// send vertex buffer
	nMax = pObj->m_nMaxVB * nVertexSize;
/*
	FLTRACE_LOG( PROGRAM_NAME, _T( "%s\t%d,%d : TYPE : %d" ), m_szFileName, pObj->m_nMaxVB, pObj->m_nVertexSize, pObj->m_VBType );
*/				
				
	if( FAILED( hr = pd3d_VB->Lock( 0, nMax, (void**)&pVertices, 0 ) ) )		// send vertex buffer
		return hr;
	memcpy( pVertices, pObj->m_pVB, nMax );	
	
	pd3d_VB->Unlock();
	
	return S_OK;
}

//
//
//
HRESULT CObject3D::SendIndexBuffer( GMOBJECT *pObj )
{
//	LPDIRECT3DDEVICE9 pd3dDevice = m_pd3dDevice;
	VOID*	pVertices;
	int		nMax;

	// send index buffer
	nMax = pObj->m_nMaxIB * sizeof(WORD);
	if( FAILED(	pObj->m_pd3d_IB->Lock( 0, nMax, (void**)&pVertices, 0 ) ) )	// send index buffer
		return FAIL;
	
	memcpy( pVertices, pObj->m_pIB, nMax );	
	pObj->m_pd3d_IB->Unlock();

	return S_OK;
}


#ifndef __WORLDSERVER
void CObject3D::SetState( MATERIAL_BLOCK* pBlock, int nEffect, DWORD dwBlendFactor )
{
	// set
	if( pBlock->m_dwEffect & XE_2SIDE )
		m_pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );
	//m_pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );

	if( m_nNoEffect == 1 )	return;
	
	if( dwBlendFactor != 0xff000000 ) // 
	//if( nBlendFactor < 255 ) // 
	{
		if( m_nNoEffect )	return;
		DWORD dwBlendF =  dwBlendFactor;
		//m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF, 0 );
		//m_pd3dDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );		// exclude a specific alpha key value.
		//m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
		//m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF,        0xb0 );
		//pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA  );
		//pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
		//m_pd3dDevice->SetRenderState( D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB( nBlendF, 0, 0, 0) );
		m_pd3dDevice->SetRenderState( D3DRS_TEXTUREFACTOR, dwBlendF );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, TRUE );
		//pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TFACTOR );
		//pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF, 0 );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );		// exclude a specific alpha key value.
		
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR  );
	}
	else
	if( (pBlock->m_dwEffect & XE_OPACITY)  )	// alpha channel
	{
		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, TRUE );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF,        0xb0 );
		//m_pd3dDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_ALWAYS   );		
		//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
		//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
		if( m_nNoEffect )	return;
		
		if( pBlock->m_nAmount < 255 )		// 
		{
			m_pd3dDevice->SetRenderState( D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB( pBlock->m_nAmount, 0, 0, 0) );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, TRUE );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF, 0 );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );		// exclude a specific alpha key value.
			
			m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
			m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
			m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR  );
		}
		
	}	

#ifdef __BS_EFFECT_LUA
	if( nEffect & XE_MTE )
	{
		if( m_nNoEffect ) 
			return;

		//animated texcoord ( alpha map - subtract )
   
		//check data
		if( !m_pMteData )
			return;

		m_pd3dDevice->SetSamplerState( 1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
        m_pd3dDevice->SetSamplerState( 1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );
		
		//D3DRS_ALPHATESTENABLE must be turned off to expect the blending effect.
		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
	    
		m_pd3dDevice->SetTexture( 0, m_pMteData->_pTex[0] );

//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR  );

		m_pd3dDevice->SetTexture( 1, m_pMteData->_pTex[1] );

		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_ADDSIGNED2X );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_SUBTRACT );

		// 20sec : 1.0f
		// The below differs from what is implemented in the tool, because the actual game decides that value by time. 
		// the tool does not need to show multiple instances, so a constant was used instead of time.
		
		extern DWORD g_timeMTE;	// timer for 20-second refresh
		float fUV = (float)(g_timeMTE * 0.00005f);
		m_pMteData->_kUV[0].x = fUV;
		m_pMteData->_kUV[0].y = fUV;

		if( m_pMteData->_kUV[0].x > 1.0f )
			m_pMteData->_kUV[0] = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
		m_pd3dDevice->SetVertexShaderConstantF( 91, (float*)&m_pMteData->_kUV[0], 1 );		//texture uv ( skinning2.vsh )


		if( g_timeMTE < 11000 ) // let it brighten gradually
		{
			float v = (float)(g_timeMTE * 0.0001f);
			m_pMteData->_kUV[1] = D3DXVECTOR3( v, v, v );
		}
		else 
		{
			float v = (float)( ( 22000 - g_timeMTE ) * 0.0001f );
			m_pMteData->_kUV[1] = D3DXVECTOR3( v, v, v );
		}
	
		////light
		m_pd3dDevice->SetVertexShaderConstantF( 93, (float*)&m_pMteData->_kUV[1], 1 );
		m_pd3dDevice->SetVertexShaderConstantF( 94, (float*)&m_pMteData->_kUV[1], 1 );
	}
	else if( nEffect & XE_MTE_NOSKIN )
	{
		if( m_nNoEffect ) 
			return;

		m_pd3dDevice->SetSamplerState( 1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
        m_pd3dDevice->SetSamplerState( 1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );

		//D3DRS_ALPHATESTENABLE must be turned off to expect the blending effect.
//		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
//		m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );

		m_pd3dDevice->SetTransform( D3DTS_TEXTURE1, &g_mReflect );
		extern LPDIRECT3DTEXTURE9 g_pReflectMap;
		m_pd3dDevice->SetTexture( 1, g_pReflectMap );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2 );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_ADDSIGNED2X );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );

		g_mReflect._41 += 0.004f;
		g_mReflect._42 += 0.004f;

//		g_mReflect._41 = 1.0f / xRandomF( 10.0f );
//		g_mReflect._42 = 1.0f / xRandomF( 10.0f );;

		if( g_mReflect._41 > 1.0f )
			g_mReflect._41 = 0.0f;

		if( g_mReflect._42 > 1.0f )
			g_mReflect._42 = 0.0f;
	
	}
	else
	
#endif //__BS_EFFECT_LUA

	// Set Reflection
	if( (pBlock->m_dwEffect & XE_REFLECT) || (nEffect & XE_REFLECT) )
	{
		if( m_nNoEffect )	return;
		m_pd3dDevice->SetTransform( D3DTS_TEXTURE1, &g_mReflect );
		extern LPDIRECT3DTEXTURE9 g_pReflectMap;
		m_pd3dDevice->SetTexture( 1, g_pReflectMap );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2 );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_ADDSIGNED2X );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );
	} else
	if( pBlock->m_dwEffect & XE_SELF_ILLUMINATE )
	{
		m_pd3dDevice->SetRenderState( D3DRS_LIGHTING, FALSE );	//
	} else
	// Set Specular
	if( (pBlock->m_dwEffect & XE_SPECULAR) || (nEffect & XE_SPECULAR) )
	{
		if( m_nNoEffect )	return;
		int a = 0;
	} else
	if( (pBlock->m_dwEffect & XE_BUMP) || (nEffect & XE_BUMP) )
	{
		if( m_nNoEffect )	return;
		int a = 0;
	}
	else
	if( (pBlock->m_dwEffect & XE_HIGHLIGHT_OBJ ) || (nEffect & XE_HIGHLIGHT_OBJ) ) 
	{
		if( m_nNoEffect )	return;
//		m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE ); 
		m_pd3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR ); 
		m_pd3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO ); 
		m_pd3dDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD); 
	}
	
//	m_pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE);
//	m_pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );

}

//
//
//
void CObject3D::ResetState( MATERIAL_BLOCK* pBlock,  int nEffect, DWORD dwBlendFactor )
{
	// reset
	if( pBlock->m_dwEffect & XE_2SIDE )
		m_pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );
	if( m_nNoEffect == 1 )	return;
	
	//if( nBlendFactor == 255 )
	if( dwBlendFactor == 0xff000000 )
	{
		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
		m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
		if( m_nNoEffect )	return;
	}
	else
	{
		m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
		if( m_nNoEffect )	return;
		m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF,        0xb0 );
		m_pd3dDevice->SetRenderState( D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB( 255, 0, 0, 0) );
		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
		
		//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TFACTOR );
		//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
	}
	
	if( 0 ) //pBlock->m_nOpacity )
	{
		if( m_nNoEffect )	return;
		if( dwBlendFactor == 255 )
		{
			m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
			m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
		}
		else
		{
			m_pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
			m_pd3dDevice->SetRenderState( D3DRS_ALPHAREF,        0xb0 );
			m_pd3dDevice->SetRenderState( D3DRS_TEXTUREFACTOR, D3DCOLOR_ARGB( 255, 0, 0, 0) );
			m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
			
			//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TFACTOR );
			//m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
		}
	} else
	if( (pBlock->m_dwEffect & XE_REFLECT) || (nEffect & XE_REFLECT) )
	{
		if( m_nNoEffect )	return;
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, 1 );	
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
	} else
	if( pBlock->m_dwEffect & XE_SELF_ILLUMINATE )
	{
		m_pd3dDevice->SetRenderState( D3DRS_LIGHTING, s_bLight );	//
	} else
	// reset Specular
	if( (pBlock->m_dwEffect & XE_SPECULAR) || (nEffect & XE_SPECULAR) )
	{
		if( m_nNoEffect )	return;
	} else
	if( (pBlock->m_dwEffect & XE_BUMP) || (nEffect & XE_BUMP) )
	{
		if( m_nNoEffect )	return;
		int a = 0;
	}
	
#ifdef __BS_EFFECT_LUA
	if( nEffect & XE_MTE )
	{
		if( m_nNoEffect ) 
			return;

		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, 1 );	
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
	}

	if( nEffect & XE_MTE_NOSKIN )
	{
		if( m_nNoEffect )
			return;

		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, 1 );	
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
		m_pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
	}
#endif //__BS_EFFECT_LUA

	m_pd3dDevice->SetTexture( 0, NULL );
}
//
//	skin-type object renderer
//  cannot work on its own.
//
void	CObject3D::RenderSkin( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 pd3d_VB, GMOBJECT *pObj, const D3DXMATRIX *mWorld, int nEffect, DWORD dwBlendFactor )
{
	//---- Hey you! Are only the skin objects not showing on screen? Then read the description of CModelObject::Render() and check!
	if( g_bUsableVS == FALSE )		// if vertex shader 1.1 is not supported
		pd3dDevice->SetSoftwareVertexProcessing(TRUE);		// switch to software mode
	
	MATERIAL_BLOCK	*pBlock;
	int		nMaxMtrl, nMaxVB, nMaxBone;
	D3DXMATRIX *pBone;
	D3DXMATRIX *pmBonesInv;
	int		i, idx;

	if( m_nNoEffect == 0 )
	{
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_CURRENT );
	}
	
	D3DXMATRIX	m1;

	if( m_pmExternBone )	
	{
		pBone = m_pmExternBone;		// if there is an externally specified skeleton, use it
		pmBonesInv = m_pmExternBoneInv;
	}
	else					
	{
		pBone = m_pBaseBone;		// otherwise use the default.
		pmBonesInv = m_pBaseBoneInv;
	}

	if( pObj->m_nMaxUseBone )		// the bone count is large, so it must be sent separately.
	{
		nMaxBone = pObj->m_nMaxUseBone;
		for( i = 0; i < nMaxBone; i ++ )	// 
		{
			idx = pObj->m_UseBone[i];
			m1 = pmBonesInv[idx] * pBone[idx];

#ifdef	__YENV		
			CString str;
			str.Format( "mBoneMatrix[%d]", i );
			HRESULT hr = g_Neuz.m_pEffect->SetMatrix( str, &m1 );
#else //__YENV
			D3DXMatrixTranspose( &m1, &m1 );		// after transposing/rotating the matrix.
			pd3dDevice->SetVertexShaderConstantF( i * 3, (float*)&m1, 3 );		// put into the constant registers.
#endif //__YENV

		}
	}
//	pd3dDevice->SetVertexShader( D3DFVF_SKINVERTEX );
	pd3dDevice->SetVertexDeclaration( g_pSkinVertexDeclaration );
//	return;
#ifndef __YENV	
	HRESULT hr = pd3dDevice->SetVertexShader( g_pSkiningVS );
#endif //__YENV

#ifdef __YENV
	if( pObj->m_bBump && g_Option.m_bSpecBump )
	{
	#ifdef __YENV_WITHOUT_BUMP
		pd3dDevice->SetFVF( D3DFVF_SKINVERTEX );
		pd3dDevice->SetStreamSource( 0, pd3d_VB, 0,sizeof(SKINVERTEX) );
	#else 
		pd3dDevice->SetFVF( D3DFVF_SKINVERTEX_BUMP );
		pd3dDevice->SetStreamSource( 0, pd3d_VB, 0, sizeof(SKINVERTEX_BUMP) );
	#endif 
	}
	else
#endif //__YENV
	{
		pd3dDevice->SetStreamSource( 0, pd3d_VB, 0,sizeof(SKINVERTEX) );
	}


	pd3dDevice->SetIndices( pObj->m_pd3d_IB );

	pd3dDevice->SetTransform( D3DTS_WORLD, mWorld );	

	LPDIRECT3DTEXTURE9	*pBlkTexture = pObj->m_pMtrlBlkTexture;

	if( m_nTextureEx )
		pBlkTexture += (pObj->m_nMaxMtrlBlk * m_nTextureEx);
	pBlock   = pObj->m_pMtrlBlk;
	nMaxMtrl = pObj->m_nMaxMtrlBlk;
	nMaxVB	 = pObj->m_nMaxVB;
	while( nMaxMtrl-- )
	{
		if( pBlock->m_nMaxUseBone )		// the bone count is large, so it must be sent separately.
		{
			nMaxBone = pBlock->m_nMaxUseBone;
			for( i = 0; i < nMaxBone; i ++ )	// 
			{
				idx = pBlock->m_UseBone[i];
				m1 = pmBonesInv[idx] * pBone[idx];

	#ifdef	__YENV		
				CString str;
				str.Format( "mBoneMatrix[%d]", i );
				HRESULT hr = g_Neuz.m_pEffect->SetMatrix( str, &m1 );
	#else //__YENV
				D3DXMatrixTranspose( &m1, &m1 );		// after transposing/rotating the matrix.
				pd3dDevice->SetVertexShaderConstantF( i * 3, (float*)&m1, 3 );		// put into the constant registers.
	#endif //__YENV

			}
		}
		// state setup 
		SetState( pBlock, nEffect, dwBlendFactor );
#ifdef __BS_EFFECT_LUA
		if( XE_MTE != nEffect)
#endif //__BS_EFFECT_LUA
		{
			LPDIRECT3DTEXTURE9 pCloakTexture = g_ModelGlobal.GetTexture();
			if( pCloakTexture )		// when there is an externally specified texture.
				pd3dDevice->SetTexture( 0, pCloakTexture );
			else
			if( m_nNoTexture && pObj->m_bOpacity == 0 )
				pd3dDevice->SetTexture( 0, NULL );
			else
				pd3dDevice->SetTexture( 0, *pBlkTexture );
		}

#ifdef	__YENV
		LPDIRECT3DTEXTURE9	pNoSpecTexture;
		LPDIRECT3DTEXTURE9	pNormalTexture;
		if( g_Option.m_bSpecBump )
		{
			pNoSpecTexture = (pObj->m_pNoSpecTexture[0]);
			pNormalTexture = (pObj->m_pNormalTexture[0]);
		}
#endif //__YENV
		
#ifdef	__YENV		
		if( g_Option.m_bSpecBump )
		{
			//if( pNoSpecTexture )
				g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexSpecular, pNoSpecTexture );
				g_Neuz.m_pEffect->SetTexture( "Tex_EnvironmentMap", g_Neuz.m_pEnvTex );
				
				//else
			//	g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexSpecular, *pBlkTexture );
		}
#endif //__YENV			

#ifdef	__YENV	
		if( g_Neuz.m_pEffect != NULL )
		{
			g_Neuz.m_pEffect->SetTechnique(g_Neuz.m_hTechnique);
			g_Neuz.m_pEffect->Begin( NULL, 0 );

	#ifdef __YENV_WITHOUT_BUMP
			if( pNoSpecTexture && g_Option.m_bSpecBump )
	#else //__YENV_WITHOUT_BUMP
			if( pBlock->m_dwEffect & XE_BUMP && g_Option.m_bSpecBump )
	#endif //__YENV_WITHOUT_BUMP
			{
				if( dwBlendFactor != 0xff000000 )
				//	g_Neuz.m_pEffect->Pass(5);
					g_Neuz.m_pEffect->BeginPass( 5 );
				else
				//	g_Neuz.m_pEffect->Pass(4);
					g_Neuz.m_pEffect->BeginPass( 4 );
					
				D3DXMATRIX mWorld2 = *mWorld;
				D3DXMATRIX m;
				m = mWorld2 * s_mView * s_mProj;
				
				// projection setup...
				g_Neuz.m_pEffect->SetMatrix( g_Neuz.m_hmWVP, &m );
				
				if( m_nNoTexture )
				{
				//	g_Neuz.m_pEffect->Pass(3);
					g_Neuz.m_pEffect->BeginPass( 3 );
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexDiffuse, NULL );
			#ifndef __YENV_WITHOUT_BUMP			
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexBump, NULL );
			#endif //__YENV_WITHOUT_BUMP
				}
				else
				{
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexDiffuse, *pBlkTexture );
					
					
					// set light position
					D3DXVECTOR4 v;
					D3DXVECTOR4 vLight_Dir = s_vLight;//D3DXVECTOR4( 0.0f, 0.0f, -0.05f, 0 );
					D3DXMATRIX mLocal;
					D3DXMatrixInverse( &mLocal, NULL, &mWorld2 );						
					D3DXVec4Transform( &v, &vLight_Dir, &mLocal );						// convert to local coordinates
					D3DXVec3Normalize( (D3DXVECTOR3*)&v, (D3DXVECTOR3*)&v );			// normalize
					
					// set light direction

//					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvLightDir, &D3DXVECTOR4( 0.0f, -1.0f, 0.0f, 1.0f) );
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvLightDir, &v );
					
					// fog
					D3DXVECTOR4 vFog;
					vFog.x = s_fFogEnd/(s_fFogEnd-s_fFogStart);
					vFog.y = -1.0f/(s_fFogEnd-s_fFogStart);
					
					if( g_Neuz.m_hvFog != NULL ) 
						g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvFog, &vFog );
					
					DWORD dwColor = CWorld::GetDiffuseColor();
					pd3dDevice->SetRenderState( D3DRS_FOGCOLOR,  dwColor );//CWorld::m_dwBgColor ) ;//CWorld::m_dwBgColor );
								
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvDiffuse, (D3DXVECTOR4*)&s_fDiffuse[0] );
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvAmbient, (D3DXVECTOR4*)&s_fAmbient[0] );
					
					// camera position
					m = mWorld2 * s_mView ;
					D3DXMatrixInverse( &m, NULL, &m );						
					v = D3DXVECTOR4( 0, 0, 0, 1 );
					D3DXVec4Transform( &v, &v, &m );
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvEyePos, &v );
					
					// normal map
			#ifndef __YENV_WITHOUT_BUMP			
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexBump, pNormalTexture );
			#endif //__YENV_WITHOUT_BUMP
				}
				
				// vertex declaration
				m_pd3dDevice->SetVertexDeclaration( m_pNormalDecl );
			}
			else
			{
				g_Neuz.m_pEffect->BeginPass( 3 );
			//	g_Neuz.m_pEffect->Pass(3);

				D3DXMATRIX mWorld2 = *mWorld;
				D3DXMATRIX m;
				m = mWorld2 * s_mView * s_mProj;
				
				// projection setup...
				g_Neuz.m_pEffect->SetMatrix( g_Neuz.m_hmWVP, &m );
				g_Neuz.m_pEffect->SetMatrix( "mView", &s_mView );
				g_Neuz.m_pEffect->SetMatrix( "mProj", &s_mProj );
				
				if( m_nNoTexture && pObj->m_bOpacity == 0 )
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexDiffuse, NULL );
				else
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexDiffuse, *pBlkTexture );
				
				// set light position
				D3DXVECTOR4 v;
				D3DXVECTOR4 vLight_Dir = s_vLight;//D3DXVECTOR4( 0.0f, 0.0f, -0.05f, 0 );
				D3DXMATRIX mLocal;
				D3DXMatrixInverse( &mLocal, NULL, &mWorld2 );						
				D3DXVec4Transform( &v, &vLight_Dir, &mLocal );						// convert to local coordinates
				D3DXVec3Normalize( (D3DXVECTOR3*)&v, (D3DXVECTOR3*)&v );			// normalize
				
				// set light direction
				g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvLightDir, &v );
			
				g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvDiffuse, (D3DXVECTOR4*)&s_fDiffuse[0] );	
				g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvAmbient, (D3DXVECTOR4*)&s_fAmbient[0] );
				
				// fog
				D3DXVECTOR4 vFog;
				vFog.x = s_fFogEnd/(s_fFogEnd-s_fFogStart);
				vFog.y = -1.0f/(s_fFogEnd-s_fFogStart);
				
				if( g_Neuz.m_hvFog != NULL ) 
					g_Neuz.m_pEffect->SetVector( "vFog", &vFog );
				
				DWORD dwColor = CWorld::GetDiffuseColor();
				pd3dDevice->SetRenderState( D3DRS_FOGCOLOR,  dwColor );//CWorld::m_dwBgColor ) ;//CWorld::m_dwBgColor );
				
				m_pd3dDevice->SetVertexDeclaration( g_pSkinVertexDeclaration );
			}

			HRESULT hr;
			hr = pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );

			g_Neuz.m_pEffect->EndPass( );

/*
	#ifdef __YENV_WITHOUT_BUMP
			g_Neuz.m_pEffect->Pass(6);		
			pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );
	#endif //__YENV_WITHOUT_BUMP
/**/

			g_Neuz.m_pEffect->End();
		}
#else //__YENV
		pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );
#endif //__YENV

		ResetState( pBlock, nEffect, dwBlendFactor );

		g_nMaxTri += pBlock->m_nPrimitiveCount;

		pBlock ++;
		pBlkTexture ++;
	}

	// for things using vertex shaders, fog must be turned off to render properly.
//	pd3dDevice->SetRenderState( D3DRS_FOGENABLE, s_bFog );
	pd3dDevice->SetVertexShader( NULL );
	pd3dDevice->SetVertexDeclaration( NULL );
	
#ifdef __CLIENT
	if( g_Neuz.m_d3dSettings.GetVertexProcessingType() != SOFTWARE_VP && g_bUsableVS == FALSE )		// if vertex shader 1.1 is not supported
		pd3dDevice->SetSoftwareVertexProcessing(FALSE);		// switch back to hardware processing.
#endif	
	
}

//
// cannot work on its own. SetRender etc. must be done beforehand.
// normal-type renderer
// mUpdate : list of final matrices after each object has been animated.
// mWorld : base matrix.
//
void	CObject3D::RenderNormal( LPDIRECT3DDEVICE9 pd3dDevice, GMOBJECT *pObj, const D3DXMATRIX *mWorld, int nEffect, int nBlendFactor )
{
	MATERIAL_BLOCK	*pBlock;
	int		nMaxMtrl, nMaxVB;
//	int		i;
//	D3DXMATRIX	m1;
//	D3DXMATRIX *mUpdate = _mUpdate;
	pd3dDevice->SetVertexShader( NULL );

	pd3dDevice->SetVertexDeclaration( NULL );
	
	if( m_nNoEffect == 0 )
	{
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );

		if( g_pSeasonEffect->getSeason() == SEASON_SPRING )
		{
			if( _stricmp( m_szFileName, "obj_macoprtr16.o3d" ) == 0 || _stricmp( m_szFileName, "obj_macoprtr17.o3d" ) == 0 )
			{
				pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE2X );
			}
			else
			{
				pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
			}
		}
		
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
	}
	
	LPDIRECT3DTEXTURE9	*pBlkTexture = pObj->m_pMtrlBlkTexture;
	if( m_nTextureEx )
		pBlkTexture += (pObj->m_nMaxMtrlBlk * m_nTextureEx);
	
#ifdef	__YENV
	if( pObj->m_bBump && g_Option.m_bSpecBump )
	{
	#ifdef __YENV_WITHOUT_BUMP
		pd3dDevice->SetFVF( D3DFVF_NORMALVERTEX );
		pd3dDevice->SetStreamSource( 0, pObj->m_pd3d_VB, 0, sizeof(NORMALVERTEX) );
	#else //__YENV_WITHOUT_BUMP
		pd3dDevice->SetFVF( D3DFVF_NORMALVERTEX_BUMP );
		pd3dDevice->SetStreamSource( 0, pObj->m_pd3d_VB, 0, sizeof(NORMALVERTEX_BUMP) );
	#endif //__YENV_WITHOUT_BUMP
	}
	else
#endif //__YENV
	{
		pd3dDevice->SetFVF( D3DFVF_NORMALVERTEX );
		pd3dDevice->SetStreamSource( 0, pObj->m_pd3d_VB, 0, sizeof(NORMALVERTEX) );
	}
	
	pd3dDevice->SetIndices( pObj->m_pd3d_IB );
	
//	m1 = mUpdate[i] * mWorld;		// it seems fine for mUpdate to arrive already multiplied by mWorld.
	pd3dDevice->SetTransform( D3DTS_WORLD, mWorld );

	pBlock   = pObj->m_pMtrlBlk;
	nMaxMtrl = pObj->m_nMaxMtrlBlk;
	nMaxVB	 = pObj->m_nMaxVB;
	
	while( nMaxMtrl-- )
	{
		// state setup 
		if( pObj->m_bLight )
		{
			if( m_nNoEffect == 0 )
			{
				//gmpbigsun( 20101001 ) : do not mix light objects and fog.
				pd3dDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);

				pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
				pd3dDevice->SetRenderState( D3DRS_LIGHTING, FALSE );	//
				pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );
				pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
				pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE  );
				pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ONE );
				pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
				pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
				pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
			}
		} else
			SetState( pBlock, nEffect, nBlendFactor );

		{
			if( m_nNoTexture && pObj->m_bOpacity == 0 )
				pd3dDevice->SetTexture( 0, NULL );
			else
				pd3dDevice->SetTexture( 0, *pBlkTexture );
		}

#ifdef	__YENV
		
		LPDIRECT3DTEXTURE9	pNoSpecTexture;
		LPDIRECT3DTEXTURE9	pNormalTexture;

		if( g_Option.m_bSpecBump )
		{
			pNoSpecTexture = pObj->m_pNoSpecTexture[0];
			pNormalTexture = pObj->m_pNormalTexture[0];
			
			//if( pNoSpecTexture )
			g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexSpecular, pNoSpecTexture );
#ifdef __YENV
			g_Neuz.m_pEffect->SetTexture( "Tex_EnvironmentMap", g_Neuz.m_pEnvTex );
#endif //__YENV				
		}			

		if( g_dwUsablePS_Level == 2 && !(nEffect & XE_REFLECT) )
		{
			if( g_Neuz.m_pEffect != NULL )
			{
				if( !m_nNoTexture )
				{
					g_Neuz.m_pEffect->SetTechnique(g_Neuz.m_hTechnique);
					g_Neuz.m_pEffect->Begin( NULL, 0 );

					D3DXMATRIX mWorld2 = *mWorld;
					D3DXMATRIX m;
					m = mWorld2 * s_mView * s_mProj;
					
					// projection setup...
					g_Neuz.m_pEffect->SetMatrix( g_Neuz.m_hmWVP, &m );
					g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexDiffuse, *pBlkTexture );
					
					// set light position
					D3DXVECTOR4 v;
					D3DXVECTOR4 vLight_Dir = s_vLight;//D3DXVECTOR4( 0.0f, 0.0f, -0.05f, 0 );
					D3DXMATRIX mLocal;
					D3DXMatrixInverse( &mLocal, NULL, &mWorld2 );						
					D3DXVec4Transform( &v, &vLight_Dir, &mLocal );						// convert to local coordinates
					D3DXVec3Normalize( (D3DXVECTOR3*)&v, (D3DXVECTOR3*)&v );			// normalize
					v.w = -0.6f;														// ambient light brightness (Ambint) Def : -0.3f
					
					// set light direction
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvLightDir, &v );
					
					// fog
					D3DXVECTOR4 vFog;
					vFog.x = s_fFogEnd/(s_fFogEnd-s_fFogStart);
					vFog.y = -1.0f/(s_fFogEnd-s_fFogStart);
					
					if( g_Neuz.m_hvFog != NULL ) 
						g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvFog, &vFog );
					
					DWORD dwColor = CWorld::GetDiffuseColor();
					pd3dDevice->SetRenderState( D3DRS_FOGCOLOR,  dwColor );//CWorld::m_dwBgColor ) ;//CWorld::m_dwBgColor );
					
					//g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvDiffuse, &D3DXVECTOR4( 1.0f, 0.0f, 0.0f, 0.0f) );	
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvDiffuse, (D3DXVECTOR4*)&s_fDiffuse[0] );	
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvAmbient, (D3DXVECTOR4*)&s_fAmbient[0] );
					
					// camera position
					m = mWorld2 * s_mView ;
					D3DXMatrixInverse( &m, NULL, &m );						
					v = D3DXVECTOR4( 0, 0, 0, 1 );
					D3DXVec4Transform( &v, &v, &m );
					g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvEyePos, &v );
					
					// the vertex shader must support 1.1 and the pixel shader must be 2.0 or higher...
					if( nEffect & XE_NOBUMP )
						g_Neuz.m_pEffect->BeginPass(0);		
					//	g_Neuz.m_pEffect->Pass(0);		
					else				
		#ifdef __YENV_WITHOUT_BUMP
					if( pNoSpecTexture && g_Option.m_bSpecBump  )
					{
						if( nBlendFactor != 0xff000000 )
							g_Neuz.m_pEffect->BeginPass(2);
						//	g_Neuz.m_pEffect->Pass(2);
						else
							g_Neuz.m_pEffect->BeginPass(1);
						//	g_Neuz.m_pEffect->Pass(1);					

						m_pd3dDevice->SetVertexDeclaration( m_pNormalDecl );
					}
					else
						g_Neuz.m_pEffect->Pass(0);		
		#else //__YENV_WITHOUT_BUMP
					if( pBlock->m_dwEffect & XE_BUMP && g_Option.m_bSpecBump  )
					{
						if( nBlendFactor != 0xff000000 )
							g_Neuz.m_pEffect->BeginPass(2);
						//	g_Neuz.m_pEffect->Pass(2);
						else
							g_Neuz.m_pEffect->BeginPass(1);
						//	g_Neuz.m_pEffect->Pass(1);
						
						// normal map
						g_Neuz.m_pEffect->SetTexture( g_Neuz.m_hTexBump, pNormalTexture );				
						
						// vertex declaration
						m_pd3dDevice->SetVertexDeclaration( m_pNormalDecl );
					}
					else
						g_Neuz.m_pEffect->BeginPass(0);
					//	g_Neuz.m_pEffect->Pass(0);		
		#endif //__YENV_WITHOUT_BUMP
				}

				pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );			
	/*
		#ifdef __YENV_WITHOUT_BUMP
				g_Neuz.m_pEffect->Pass(6);		
				pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );
		#endif //__YENV_WITHOUT_BUMP
	/**/
				g_Neuz.m_pEffect->EndPass( );

				if( !m_nNoTexture )
					g_Neuz.m_pEffect->End();
			}
		}
		else
			pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );

#else //__YENV
		pd3dDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, nMaxVB, pBlock->m_nStartVertex, pBlock->m_nPrimitiveCount );
#endif //__YENV

		// state restore 
		if( pObj->m_bLight )
		{
			if( m_nNoEffect == 0 )
			{
				//gmpbigsun( 20101001 ) : do not mix light objects and fog.
				pd3dDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);

				pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
				pd3dDevice->SetRenderState( D3DRS_LIGHTING, s_bLight );	//
				pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );
				pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
			}
		} else
			ResetState( pBlock, nEffect, nBlendFactor );

		g_nMaxTri += pBlock->m_nPrimitiveCount;

		pBlock ++;
		pBlkTexture ++;
	}
}

//
// background objects using their own bone animation send the bone matrices to the shader with this function.
//
void	CObject3D::SetShader( const D3DXMATRIX *mWorld )
{
	int		i;
	if( m_pBaseBone == NULL )	return;

	D3DXMATRIX *pmBones = m_pBaseBone;		// if no skeleton motion is loaded, use the default.
	D3DXMATRIX *pmBonesInv = m_pBaseBoneInv ;
	D3DXMATRIX mWorldTranspose;
	
	if( m_bSendVS )	// the bone count is MAX_VS_BONE or less, so send everything at once.
	{
		int		nMaxBone = m_nMaxBone;
		if( nMaxBone > MAX_VS_BONE )	
			FLERROR_LOG( PROGRAM_NAME, _T( "Bone count exceeded the maximum. %d" ), nMaxBone );

		for( i = 0; i < nMaxBone; i ++ )	// MAX_VS_BONE or fewer	
		{
			mWorldTranspose = pmBonesInv[i] * pmBones[i];

#ifdef	__YENV		
			CString str;
			str.Format( "mBoneMatrix[%d]", i );
			HRESULT hr = g_Neuz.m_pEffect->SetMatrix( str, &mWorldTranspose );
#else //__YENV
			D3DXMatrixTranspose( &mWorldTranspose, &mWorldTranspose );		// after transposing/rotating the matrix.
			m_pd3dDevice->SetVertexShaderConstantF( i * 3, (float*)&mWorldTranspose, 3 );		// put into the constant registers.
#endif //__YENV

		}
	}
	
	D3DXMATRIX	mView, mProj;
	D3DXMATRIX	mViewProj, mViewProjTranspose, mInvWorld;
	
	//		static D3DXVECTOR4 vConst( 1.0f, 1.0f, 1.0f, 100.0f );
	D3DXVECTOR4 vLight = s_vLight;
//	D3DXVECTOR4 vLight( 0.0f, 0.0f, 1.0f, 0.0f );
//	D3DXVECTOR4 vEyePos( 0.0f, 1.0f, -5.0f, 0.0f );
//	D3DXVec4Normalize( &vLight, &vLight );
	//	FLOAT       fDiffuse[] = { 1.00f, 1.00f, 0.00f, 0.00f };
	//	FLOAT       fAmbient[] = { 0.25f, 0.25f, 0.25f, 0.25f };
//	static FLOAT       fDiffuse[] = { 1.00f, 1.00f, 1.00f, 1.00f };
	//		static FLOAT       fDiffuse[] = { 1.00f, 1.00f, 1.00f, 1.00f };
//	static FLOAT       fAmbient[] = { 1.00f, 1.00f, 1.00f, 1.00f };
//	static FLOAT       fSpecular[] ={ 1.00f, 1.00f, 1.00f, 128.00f };
//	static FLOAT       fLightCol[] ={ 1.00f, 1.00f, 1.00f, 1.00f };
//	m_pd3dDevice->GetTransform( D3DTS_VIEW,       &mView );
//	m_pd3dDevice->GetTransform( D3DTS_PROJECTION, &mProj );
//	mViewProj = *mWorld * mView * mProj;
	mViewProj = *mWorld * s_mView * s_mProj;
	D3DXMatrixTranspose( &mViewProjTranspose, &mViewProj );
	D3DXMatrixTranspose( &mWorldTranspose, mWorld );
	
	D3DXMatrixInverse( &mInvWorld, NULL, mWorld );
	D3DXVec4Transform( &vLight, &vLight, &mInvWorld );
//	D3DXVec4Transform( &vEyePos, &vEyePos, &mInvWorld );
	D3DXVec4Normalize( &vLight, &vLight );
	
#ifdef __YENV	
	/*
	// projection setup...
	g_Neuz.m_pEffect->SetMatrix( g_Neuz.m_hmWVP, &mViewProjTranspose );
	
	// set light position
	D3DXVECTOR4 v;
	D3DXVECTOR4 vLight_Pos = s_vLight;
	D3DXMATRIX mLocal;
	D3DXMatrixInverse( &mLocal, NULL, &mViewProjTranspose );						
	D3DXVec4Transform( &v, &vLight_Pos, &mLocal );						// convert to local coordinates
	D3DXVec3Normalize( (D3DXVECTOR3*)&v, (D3DXVECTOR3*)&v );			// normalize
	v.w = -0.6f;														// ambient light brightness (Ambint) Def : -0.3f
	
	// set light direction
	g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvLightDir, &v );
	
	g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvDiffuse, (D3DXVECTOR4*)&s_fDiffuse[0] );	
	g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvAmbient, (D3DXVECTOR4*)&s_fAmbient[0] );	
	*/
#else //__YENV
	m_pd3dDevice->SetVertexShaderConstantF( 84, (float*)&mViewProjTranspose, 4 );
	//		m_pd3dDevice->SetVertexShaderConstantF( 88, (float*)&mWorldTranspose, 4 );
//	m_pd3dDevice->SetVertexShaderConstantF( 88, (float*)&vEyePos,  1 );
//	m_pd3dDevice->SetVertexShaderConstantF( 89, (float*)&fSpecular, 1 );
//	m_pd3dDevice->SetVertexShaderConstantF( 90, (float*)&fLightCol, 1 );
	m_pd3dDevice->SetVertexShaderConstantF( 92, (float*)&vLight,   1 );
	m_pd3dDevice->SetVertexShaderConstantF( 93, (float*)&s_fDiffuse, 1 );
	m_pd3dDevice->SetVertexShaderConstantF( 94, (float*)&s_fAmbient, 1 );
	//		m_pd3dDevice->SetVertexShaderConstant( 95, &vConst, 1 );
#endif //__YENV

}

//
//
//
void	CObject3D::Render( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, FLOAT fFrameCurrent, int nNextFrame, const D3DXMATRIX *mWorld, int nEffect, DWORD dwBlendFactor )
{
	int			i;
	int			nMax = m_pGroup->m_nMaxObject;
	GMOBJECT	*pObj;
	D3DXMATRIX	m1;
	D3DXMATRIX	*pBone = NULL;

//	m_tmCreate = g_tmCurrent;	// if it has been rendered even once, it must be regarded as still in use.

	// if there is an animation or an externally specified skeleton, Animate must run.
	if( m_pGroup->_mUpdate )		// if there is maxframe, Animate must run whether the bones are external or built-in.
		Animate( fFrameCurrent, nNextFrame );	// mUpdate matrix updated after animation calculation
	if( m_nMaxFrame > 0 )
	{
		if( m_pmExternBone == NULL )
		{
			if( m_pMotion )	
				m_pMotion->AnimateBone( m_pBaseBone, NULL, fFrameCurrent, nNextFrame, 0, FALSE, 0.0f );
		}
	}

	if( m_pBaseBone )	// even if there is no motion and only bones, it must be sent to the shader.
		SetShader( mWorld );
	
	for( i = 0; i < nMax; i ++ )
	{
		pObj = &m_pGroup->m_pObject[i];

		if( pObj->m_nVertexSize == 0 || pObj->m_dwFVF == 0 )
			FLERROR_LOG( PROGRAM_NAME, _T( "%s : FVF is not described. VertexSize=%d, FVF=%d" ), m_szFileName, pObj->m_nVertexSize, pObj->m_dwFVF );

		if( pObj->m_Type == GMT_SKIN )
		{
			if( ppd3d_VB == NULL )
				FLERROR_LOG( PROGRAM_NAME, _T( "%s is a skin object but has no ppd3d_VB." ), m_szFileName );

			RenderSkin( pd3dDevice, ppd3d_VB[i], pObj, mWorld, nEffect, dwBlendFactor );

#ifdef __BS_EFFECT_LUA
			if( m_dwEffect_EX & XE_MTE )
				RenderSkin( pd3dDevice, ppd3d_VB[i], pObj, mWorld, XE_MTE, dwBlendFactor );
#endif //__BS_EFFECT_LUA

		} else
		{
#ifdef __BS_TEST_MTE
			BOOL bMode_A = FALSE;
			if( gConsole()->_bTestMTE && NULL != strstr( this->m_szFileName, "item_" ) )
				bMode_A = TRUE;

			if( bMode_A )
			{
				//test
				D3DXMATRIX tempMat;
				D3DXMatrixScaling( &tempMat, gConsole()->_fTestMTE, 1.0f, gConsole()->_fTestMTE ); //, gConsole()->_fTestMTE, gConsole()->_fTestMTE ); //gConsole()->_fTestMTE, gConsole()->_fTestMTE );

				tempMat = tempMat * (*mWorld);
				mWorld = &tempMat;
			}
#endif //__BS_TEST_MTE

			m1 = m_pGroup->_mUpdate[i] * *mWorld;
			if( pObj->m_bLight && s_bNight == FALSE && s_bOutDoor )	// light objects are not rendered during the day.
				continue;
#ifdef __BS_TEST_MTE
			//test
			if( bMode_A )
			{
				RenderNormal( pd3dDevice, pObj, &m1, XE_MTE_NOSKIN, dwBlendFactor );
			}
			else
#endif //__BS_TEST_MTE
				RenderNormal( pd3dDevice, pObj, &m1, nEffect, dwBlendFactor );
		}
	}
	if( m_nNoTexture == 0 )
	{
		pd3dDevice->SetTexture( 1, NULL );
		pd3dDevice->SetTexture( 0, NULL );
	}

}

//
//
//

#ifdef __YENV
HRESULT CObject3D::ExtractBuffers( int nType, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, GMOBJECT *pObject )
{
	#ifdef __YENV_WITHOUT_BUMP
	return S_OK;
	#endif //__YENV_WITHOUT_BUMP

	int		nMax;
	GMOBJECT* pObj = pObject;
	WORD		*pIB;
	int		 j;

	if( pObj->m_VBType == VBT_BUMP )
		return S_OK;

	if( nType == GMT_SKIN )
	{
		SKINVERTEX_BUMP*  pVB_BUMP;

		{
			SKINVERTEX *pVB;
			nMax = pObj->m_nMaxFaceList;

			pVB	= (SKINVERTEX*)(pObj->m_pVB);
			pIB	= pObj->m_pIB;

			pVB_BUMP = new SKINVERTEX_BUMP[ pObj->m_nMaxVB ];

			for( j = 0; j < nMax; j++ )
			{
				int nIndex = *pIB++;
				pVB_BUMP[nIndex].position	= pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal		= pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].w1			= pVB[ nIndex ].w1;
				pVB_BUMP[nIndex].w2			= pVB[ nIndex ].w2;
				pVB_BUMP[nIndex].matIdx		= pVB[ nIndex ].matIdx;
				pVB_BUMP[nIndex].tu			= pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv			= pVB[ nIndex ].tv;
				SKINVERTEX_BUMP *pVertex1	= &pVB_BUMP[nIndex];
				nIndex = *pIB++;
				pVB_BUMP[nIndex].position	= pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal		= pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].w1			= pVB[ nIndex ].w1;
				pVB_BUMP[nIndex].w2			= pVB[ nIndex ].w2;
				pVB_BUMP[nIndex].matIdx		= pVB[ nIndex ].matIdx;
				pVB_BUMP[nIndex].tu			= pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv			= pVB[ nIndex ].tv;
				SKINVERTEX_BUMP *pVertex2	= &pVB_BUMP[nIndex];
				nIndex = *pIB++;
				pVB_BUMP[nIndex].position	= pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal		= pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].w1			= pVB[ nIndex ].w1;
				pVB_BUMP[nIndex].w2			= pVB[ nIndex ].w2;
				pVB_BUMP[nIndex].matIdx		= pVB[ nIndex ].matIdx;
				pVB_BUMP[nIndex].tu			= pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv			= pVB[ nIndex ].tv;
				SKINVERTEX_BUMP *pVertex3	= &pVB_BUMP[nIndex];

				//Compute the U and V in terms of X gradients
				D3DXVECTOR3 Side1 = D3DXVECTOR3(pVertex2->position.x - pVertex1->position.x, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				D3DXVECTOR3 Side2 = D3DXVECTOR3(pVertex3->position.x - pVertex1->position.x, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				//Get the cross product to find the X component of the U and V vectors
				D3DXVECTOR3 CrossProduct;
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				D3DXVECTOR3 U;
				D3DXVECTOR3 V;
				
				//Set the X components
				U.x = -CrossProduct.y / CrossProduct.x;
				V.x = -CrossProduct.z / CrossProduct.x;
				
				//repeat for y
				Side1 = D3DXVECTOR3(pVertex2->position.y - pVertex1->position.y, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				Side2 = D3DXVECTOR3(pVertex3->position.y - pVertex1->position.y, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				//Get the cross product to find the Y component of the U and V vectors
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				//Set the Y components
				U.y = -CrossProduct.y / CrossProduct.x;
				V.y = -CrossProduct.z / CrossProduct.x;
				
				
				//repeat for z
				Side1 = D3DXVECTOR3(pVertex2->position.z - pVertex1->position.z, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				Side2 = D3DXVECTOR3(pVertex3->position.z - pVertex1->position.z, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				U.z = -CrossProduct.y / CrossProduct.x;
				V.z = -CrossProduct.z / CrossProduct.x;
				
				//Normalize the U and V vectors		
				D3DXVec3Normalize(&U, &U);
				D3DXVec3Normalize(&V, &V);
				
				//Now, compute the UxV vector
				D3DXVECTOR3 UxV;
				D3DXVec3Cross(&UxV, &U, &V);
				
				//Make sure UxT is in the same direction as the normal
				if (D3DXVec3Dot(&UxV, &D3DXVECTOR3(pVertex1->normal.x, pVertex1->normal.y, pVertex1->normal.z)) < 0.0f)
					UxV = -UxV;
				
				D3DXVec3Normalize( &pVertex1->normal, &pVertex1->normal );
				D3DXVec3Normalize( &pVertex2->normal, &pVertex2->normal );
				D3DXVec3Normalize( &pVertex3->normal, &pVertex3->normal );
				
				//Now, set each vertex component to the vectors
				pVertex1->tangent.x = pVertex2->tangent.x = pVertex3->tangent.x = UxV.x;
				pVertex1->tangent.y = pVertex2->tangent.y = pVertex3->tangent.y = UxV.y;
				pVertex1->tangent.z = pVertex2->tangent.z = pVertex3->tangent.z = UxV.z;
			}
			SAFE_DELETE_ARRAY( pObj->m_pVB );

			pObj->m_pVB = new SKINVERTEX_BUMP[ pObj->m_nMaxVB ];
			memcpy( pObj->m_pVB, pVB_BUMP, sizeof(SKINVERTEX_BUMP) * pObj->m_nMaxVB );

			pObj->m_nVertexSize = sizeof(SKINVERTEX_BUMP);		
			//SendVertexBuffer( pObj, *ppd3d_VB );


			SAFE_DELETE_ARRAY( pVB_BUMP );

		}
	}
	else
	if( nType == GMT_NORMAL )
	{
		NORMALVERTEX_BUMP*  pVB_BUMP;

		{
			NORMALVERTEX *pVB;
			nMax = pObj->m_nMaxFaceList;
			pVB	= (NORMALVERTEX*)(pObj->m_pVB);
			pIB	= pObj->m_pIB;

			pVB_BUMP = new NORMALVERTEX_BUMP[ pObj->m_nMaxVB ];

			for( j = 0; j < nMax; j++ )
			{
				int nIndex = *pIB++;
				pVB_BUMP[nIndex].position = pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal = pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].tu = pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv = pVB[ nIndex ].tv;
				NORMALVERTEX_BUMP *pVertex1 = &pVB_BUMP[nIndex];
				nIndex = *pIB++;
				pVB_BUMP[nIndex].position = pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal = pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].tu = pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv = pVB[ nIndex ].tv;
				NORMALVERTEX_BUMP *pVertex2 = &pVB_BUMP[nIndex];
				nIndex = *pIB++;
				pVB_BUMP[nIndex].position = pVB[ nIndex ].position;
				pVB_BUMP[nIndex].normal = pVB[ nIndex ].normal;
				pVB_BUMP[nIndex].tu = pVB[ nIndex ].tu;
				pVB_BUMP[nIndex].tv = pVB[ nIndex ].tv;
				NORMALVERTEX_BUMP *pVertex3 = &pVB_BUMP[nIndex];

				//Compute the U and V in terms of X gradients
				D3DXVECTOR3 Side1 = D3DXVECTOR3(pVertex2->position.x - pVertex1->position.x, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				D3DXVECTOR3 Side2 = D3DXVECTOR3(pVertex3->position.x - pVertex1->position.x, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				//Get the cross product to find the X component of the U and V vectors
				D3DXVECTOR3 CrossProduct;
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				D3DXVECTOR3 U;
				D3DXVECTOR3 V;
				
				//Set the X components
				U.x = -CrossProduct.y / CrossProduct.x;
				V.x = -CrossProduct.z / CrossProduct.x;
				
				//repeat for y
				Side1 = D3DXVECTOR3(pVertex2->position.y - pVertex1->position.y, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				Side2 = D3DXVECTOR3(pVertex3->position.y - pVertex1->position.y, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				//Get the cross product to find the Y component of the U and V vectors
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				//Set the Y components
				U.y = -CrossProduct.y / CrossProduct.x;
				V.y = -CrossProduct.z / CrossProduct.x;
				
				
				//repeat for z
				Side1 = D3DXVECTOR3(pVertex2->position.z - pVertex1->position.z, 
					pVertex2->tu - pVertex1->tu, 
					pVertex2->tv - pVertex1->tv);
				
				Side2 = D3DXVECTOR3(pVertex3->position.z - pVertex1->position.z, 
					pVertex3->tu - pVertex1->tu, 
					pVertex3->tv - pVertex1->tv);
				
				D3DXVec3Cross(&CrossProduct, &Side1, &Side2);
				
				U.z = -CrossProduct.y / CrossProduct.x;
				V.z = -CrossProduct.z / CrossProduct.x;
				
				//Normalize the U and V vectors		
				D3DXVec3Normalize(&U, &U);
				D3DXVec3Normalize(&V, &V);
				
				//Now, compute the UxV vector
				D3DXVECTOR3 UxV;
				D3DXVec3Cross(&UxV, &U, &V);
				
				//Make sure UxT is in the same direction as the normal
				if (D3DXVec3Dot(&UxV, &D3DXVECTOR3(pVertex1->normal.x, pVertex1->normal.y, pVertex1->normal.z)) < 0.0f)
					UxV = -UxV;
				
				D3DXVec3Normalize( &pVertex1->normal, &pVertex1->normal );
				D3DXVec3Normalize( &pVertex2->normal, &pVertex2->normal );
				D3DXVec3Normalize( &pVertex3->normal, &pVertex3->normal );
				
				//Now, set each vertex component to the vectors
				pVertex1->tangent.x = pVertex2->tangent.x = pVertex3->tangent.x = UxV.x;
				pVertex1->tangent.y = pVertex2->tangent.y = pVertex3->tangent.y = UxV.y;
				pVertex1->tangent.z = pVertex2->tangent.z = pVertex3->tangent.z = UxV.z;
			}
			SAFE_DELETE_ARRAY( pObj->m_pVB );

			pObj->m_pVB = new NORMALVERTEX_BUMP[ pObj->m_nMaxVB ];
			memcpy( pObj->m_pVB, pVB_BUMP, sizeof(NORMALVERTEX_BUMP) * pObj->m_nMaxVB );

			pObj->m_nVertexSize = sizeof(NORMALVERTEX_BUMP);		
			//SendVertexBuffer( pObj, pObj->m_pd3d_VB );


			SAFE_DELETE_ARRAY( pVB_BUMP );
		}
	}
			
	pObj->m_VBType = VBT_BUMP;

	return S_OK;
}

LPDIRECT3DTEXTURE9 CObject3D::CreateNormalMap( int nType, LPDIRECT3DDEVICE9 m_pd3dDevice, LPDIRECT3DTEXTURE9* pTexture, LPCTSTR strFileName, LPCTSTR szPath )
{
	HRESULT hr;
	
#ifdef __YENV_WITHOUT_BUMP
	D3DVERTEXELEMENT9 decl1[] =
	{
		{0,  0, D3DDECLTYPE_FLOAT3,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
		{0, 12, D3DDECLTYPE_FLOAT3,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL,	0},
		{0, 24, D3DDECLTYPE_FLOAT2,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
		D3DDECL_END()
	};
	
	D3DVERTEXELEMENT9 decl2[] =
	{
		{ 0,   0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_POSITION     , 0}, 
		{ 0,  12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDWEIGHT  , 0}, 
		{ 0,  20, D3DDECLTYPE_SHORT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDINDICES , 0}, 
		{ 0,  24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_NORMAL       , 0}, 
		{ 0,  36, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_TEXCOORD     , 0}, 
		
		D3DDECL_END()
	};
#else //__YENV_WITHOUT_BUMP
	D3DVERTEXELEMENT9 decl1[] =
	{
		{0,  0, D3DDECLTYPE_FLOAT3,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
		{0, 12, D3DDECLTYPE_FLOAT3,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL,	0},
		{0, 24, D3DDECLTYPE_FLOAT3,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT,	0},
		{0, 36, D3DDECLTYPE_FLOAT2,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
		D3DDECL_END()
	};

	D3DVERTEXELEMENT9 decl2[] =
	{
		{ 0,   0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_POSITION     , 0}, 
		{ 0,  12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDWEIGHT  , 0}, 
		{ 0,  20, D3DDECLTYPE_SHORT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_BLENDINDICES , 0}, 
		{ 0,  24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_NORMAL       , 0}, 
		{ 0,  36, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT		, 0},
		{ 0,  48, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT,  D3DDECLUSAGE_TEXCOORD     , 0}, 
		
		D3DDECL_END()
	};
#endif //__YENV_WITHOUT_BUMP	
	
	if( !m_pNormalDecl )
	{
		if( nType == GMT_NORMAL )
		{
			if( FAILED( hr = m_pd3dDevice->CreateVertexDeclaration(
				decl1, &m_pNormalDecl )))
				return NULL;
		}
		else
		if( nType == GMT_SKIN )
		{
			if( FAILED( hr = m_pd3dDevice->CreateVertexDeclaration(
				decl2, &m_pNormalDecl )))
				return NULL;
		}
	}

#ifndef __YENV_WITHOUT_BUMP
	{
		LoadTextureFromRes( m_pd3dDevice, MakePath( DIR_MODELTEX, strFileName ), pTexture );
	}
#endif //__YENV_WITHOUT_BUMP	

#ifdef __YENV_WITHOUT_BUMP
	if( pTexture == NULL )
		return NULL;
#endif //__YENV_WITHOUT_BUMP

	return *pTexture;
}

#endif //__YENV

#endif // __WORLDSERVER


