#include "stdafx.h"

#include "GuildRender.h"


#ifndef __WORLDSERVER
#ifdef __XCLOAK

//
//
//
CGuildTexture	g_GuildTexture;

//
//
//
CGuildTexture::CGuildTexture()
{
	m_nMax = 0;
	memset( m_Texture, 0, sizeof(m_Texture) );
//	m_pTextures = NULL;  // Specify start position.
//	m_pFree = NULL;
}

CGuildTexture::~CGuildTexture()
{
	// DeleteDevicesObject();  // Delete texture device
	m_nMax = 0;
	memset( m_Texture, 0, sizeof(m_Texture) );
//	m_pTextures = NULL;  // Specify start position.
//	m_pFree = NULL;
}

//
//
//
LPDIRECT3DTEXTURE9 CGuildTexture::LoadGuildTexture( DWORD idGuild )
{
#ifndef _DEBUG
	return NULL;		// Just return NULL when going up to the live server.
#endif
	int	i;
	GUILD_TEXTURE *pList = m_Texture, *pNode;
	MATERIAL	*pMtrl;
	D3DMATERIAL9	mMaterial;
	char	szName[128] = { 0 };

	//mem_set( szName, 0, sizeof(szName) );

	for( i = 0; i < MAX_GUILD_TEXTURE; i ++ )
	{
		pNode = pList++;
		if( pNode->idGuild == 0 )	continue;
		if( pNode->idGuild == idGuild )		// When trying to read something already loaded
			return pNode->lpCloakTexture;
	}

	pList = m_Texture;
	for( i = 0; i < MAX_GUILD_TEXTURE; i ++ )
	{
		pNode = pList++;
		if( pNode->idGuild )		continue;
		// Only nodes with idGuild 0 are empty.
		pNode->idGuild = idGuild;

		// Build/load the texture name as CT + guild number + .jpg
		sprintf( szName, "CT%06d.jpg", idGuild );
		pMtrl = g_TextureMng.AddMaterial( D3DDEVICE, &mMaterial, szName, DIR_LOGO );

		pNode->lpCloakTexture = pMtrl->m_pTexture;
		pNode->tmLoad = timeGetTime();			// Record the load time.
		return pNode->lpCloakTexture;
	}

	FLERROR_LOG( PROGRAM_NAME, _T( "Occurs when full" ) );
	return NULL;
}






/*
	. User registers the cloak texture jpg on the homepage.
	. Convert the texture to CTxxx.jpg and register it in the folder set in SourceSafe.  - These files are merged later.
	. xxx maps 1:1 to the guild ID. Reuse of guild IDs is prohibited.
	. "CT" + guildID + ".jpg" format.
	. Periodically get the number list of currently existing guilds from the DB as a text file, and delete files of guilds that no longer exist.
	. The guild master creates the guild cloak; on "Create", money is paid and a plain cloak holding the logo info is created in the inventory.
	. This cloak can be given to others. However, if the guild is deleted, the cloak reverts to a plain cloak.

*/






#endif
#endif // not WORLDSERVER