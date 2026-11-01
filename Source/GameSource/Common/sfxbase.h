#ifndef __SFXBASE_H
#define __SFXBASE_H

class CModel;

#define DEGREETORADIAN(x) ((2.0f*D3DX_PI*(x))/(360.0f))

class CSfxTexture;
class CSfxMeshMng;
class CSfxMng; 
class CSfxObjMng;
extern CSfxMng g_SfxMng; // SFX prototype manager
extern CSfxObjMng g_SfxObjMng; // Manager of actually created SFX objects (not needed since the game uses CModelMng)
extern CSfxTexture g_SfxTex; // Manager for textures used by SFX
extern CSfxMeshMng g_SfxMeshMng; // Manager for meshes used by SFX

enum SFXPARTTYPE {
	SFXPARTTYPE_BILL=1,
	SFXPARTTYPE_PARTICLE=2,
	SFXPARTTYPE_MESH=3,
	SFXPARTTYPE_CUSTOMMESH=4,
};
enum SFXPARTBILLTYPE {
	SFXPARTBILLTYPE_BILL=1,
	SFXPARTBILLTYPE_BOTTOM=2,
	SFXPARTBILLTYPE_POLE=3,
	SFXPARTBILLTYPE_NORMAL=4,
};
enum SFXPARTALPHATYPE {
	SFXPARTALPHATYPE_BLEND=1,
	SFXPARTALPHATYPE_GLOW=2,
};

//
// Each SFX has one SFX prototype.
// 
//
//
//
//

#define D3DFVF_D3DSFXVERTEX (D3DFVF_XYZ|D3DFVF_TEX1)
#ifndef DIR_SFX
	#define DIR_SFX     _T( "SFX\\"  )
#endif 

struct D3DSFXVERTEX // Vertex format used by SFX
{
	D3DXVECTOR3 p;
	FLOAT       tu1, tv1;
};

struct SfxKeyFrame
{
	WORD nFrame;       // Keyframe position (frame)
	D3DXVECTOR3 vPos;  // Position
	D3DXVECTOR3 vPosRotate; // Positional rotation around each axis, centered on the local origin
	D3DXVECTOR3 vScale; // Scale
	D3DXVECTOR3 vRotate; // Rotation
	int nAlpha;
}; // Keyframe struct

struct Particle
{
	WORD nFrame;
	D3DXVECTOR3 vPos;
	D3DXVECTOR3 vSpeed;
	D3DXVECTOR3 vScale;

	D3DXVECTOR3 vRotation;
	D3DXVECTOR3 vScaleStart;
	D3DXVECTOR3 vScaleEnd;
	D3DXVECTOR3 vScaleSpeed;
	BOOL        bSwScal;

}; // Particle struct

class CSfxPart
{
public:

	CString m_strName;  // Layer name...

	CString m_strTex; // Texture file name
	SFXPARTTYPE m_nType; // What does this part do
	SFXPARTBILLTYPE m_nBillType; // Is this part a billboard or a floor
	SFXPARTALPHATYPE m_nAlphaType; // Purpose of alpha
	WORD m_nTexFrame; // Number of texture animation frames (number of images)
	WORD m_nTexLoop;  // Number of frames (time) taken for one full texture animation loop
	BOOL m_bUseing;

	CPtrArray m_apKeyFrames; // Keyframe array
	SfxKeyFrame* Key(BYTE nIndex) { // Keyframe
		if(nIndex>=m_apKeyFrames.GetSize()) return NULL;
		return (SfxKeyFrame*)(m_apKeyFrames[nIndex]);
	}
	SfxKeyFrame* KeyByFrame(WORD nFrame) { // Keyframe at a specific frame
		SfxKeyFrame* pKey;
		for(int i=0;i<m_apKeyFrames.GetSize();i++) {
			pKey=Key((BYTE)i);
			if(pKey->nFrame==nFrame) return pKey;
		}
		return NULL;
	}

	CSfxPart();
	virtual ~CSfxPart();
#ifndef __WORLDSERVER
	virtual void Render( D3DXVECTOR3 vPos, WORD nFrame, FLOAT fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f ) ); // Render
#endif
	virtual void Render2( D3DXVECTOR3 vPos, WORD nFrame, D3DXVECTOR3 fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f ) ); // Render

	void DeleteAllKeyFrame();
	void AddKeyFrame(WORD nFrame); // Add keyframe
	void DeleteKeyFrame(WORD nFrame); // Delete keyframe
	SfxKeyFrame* GetPrevKey(WORD nFrame); // Get the previous keyframe from the given frame
	SfxKeyFrame* GetNextKey(WORD nFrame, BOOL bSkip=TRUE); // Get the next keyframe from the given frame
	virtual void Load(CResFile& file); // Load
	virtual void OldLoad(CResFile& file); // Load previous version
	virtual void Load2(CResFile& file); 
	virtual void Load3(CResFile& file) {}; // Latest version
	
	void GetKey(WORD nFrame,SfxKeyFrame* pKey); // Get the interpolated key value at a specific frame

	void AdjustKeyFrame(WORD nFrame, SfxKeyFrame& key); // Update the contents of the keyframe at a specific frame
};

class CSfxPartBill : public CSfxPart
{
public:
	CSfxPartBill();
	~CSfxPartBill() {}
	virtual void Render2( D3DXVECTOR3 vPos, WORD nFrame, D3DXVECTOR3 fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  );
#ifndef __WORLDSERVER
	virtual void Render( D3DXVECTOR3 vPos, WORD nFrame, FLOAT fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  );
#endif
	virtual void Load(CResFile& file);
	virtual void Load2(CResFile& file);
	virtual void OldLoad(CResFile& file);
};

class CSfxPartParticle: public CSfxPart
{
public:
	WORD m_nParticleCreate;     // Spawn interval (frames)
	WORD m_nParticleCreateNum;     // Spawn interval (frames)

	// Lifecycle of a single particle
	WORD m_nParticleFrameAppear; // Time taken to appear (frames)
	WORD m_nParticleFrameKeep; // Hold time (frames)
	WORD m_nParticleFrameDisappear; // Time taken to disappear (frames)

	/// The following initial values are random values between the minimum and maximum.
	FLOAT m_fParticleStartPosVar; // Start position XZ range (radius): spawns at a random position on the XZ plane at up to this distance from the generator's position
	FLOAT m_fParticleStartPosVarY; // Start position Y range. Spawns at a random position within this value from the generator's Y coordinate
	FLOAT m_fParticleYLow; // Vertical speed initial minimum
	FLOAT m_fParticleYHigh; // Vertical speed initial maximum
	FLOAT m_fParticleXZLow; // Horizontal speed initial minimum
	FLOAT m_fParticleXZHigh; // Horizontal speed initial maximum

	D3DXVECTOR3 m_vParticleAccel;  // Acceleration vector... value added to the speed every frame

	D3DXVECTOR3 m_vScale; // Initial size
	D3DXVECTOR3 m_vScaleSpeed; // Value added to the size every frame
	D3DXVECTOR3 m_vRotation; 
	D3DXVECTOR3 m_vRotationLow; 
	D3DXVECTOR3 m_vRotationHigh; 

	BOOL		m_bRepeatScal;
	FLOAT		m_fScalSpeedXLow;
	FLOAT		m_fScalSpeedXHigh;
	FLOAT		m_fScalSpeedYLow;
	FLOAT		m_fScalSpeedYHigh;
	FLOAT		m_fScalSpeedZLow;
	FLOAT		m_fScalSpeedZHigh;
	D3DXVECTOR3 m_vScaleSpeed2;
	D3DXVECTOR3 m_vScaleEnd;
	
	
	BOOL        m_bRepeat;
	
	
	CSfxPartParticle();
	~CSfxPartParticle();

#ifndef __WORLDSERVER
	virtual void Render( D3DXVECTOR3 vPos, WORD nFrame, FLOAT fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  ); // For particles, this render function is used only in the editor. Other parts use it in both the game and the editor.
#endif
	virtual void Load(CResFile& file);
	virtual void Load2(CResFile& file);
	virtual void Load3(CResFile& file);
	virtual void OldLoad(CResFile& file);
};
class CSfxPartMesh: public CSfxPart
{
public:
	CSfxPartMesh();
	~CSfxPartMesh();
#ifndef __WORLDSERVER
	virtual void Render( D3DXVECTOR3 vPos, WORD nFrame, FLOAT fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  );
#endif
	virtual void Load(CResFile& file);
	virtual void Load2(CResFile& file);
	virtual void Load3(CResFile& file) {};
	virtual void OldLoad(CResFile& file);
};
class CSfxPartCustomMesh: public CSfxPart
{
public:
	int m_nPoints;
	CSfxPartCustomMesh();
	~CSfxPartCustomMesh();
#ifndef __WORLDSERVER
	virtual void Render( D3DXVECTOR3 vPos, WORD nFrame, FLOAT fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  );
#endif
	virtual void Render2( D3DXVECTOR3 vPos, WORD nFrame, D3DXVECTOR3 fAngle, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f )  );
	virtual void Load(CResFile& file);
	virtual void Load2(CResFile& file);
	virtual void Load3(CResFile& file) {};
	virtual void OldLoad(CResFile& file);
};

// SFX prototype. When loaded, it is stored per SFX and game objects take it out for use.
class CSfxBase
{
public:
	BOOL    LoadMerge();
	CString m_strName; // Name of the sfx. The file name without the extension

	CPtrArray m_apParts; // Array of parts
	CSfxPart* Part(BYTE nIndex) { // Fetch the pointer of the specified part. Returns NULL if out of range
		if(m_apParts.GetSize()>nIndex) return (CSfxPart*)(m_apParts[nIndex]);
		return NULL;
	}

	CSfxBase();
	~CSfxBase();

	CSfxPart* AddPart(SFXPARTTYPE nType); // Add part
	void DeletePart(BYTE nIndex); // Delete part
	void AdjustPart(BYTE nIndex); // Modify part

	BOOL Load(void); // Load
};

// CSfxBase manager
class CSfxMng
{
public:
	static LPDIRECT3DDEVICE9 m_pd3dDevice; // d3d device pointer
	static LPDIRECT3DVERTEXBUFFER9 m_pSfxVB; // Vertex buffer to use for

	FLOAT m_fScale; // Size of the sfx

	CPtrArray m_apSfxBase; // Array of SfxBase

	CSfxMng() {	m_fScale=0.5f; }
	~CSfxMng();

	void AddSfxBase(CSfxBase* pSfxBase); // Add SfxBase
	void DeleteSfxBase(BYTE nIndex); // Delete the specified SfxBase
	CSfxBase* GetSfxBase(BYTE nIndex); // Get the pointer of the specified SfxBase.
	CSfxBase* GetSfxBase(CString strSfxName); // Get the pointer of the SfxBase specified by SfxBase name.

	HRESULT InitDeviceObjects(LPDIRECT3DDEVICE9 pd3dDevice);
	HRESULT RestoreDeviceObjects();
	HRESULT InvalidateDeviceObjects();
	HRESULT DeleteDeviceObjects();
};

// CModel object for outputting SFX from in-game objects
class CSfxModel : public CModel
{
public:

	WORD m_nSfxBase; //
	CSfxBase* m_pSfxBase;

	D3DXMATRIX  m_matScale;
	D3DXVECTOR3 m_vPos;
	D3DXVECTOR3 m_vRotate;
	D3DXVECTOR3 m_vScale;
	WORD m_nCurFrame;

	CPtrArray m_apParticles;

	CSfxModel();
	~CSfxModel();
	void DeleteAll(void);
	void RemovePart( int nIndex );
	void SetSfx(CSfxBase* pSfxBase);
	void SetSfx(DWORD dwIndex);	
	void SetSfx(LPCTSTR strSfxName);
#ifndef __WORLDSERVER	
	virtual BOOL Render( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX* pmWorld = NULL );
	BOOL RenderZ( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX* pmWorld = NULL );
	void RenderParticles( D3DXVECTOR3 vPos,WORD nFrame,FLOAT fAngle,CSfxPartParticle* pPartParticle,CPtrArray* pParticles, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f ) );
#endif
	virtual BOOL Render2( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXMATRIX* pmWorld = NULL );
	void RenderParticles2( D3DXVECTOR3 vPos,WORD nFrame,D3DXVECTOR3 fAngle,CSfxPartParticle* pPartParticle,CPtrArray* pParticles, D3DXVECTOR3 vScale = D3DXVECTOR3( 1.0f, 1.0f, 1.0f ) );
	//void Render(void);
	BOOL Process(void);
	BOOL SetFrame( int nFrame );
#ifdef __CLIENT
	MEMPOOLER_DECLARE( CSfxModel );
#endif	// __CLIENT
};

// Manager of the actual in-game SFX objects. (It was made but something else manages them, so it is not actually used)
class CSfxObjMng
{
public:
	CPtrArray m_apSfxObj; // Array of in-game SFX objects

	CSfxObjMng();
	~CSfxObjMng();
	void AddObj(CSfxBase *pSfxBase,D3DXVECTOR3 vPos=D3DXVECTOR3(0,0,0),D3DXVECTOR3 vRotate=D3DXVECTOR3(0,0,0)); // 
	void Process(void);
#ifndef __WORLDSERVER
	void Render(void);
#endif
	void RemoveAll(void); // Destroy all components
};

// Texture manager used only by SFX
class CSfxTexture
{
public:
	CMapStringToPtr m_apTexture; // Hash table that references texture pointers by string

	CSfxTexture();
	~CSfxTexture();

	LPDIRECT3DTEXTURE9 AddTex(CString str); // Add texture
	void DeleteTex(CString str); // Delete texture
	LPDIRECT3DTEXTURE9 Tex(CString str); //  Return the texture pointer of the specified name
	void DeleteAll(void); // Delete all textures
};

class CSfxMeshMng
{
public:
	LPDIRECT3DDEVICE9 m_pd3dDevice; // d3d device pointer
	CMapStringToPtr m_apMesh; // Hash table that references mesh pointers by string

	CSfxMeshMng();
	~CSfxMeshMng();

	CModelObject* AddMesh(CString str);// Add mesh
	void DeleteMesh(CString str); // Delete mesh
	CModelObject* Mesh(CString str); //  Return the mesh pointer of the specified name
	void DeleteAll(void); // Delete all

	HRESULT InitDeviceObjects(LPDIRECT3DDEVICE9 pd3dDevice);
	HRESULT RestoreDeviceObjects();
	HRESULT InvalidateDeviceObjects();
	HRESULT DeleteDeviceObjects();
};

#ifdef __BS_EFFECT_LUA

void open_lua_sfx();
void close_lua_sfx();

void run_lua_sfx( int nState, OBJID caller, const char* szMoverName );

//for lua glue
struct lua_State;
static int call_sfx( lua_State* L );
static BOOL stop_sfx( OBJID caller );

// Own update
struct SfxModelSet
{
	SfxModelSet( ) : _idMaster(0), _pModel(NULL), _bLoop(FALSE), _nMaxFrame(0), _nState(0) { }
	SfxModelSet( const OBJID idMaster, const char* szSfxName, const char* szBoneName, BOOL bLoop, int _nState );
	
	~SfxModelSet( );

	BOOL Update( );
	BOOL Render( LPDIRECT3DDEVICE9 pd3dDevice );
	
	OBJID _idMaster;
	char _szBone[ 64 ];
	char _szFileName[ 64 ];
	int _nMaxFrame;
	BOOL _bLoop;
	CSfxModel* _pModel;

	int _nState;		//State: the state in which the effect is triggered

};

typedef std::vector< SfxModelSet* >					SMSVector;				//SMS : SfxModelSet
typedef std::map< OBJID, SMSVector >					SfxModelSetContainer;
typedef SfxModelSetContainer::iterator			SfxModelSetIter;

//gmpbigsun(100128 ) : Manager of sfx called from Lua (all attributes exist as data)
// Only effects linked to a bone and looping are supported.
class CSfxModelMng 
{
public:
	CSfxModelMng( );
	~CSfxModelMng( );

	BOOL AddData( SfxModelSet* pData, BOOL bChecked );				
	BOOL SubData( OBJID objID );						//Delete all lua-related sfx of the given object
	BOOL SubData( OBJID objID, const int nState );		//Delete the sfx corresponding to all states of the given object
	BOOL SubData( OBJID objID, const char* szBone );	//Delete all sfx linked to the given bone of the given object
	
	void Update( );
	void Render( LPDIRECT3DDEVICE9 pd3dDevice );

	BOOL IsFull( OBJID objID, const char* szSfx, const char* szBone );	//optimized 

	static CSfxModelMng* GetThis();
	static void Free();

public:
	std::map< DWORD, int > _cWaitingObj;

private:
	static CSfxModelMng* _pThis;

	SfxModelSetContainer	_cDatas;
};


#endif //__BS_EFFECT_LUA

#endif
