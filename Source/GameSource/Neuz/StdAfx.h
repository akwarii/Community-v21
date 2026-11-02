#if !defined(AFX_STDAFX_H__A9DB83DB_A9FD_11D0_BFD1_444553540000__INCLUDED_)
#define AFX_STDAFX_H__A9DB83DB_A9FD_11D0_BFD1_444553540000__INCLUDED_
#pragma once 
#define POINTER_64 __ptr64

#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers
#define _WIN32_WINNT 0x0501
#define WINVER 0x0501
#define NTDDI_VERSION 0x05010000

#if	defined( _DLL ) && defined( _MT )
	#define	_AFXDLL
#endif

#define		__CLIENT
#define		_HAS_ITERATOR_DEBUGGING 0
   
// Windows or Standard        
#include <afxwin.h>      
#include <AFXTEMPL.H>        // MFC Automation classes  
#ifdef _xtrap
#include <xdebug>   
#endif
#include <winuser.h>    
#include <basetsd.h>  
#include <memory.h>  
#include <mmsystem.h>   
#include <string>   
#include <string.h> 
#include <stdio.h>  
#include <tchar.h>  
#include <time.h> 
#include <stdlib.h>
#include <process.h>

#include <afxdisp.h>        // MFC Automation classes

// STL 
#include <vector>
#include <list>
#include <map>
#include <string> 
#include <queue>

#ifndef	_DEBUG
#define	__FLLOG_EXCLUDE_DEBUG_TRACE
#endif


extern	TCHAR	PROGRAM_NAME[128];
extern	TCHAR	NETWORK_LOG_NAME[128];

#include <common/FLStringFunction.h>
#include <thread/FLCriticalSection.h>
#include <thread/FLAutoLock.h>
#include <logging/FLLogFacade.h>
#include <network/FLNetworkCommon.h>

// exception handler related 

#include "NeuzVersion.h"  
#include "VersionCommon.h"
#include "../all/Dekane.hpp"

#include "../CommonDefine/FLCommonLength.h"
#include "../CommonDefine/RefectoringDefine.h"
#include "../CommonDefine/FLResourceDefines.h"
#include "../CommonDefine/FLReturnStateCode.h"

#include "DefineCommon.h"
#include "Resource.h"    
#include "authorization.h" 

#pragma	warning( push )
#pragma warning( disable : 4819 )
// DirectX or 3D Core
#include <D3D9.h>
#include <dsound.h>
#include <dshow.h>

#include "dxutil.h"
#include "d3denumeration.h" 
#include "d3dsettings.h"
#include "d3dapp.h" 
#include "vutil.h"
#include "d3dfont.h"
#include "d3dutil.h"
#include "DSUtil.h"
#include "d3dx9math.h"
#pragma	warning( pop )

// _Network
#include "CmnHdr.h"
#include "ErrorCode.h"
#include "MsgHdr.h"
#include "tools.h"

#include "File.h"

#include "../Interface/AppDefine.h"
#include "../Network/Misc/Include/Misc.h"

// Resource
#include <define.h>
#include <defineAttribute.h>
#include <defineItemkind.h>
#include <defineEventArena.h>
#include <defineItemType.h>
#include <defineItemGrade.h>
#include <defineJob.h>
#include <defineWorld.h>
#include <defineText.h>
#include <defineSound.h>
#include <WndStyle.h>
#include <ResData.h>

#include "../CommonDefine/FLTm.h"
#include "../CommonDefine/FLFlyffConfig.h"
#include "../CommonDefine/FLFileCompare.h"
#include "../CommonDefine/FLCommonCount.h"
#include "../CommonDefine/FLMakeFileData.h"
#include "../CommonDefine/FLPacketStruct.h"
#include "../CommonDefine/FlyffCommonDefine.h"

#include "../CommonDefine/UTIL/FLKeyGenerator.h"

#include "../CommonDefine/Packet/FLPacketAllDefine.h"
#include "../CommonDefine/Packet/FLPacketItemUpgrade.h"

#include "../UnhandledException/ExceptionHandler.h"
#include "FLContentSwitch.h"
// MultiMedia
#include <atlbase.h> 
// Common
#include "Data.h"
#include "Timer.h"
#include "Scanner.h"
#include "Script.h"
#include "2DRender.h"
#include "TextureManager.h"
#include "SkyBox.h"
#include "patch.h"
#include "Project.h"
#include "path.h"
#include "landscape.h"
#include "xUtil3D.h"
#include "Graphic3D.h"
#include "Music.h"
#include "HwOption.h"
#include "yUtil.h"


//////////////////////////////////////////////////////////////////////////
//	spec
//////////////////////////////////////////////////////////////////////////
#include "../CommonDefine/Spec/FLSpecStruct.h"
#include "../CommonDefine/Spec/FLSpecManager.h"
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
// item container
#include "../CommonDefine/FLItemContainer.h"
//////////////////////////////////////////////////////////////////////////

#include "../Neuz/FLApplyItemEffect.h"

#include "TexturePool.h"	//gmpbigsun

// Model
#include "Model.h"
#include "Billboard.h"
#include "Material.h"
#include "Bone.h"
#include "Object3D.h"
#include "ModelObject.h"
#include "ModelMng.h"
#include "Particle.h"

// object
#include "Obj.h"
#include "Ctrl.h"
#include "Item.h"
#include "sfxbase.h"
#include "Mover.h"   
#include "Region.h"
//#include "Weather.h"
#include "Camera.h"
#include "Light.h"
#include "World.h"
#include "WorldMng.h"

#include "CreateObj.h"
#include "authorization.h"

// Interface
#include "EditString.h"      // CEditString extending CString
#include "ToolTip.h"         // Tooltip 
#include "ITheme.h"          // Class defining interface colors, skins, fonts, etc. 
#include "WndBase.h"         // Base window class, and various other controls (buttons, scrollbars, etc.) 
#include "WndControl.h"      // Various window controls (buttons, scrollbars, etc.)
#include "wndEditCtrl.h"     // Edit control, IME, text input
#include "WndItemCtrl.h"     // Various window controls (buttons, scrollbars, etc.)
#include "WndTradeCtrl.h"     // Various window controls (buttons, scrollbars, etc.)
#include "WndNeuz.h"         // Base class for Neuz-style window output 
#include "WndMessageBox.h"   // Message box, warning, exit, etc. 
#include "WndGuideSystem.h"
#include "WndTitle.h"        // Title window classes (Login, Character List, etc.)
#include "WndTaskBar.h"      // Task bar class related, menu, etc. 
#include "WndField.h"        // Field window classes (status, inventory, etc.)
#include "WndCommunication.h"// Field window classes (status, inventory, etc.)
#include "WndOption.h"       // Option related 
#include "WndOptionGame.h"	 // Game options
#include "WndDialog.h"       // Conversation  
#include "WndShop.h"         // Shop 
#include "WndMessengerSearch.h" // Messenger search window
#include "WndManager.h"      // Window manager 
#include "WndWorld.h"        // World window 
#include "WndGuild.h"			// Guild window
#include "WndRankGuild.h"		// Guild ranking
#include "WndRankInfo.h"
#include "WndRankWar.h"
#include "WndGuildVote.h"         // Guild vote window
#include "WndUpgradeBase.h"         // Refining window 

#include "FLColorManager.h"
#include "WndFontColorManager.h"

#include "FLShortcutKeyManager.h"


#ifdef __YCLOTH
#include "cloth.h"
#endif

// Application
#include "DialogMsg.h"
#include "Neuz.h"
#include <common/FLTickCount.h>
#include <common/FLStdFile.h>
#include "flyffevent.h"

// console
#ifdef __BS_CONSOLE
#include "Console.h"
#endif

#ifdef __BS_EFFECT_LUA
//#include "BsCommon.h"
#include "../CommonDefine/FLDeleter.h"
#endif

#include "GlobalTickManager.h"		//gmpbigsun( 20100713 )

#include "../Neuz/DPClient.h"

#define D3DDEVICE   g_Neuz.m_pd3dDevice


extern BYTE             g_bKeyTable[256]; // Key input table 
extern BOOL             g_bSlotSwitchAboutEquipItem[ MAX_SLOT_ITEM ];
extern CNeuzApp         g_Neuz        ; // Application class, DX3D framework 
extern CToolTip         g_toolTip     ; // Tooltip output 
extern CToolTip         g_toolTipSub1 ;
extern CToolTip         g_toolTipSub2 ;
extern CMover*          g_pPlayer     ; // Player object 
extern CWorldMng	    g_WorldMng    ;
extern CProject         prj;
extern CModelObject*    g_pBipedMesh;
extern CD3DApplication* g_pD3dApp;
extern CGameTimer       g_GameTimer;
extern CDPClient		g_DPlay;


struct CULLINFO
{
    D3DXVECTOR3 vecFrustum[8];    // corners of the view frustum
    D3DXPLANE planeFrustum[6];    // planes of the view frustum
};
extern CULLINFO     g_cullinfo;
extern FLTickCount	g_TickCount;
extern CFlyffEvent	g_eLocal; 
extern ADDSMMODE	g_AddSMMode;
extern DWORD		g_tmCurrent;	// Current time for global use.
extern int			g_nRenderCnt;	// Variable counted once per render frame
extern int			g_nProcessCnt;	// Variable counted once per process.

#include "GuildCombat1to1.h"						//sun: 11, One-on-one guild war
extern CGuildCombat1to1Mng g_GuildCombat1to1Mng;

#ifdef __BS_CONSOLE
extern DlgConsole g_Console;
#endif
extern std::vector< CString > g_vecEncryptedValidCertifierIP;

#include <crypto/FLRijndael.h>
#include <crypto/FLMD5.h>

inline int (WINAPIV* __snprintf)(char* buffer, size_t sizeOfBuffer, size_t count, const char* format ...) = _snprintf_s;
inline int (WINAPIV* __vsnprintf)(char*, size_t, const char*, va_list) = _vsnprintf;
inline int (WINAPIV* __vsnwprintf)(wchar_t*, size_t, const wchar_t*, va_list) = _vsnwprintf;


#endif 
