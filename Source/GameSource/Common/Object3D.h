#ifndef	__OBJECT3D_H__
#define	__OBJECT3D_H__

#include <d3dx9.h>
#include "Material.h"
#include "Bone.h"

#define D3DFVF_SKINVERTEX_BUMP (D3DFVF_XYZB3 | D3DFVF_LASTBETA_UBYTE4 | D3DFVF_NORMAL | D3DFVF_NORMAL | D3DFVF_TEX1)
#define D3DFVF_SKINVERTEX (D3DFVF_XYZB3 | D3DFVF_LASTBETA_UBYTE4 | D3DFVF_NORMAL | D3DFVF_TEX1)
#define D3DFVF_NORMALVERTEX_BUMP (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_NORMAL | D3DFVF_TEX1)
#define D3DFVF_NORMALVERTEX (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1)
#define D3DFVF_SHADOWMASKVERTEX (D3DFVF_XYZRHW | D3DFVF_DIFFUSE)
struct SHADOWMASK_VERTEX
{
	float x, y, z, rhw;
	DWORD color;
};

// Mesh Type
enum GMTYPE
{
	GMT_ERROR = -1,
	GMT_NORMAL,
	GMT_SKIN,
	GMT_BONE
};

// Vertex Buffer Type
enum VBTYPE
{
	VBT_ERROR = -1,
	VBT_NORMAL,
	VBT_BUMP,
};


struct	INDEX_BUFFER
{
	int		nIdx;				// index into the vertex list
	D3DXVECTOR3		normal;
};

struct SKINVERTEX
{
    D3DXVECTOR3 position;	// The 3D position for the vertex
	FLOAT		w1, w2;		// vertex weight
	DWORD		matIdx;
    D3DXVECTOR3 normal;		// The surface normal for the vertex
    FLOAT       tu, tv;		// The texture coordinates
};

#ifdef __YENV
struct SKINVERTEX_BUMP
{
    D3DXVECTOR3 position;	// The 3D position for the vertex
	FLOAT		w1, w2;		// vertex weight
	DWORD		matIdx;
    D3DXVECTOR3 normal;		// The surface normal for the vertex
	D3DXVECTOR3 tangent;	
	FLOAT       tu, tv;		// The texture coordinates
};
#endif //__YENV

struct NORMALVERTEX
{
    D3DXVECTOR3 position;	// The 3D position for the vertex
    D3DXVECTOR3 normal;		// The surface normal for the vertex
    FLOAT       tu, tv;		// The texture coordinates
};

#ifdef __YENV
struct NORMALVERTEX_BUMP
{
    D3DXVECTOR3 position;	// The 3D position for the vertex
    D3DXVECTOR3 normal;		// The surface normal for the vertex
	D3DXVECTOR3 tangent;	
	FLOAT       tu, tv;		// The texture coordinates
};
#endif //__YENV

struct	MATERIAL_BLOCK
{
	int		m_nStartVertex;			// start index in the vertex buffer
	int		m_nPrimitiveCount;		// primitive (triangle) count
	int		m_nTextureID;			// texture number
//	int		m_n2Side;				// 2 side render block
//	int		m_nReflect;
//	int		m_nOpacity;
	DWORD	m_dwEffect;
	int		m_nAmount;		// opacity
	int		m_nMaxUseBone;
	int		m_UseBone[MAX_VS_BONE];
};

struct GMOBJECT;
//
// mesh-type data structure holding vertex and face information
// Geometry Object
//
struct GMOBJECT		// base object
{
	GMTYPE	m_Type;					// GMOBJECT Type
	int			m_nVertexSize;		// sizeof(FVF)
	DWORD		m_dwFVF;			// FVF format
	int			m_nMaxUseBone;		
	int			m_UseBone[ MAX_VS_BONE ];
	int			m_nID;
	int			m_bOpacity;
	int			m_bBump;
	int			m_bRigid;
	int			m_bLight;
	int			m_nMaxVertexList;			// read
	int			m_nMaxFaceList;				// read
	int			m_nMaxMtrlBlk;				// read
	int			m_nMaxMaterial;				// read
	GMTYPE		m_ParentType;				// parent type
	int			m_nParentIdx;				// read		// for skin it is the bone index, for normal it is the GMOBJECT index
	GMOBJECT*	m_pParent;					// link meshes whose parent is a biped do not use this.
	D3DXMATRIX		m_mLocalTM;			// read
	D3DXMATRIX		m_mInverseTM;			// read pre-transformed inverse TM 

	D3DXVECTOR3		*m_pVertexList;			// read local coordinates for each joint go here
//	INDEX_BUFFER	*m_pIndexBuffer;		// read 
	int				*m_pPhysiqueVertex;		// read physique, the bone ID referenced by each vertex's physique
	MATERIAL_BLOCK	*m_pMtrlBlk;			// read
	LPDIRECT3DTEXTURE9	*m_pMtrlBlkTexture;		// texture pointer in the material block

#ifdef __YENV
	VBTYPE		m_VBType;
	LPDIRECT3DTEXTURE9	*m_pNormalTexture;		// normal map (for bump)
	LPDIRECT3DTEXTURE9	*m_pNoSpecTexture;		// no-specular map (for bump)
#endif //__YENV
	
	TM_ANIMATION	*m_pFrame;				// if there is an animation, there are as many as the frame count

	D3DXVECTOR3		m_vBBMin, m_vBBMax;			// read bound box min, max
//	D3DXVECTOR3		m_vBBVList[8];				// read bound box vlist

	int				m_bMaterial;				// did the MES file have materials? Backed up for saving
	MATERIAL		m_MaterialAry[16];			// Material info stored in the MES. Used when saving or when materials need to be set again

	// always cast when using the void* VB.
//	NORMALVERTEX	*m_ptempVB;
	void			*m_pVB;			// vertex buffer for Indexed - differs from the vertex list in that vertices with the same coordinates but different TU,TV are extracted separately. It does not have matIdx.

	WORD			*m_pIB;			// index buffer, copy of m_pIIndexBuffer.
	WORD			*m_pIIB;		// index of which m_pVertexList each m_pVB corresponds to, m_nMaxIVB, used for skinning. Needed because the vertex buffer and vertex list sizes differ.
	int				m_nMaxVB;
	int				m_nMaxIB;

	// for skin-type objects VB is NULL. An externally specified VB must be used separately.
	LPDIRECT3DVERTEXBUFFER9		m_pd3d_VB;		// VB for Indexed
	LPDIRECT3DINDEXBUFFER9		m_pd3d_IB;		// IB for Indexed

	// temporary - written temporarily.
//	SKINVERTEX		*_pVB;					// used only for skinning objects. Same content as d3d_VB. May disappear in the future...
	

};

//
// 3D object
// humans, monsters, trees, Ferris wheels, etc.....
// Object3D is composed of GMOBJECTs. Within the class they are called Object for convenience.
// it is an o3d file.
// smallest unit of 3D object data.
// 
//
/*
Various types
* skin,skin,skin,normal,normal,normal
. skins are affected by only one set of bones.
. normals each have their own matrix for the final update.

skin
. affected only by bones.

normal,normal,normal,normal,normal
. each has its own matrix.

*/

#define		MAX_GROUP		3

#define		LOD_HIGH	0
#define		LOD_MEDIUM	1
#define		LOD_LOW		2

struct LOD_GROUP
{
	int			m_nMaxObject;
	GMOBJECT*	m_pObject;		// sizeof(GMOBJECT) * m_nMaxObject
	// temporary buffer to hold the matrices updated after hierarchical animation, created for m_nMaxObject. 
	// if the object has only skins, this is not created.
	D3DXMATRIX	*_mUpdate;
};

class CObject3D
{
private:
	LOD_GROUP		*m_pGroup;		// currently selected LOD group
	LOD_GROUP		m_Group[ MAX_GROUP ];		// LOD group
	D3DXMATRIX	*m_pmExternBone;	// bone pointer specified externally.
	D3DXMATRIX	*m_pmExternBoneInv;	// bone Inv pointer specified externally.
	
	int			m_nMaxBone;			// number of bones used by this object. Also verify it matches this count when a skeleton is specified externally.
	D3DXMATRIX	*m_pBaseBone;		// default skeleton set contained in the o3d. Holds an already calculated matWorld list. If no skeleton is used this is NULL.
	D3DXMATRIX	*m_pBaseBoneInv;	// Inverse of BaseBone. This is not destroyed.
	CMotion		*m_pMotion;			// allocated if the o3d contains bone animation.
	
	int		m_nMaxEvent;

	int		m_nTextureEx;			// which texture set to render with.
	MOTION_ATTR		*m_pAttr;			// allocated for the frame count. Attributes of each frame.
	
public:
	D3DXVECTOR3	m_vEvent[MAX_MDL_EVENT];
	LPDIRECT3DDEVICE9		m_pd3dDevice;
	int		m_bSendVS;
	int		m_bLOD;						// is there LOD data?
	int		m_nID;						// unique ID of the object
	int		m_nHavePhysique;			// does it have a physique object.
	char	m_szFileName[64];			// object file name
	GMOBJECT	m_CollObject;	// collision mesh
	
	// sword glow points cannot be indices; actual vertex positions must be recorded.
	D3DXVECTOR3		m_vBBMin, m_vBBMax;			// read bound box min, max
	D3DXVECTOR3		m_vForce1, m_vForce2;		// sword glow start point, end point

	D3DXVECTOR3		m_vForce3, m_vForce4;			// additional point start, end		//sun: 9th refine related (additional sword glow feature)

	float	m_fScrlU, m_fScrlV;
	int		m_nMaxFace;					// total polygon count of the objects
	int		m_nNoTexture;				// do not use textures.
	int		m_nNoEffect;				// do not touch the state settings.
	
	// used if there is its own keyframe animation.
//	double		m_dKPS;
	float		m_fPerSlerp;
	int			m_nMaxFrame;
//	D3DXVECTOR3		m_vBBVList[8];				// read bound box vlist

	int		m_nUseCnt;		// how many times it has been shared and used.	

	FLOAT	m_fAmbient[3];

#ifdef __BS_EFFECT_LUA
	DWORD m_dwEffect_EX;	// Render effect extension

	struct MTE_DATA	// Multi Texturing Effect
	{
		MTE_DATA() { _pTex[ 0 ] = NULL; _pTex[ 1 ] = NULL; _kUV[0] = D3DXVECTOR3( 0.f, 0.f, 0.f ); _kUV[1] = D3DXVECTOR3( 0.f, 0.f, 0.f ); }
		LPDIRECT3DTEXTURE9 _pTex[2];
		D3DXVECTOR3 _kUV[2];
	};
	MTE_DATA* m_pMteData;
#endif //__BS_EFFECT_LUA
	
private:
	void	Init( void );
	void	Destroy( void );

	int		LoadGMObject( CResFile *file, GMOBJECT *pObject );
	int		LoadTMAni	( CResFile *file, GMOBJECT *pObject );
	int		SaveGMObject( FILE *fp, GMOBJECT *pObject );
	int		SaveTMAni	( FILE *fp, GMOBJECT *pObject );

public:

#ifdef __YENV
	LPDIRECT3DVERTEXDECLARATION9 m_pNormalDecl;
	HRESULT						ExtractBuffers( int nType, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, GMOBJECT *pObject );
	LPDIRECT3DTEXTURE9			CreateNormalMap( int nType, LPDIRECT3DDEVICE9 m_pd3dDevice, LPDIRECT3DTEXTURE9* pTexture, LPCTSTR strFileName, LPCTSTR szPath = NULL );
#endif //__YENV
	
	CObject3D();
	~CObject3D();

	const int	GetMaxEvent( )		{ return m_nMaxEvent; }
	GMOBJECT*	GetGMOBJECT( int nIdx = 0 ) { return &m_pGroup->m_pObject[ nIdx ]; }
	int		GetMaxObject( void ) { return m_pGroup->m_nMaxObject; }
	int		GetMaxFrame( void ) { return m_nMaxFrame; }
	int		GetMaxBone( void )	{ return m_nMaxBone; }
	D3DXMATRIX *GetBaseBone( void ) { return m_pBaseBone; }
	void	SetExternBone( D3DXMATRIX *pmBone, D3DXMATRIX *pmBoneInv ) { if(m_pBaseBone == NULL) { m_pmExternBone = pmBone; m_pmExternBoneInv = pmBoneInv; } }	// only skins have already allocated m_pBaseBone.
//	int		Find( int nID );
	void	SetTexture( LPCTSTR szTexture );		// manually specify the texture.
	void	SetTexture( LPDIRECT3DTEXTURE9 pTexture );
	void	SetTextureEx( GMOBJECT *pObj, int nNumEx );
	void	SetTextureEx( int nNumEx )
	{
		for( int i = 0; i < m_pGroup->m_nMaxObject; i ++ )
			SetTextureEx( &(m_pGroup->m_pObject[i]), nNumEx );		
	}
	void	LoadTextureEx( int nNumEx, GMOBJECT *pObj, MATERIAL *pmMaterial[16] );
	void	ChangeTexture( LPCTSTR szSrc, LPCTSTR szDest );
	void	SetBone( D3DXMATRIX *pmBone ) { m_pmExternBone = pmBone; }
	int		GetMaxVertex( void );
	int		GetMaxFace( void );
	int		GetMaxMtrlBlk( void );
	BOOL	IsHaveCollObj( void ) { return (m_CollObject.m_Type != GMT_ERROR)? TRUE : FALSE; }
	BOOL	IsUseExternBone( void ) { if( m_nHavePhysique && m_pBaseBone == NULL ) return TRUE; else return FALSE; }	// it is a skin object without its own bones. This is a skin that uses external bones
	void	SetLOD( int nLevel ) 
	{ 
		if( nLevel < 0 || nLevel >= MAX_GROUP )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "lv=%d, %s" ), nLevel, m_szFileName );
			nLevel = 0;
		}
		if( m_bLOD == 0 ) nLevel = 0;	// if there is no LOD data, always High level only..
		m_pGroup = &m_Group[nLevel]; 
	}	// 0:high,  1:medium,   2:low
	MOTION_ATTR *GetMotionAttr( int nNumFrm ) { return m_pAttr + nNumFrm; }	
	DWORD	GetAttr( int nNumFrm ) 
	{ 
		if( m_pAttr == NULL )	return 0;
		return m_pAttr[ nNumFrm ].m_dwAttr; 
	}
	DWORD	IsAttrHit( float fNumFrm ) 
	{ 
		if( m_pAttr == NULL )	return 0;
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_HIT )
			if( pAttr->m_fFrame == fNumFrm )		// the attribute is at 8.0, but this is needed to compare accurately when fNumFrm==8.5 comes in.
				return pAttr->m_dwAttr;
			return 0;
	}
	MOTION_ATTR *IsAttrSound( float fNumFrm )
	{ 
		if( m_pAttr == NULL )	return 0;
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_SOUND )
			if( pAttr->m_fFrame == fNumFrm )
				return pAttr;
			return NULL;
	}
	DWORD	IsAttrQuake( float fNumFrm ) 
	{ 
		if( m_pAttr == NULL )	return 0;
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_QUAKE )
			if( pAttr->m_fFrame == fNumFrm )		// the attribute is at 8.0, but this is needed to compare accurately when fNumFrm==8.5 comes in.
				return pAttr->m_dwAttr;
			return 0;
	}
	
	
	HRESULT	CreateDeviceBuffer( GMOBJECT *pObject, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, D3DPOOL pool = D3DPOOL_MANAGED );
	HRESULT SendVertexBuffer( GMOBJECT *pObj, LPDIRECT3DVERTEXBUFFER9 pd3d_VB );
	HRESULT SendIndexBuffer( GMOBJECT *pObj );
	int		LoadObject( LPCTSTR szFileName );
static 	BOOL IsAnimateFile( LPCTSTR szFileName );		// does szFileName have an animation?
	int		SaveObject( LPCTSTR szFileName );
	void	ClearNormal( void );

	// collision/intersection routines.
	int		SlideVectorXZ( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, BOOL bCollObj/* = TRUE*/, int nSlideCnt );
	int		SlideVectorXZ2( D3DXVECTOR3 *pOut, D3DXVECTOR3 *pIntersect, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, BOOL bCollObj = TRUE);
	int		SlideVectorUnder( D3DXVECTOR3 *pOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, D3DXVECTOR3 *pIntersect );
	void	FindTouchTriLine( D3DXVECTOR3 **pTriOut, const D3DXVECTOR3 &vPos, const D3DXVECTOR3 &vEnd , const D3DXMATRIX &mWorld, FLOAT *pDist, BOOL bCollObj = TRUE );
	D3DXVECTOR3 *IntersectRayTri( const D3DXVECTOR3 &vRayOrig, const D3DXVECTOR3 &vRayDir, const D3DXMATRIX &mWorld, D3DXVECTOR3* pvIntersect, FLOAT* pfDist, BOOL bColl = FALSE );
//sun: 13, housing system
	BOOL	SimpleTriIntersect(D3DXMATRIX mWorld, GMOBJECT* TargetObj, D3DXMATRIX mTargetWorld);
	void	ComputeInterval(float fVV0,float fVV1,float fVV2,float fD0,float fD1,float fD2,float fD0D1,float fD0D2,float &fA,float &fB,float &fC,float &fX0,float &fX1);

	void	Skining( GMOBJECT *pObj, const D3DXMATRIX *mBones );
	HRESULT	SetVertexBuffer( GMOBJECT *pObj );
	void	Animate( FLOAT fFrameCurrent, int nNextFrame );
#ifndef __WORLDSERVER
	void    SetState( MATERIAL_BLOCK* pBlock, int nEffect, DWORD dwBlendFactor );
	void    ResetState( MATERIAL_BLOCK* pBlock, int nEffect, DWORD dwBlendFactor );
	void	SetShader( const D3DXMATRIX *mWorld );
	void	Render( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, FLOAT fFrameCurrent, int nNextFrame, const D3DXMATRIX *mWorld, int nEffect = 0, DWORD dwBlendFactor = 0xff000000 );
	void	RenderSkin( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 pd3d_VB, GMOBJECT *pObj, const D3DXMATRIX *mWorld, int nEffect, DWORD dwBlendFactor = 0xff000000 );
	void	RenderNormal( LPDIRECT3DDEVICE9 pd3dDevice, GMOBJECT *pObj, const D3DXMATRIX *mWorld, int nEffect, int nBlendFactor = 255 );
	
	void	RenderBB( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld );
#endif

	BOOL	TriIntersect_BBOX( D3DXMATRIX mWorld, CObj* pTargetObj, D3DXMATRIX mTargetWorld);		//gmpbigsun(20101021 )
	
	HRESULT InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice ) { m_pd3dDevice = pd3dDevice;  return S_OK; }
	HRESULT RestoreDeviceObjects( LPDIRECT3DVERTEXBUFFER9 *ppd3d_VB, D3DPOOL pool = D3DPOOL_MANAGED );
	HRESULT InvalidateDeviceObjects();
	HRESULT DeleteDeviceObjects();
};

#define		MAX_OBJECT3D			2048
#define		MAX_OBJECT3D_CACHE		32

class	CObject3DMng
{
private:
	std::map<std::string, CObject3D*>	m_mapObject3D;

	void	Init( void );

public:
	void	Destroy( void );
	HRESULT DeleteDeviceObjects();
	HRESULT InvalidateDeviceObjects();
		
	CObject3DMng();
	~CObject3DMng();

	int			DeleteObject3D( CObject3D *pObject3D );
	CObject3D	*LoadObject3D( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName );
	void	Process( void );

	//HRESULT InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice ) { m_pd3dDevice = pd3dDevice; }

};

extern CObject3DMng		g_Object3DMng;
extern D3DXMATRIX	g_mReflect;

HRESULT		CreateShadowVS( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName );
HRESULT		CreateSkinningVS( LPDIRECT3DDEVICE9 pd3dDevice, LPCTSTR szFileName );
void		DeleteVertexShader( LPDIRECT3DDEVICE9 pd3dDevice );


HRESULT		CreateShadowMask( LPDIRECT3DDEVICE9 pd3dDevice, int nWidth, int nHeight );
void	RenderShadowMask( LPDIRECT3DDEVICE9 pd3dDevice );
void	DeleteShadowMask( void );

void	SetTransformViewProj( const D3DXMATRIX &mViewProj );

D3DXVECTOR3 *GetLastPickTri( void );		// start pointer of the triangle vertices picked last.



#endif // OBJECT3D
