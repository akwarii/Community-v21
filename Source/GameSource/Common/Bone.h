#ifndef	__BONE_H__
#define	__BONE_H__

#include <d3dx9.h>
#include "file.h"

#define		MAX_VS_BONE		28		// Maximum number of bone registers usable in the VS.

struct BONE;
struct BONE
{
	BONE() : m_pParent( NULL ), m_nParentIdx( -1 )
	{
		m_szName[ 0 ]	= '\0';		
		::memset( &m_mTM, 0, sizeof( m_mTM ) );
		::memset( &m_mInverseTM, 0, sizeof( m_mInverseTM ) );
		::memset( &m_mLocalTM, 0, sizeof( m_mLocalTM ) );
	}

	BONE		*m_pParent;			// Upper parent node

//\tint\t\t\tm_nID;\t\t\t\t// Number assigned in hierarchy order - it seems unnecessary anyway.
	int			m_nParentIdx;		// Parent index
	char		m_szName[32];		// * Node name as a string
	D3DXMATRIX		m_mTM;		// ase original TM
	D3DXMATRIX		m_mInverseTM;	// * Pre-transformed inverse TM
	D3DXMATRIX		m_mLocalTM;	// * Pre-transformed local TM
};

#define MAX_MDL_EVENT		8	// #event xx

//
// Bone set structure
class CBones
{
public:
	int		m_nID;				// Unique ID of the bone (stored in the file)
	char	m_szName[64];		// File name of the bone - this will be removed later.
	int		m_nMaxBone;			// Bone count
	BONE	*m_pBones;			// Bone list
	int		m_bSendVS;			// Whether the bone count is less than MAX_VS_BONE...

	D3DXMATRIX	m_mLocalRH;		// TM of the right-hand weapon relative to RHand
	D3DXMATRIX	m_mLocalLH;		// TM of the right-hand weapon relative to LHand
	D3DXMATRIX	m_mLocalShield;	// TM of the shield relative to LForeArm
	D3DXMATRIX	m_mLocalKnuckle;	// Knuckle.
	int		m_nRHandIdx;		// Right hand index
	int		m_nLHandIdx;		// Left hand index
	int		m_nRArmIdx;			// Right forearm
	int		m_nLArmIdx;			// Left forearm index.
	D3DXVECTOR3	m_vEvent[MAX_MDL_EVENT];	
//\tBONE\t*m_pEventParent[MAX_MDL_EVENT];\t// Parents of the event coordinates
	int		m_nEventParentIdx[MAX_MDL_EVENT];	// Parent indices of the event coordinates.
	
private:
	void Init( void );
	void Destroy( void );

public:
	CBones();
	~CBones();

//\tBONE\t*FindBone( int nID );\t\t\t\t\t\t\t\t// Find the bone with the nID value
	BONE	*GetBone( int nIdx ) { return &m_pBones[ nIdx ]; }

	int		LoadBone( LPCTSTR szFileName );		// Actually read the bone file
};


// read only bone database
class CBonesMng
{
public:
//sun: 12, // __LEAK_0827
	std::map<std::string, CBones*>	m_mapBones;

//#ifdef __WORLDSERVER
//	CMclCritSec	m_AccessLock;
//#endif	// __WORLDSERVER

	CBonesMng();
	~CBonesMng();

	void	Init( void );
	void	Destroy( void );

	CBones *LoadBone( LPCTSTR szFileName );									// Read the Bone file and load it into memory.

};

extern CBonesMng		g_BonesMng;


//////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////
////////////////
////////////////
////////////////
////////////////
////////////////
////////////////
////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////
#define		MA_HIT			(0x00000001)		// Hit point
#define		MA_SOUND		(0x00000002)		// Sound
#define		MA_QUAKE		(0x00000004)		// Earthquake.
struct TM_ANIMATION
{
	TM_ANIMATION() : m_vPos( D3DXVECTOR3( 0, 0, 0 ) )		{	::memset( &m_qRot, 0, sizeof( m_qRot ) ); 		}
//	D3DXMATRIX			m_mAniTM;
	D3DXQUATERNION		m_qRot;
	D3DXVECTOR3			m_vPos;
};

// A motion is closely tied to a bone.  If the size differs from the bone or the motion did not come from the same bone, it may malfunction.
// Class for a single character motion
struct	BONE_FRAME
{
	BONE_FRAME() : m_pFrame( NULL )  { ::memset( &m_mLocalTM, 0, sizeof( m_mLocalTM ) ); }
	TM_ANIMATION	*m_pFrame;
	D3DXMATRIX		m_mLocalTM;
};

// Attributes of each frame
struct	MOTION_ATTR
{
	MOTION_ATTR() : m_dwAttr( 0 ), m_nSndID( 0 ), m_fFrame( 0.0 ) {}
	DWORD	m_dwAttr;
//	char	m_szFileName[32];
	int		m_nSndID;		// Sound resource ID
	float	m_fFrame;		// Exact frame number in decimal units
};

class CMotion
{
private:
	TM_ANIMATION	*m_pMotion;			// Contains each animation in bone order.  Bones without animation have only LocalTM.
	MOTION_ATTR		*m_pAttr;			// Allocated by frame size.  Attributes of each frame.
	int		m_nMaxFrame;				// Motion frame count
public:
	int		m_nID;						// Unique ID of the motion (stored in the file)
	char	m_szName[64];				// Motion file name - this will be removed later.
	float	m_fPerSlerp;				//
	int		m_nMaxBone;					// This is only a variable for verification.  If you need the actual bone count, read it from CBone.
	D3DXVECTOR3	m_vPivot;				// Coordinates of the pelvis (root) relative to 0,0,0 (feet).  Same as the coordinates of key 0.
	BONE_FRAME	*m_pBoneFrame;		// Allocated by bone count. Pointers are rearranged after loading for convenient use.  NULL where there are no frames
	BONE		*m_pBoneInfo;		// Skeleton structure info
	int		m_nMaxEvent;
	D3DXVECTOR3	m_vEvent[4];
	D3DXVECTOR3		*m_pPath;			// path
	
	CMotion();
	~CMotion();

	void Init( void );
	void Destroy( void );

	MOTION_ATTR *GetMotionAttr( int nNumFrm ) { return m_pAttr + nNumFrm; }	
	DWORD	GetAttr( int nNumFrm ) 
	{ 
		return m_pAttr[ nNumFrm ].m_dwAttr; 
	}

	DWORD	IsAttrHit( float fOldFrm, float fNumFrm ) 
	{ 
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_HIT )
			if( fOldFrm < pAttr->m_fFrame && pAttr->m_fFrame <= fNumFrm )	// Was there a hit point between the previous frame and the current frame?
				return pAttr->m_dwAttr;
			return 0;
	}
	MOTION_ATTR *IsAttrSound( float fOldFrm, float fNumFrm )
	{ 
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_SOUND )
			if( fOldFrm < pAttr->m_fFrame && pAttr->m_fFrame <= fNumFrm )	// Was there a hit point between the previous frame and the current frame?
				return pAttr;
			return NULL;
	}
	DWORD	IsAttrQuake( float fOldFrm, float fNumFrm ) 
	{ 
		MOTION_ATTR		*pAttr = &m_pAttr[ (int)fNumFrm ];
		if( pAttr->m_dwAttr & MA_QUAKE )
			if( fOldFrm < pAttr->m_fFrame && pAttr->m_fFrame <= fNumFrm )	// Was there a hit point between the previous frame and the current frame?
				return pAttr->m_dwAttr;
			return 0;
	}
	void	SetAttr( float fNumFrm, DWORD dwAttr ) 
	{
		m_pAttr[ (int)fNumFrm ].m_dwAttr |= dwAttr;
		m_pAttr[ (int)fNumFrm ].m_fFrame = fNumFrm;
	}
	void	ResetAttr( int nNumFrm, DWORD dwAttr ) { m_pAttr[ nNumFrm ].m_dwAttr &= (~dwAttr); }
	TM_ANIMATION*	GetFrame( int nNumFrm ) { return &m_pMotion[nNumFrm]; }
	int		GetMaxFrame( void ) { return m_nMaxFrame; }

	int		LoadMotion( LPCTSTR strFileName );			// Read the motion file from the file
	void	ReadTM( CResFile *file, int nNumBone, int nNumFrame );

	void	AnimateBone( D3DXMATRIX *pmUpdateBone, CMotion *pMotionOld, float fFrameCurrent, int nNextFrame, int nFrameOld, BOOL bMotionTrans, float fBlendWeight );
	
};

// read only motion database
class CMotionMng
{
public:
//sun: 12, // __LEAK_0827
	std::map<std::string, CMotion*>	m_mapMotions;
	
	CMotionMng();
	~CMotionMng();

	void	Init( void );
	void	Destroy( void );

	CMotion	*LoadMotion( LPCTSTR strFileName );			// Load the motion into memory.  Does not load duplicates.
};

extern CMotionMng		g_MotionMng;




#endif
