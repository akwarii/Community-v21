// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__62EF877B_D6C5_4541_B5DA_F06125586A92__INCLUDED_)
#define AFX_STDAFX_H__62EF877B_D6C5_4541_B5DA_F06125586A92__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

// STL 
//#pragma warning(disable:4786)
#include <vector>
#include <list>
#include <map>
#include <string> 
#include <queue>
#include <iostream>

using namespace std;


//#include <winsock2.h>

typedef	__int64	EXPINTEGER;
typedef	double	EXPFLOAT;

#include "defineCommon.h"
#include "Version.h"

typedef map< string, void* > CMapStrToPtr;
typedef CMapStrToPtr::value_type MapStrToPtrType;
typedef CMapStrToPtr::iterator MapStrToPtrItor;


#include <d3d9.h>
#include <d3dx9.h>
#include <dxerr9.h>
#include <stdio.h>
#include <mmsystem.h>

#include "..\UnhandledException\ExceptionHandler.h"

#include "..\DirectX\dxutil.h"
#include "..\DirectX\d3denumeration.h"
#include "..\DirectX\d3dsettings.h"
#include "..\DirectX\d3dutil.h"
#include "..\DirectX\d3dapp.h"
#include "..\DirectX\d3dfont.h"
#include "..\DirectX\dsutil.h"

//#include "d3dutil.h"
#include "..\Common\xuzhu.h"
#include "..\Common\Project.h"
#include "..\Common\Model.h"
#include "..\Common\ModelGlobal.h"
#include "..\Common\bone.h"
#include "..\Common\Object3D.h"
#include "..\Common\ModelObject.h"
#include "..\Common\Material.h"
#include "..\Common\xUtil.h"
#include "..\Common\xUtil3D.h"
#include "..\Common\Timer.h"
#include "..\Common\vutil.h"
#include "..\Common\data.h"
#include "..\Common\path.h"
#include "..\Common\script.h"
#include "..\Common\file.h"

#include "..\Common\file.h"

#include "..\Resource\define.h"
#include "ProjectCmn.h"

#include "Resource.h"
#include "Tool.h"
#include "Graphic2D.h"
#include "Graphic3D.h"

#include <assert.h>

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__62EF877B_D6C5_4541_B5DA_F06125586A92__INCLUDED_)
