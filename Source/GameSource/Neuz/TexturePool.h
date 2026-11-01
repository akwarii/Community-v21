
// gmpbigsun
// date : 2009_09_09
// texture pooling

#pragma  once 


typedef std::map< std::string, IDirect3DTexture9* >		Texture_Container;
typedef Texture_Container::iterator					Texture_Iter;

class TexturePool 
{
	// Made to be used as a pool managing all IDirect3DTexture9*, but I do not want to touch the existing data -_-;
public:
	TexturePool( );
	~TexturePool( );

	static TexturePool* Get( );
	void Init( IDirect3DDevice9* pDevice )		{ _pMyDevice = pDevice; }

	void Free( );
	IDirect3DTexture9* GetTexture( const std::string& dir, const std::string& filename );		//if not find, create the texture

protected:
	IDirect3DDevice9* _pMyDevice;
	Texture_Container _cTextures;

};






