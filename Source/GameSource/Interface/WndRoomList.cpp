

#include "StdAfx.h"
#include "WndRoomList.h"
#include "playerdata.h"

//sun: 13, Housing system
/****************************************************
  WndId : APP_MINIROOM_LIST - Mini room list
  CtrlId : WIDC_BUTTON1 - Button
  CtrlId : WIDC_BUTTON2 - Button
  CtrlId : WIDC_BUTTON3 - Button
  CtrlId : WIDC_LISTBOX1 - Listbox
  CtrlId : WIDC_TEXT1 - List of characters in mini rooms that can currently be entered.
****************************************************/

CWndRoomList::CWndRoomList() 
{ 
} 
CWndRoomList::~CWndRoomList() 
{ 
	
} 
void CWndRoomList::OnDraw( C2DRender* p2DRender ) 
{ 
} 

void CWndRoomList::Refresh()
{
	// Refresh the list
	CWndListBox*				pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	std::vector<DWORD>::iterator		iter		= CHousing::GetInstance()->m_vecVisitable.begin();
	int							nIndex		= 0;
	
	pWndListBox->ResetContent();
	
	for(;iter != CHousing::GetInstance()->m_vecVisitable.end(); ++iter)
	{
		PlayerData* pPlayerData	= CPlayerDataCenter::GetInstance()->GetPlayerData(*iter);
		if(pPlayerData)
		{
			CString	strName;
			strName.Format("%d. %s", nIndex + 1, pPlayerData->szPlayer);
			pWndListBox->AddString(strName);
			pWndListBox->SetItemData(nIndex, *iter);
			++nIndex;
		}
	}
}

void CWndRoomList::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	CHousing::GetInstance()->m_vecVisitable.clear();
	g_DPlay.SendHousingReqVisitableList();

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->m_nSelectColor = D3DCOLOR_ARGB(255, 255, 0, 0);

	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function the first time opens the window.
BOOL CWndRoomList::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_MINIROOM_LIST, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Used when opening the window directly 
BOOL CWndRoomList::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndRoomList::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndRoomList::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndRoomList::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndRoomList::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndRoomList::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	switch(nID)
	{
		case WIDC_BUTTON1:// ok button
			if(pWndListBox->GetCurSel() >= 0)
			{
				
				DWORD dwID = pWndListBox->GetItemData(pWndListBox->GetCurSel());
				if(dwID >= 0)
					g_DPlay.SendHousingVisitRoom(dwID);
				Destroy();
			}
			break;

		case WIDC_BUTTON2:// refresh button
			g_DPlay.SendHousingReqVisitableList();
			break;

		case WIDC_BUTTON3:// cancel button
			Destroy();
			break;
	};

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
