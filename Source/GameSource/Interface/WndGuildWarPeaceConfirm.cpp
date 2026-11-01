
#include "stdafx.h"
#include "WndGuildWarPeaceConfirm.h"

/****************************************************
  WndId : APP_GUILD_WARPEACECONFIRM - Truce approval window
  CtrlId : WIDC_YES - Yes
  CtrlId : WIDC_NO - No
  CtrlId : WIDC_STATIC1 - A truce request has arrived.
  CtrlId : WIDC_STATIC2 - Approve?
****************************************************/

CWndGuildWarPeaceConfirm::CWndGuildWarPeaceConfirm() 
{ 
} 
CWndGuildWarPeaceConfirm::~CWndGuildWarPeaceConfirm() 
{ 
} 
void CWndGuildWarPeaceConfirm::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildWarPeaceConfirm::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	

	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildWarPeaceConfirm::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILD_WARPEACECONFIRM, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Use when opening the window directly 
BOOL CWndGuildWarPeaceConfirm::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndGuildWarPeaceConfirm::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildWarPeaceConfirm::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildWarPeaceConfirm::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildWarPeaceConfirm::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildWarPeaceConfirm::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
	case WIDC_YES:
		// Send the truce acceptance to the server.
		if( g_pPlayer )
			g_DPlay.SendAcptTruce( g_pPlayer->m_idPlayer );
		Destroy();
		break;
	case WIDC_NO:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

