#include "stdafx.h"
#include "WndPartyConfirm.h"

/****************************************************
  WndId : APP_PARTY_CONFIRM - party confirm
  CtrlId : WIDC_YES - yes
  CtrlId : WIDC_NO - No
  CtrlId : WIDC_STATIC1 - Static
****************************************************/

CWndPartyConfirm::CWndPartyConfirm() 
{ 
	m_uLeader = m_uMember = 0;
	m_szLeaderName[ 0 ] = '\0';
	m_szMemberName[ 0 ] = '\0';
	bTroup = FALSE;
} 
CWndPartyConfirm::~CWndPartyConfirm() 
{ 
} 

void CWndPartyConfirm::SetMember( u_long uLeader, LONG nLLevel, LONG nLJob, DWORD dwLSex, u_long uMember, LONG nMLevel, LONG nMJob, DWORD dwMSex, char * szLName, BOOL bTroupbuf )
{
	m_uLeader = uLeader;
	m_nLeaderLevel = nLLevel;
	m_nLeaderJob = nLJob;
	m_dwLeaderSex = dwLSex;
	m_uMember = uMember;
	m_nMemberLevel = nMLevel;
	m_nMemberJob = nMJob;
	m_dwMemberSex = dwMSex;
	FLStrcpy( m_szLeaderName, _countof( m_szLeaderName ), szLName );
	bTroup = bTroupbuf;
}

void CWndPartyConfirm::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndPartyConfirm::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Write your code here

	CWndText* pWndText = (CWndText*)GetDlgItem( WIDC_TEXT1 );
//	CWndStatic* pWndStatic;
//	pWndStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC1 );
	CString strTemp;
	strTemp.Format(_T(prj.GetText(TID_DIAG_0072)),m_szLeaderName); // Change this to change the message
//	strTemp.Format(_T("%s invites you to the party. Do you want to join?"),m_szLeaderName); // Change this to change the message
	pWndText->SetString( strTemp );
//	pWndStatic->SetTitle(strTemp); 
	
	// Part that moves the window to the center.
	/*
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
	*/
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( ( rectRoot.right - rectWindow.Width() ) / 2, 70 );
	Move( point );	
} 
// The window opens the first time this function is called.
BOOL CWndPartyConfirm::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_PARTY_CONFIRM, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  Used when opening the window directly 
BOOL CWndPartyConfirm::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndPartyConfirm::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndPartyConfirm::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndPartyConfirm::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndPartyConfirm::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndPartyConfirm::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_YES ) 
	{
		// Add the accept handling here
		if( bTroup == FALSE ) // One-off party
		{
			g_DPlay.SendAddPartyMember( m_uLeader, m_nLeaderLevel, m_nLeaderJob, m_dwLeaderSex, m_uMember, m_nMemberLevel, m_nMemberJob, m_dwMemberSex );		
		}
		Destroy();	// Changed to manual destroy -XUZHU- 09/16
	}
	else if(nID==WIDC_NO || nID==WTBID_CLOSE)
	{
		// Add the reject handling here
		g_DPlay.SendPartyMemberCancle( m_uLeader, m_uMember );
		Destroy();	// Changed to manual destroy -XUZHU- 09/16
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

