#ifndef		__MODELOBJECT_H__
#define		__MODELOBJECT_H__

#include "Object3D.h"
#include "Bone.h"
#include "xuzhu.h"
#include "xUtil3D.h"
#include "ModelGlobal.h"
#ifdef __ATTACH_MODEL
#include <boost/shared_ptr.hpp>
#endif //__ATTACH_MODEL

#define		MAX_SF_SLERP		3		// How many steps to interpolate between keys
#define		MAX_SF_SWDFORCE		512
#define		MAX_SF_SPLINE		4096

struct FVF_SWDFORCE
{
    D3DXVECTOR3 position;	// The 3D position for the vertex
    DWORD		color;		// The vertex color
};
#define	D3DFVF_SWDFORCE			(D3DFVF_XYZ | D3DFVF_DIFFUSE)

class CSwordForce
{
public:
	int		m_nMaxVertex;
	int		m_nMaxSpline;
	int		m_nMaxDraw;			// The list to draw among the spline lists
	DWORD	m_dwColor;			// Sword-trail color.
	FVF_SWDFORCE	m_aList[ MAX_SF_SWDFORCE ];
	FVF_SWDFORCE	m_aList2[ MAX_SF_SWDFORCE ];
	FVF_SWDFORCE	m_aSpline[ MAX_SF_SPLINE ];

	CSwordForce() { Init(); }
	~CSwordForce() { Destroy(); }

	void	Init( void )
	{
		m_nMaxVertex = 0;
		m_nMaxSpline = 0;
		m_nMaxDraw = 0;
		m_dwColor = D3DCOLOR_ARGB( 255, 120, 120, 230 );
		memset( m_aList, 0, sizeof(m_aList) );
		memset( m_aSpline, 0, sizeof(m_aSpline) );
	}
	void	Destroy( void )
	{
		Init();
	}

	void	Clear( void )
	{
		m_nMaxVertex = 0;
		m_nMaxSpline = 0;
		m_nMaxDraw = 0;
	}
	BOOL	IsEmpty( void ) { (m_nMaxSpline == 0) ? TRUE : FALSE; }

	void	Add( D3DXVECTOR3 v1, D3DXVECTOR3 v2 );
	void	Process( void );
	void	Draw( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld );
	void	MakeSpline( void );

};

//
// The o3ds that make up the object.  Let's call them Elements.
//
struct O3D_ELEMENT
{
	int				m_nParentIdx;
	CObject3D		*m_pObject3D;
	D3DXMATRIX		m_mLocalTM;				// LocalTM from m_pParent. Kept separately because the parent can be changed arbitrarily.
	D3DXMATRIX		m_mLocalRH;				// Local matrix of the weapon held in the right hand
	D3DXMATRIX		m_mLocalLH;				// Local matrix of the weapon held in the left hand
	D3DXMATRIX		m_mLocalShield;			// Local for the shield position "
	D3DXMATRIX		m_mLocalKnuckle;		// Local for the knuckle position "

	// m_ppd3d_VB, which CModelObject has on its own, is
	// an independent vertex buffer space for handling skinning objects.
	// When a CObject3D is loaded, if it has physique info,
	// no vertex buffer is created in m_ppd3d_VB inside CObject3D.
	// Instead, a vertex buffer is created in m_ppd3d_VB of CModelObject, the higher dynamic level, and its data is updated there every frame.
	// The memory buffer holding vertex info is always kept only in CObject3D (read only)
	// Depending on whether it is a static object or a dynamic object, the vertex buffer is kept in CObject3D or in CModelObject.
	// 
	LPDIRECT3DVERTEXBUFFER9		*m_ppd3d_VB;	// Buffer pool - when deleting, only this needs to be freed.
	LPDIRECT3DVERTEXBUFFER9		*m_ppd3d_VB1;	// Independent vertex buffers for skin objects, created m_pObject3D->m_nMaxObject of them. - must not be deleted directly.
	LPDIRECT3DVERTEXBUFFER9		*m_ppd3d_VB2;	// LOD2
	LPDIRECT3DVERTEXBUFFER9		*m_ppd3d_VB3;	// LOD3
	LPDIRECT3DVERTEXBUFFER9		*m_ppd3d_VBSel;	// Currently selected buffer
	LPDIRECT3DTEXTURE9			m_pTextureEx;	// Additional texture. (Used when layering clothes with multi-texture.) Goes into texture stage 1.
	MATERIAL					m_Mtrl;			// When using a texture other than the one included in the mes.  If there is no value here, use the default.
	int							m_nEffect;		// Externally specified effect settings for each part.
	int							m_nPartsIdx;
};

#define		MAX_ELEMENT		21

#ifdef __ATTACH_MODEL
class CModelObject;
typedef	boost::shared_ptr<CModelObject>	SpModelObject;
typedef	std::map<int, SpModelObject> MapSpModelObject;
#endif //__ATTACH_MODEL

// Animation entity. The smallest unit of an in-game object.
// Since the motion is included here, whether biped or normal, if you animate it
// be sure to create and use it with this.
// Has its own world coordinates.
class CModelObject : public CModel
{
public:
	BOOL				m_bMotionBlending;				// Motion blending flag
	float				m_fBlendWeight;					// Weight of the motion transition; it ends when it goes from 0.0 to 1.0.
	D3DXMATRIX			*m_pBaseBoneInv;				// InverseTM - do not destroy
	BOOL				m_bCollObj;						// Does it contain a collision mesh?
	LPDIRECT3DTEXTURE9	m_pCloakTexture;				// Externally specified cloak texture
	O3D_ELEMENT			m_Element[ MAX_ELEMENT ];		// The o3ds that make up the object.  Let's call them Elements.
	int					m_nEffectCount;					//sun: refine effect enhanced version
	
public:
	// Bone / animation
	// Motion should properly be inside Element, but to simplify the problem
	// it was pulled out into CModelObject.  A 1-skeleton n-mesh structure is easier to understand.
	CBones				*m_pBone;						// Skeleton class - must not be destroyed directly.
	CMotion				*m_pMotionOld;					// Previous motion
	CMotion				*m_pMotion;						// Currently loaded motion pointer - must not be destroyed directly.
	CSwordForce			*m_pForce;						// Sword trail
	CSwordForce			*m_pForce2;						// Sword trail - left hand
	int					m_nFrameOld;					// Frame number of the previous motion
	D3DXMATRIX			*m_mUpdateBone;					// Matrices transformed after the skeleton's animation calculation - created as many as the bone count - objects without a skeleton do not use this.
	CPartsEffect		*m_pPartsEffect;				// Effect attached to parts.
	CPartsEffect		*m_pPartsEffect2;				// Effect attached to the left-hand weapon.
	
//sun: refine effect enhanced version
	CPartsEffect		*m_pPartsEffect1_Detail;				// Effect attached to parts.
	CPartsEffect		*m_pPartsEffect2_Detail;				// Effect attached to the left-hand weapon.

#ifdef __CLIENT
	//_SUN_ENCHANT_EFFECT17
	enum { 
		PEF_NORMAL_L = 0, 
		PEF_ATTR_L = 1, 
		PEF_NORMAL_R = 2, 
		PEF_ATTR_R = 3, 
		PEF_MAX = 4 
		};

	CPartsWeaponEffect*		m_pPartsEffectNew[PEF_MAX];			//0 normal, 1 element

#ifdef _DEBUG
	CPartsWeaponEffect*		m_pPartsEffectNew_Debug[2];
#endif 

#endif //__CLIENT

	D3DXVECTOR3			m_vForce1, m_vForce2;
	D3DXVECTOR3			m_vForce3, m_vForce4;		// 9th refine related (additional sword-trail feature)

#ifdef __ATTACH_MODEL
private:
	MapSpModelObject	m_mapAttachModel;
#endif //__ATTACH_MODEL

private:
	void				Init( int nParts );
	void				Init( void );
	void				Destroy( void );
	BOOL				Destroy( int nParts );

public:
	CModelObject();
	virtual ~CModelObject();

	void				CreateForce( int nParts );		// Create sword-trail class
	int					GetRHandIdx( void ) { return m_pBone->m_nRHandIdx; }
	int					GetLHandIdx( void ) { return m_pBone->m_nLHandIdx; }
	int					GetRArmIdx( void ) { return m_pBone->m_nRArmIdx; }
	int					GetLArmIdx( void ) { return m_pBone->m_nLArmIdx; }

#ifdef __ATTACH_MODEL
	void				SetAttachModel(int nEventIndex, CModelObject* pModelObject);
	void				SetDetachModel(int nEventIndex);
	void				RenderAttachModel(LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld);
	int					RenderAttachModelElem(LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld);
	void				FrameMoveAttachModel( D3DXVECTOR3 *pvSndPos = NULL, float fSpeed = 1.0f );

	void				InitAttachModelDeviceObjects(LPDIRECT3DDEVICE9 pd3dDevice);
	void				RestoreAttachModelDeviceObjects();
	void				InvalidateAttachModelDeviceObjects();
	void				DeleteAttachModelDeviceObjects();
#endif //__ATTACH_MODEL
	CString				GetMotionFileName( const CString& rstrMotion ) const;

	O3D_ELEMENT	*GetParts( int nParts ) 
	{ 
		for( int i=0; i<MAX_ELEMENT; i++ )
		{
			if( m_Element[i].m_nPartsIdx == nParts )
				return &(m_Element[i]);
		}
		return NULL; 
	}

	int	GetPartsIdx( int nParts ) 
	{ 
		for( int i=0; i<MAX_ELEMENT; i++ )
		{
			if( m_Element[i].m_nPartsIdx == nParts )
				return i;
		}
		return -1; 
	}
	
	CObject3D	*GetObject3D( void ) { return m_Element[0].m_pObject3D; }		// This is used for single meshes only.

	CObject3D	*GetObject3D( int nNum ) 
	{ 
		for( int i=0; i<MAX_ELEMENT; i++ )
		{
			if( m_Element[i].m_nPartsIdx == nNum )
				return m_Element[i].m_pObject3D;
		}
		return NULL; 
	}		
	void	SetExtTexture( LPDIRECT3DTEXTURE9 pTexture ) { m_pCloakTexture = pTexture; }
	void	GetForcePos( D3DXVECTOR3 *vOut, int nIdx, int nParts, const D3DXMATRIX &mWorld );
	void	GetForcePos( D3DXVECTOR3 *vOut, int nIdx, int nParts, const D3DXMATRIX &mWorld, float fScale);
	void	GetHandPos( D3DXVECTOR3 *vOut, int nParts, const D3DXMATRIX &mWorld );
		
	int		MovePart( int nDstPart, int nSrcPart );
	void	SetMotionBlending( BOOL bFlag = TRUE );
	void	TakeOffParts( int nParts );		// Used when unequipping.
	void	SetGroup( int nNum ) 
	{
		if( nNum < 0 || nNum >= MAX_GROUP )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "SetGroup : lv=%d" ), nNum );
			nNum = 0;
		}

		for( int i = 0; i < MAX_ELEMENT; i ++ )
		{
			if( m_Element[i].m_pObject3D )	
			{
				if( m_Element[i].m_pObject3D->m_bLOD == 0 )		
					m_Element[i].m_pObject3D->SetLOD( 0 );		// If there is no LOD data, always use High level only..
				else
				{
					m_Element[i].m_pObject3D->SetLOD( nNum );
					switch( nNum )
					{
					case 0:		m_Element[i].m_ppd3d_VBSel = m_Element[i].m_ppd3d_VB1;	break;		// Switch the buffer pointer every time an lod is selected.
					case 1:		m_Element[i].m_ppd3d_VBSel = m_Element[i].m_ppd3d_VB2;	break;
					case 2:		m_Element[i].m_ppd3d_VBSel = m_Element[i].m_ppd3d_VB3;	break;
					}
				}
				
			}
		}
	}		// Set LOD Group
	// Used to specify each part's rendering effect from outside.	Combine the XE_??? series.
	O3D_ELEMENT*	SetEffect( int nParts, int nEffect ) 
	{ 
		if( GetParts(nParts) )
		{
			GetParts(nParts)->m_nEffect |= nEffect; 

			//gmpbigsun( 20120105 ) : Design request
			if( PARTS_HEAD == nParts )
			{
				O3D_ELEMENT* pParts = GetParts( PARTS_MASK );
				if( pParts )
					pParts->m_nEffect |= nEffect;
			}
			return GetParts(nParts);
		}
		return NULL;
	} 
	O3D_ELEMENT*	SetEffectOff( int nParts, int nEffect ) 
	{ 
		if( GetParts(nParts) )
		{
			GetParts(nParts)->m_nEffect &= (~nEffect); 

			//gmpbigsun( 20120105 ) : Design request
			if( PARTS_HEAD == nParts )
			{
				O3D_ELEMENT* pParts = GetParts( PARTS_MASK );
				if( pParts )
					pParts->m_nEffect &= (~nEffect);
			}
			return GetParts(nParts);
		}
		return NULL;
	} 
	void	SetTextureEx( int nNumEx )		// Which texture set to use
	{
		
		m_Element[0].m_pObject3D->SetTextureEx( nNumEx );		// Assume monsters use only [0].
	}

	
	BOOL	IsLoadAttr( void ) { if(m_pMotion) return TRUE; else return FALSE; }
	MOTION_ATTR *GetMotionAttr( int nNumFrm ) { return m_pMotion->GetMotionAttr(nNumFrm); }	
	DWORD	IsAttrHit( void ) 
	{ 
		if( m_pMotion )
			return m_pMotion->IsAttrHit( m_fFrameOld, m_fFrameCurrent ); 
		else
			return GetObject3D()->IsAttrHit( m_fFrameCurrent );
	}	// Does the current frame have a hit attribute?
	DWORD	IsAttrHit( float fNumFrm ) { 
		if( m_pMotion )
			return m_pMotion->IsAttrHit( m_fFrameOld, fNumFrm ); // Does frame nNumFrm have a hit attribute?
		else 
			return GetObject3D()->IsAttrHit( fNumFrm );
	}
	MOTION_ATTR *IsAttrSound( void ) 
	{ 
		if( m_pMotion != NULL )
		{
			return m_pMotion->IsAttrSound( m_fFrameOld, m_fFrameCurrent ); 
		}

		FLERROR_LOG( PROGRAM_NAME, _T( "pMotion==NULL %d %d" ), m_fFrameOld, m_fFrameCurrent );
		return NULL;
	}	// Does the current frame have a sound attribute?
	MOTION_ATTR *IsAttrSound( float fNumFrm ) 
	{ 
		if( m_pMotion)	//gmpbigsun: If m_pMotion is NULL, we have a problem ..
			return m_pMotion->IsAttrSound( m_fFrameOld, fNumFrm ); 	// Does frame nNumFrm have a sound attribute?
		return NULL;
	}
	DWORD	IsAttrQuake( float fNumFrm )			{ if( m_pMotion ) { return m_pMotion->IsAttrQuake( m_fFrameOld, fNumFrm ); } return 0; }
	DWORD	IsAttrQuake( void )						{ if( m_pMotion) { return m_pMotion->IsAttrQuake( m_fFrameOld, m_fFrameCurrent ); } return 0; }
	void	SetAttr( float fNumFrm, DWORD dwAttr )	{ if( m_pMotion ) { m_pMotion->SetAttr( fNumFrm, dwAttr ); } }
	void	UpdateMatrixBone( void )
	{
		if( m_pMotion )		// Update the matrix for the motion of the current frame.
			m_pMotion->AnimateBone( m_mUpdateBone, m_pMotionOld, m_fFrameCurrent, GetNextFrame(), m_nFrameOld, m_bMotionBlending, m_fBlendWeight );	
	}
	void	GetEventPos( D3DXVECTOR3 *pOut, int nIdx = 0 )		// Event coordinates calculated based on the updated bone.
	{ 
		if( m_pBone == NULL )	return;
		if( m_mUpdateBone == NULL )	return;
		D3DXVec3TransformCoord( pOut, &m_pBone->m_vEvent[nIdx], &m_mUpdateBone[ m_pBone->m_nEventParentIdx[nIdx] ] );
		// The resulting pOut is local, so it must be multiplied with the final m_mWorld.
		// vFinal = pOut * m_mWorld;
	}
	D3DXMATRIX *GetMatrixBone( int nBoneIdx )
	{
		if( m_pBone == NULL )	return NULL;
		if( m_mUpdateBone == NULL )	return NULL;
		return &m_mUpdateBone[ nBoneIdx ];
	}
	BOOL	IsEmptyElement( void )
	{
		for( int i = 0; i < MAX_ELEMENT; i ++ )
			if( m_Element[i].m_pObject3D )	return FALSE;
		return TRUE;
	}
	D3DXVECTOR3 *GetPath( void ) { return ( m_pMotion ) ? m_pMotion->m_pPath : NULL; }

	int		IsHaveCollObj( void ) { return m_bCollObj; }
	HRESULT	CreateDeviceBuffer( O3D_ELEMENT *pElem );
	int		LoadBone( LPCTSTR szFileName );
	int		LoadMotion( LPCTSTR szFileName );
	int		LoadElement( LPCTSTR szFileName, int nParts = 0 );
	void	SetParent( int nParts, int nBoneIdx );
	void	SetTextureMulti( LPCTSTR szBitmap, int nParts );
	void	ClearTextureEx( int nParts );
	void	ChangeTexture( int nParts, LPCTSTR szSrc, LPCTSTR szDest );
	
//_SUN_ENCHANT_EFFECT17  *BEGIN=======================================================================================================
#ifdef __CLIENT

	// Old interface integration.
	void    CreateParticleAndRender( int nParts, const D3DXMATRIX *pmWorld, int nType, int nLevel, int nLevel2, DWORD ik3_kind, BOOL bBaruna = FALSE );

protected:
	void	CreateParticle_New( int nParts, const D3DXMATRIX *pmWorld, int nAttr, int nLevel, DWORD ik3_kind, int nType = 0 );
	CPartsWeaponEffect*	CreateParticle_Internal( int nParts, int nAttr, int nLevel, DWORD ik3_kind, int nType = 0, TCHAR* filenameSFX = NULL );	
	void	RenderParticle_New( CPartsWeaponEffect* pEffect, int nParts, DWORD ik3_kind, const D3DXMATRIX* pmWorld );
	int		GetParticleIndex( int nParts, int nAttr );
	DWORD	GetSfxIDByAttr( int nAttr, int nLevel, DWORD ik3_kind, int nType = 0 );
	int		GetEffectLevelByOrgLevel( int nAttr, int nLevel );

public:
#ifdef _DEBUG
	//test new enchnat effect
	void    RenderItemEffect_TEST( const D3DXMATRIX* pmWorld );
#endif

#endif	//__CLIENT
//_SUN_ENCHANT_EFFECT17  *END=======================================================================================================

	void	CreateParticle( int nParts, const D3DXMATRIX *pmWorld, int nType, int nLevel, int nLevel2 );
	void	RenderItemElec_Adv( int nParts, const D3DXMATRIX *pmWorld, int nLevel );

#ifndef __WORLDSERVER
	BOOL	Render( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld );
	void	RenderEffect( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX *mWorld, DWORD dwItemKind3 = NULL_ID, int nLevelL = 0, int nLeveR = 0, int nType = 0 );

	int LoadClonedElement( LPCTSTR szFileName );		//gmpbigsun: Create a copy

#endif //__WORLDSERVER

	void	MakeSWDForce( int nParts, DWORD dwItemKind3, BOOL bSlow = FALSE, DWORD dwColor = D3DCOLOR_ARGB(255,120,120,230), float fSpeed = 1.0f );		// Create the sword trail of m_pMotion
	void	FrameMove( D3DXVECTOR3 *pvSndPos = NULL, float fSpeed = 1.0f );

	// collision detect
	BOOL	Intersect( const D3DXVECTOR3 &vRayOrig, const D3DXVECTOR3 &vRayDir, const D3DXMATRIX &mWorld, D3DXVECTOR3* pvIntersect, FLOAT* pfDist, BOOL bColl = FALSE  ) 
	{ 
		if( IntersectRayTri( vRayOrig, vRayDir, mWorld, pvIntersect, pfDist, bColl ) ) 
			return TRUE; 
		else 
			return FALSE; 
	}

	D3DXVECTOR3 *IntersectRayTri( const D3DXVECTOR3 &vRayOrig, const D3DXVECTOR3 &vRayDir, const D3DXMATRIX &mWorld, D3DXVECTOR3* pvIntersect, FLOAT* pfDist, BOOL bColl = FALSE ) 
	{	
		O3D_ELEMENT *pElem = m_Element;
		
		for( int i = 0; i < MAX_ELEMENT; i ++ )
		{
			if( pElem->m_pObject3D )
			{
				if( m_pBone )
					pElem->m_pObject3D->SetExternBone( m_mUpdateBone, m_pBaseBoneInv );	// If there is an external bone, pass it on.

				D3DXVECTOR3 *pTri = pElem->m_pObject3D->IntersectRayTri( vRayOrig, vRayDir, mWorld, pvIntersect, pfDist, bColl );
				if( pTri )
					return pTri;
			}
			pElem ++;
		}
		return NULL;
	}
	BOOL	IsTouchOBB_Line( const D3DXVECTOR3 &vStart, const D3DXVECTOR3 &vEnd, const D3DXMATRIX &mWorld, D3DXVECTOR3* pvIntersect, BOOL bNeedCollObject = TRUE )
	{ 
		CObject3D *pObj = m_Element[0].m_pObject3D;
		if( pObj->m_CollObject.m_Type == GMT_ERROR && bNeedCollObject )	// No check if there is no collision mesh.
			return FALSE;
		
		return ::IsTouchOBB_Line( m_vMin, m_vMax, mWorld, vStart, vEnd, pvIntersect );
	}

	BOOL	TestIntersectionOBB_Line( const Segment3& segment, const CObj* pObj, BOOL bNeedCollObject = TRUE );

	// virtual
	int LoadModel( LPCTSTR szFileName ) { return LoadElement( szFileName, 0 ); }

#ifdef __BS_EFFECT_LUA
	BOOL CModelObject::GetPosBone( D3DXVECTOR3* pOut, const char* bonename );
#endif

	// Device initialization and deletion
	HRESULT InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice );
	HRESULT RestoreDeviceObjects();
	HRESULT InvalidateDeviceObjects();
	HRESULT DeleteDeviceObjects();
};

extern BOOL		g_bUsableVS;			// Can hardware vertex shader (1.1) be used?
extern DWORD	g_dwUsablePS_Level;		// Hardware pixel shader version check; 2 for 2.0 or lower


#endif // MODELOBJECT