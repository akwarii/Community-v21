
#include "stdafx.h"
#include "WndGuildWarGiveUp.h"

/****************************************************
  WndId : APP_GUILD_WARGIVEUP - Surrender window
  CtrlId : WIDC_YES - Button
  CtrlId : WIDC_NO - Button
  CtrlId : WIDC_STATIC1 - Surrender in the guild war?
****************************************************/

CWndGuildWarGiveUp::CWndGuildWarGiveUp() 
{ 
} 
CWndGuildWarGiveUp::~CWndGuildWarGiveUp() 
{ 
} 
void CWndGuildWarGiveUp::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildWarGiveUp::OnInitialUpdate() 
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
BOOL CWndGuildWarGiveUp::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILD_WARGIVEUP, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Use when opening the window directly 
BOOL CWndGuildWarGiveUp::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndGuildWarGiveUp::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildWarGiveUp::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildWarGiveUp::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildWarGiveUp::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildWarGiveUp::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
	case WIDC_YES:
		// Send the surrender to the server.
		if( g_pPlayer )
			g_DPlay.SendSurrender( g_pPlayer->m_idPlayer );
		Destroy();
		break;
	case WIDC_NO:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
