#ifndef		__MATERIAL_H__
#define		__MATERIAL_H__

#include <d3d9.h>

struct MATERIAL
{
	D3DMATERIAL9			m_Material;
	LPDIRECT3DTEXTURE9		m_pTexture;		// Texture memory pointer
	char			strBitMapFileName[64];	// Texture filename
	LPDIRECT3DDEVICE9       m_pd3dDevice;
	int						m_nUseCnt;		// How many times the same texture has been used ...
	BOOL					m_bActive;
};

#define		MAX_MATERIAL		2048

class CTextureManager
{
protected:
//	LPDIRECT3DDEVICE9 m_pd3dDevice;        // The D3D rendering device
	int		m_nMaxTexture;
	
public:
	MATERIAL	m_pMaterial[ MAX_MATERIAL ];		// Holds all materials used in the game.
	CTextureManager();
	~CTextureManager();

	HRESULT DeleteDeviceObjects();

	int		DeleteMaterial( LPDIRECT3DTEXTURE9 pTexture );	// Find and delete the material that uses pTexture.
//	void	SetD3DDevice( LPDIRECT3DDEVICE9 pd3dDevice ) { m_pd3dDevice = pd3dDevice;  }

	D3DMATERIAL9			*GetMaterial( LPDIRECT3DDEVICE9 pd3dDevice, int nIdx );
	LPDIRECT3DTEXTURE9		GetTexture( LPDIRECT3DDEVICE9 pd3dDevice, int nIdx );
		
	//D3DMATERIAL9			*GetMaterial( int nIdx ) { return &m_pMaterial[ nIdx ].m_Material; }
	//LPDIRECT3DTEXTURE9		GetTexture( int nIdx ) { return m_pMaterial[ nIdx ].m_pTexture; }

	MATERIAL	*AddMaterial( LPDIRECT3DDEVICE9 m_pd3dDevice, D3DMATERIAL9 *pMaterial, LPCTSTR strFileName, LPCTSTR szPath = NULL );		// Add one material and return its pointer.
};

extern CTextureManager		g_TextureMng;


#endif

