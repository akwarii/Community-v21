#ifndef __GUILDRENDER_H__
#define __GUILDRENDER_H__

#define MAX_GUILD_TEXTURE	256			// Total possible number of guilds (replace 256 with the maximum possible number of guilds)

// Keep it under 64k.
struct GUILD_TEXTURE
{
	DWORD	idGuild;						// Guild ID
	LPDIRECT3DTEXTURE9	lpCloakTexture;		// Cloak texture
	//LPDIRECT3DTEXTURE9	lpIconTexture;	// ICON texture
	DWORD	tmLoad;							// Time loaded into memory. Deleted after time passes.
};

class CGuildTexture
{
	int m_nMax;
	GUILD_TEXTURE	m_Texture[ MAX_GUILD_TEXTURE ];		// Texture memory pool.  If performance drops, switch to a list structure.
public:
	CGuildTexture();
	~CGuildTexture();
	
	// Takes a guild number and loads the CT+guildnumber.JPG file. Returns the loaded texture pointer.
	LPDIRECT3DTEXTURE9	LoadGuildTexture( DWORD idGuild );		
};

extern CGuildTexture	g_GuildTexture;


#endif // __GUILDRENDER_H__