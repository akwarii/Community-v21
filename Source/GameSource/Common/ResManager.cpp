#include "StdAfx.h"
#include "ResManager.h"
#include "FLTable.h"

LPWNDCTRL WNDAPPLET::GetAt( DWORD dwWndId )
{
	LPWNDCTRL pWndCtrl = NULL;
	for( int i = 0; i < ptrCtrlArray.GetSize(); i++ )
	{
		pWndCtrl = (LPWNDCTRL) ptrCtrlArray.GetAt( i );
		if( pWndCtrl->dwWndId == dwWndId )
			return pWndCtrl;
	}
	return NULL;
}

CResManager::CResManager()
{
}

CResManager::~CResManager()
{
	Free();
}

void CResManager::Free()
{
	DWORD dwAppletId;
	LPWNDAPPLET LPWNDAPPLET;
	POSITION pos = m_mapWndApplet.GetStartPosition();
	while(pos)
	{
		m_mapWndApplet.GetNextAssoc( pos, (void*&)dwAppletId, (void*&)LPWNDAPPLET );
		for( int i = 0; i < LPWNDAPPLET->ptrCtrlArray.GetSize(); i++ )
			SAFE_DELETE_CONST( (LPWNDCTRL)LPWNDAPPLET->ptrCtrlArray.GetAt( i ) );
		SAFE_DELETE( LPWNDAPPLET );
	}
}

LPWNDAPPLET CResManager::GetAt( DWORD dwAppletId )
{
	LPWNDAPPLET LPWNDAPPLET = NULL;
	m_mapWndApplet.Lookup( (void*)dwAppletId, (void*&) LPWNDAPPLET );
	return LPWNDAPPLET;
}

LPWNDCTRL CResManager::GetAtControl( DWORD dwAppletId, DWORD dwCtrlId )
{
	LPWNDAPPLET lpWndApplet = GetAt( dwAppletId );
	if( lpWndApplet )
		return lpWndApplet->GetAt ( dwCtrlId );
	return NULL;
}

CString CResManager::GetLangApplet( CScript& scanner, LPWNDAPPLET lpWndApplet, BOOL bToolTip )
{
	CString string;
	scanner.GetToken();	// {
	scanner.GetToken();
	string	= scanner.token;
	scanner.GetToken();	// }

	return string;
}
CString CResManager::GetLangCtrl( CScript& scanner, LPWNDCTRL lpWndCtrl, BOOL bToolTip )
{

	CString string;
	scanner.GetToken();	// {
	scanner.GetToken();
	string	= scanner.token;
	scanner.GetToken();	// }

	return string;
}

BOOL CResManager::Load( LPCTSTR lpszWindows, LPCTSTR lpszControls )
{
	// Window/Windows.csv: one row per window; Window/Controls.csv: its controls in order
	FLTable kWindows;
	if( kWindows.Load( lpszWindows, { { "id", FLColumn::STRING, FLColumn::UNIQUE }, { "texture", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "default_image", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "tile", FLColumn::INT }, { "width", FLColumn::INT },
		{ "height", FLColumn::INT }, { "style", FLColumn::UINT }, { "d3d_format", FLColumn::INT }, { "title", FLColumn::STRING },
		{ "help", FLColumn::STRING } } ) == false )
		return FALSE;
	FLTable kControls;
	if( kControls.Load( lpszControls, { { "window", FLColumn::STRING }, { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "WTYPE_" },
		{ "id", FLColumn::STRING }, { "texture", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "tile", FLColumn::INT },
		{ "left", FLColumn::INT }, { "top", FLColumn::INT }, { "right", FLColumn::INT }, { "bottom", FLColumn::INT },
		{ "style", FLColumn::UINT }, { "visible", FLColumn::INT }, { "group", FLColumn::INT }, { "disabled", FLColumn::INT },
		{ "tab_stop", FLColumn::INT }, { "color_r", FLColumn::INT }, { "color_g", FLColumn::INT }, { "color_b", FLColumn::INT },
		{ "title", FLColumn::STRING }, { "tooltip", FLColumn::STRING } } ) == false )
		return FALSE;

	std::map< std::string, LPWNDAPPLET > mapByName;
	for( const FLRow& kRow : kWindows )
	{
		LPWNDAPPLET pWndApplet = new WNDAPPLET;
		pWndApplet->pWndBase		= NULL;
		pWndApplet->strDefine		= kRow.String( "id" ).c_str();
		pWndApplet->dwWndId			= CScript::GetDefineNum( pWndApplet->strDefine );
		pWndApplet->strTexture		= kRow.String( "texture" ).c_str();
		pWndApplet->strDefaultImg	= kRow.String( "default_image" ).c_str();
		pWndApplet->bTile			= kRow.Int( "tile" );
		pWndApplet->size.cx			= kRow.Int( "width" );
		pWndApplet->size.cy			= kRow.Int( "height" );
		pWndApplet->dwWndStyle		= kRow.UInt( "style" );
		pWndApplet->d3dFormat		= (D3DFORMAT)kRow.Int( "d3d_format" );
		pWndApplet->strTitle		= kRow.Text( "title" ).c_str();
		pWndApplet->strToolTip		= kRow.Text( "help" ).c_str();
		m_mapWndApplet.SetAt( (void*)pWndApplet->dwWndId, pWndApplet );
		mapByName[ kRow.String( "id" ) ] = pWndApplet;
	}

	for( const FLRow& kRow : kControls )
	{
		std::map< std::string, LPWNDAPPLET >::const_iterator it = mapByName.find( kRow.String( "window" ) );
		if( it == mapByName.end() )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: window %s is not in %s ]" ), lpszControls, static_cast< int >( kRow.Index() ) + 1, kRow.String( "window" ).c_str(), lpszWindows );
			continue;
		}
		LPWNDAPPLET pWndApplet = it->second;
		LPWNDCTRL pWndCtrl = new WNDCTRL;
		pWndCtrl->dwWndType		= kRow.Symbol( "type" );
		pWndCtrl->strDefine		= kRow.String( "id" ).c_str();
		for( int z = 0; z < pWndApplet->ptrCtrlArray.GetSize(); z++ )
		{
			if( ((LPWNDCTRL)pWndApplet->ptrCtrlArray.GetAt( z ) )->strDefine == pWndCtrl->strDefine )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: control %s appears twice in %s ]" ), lpszControls, static_cast< int >( kRow.Index() ) + 1, pWndCtrl->strDefine.GetString(), pWndApplet->strDefine.GetString() );
		}
		pWndCtrl->dwWndId		= CScript::GetDefineNum( pWndCtrl->strDefine );
		pWndCtrl->strTexture	= kRow.String( "texture" ).c_str();
		pWndCtrl->bTile			= kRow.Int( "tile" );
		pWndCtrl->rect.left		= kRow.Int( "left" );
		pWndCtrl->rect.top		= kRow.Int( "top" );
		pWndCtrl->rect.right	= kRow.Int( "right" );
		pWndCtrl->rect.bottom	= kRow.Int( "bottom" );
		pWndCtrl->dwWndStyle	= kRow.UInt( "style" );
		pWndCtrl->m_bVisible	= kRow.Int( "visible" );
		pWndCtrl->m_bGroup		= kRow.Int( "group" );
		pWndCtrl->m_bDisabled	= kRow.Int( "disabled" );
		pWndCtrl->m_bTabStop	= kRow.Int( "tab_stop" );
		pWndCtrl->m_nFontColorR	= kRow.Int( "color_r" );
		pWndCtrl->m_nFontColorG	= kRow.Int( "color_g" );
		pWndCtrl->m_nFontColorB	= kRow.Int( "color_b" );
		pWndCtrl->strTitle		= kRow.Text( "title" ).c_str();
		pWndCtrl->strToolTip	= kRow.Text( "tooltip" ).c_str();
		pWndApplet->ptrCtrlArray.Add( pWndCtrl );
	}

	return TRUE;
}
