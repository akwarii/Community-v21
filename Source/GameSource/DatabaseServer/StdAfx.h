#if !defined(AFX_STDAFX_H__A9DB83DB_A9FD_11D0_BFD1_444553540000__INCLUDED_)
#define AFX_STDAFX_H__A9DB83DB_A9FD_11D0_BFD1_444553540000__INCLUDED_
#pragma once

#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers
#define	_WIN32_WINNT	0x0501
#define	WINVER			0x0501

#if	defined( _DLL ) && defined( _MT )
	#define	_AFXDLL
#endif

#define __DBSERVER

#pragma warning( disable : 6262 )

#include <afx.h>
#include <afxwin.h>
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPO


#pragma	warning( push )
#pragma warning( disable : 4819 )
#include <d3dx9math.h>
#pragma	warning( pop )
#include <mmsystem.h>

#include <map>
#include <set>
#include <string>
#include <vector>

//#define	FLASSERT_ENABLE
//#define	FLASSERT_HOOKER_ENABLE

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


#include "VersionCommon.h"
#include "../all/Dekane.hpp"
#include "../CommonDefine/RefectoringDefine.h"
#include "..\CommonDefine\FLResourceDefines.h"

#include <DefineCommon.h>
#include <CmnHdr.h>

#include "..\CommonDefine\FLCommonLength.h"
#include "..\CommonDefine\FLFlyffConfig.h"
#include "..\CommonDefine\FlyffCommonDefine.h"
#include "..\CommonDefine\FLPacketStruct.h"
#include "../CommonDefine/Packet/FLPacketAllDefine.h"
#include "..\Common\FLContentSwitch.h"
#include "../Common/FLCommonCheck.h"
#include "..\CommonDefine\FLReturnStateCode.h"

#include <vutil.h>
#include <dxutil.h>
#include <xUtil.h>
#include <path.h>
#include <define.h>
#include <defineNeuz.h>
#include <defineJob.h>
#include <defineAttribute.h>
#include <defineWorld.h>
#include <ResData.h>


#include <data.h>
#include <defineItemKind.h>
#include <defineItemGrade.h>
#include <defineItemType.h>
#include <file.h>
#include <authorization.h>
#include <scanner.h>
#include <scriptdialog.h>
#include "project.h"
#include <timer.h>
#include <d3dfont.h>
#include <Query.h>
#include <defineLanguage.h>


//////////////////////////////////////////////////////////////////////////
// script file manager
#include "../CommonDefine/FLScriptFileManager.h"
//////////////////////////////////////////////////////////////////////////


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


//////////////////////////////////////////////////////////////////////////
// Item Log
#include "../CommonDefine/Log/FLItemLogStruct.h"
//////////////////////////////////////////////////////////////////////////



#include <DbManager.h>
#include <buyinginfo.h>




extern	HWND	hMainWnd;
extern	HINSTANCE	g_hInstance;

typedef	struct	AppInfo
{
	DWORD	dwSys;
	DWORD	dwId;		// server id
	int		nSerialNumberStatus;	// Serial number state variable (if smaller than this value, a serial number must be newly allocated.)
}	APP_INFO, *LPAPP_INFO;

extern	char	DSN_NAME_CHARACTER01[260];
extern	char	DB_ADMIN_ID_CHARACTER01[260];
extern	char	DSN_NAME_LOG[260];
extern	char	DB_ADMIN_ID_LOG[260];

#ifdef __S1108_BACK_END_SYSTEM
extern	char	DSN_NAME_BACKSYSTEM[260];
extern	char	DB_ADMIN_ID_BACKSYSTEM[260];
#endif // __S1108_BACK_END_SYSTEM

extern	char	DSN_NAME_ITEMUPDATE[260];
extern	char	DB_ADMIN_ID_ITEMUPDATE[260];


struct	T_SLOT_ACTION_FLAG
{
	bool	bNotCreate;	// Cannot create
	bool	bNotDelete;	// Cannot delete
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__A9DB83DB_A9FD_11D0_BFD1_444553540000__INCLUDED_)
