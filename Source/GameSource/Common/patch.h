#ifndef PATCH_H
#define PATCH_H

class CLandscape;


// Patch class
// A kind of tile that makes up the landscape

class CPatch
{
protected:
	FLOAT *m_pHeightMap;			// Height map (address to be used by this patch)

	BOOL m_bDirty;					// Set to TRUE when the vertex buffer needs to be modified

	BOOL m_bVisible;				// Culled result
	D3DXVECTOR3  m_avBounds[8];		// Bound box vectors used for culling
	D3DXPLANE    m_aplaneBounds[6];	// Bound box planes used for culling

	D3DXVECTOR3 m_vCenter;          // Center of this patch used for culling

public:
	int m_nWorldX,m_nWorldY;		// World coordinates of the bottom-left of this patch

	int m_nLevel;           // LOD level of this patch
	int m_nTopLevel;        // LOD level of the top of this patch
	int m_nLeftLevel;       // LOD level of the left side of this patch
	int m_nRightLevel;      // LOD level of the right side of this patch
	int m_nBottomLevel;     // LOD level of the bottom of this patch

	CPatch() { m_pHeightMap = NULL; m_nBottomLevel = m_nRightLevel = m_nLeftLevel = m_nTopLevel = m_nLevel = 0; }
	~CPatch();

//\tvoid SetExPatch(BOOL bEnable); // No longer used. A feature was added before but then removed.

	void Init( int heightX, int heightY, int worldX, int worldY, FLOAT *hMap ); // Initialize patch. (Specify its position in the whole world and the address of the height map this patch will use.)
	BOOL isVisibile( ) { return m_bVisible; } // Return the culled result.
	BOOL isDirty( ) { return m_bDirty; } // When the height map contents etc. change, modify the vertex buffer and lightmap.
	void SetDirty( BOOL bDirty ) { m_bDirty=bDirty; }
	void Render(LPDIRECT3DDEVICE9 pd3dDevice,int X,int Y);

	void CalculateBound();
	void Cull();

	void CalculateLevel();
};

#endif
