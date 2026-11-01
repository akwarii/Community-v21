// stdafx.cpp : source file that includes just the standard includes
//	Neuz.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"  

#include "Ship.h"

TCHAR	PROGRAM_NAME[128] = _T( "Neuz" );
TCHAR	NETWORK_LOG_NAME[128] = _T( "CLNetwork" );


CProject         prj;
CWorldMng  	     g_WorldMng;
CToolTip         g_toolTip;
CToolTip         g_toolTipSub1;
CToolTip         g_toolTipSub2;
CULLINFO         g_cullinfo;
CMover*          g_pPlayer;
CShip*			 g_pShip;				// Airship controlled by the player.
BYTE             g_bKeyTable[256];		// Key input table
BOOL             g_bSlotSwitchAboutEquipItem[ MAX_SLOT_ITEM ];		// Key press switches for equipped items
CModelObject*    g_pBipedMesh;
CD3DApplication* g_pD3dApp; 
CGameTimer       g_GameTimer;
FLTickCount       g_TickCount;
CFlyffEvent      g_eLocal;
ADDSMMODE        g_AddSMMode;
DWORD	         g_tmCurrent = 0;		// Current time for global use.
time_t		g_tCurrent;		//	time( NULL )
int		         g_nRenderCnt = 0;		// Variable counted once per render frame
int		         g_nProcessCnt = 0;		// Variable counted once per process.

#ifdef __BS_CONSOLE
DlgConsole g_Console;
#endif

std::vector< CString > g_vecEncryptedValidCertifierIP;

CNeuzApp         g_Neuz;                // At the very end

CGuildCombat1to1Mng g_GuildCombat1to1Mng;	//sun: 11, One-on-one guild war
