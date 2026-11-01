#include "stdafx.h"
#include "WndMessengerSearch.h"

#include "../Neuz/dpCertified.h"
extern	CDPCertified	g_dpCertified;

#include "../Common/FLServerDescription.h"

/****************************************************
  WndId : APP_MESSENGER_SEARCH - User search
  CtrlId : WIDC_STATIC_ID - ID search
  CtrlId : WIDC_EDIT_ID - 
  CtrlId : WIDC_STATIC_SERVER - Search by server
  CtrlId : WIDC_COMBOBOX_SERVER - 
  CtrlId : WIDC_STATIC_SEX - Search by gender
  CtrlId : WIDC_RADIO_MALE - Male
  CtrlId : WIDC_RADIO_FEMALE - Female
  CtrlId : WIDC_BUTTON_OK - Button
  CtrlId : WIDC_BUTTON_CANCLE - Button
  CtrlId : WIDC_LIST - 
****************************************************/

CWndMessengerSearch::CWndMessengerSearch() 
{ 
} 
CWndMessengerSearch::~CWndMessengerSearch() 
{ 
} 
void CWndMessengerSearch::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndMessengerSearch::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	CWndComboBox* pWndComboBox = (CWndComboBox*)GetDlgItem( WIDC_COMBOBOX_SERVER );
	
	CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_LIST );
	WTCITEM tabTabItem;
	
	m_wndFriend.Create( WLVS_ICON, CRect( 0, 0, 250, 250 ), pWndTabCtrl, 11 );
	m_wndFriend.AddWndStyle( WBS_NODRAWFRAME );
//	m_wndFriend.InitItem( g_pPlayer->m_nJob, g_pPlayer->m_nJob, g_pPlayer->m_aJobSkill, APP_MESSENGER_SEARCH );

	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;
	tabTabItem.pszText = prj.GetText(TID_APP_COMMUNITY_FRIEND);//"Friend";
	tabTabItem.pWndBase = &m_wndFriend;
	pWndTabCtrl->InsertItem( 0, &tabTabItem );

	// Fill in per-server list
	pWndComboBox->AddString( "All Server" );

	ServerDescVec vecServerDesc;
	g_pServerDescription->GetAllServerDescription( &vecServerDesc );

	for( ServerDescCItr kCItr = vecServerDesc.begin(); kCItr != vecServerDesc.end(); ++kCItr )
	{
		if( kCItr->dwParentID == g_Neuz.m_dwSys )
		{
			pWndComboBox->AddString( kCItr->szName );
		}
	}
	pWndComboBox->SetCurSel( 0 );


	// Male / Female / All
	CWndButton* pWndButton[ 3 ];
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_RADIO_MALE );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_RADIO_FEMALE );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_RADIO_ALL );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ 2 ]->SetCheck( TRUE );
	nSexSearch = 3;
	
	

	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// The window opens when this function is called for the first time.
BOOL CWndMessengerSearch::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_MESSENGER_SEARCH, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Used when opening the window directly 
BOOL CWndMessengerSearch::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndMessengerSearch::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndMessengerSearch::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndMessengerSearch::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndMessengerSearch::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndMessengerSearch::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch(nID)
	{
		case WIDC_BUTTON_OK:
			{
				CWndComboBox* pWndComboBox = (CWndComboBox*)GetDlgItem( WIDC_COMBOBOX_SERVER );
				CWndEdit* pWndEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT_ID );
				int nSelect = pWndComboBox->GetCurSel();
				CString strId = pWndEdit->GetString();
				if( strId.GetLength() < MAX_PATH )
					m_wndFriend.SetSearch( nSelect, nSexSearch, strId );
			}
			break;
		case WIDC_BUTTON_CANCLE:
			{
				Destroy();
			}
			break;
		case WIDC_RADIO_MALE:
			{
				nSexSearch = 0;
			}
			break;
		case WIDC_RADIO_FEMALE:
			{
				nSexSearch = 1;
			}
			break;
		case WIDC_RADIO_ALL:
			{
				nSexSearch = 3;
			}
			break;
		default:
			break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

