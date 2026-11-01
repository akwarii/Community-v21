#ifndef LANDSCAPE_H
#define LANDSCAPE_H

#ifndef __MAP_SIZE

#define MAP_SIZE (128)
#define NUM_PATCHES_PER_SIDE (16)							// There are 16 (NUM_PATCHES_PER_SIDE) patches in 128 (MAP_SIZE)
#define PATCH_SIZE (MAP_SIZE/NUM_PATCHES_PER_SIDE)			// Size of one side of a patch
#define LIGHTMAP_SIZE ((PATCH_SIZE-1)*NUM_PATCHES_PER_SIDE) // Size of one side of the lightmap used for one landscape

#ifdef __CLIENT
#define LANDREALSCALE ( MAP_SIZE * MPU )
#define MPU g_MPU
#define MPU_INV ( 1.0f / float( MPU ) )
#else
//#define MPU 4												// METER PER UNIT
#define MPU OLD_MPU
#endif

//const float MPU_INV = 1.0f / float(MPU);

#define INIT_HEIGHT		0
#define MAX_LAYER		20

#define D3DFVF_D3DLANDSCAPEVERTEX (D3DFVF_XYZ|D3DFVF_NORMAL|D3DFVF_TEX2)
#define D3DFVF_WATERVERTEX (D3DFVF_XYZ|D3DFVF_NORMAL|D3DFVF_DIFFUSE|D3DFVF_TEX1) 
#define D3DFVF_HGTATTRVERTEX (D3DFVF_XYZ|D3DFVF_NORMAL|D3DFVF_DIFFUSE) 

#define HGT_NOWALK 1000.0f // Walking and jumping prohibited
#define HGT_NOFLY  2000.0f // Flying prohibited
#define HGT_NOMOVE 3000.0f // Walking and flying prohibited
#define HGT_DIE    4000.0f // Death

#define HATTR_NONE   0 
#define HATTR_NOWALK 1 // Walking and jumping prohibited
#define HATTR_NOFLY  2 // Flying prohibited
#define HATTR_NOMOVE 3 // Walking and flying prohibited
#define HATTR_DIE    4 // Death

#define WTYPE_NONE  0x00
#define WTYPE_CLOUD 0x01
#define WTYPE_WATER 0x02

struct WATERVERTEX 
{ 
	D3DXVECTOR3 p; 
	D3DXVECTOR3 n; 
	DWORD color; 
	FLOAT u, v; 
};

struct HGTATTRVERTEX 
{ 
	D3DXVECTOR3 p; 
	D3DXVECTOR3 n; 
	DWORD color; 
};

struct D3DLANDSCAPEVERTEX
{
	D3DXVECTOR3 p; 
	D3DXVECTOR3 n;
	FLOAT       tu1, tv1;
	FLOAT       tu2, tv2;
};

class CObj;
class CWorld;


// Layer class used by the landscape
// Each one holds info on how one kind of texture is laid out
struct CLandLayer
{
public:
	BOOL m_bVisible;
	WORD m_nTex; // Texture ID handled by this layer
	BOOL m_aPatchEnable[NUM_PATCHES_PER_SIDE*NUM_PATCHES_PER_SIDE]; // Array storing the display state of patches
	LPDIRECT3DTEXTURE9 m_pLightMap; // Lightmap pointer

	CLandLayer(LPDIRECT3DDEVICE9 pd3dDevice,WORD nTex);
	~CLandLayer();
	BOOL GetPatchEnable(int x, int z) { return m_aPatchEnable[x+z*NUM_PATCHES_PER_SIDE]; } // Return the display state of the patch for this part
};



typedef struct
{
	BYTE byWaterHeight;
	BYTE byWaterTexture;

} WATERHEIGHT,* LPWATERHEIGHT;

typedef struct
{
	DWORD					WaterVertexNum;
	LPDIRECT3DVERTEXBUFFER9	pVB;
} WATERVERTEXBUFFER, * LPWATERVB;

#define MASK_WATERFRAME	0xfc

// Landscape class
// Forms part of the world as a set of patches
class CLandscape
{
	friend CWorld;

public:
	CLandscape();
	~CLandscape();

protected:
	static FLOAT	m_fCloud_u1, m_fCloud_v1 ;
	static FLOAT	m_fCloud_u2, m_fCloud_v2 ;

	LPDIRECT3DDEVICE9		m_pd3dDevice;	// d3d device
	CWorld*					m_pWorld;		// World pointer
	FLOAT*					m_pHeightMap;											// Height map (actual allocated address)
	WATERHEIGHT				m_aWaterHeight[ NUM_PATCHES_PER_SIDE * NUM_PATCHES_PER_SIDE ];
	BYTE					m_aLandAttr[ NUM_PATCHES_PER_SIDE * NUM_PATCHES_PER_SIDE ];
	BOOL					m_bDirty;										// Set to TRUE when the vertex buffer needs to be modified
	BOOL					m_bVisible;				 						// Culled result
	D3DXVECTOR3				m_avBounds[8];									// Bound box vectors used for culling
	D3DXPLANE				m_aplaneBounds[6];								// Bound box planes used for culling
	int						m_nWorldX,m_nWorldY;							// World coordinates of the bottom-left of this landscape
	LPDIRECT3DVERTEXBUFFER9 m_pVB;											// Vertex buffer
	WATERVERTEXBUFFER		*m_pWaterVB;

	DWORD					m_nCloudVertexNum;
	LPDIRECT3DVERTEXBUFFER9 m_pCloudVertexBuffer;
	DWORD					m_nWaterVertexNum;
	LPDIRECT3DVERTEXBUFFER9 m_pWaterVertexBuffer;


	FLOAT				GetHeightMap( int nOffset );  
	void				OptimizeLayer();
	CLandLayer*			NewLayer( WORD nTex, BOOL bOverlap = FALSE );	// Return the pointer of the specified layer, gmpbigun: added arg ( bOverlap : allow duplicate creation )
	int					GetHeightAttribute( int x, int z );
	LPWATERHEIGHT		GetWaterHeight(int x, int z );
	HRESULT				MakeWaterVertexBuffer();
	HRESULT				MakeLandAttrVertexBuffer();
	HRESULT				MakeHgtAttrVertexBuffer();

public:
	static	int			m_nWidthLinkMap[ MAX_LINKLEVEL ];

	DWORD				m_dwVersion;
	CPtrArray			m_aLayer; // Array of layers used by this landscape
	BOOL				m_abPatchRendered[NUM_PATCHES_PER_SIDE*NUM_PATCHES_PER_SIDE];
	CObj**				m_apObject [ MAX_OBJARRAY ];
	DWORD				m_adwObjNum[ MAX_OBJARRAY ];
	CDWordStack			m_aObjStack[ MAX_OBJARRAY ];
	CTexture			m_texMiniMap;
	CPatch				m_aPatches[NUM_PATCHES_PER_SIDE][NUM_PATCHES_PER_SIDE];	// Patch array
	CObj**				m_apObjLink[MAX_LINKTYPE][MAX_LINKLEVEL];
	
	CObj***				GetObjLink( DWORD dwLinkType )	{	return( m_apObjLink[dwLinkType] );	}
	CObj**				GetObjLink( DWORD dwLinkType, DWORD dwLinkLevel )	{	return( m_apObjLink[dwLinkType][dwLinkLevel] );		}
	HRESULT				InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice, CWorld* pWorld );
	HRESULT				RestoreDeviceObjects(LPDIRECT3DDEVICE9 pd3dDevice);
	HRESULT				InvalidateDeviceObjects();
	HRESULT				DeleteDeviceObjects();
	int					isVisibile( ) { return m_bVisible; } // Return the culled result
	void				FreeTerrain(); // Free the terrain's memory allocation.
	void				ResetTerrain( DWORD dwInitHeight ,BYTE* pHeight=NULL); // Initialize the terrain.
	void				NewLandscape( DWORD dwTextureId ); // Create the terrain anew.
	void				SetVertices(); // Rebuild the vertex buffer
	void				RenderPatches(); // Draw all patches, layer by layer.
	HRESULT				Render( LPDIRECT3DDEVICE9 pd3dDevice, BOOL bLod = TRUE );
	HRESULT				RenderWater( LPDIRECT3DDEVICE9 pd3dDevice );
	BOOL				ForceTexture(LPDIRECT3DTEXTURE9 pNewTex);	//sun: 13, Housing system

	void				CalculateBound(); // Recalculate the culling bound box
	void				UpdateCull(void); // Apply culling and LOD per patch
	void				Cull(); // Culling
	FLOAT				GetHeight_Fast( float x, float z );
	FLOAT				GetHeight( FLOAT x, FLOAT z );
	FLOAT				GetHeight( DWORD x, DWORD z ); // Return the height at the specified position.
	FLOAT				GetHeight( POINT pos );
	void				ReadLandscape(FILE* fp); // Load
	BOOL				LoadLandscape( LPCTSTR lpszFileName, int x = 0, int y = 0  );
	void				SetUsedAllObjects();
	void				AddObjArray( CObj* pObj );
	void				RemoveObjArray( CObj* pObj );
	void				RemoveObjArray( int nIndex );
	BOOL				InsertObjLink( CObj* pObj );
	BOOL				RemoveObjLink( CObj* pObj );
	BOOL				SetObjInLinkMap( D3DXVECTOR3 vPos, DWORD dwLinkType, int nLinkLevel, CObj* pObj );
	CObj*				GetObjInLinkMap( D3DXVECTOR3 vPos, DWORD dwLinkType, int nLinkLevel );
	int					GetObjArraySize();
};

void SetLODDetail( int nDetail );

#else	// not __MAP_SIZE

 #define MAP_SIZE (128)
 #define NUM_PATCHES_PER_SIDE (16)
 #define MPU 4 // METER PER UNIT

#endif	// __MAP_SIZE
#endif	// LANDSCAPE_H