
#include "StdAfx.h"
#include "WndQuitRoom.h"

//sun: 13, Housing system
/****************************************************
  WndId : APP_QUIT_ROOM - Mini room
  CtrlId : WIDC_STATIC1 - Do you want to leave the mini room?
  CtrlId : WIDC_BUTTON1 - Button
  CtrlId : WIDC_BUTTON2 - Button
****************************************************/

CWndQuitRoom::CWndQuitRoom() 
{ 
} 
CWndQuitRoom::~CWndQuitRoom() 
{ 
} 
void CWndQuitRoom::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndQuitRoom::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	

	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function the first time opens the window.
BOOL CWndQuitRoom::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_QUIT_ROOM, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Used when opening the window directly 
BOOL CWndQuitRoom::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndQuitRoom::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndQuitRoom::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndQuitRoom::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndQuitRoom::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndQuitRoom::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch(nID)
	{
		case WIDC_BUTTON1:// ok button
			g_DPlay.SendHousingGoOut();
			Destroy();
			break;

		case WIDC_BUTTON2:// cancel button
			Destroy();
			break;
	};
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
