#include "stdafx.h"
#include "WndPartyChangeTroup.h"
#include "WndManager.h"
#include "party.h"
extern	CParty g_Party;

/****************************************************
  WndId : APP_CHANGETROUP - Change party
  CtrlId : WIDC_STATIC1 - Change to an Advanced Party?
  CtrlId : WIDC_STATIC2 - Party name : 
  CtrlId : WIDC_EDIT1 - 
  CtrlId : WIDC_OK - Button
  CtrlId : WIDC_CANCEL - Button
****************************************************/

CWndPartyChangeName::CWndPartyChangeName() 
{ 
} 
CWndPartyChangeName::~CWndPartyChangeName() 
{ 
} 
void CWndPartyChangeName::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndPartyChangeName::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	if( 0 == strlen( g_pPlayer->m_szPartyName ) )
	{
		FLStrcpy( m_sParty, _countof( m_sParty ), prj.GetText(TID_GAME_PARTY_NAME) );
	}
	else
	{
		FLStrcpy( m_sParty, _countof( m_sParty ), g_pPlayer->m_szPartyName );
	}

	//sprintf( m_sParty, "Advanced Party" );
	
	CWndEdit *pEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT1 );
	pEdit->SetString( m_sParty );
	
	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 

// The window opens when this function is called for the first time.
BOOL CWndPartyChangeName::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_PARTYCHANGENAME, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndPartyChangeName::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndPartyChangeName::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndPartyChangeName::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndPartyChangeName::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndPartyChangeName::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_OK )
	{
		CWndEdit *pEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT1 );
		CString PartyName = pEdit->GetString();

		PartyName.TrimLeft();
		PartyName.TrimRight();
		LPCTSTR lpszString = PartyName;		
		if( PartyName.IsEmpty() == FALSE )
		{
			CHAR c = PartyName[ 0 ];

			if( PartyName.GetLength() < 4 || PartyName.GetLength() > 16 )	//sun: 10, __RULE_0615
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_RULE_0) ) );	//sun: 10, __RULE_0615
				return TRUE;
			}
			else
			if( IsDBCSLeadByte( c ) == FALSE && isdigit2( c ) ) 
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0012) ) );
//				g_WndMng.OpenMessageBox( _T( "The first character of the name cannot be a number." ) );
				return TRUE;
			}
			else
			{

				for( int i = 0; i < PartyName.GetLength(); i++ )
				{
					c = PartyName[ i ];
					// Be suspicious if it is not a digit or alphabet.
					if( IsDBCSLeadByte( c ) == TRUE ) 
					{
						CHAR c2 = PartyName[ ++i ];
						WORD word = ( ( c << 8 ) & 0xff00 ) | ( c2 & 0x00ff );
						if( g_xFlyffConfig->GetMainLanguage() == LANG_KOR )
						{
							if( IsHangul( word ) == FALSE ) 
							{
								g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0014) ) );
//								g_WndMng.OpenMessageBox( _T( "The name cannot contain Chinese characters or special characters." ) );
								return TRUE;
							}
						}
					}
					else
					if( g_xFlyffConfig->GetMainLanguage() != LANG_THA )
					{
						if( !IsCyrillic( c ) && ( isalnum( c ) == FALSE || iscntrl( c ) )  )
						{
							// It is not a special character either (i.e. a control character or one of !@#$%^&**()... )
							g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0013) ) );
//							g_WndMng.OpenMessageBox( _T( "The name cannot contain control characters, spaces, or special characters." ) );
							return TRUE;
						}
					}
				}
			}

			if( prj.IsInvalidName( PartyName ) 
				|| prj.IsAllowedLetter( PartyName ) == FALSE	//sun: 10, __RULE_0615
				)
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0020) ) );
				return TRUE;
			}

			FLStrcpy( m_sParty, _countof( m_sParty ), PartyName );
			if( 0 == strcmp( m_sParty, prj.GetText(TID_GAME_PARTY_NAME ) ) )
			{
			}
			else
			{
				g_DPlay.SendChangeTroup( TRUE, m_sParty );
				Destroy();			
			}
			
		}
		else
		{
			// "Enter a name of at least 3 and at most 16 characters."
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_RULE_0) ) );	//sun: 10, __RULE_0615
			return TRUE;
		}
	}
	else if( nID == WIDC_CANCEL )
	{
		Destroy();
//		g_WndMng.OpenMessageBox( _T( "You must set an Advanced Party name." ) );
	}
/*	else if( nID == WTBID_CLOSE )
	{
		g_WndMng.OpenMessageBox( _T( "You must set an Advanced Party name." ) );
//		SAFE_DELETE( g_WndMng.m_pWndPartyChangeName );
//		g_WndMng.m_pWndPartyChangeName = new CWndPartyChangeName;
//		g_WndMng.m_pWndPartyChangeName->Initialize( );	
		return FALSE;
	}
*/
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

//--------------------------------------------------------------------------------------------------------------------

CWndPartyChangeTroup::CWndPartyChangeTroup() 
{ 
	m_WndPartyChangeName = NULL;
} 
CWndPartyChangeTroup::~CWndPartyChangeTroup() 
{ 
	SAFE_DELETE( m_WndPartyChangeName );
} 

void CWndPartyChangeTroup::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndPartyChangeTroup::OnInitialUpdate() 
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
// The window opens when this function is called for the first time.
BOOL CWndPartyChangeTroup::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_CHANGETROUP, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndPartyChangeTroup::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndPartyChangeTroup::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndPartyChangeTroup::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndPartyChangeTroup::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndPartyChangeTroup::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_OK )
	{
		SAFE_DELETE( m_WndPartyChangeName );
		m_WndPartyChangeName = new CWndPartyChangeName;
		m_WndPartyChangeName->Initialize( );

		Destroy();		
	}
	else if( nID == WIDC_CANCEL )
	{
		Destroy();
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

//------------------------------------------------------------------------------------------------
// Confirmation window when leaving the party
//------------------------------------------------------------------------------------------------
/****************************************************
WndId : APP_PARTYLEAVE_CONFIRM - Confirm party leave
CtrlId : WIDC_EDIT1 - 
CtrlId : WIDC_YES - Yes
CtrlId : WIDC_NO - Button
****************************************************/

CWndPartyLeaveConfirm::CWndPartyLeaveConfirm() 
{ 
} 
CWndPartyLeaveConfirm::~CWndPartyLeaveConfirm() 
{ 
} 
void CWndPartyLeaveConfirm::SetLeaveId( u_long uidPlayer )
{
	uLeaveId = uidPlayer;

	CWndEdit* pWndEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT1 );
	if( g_pPlayer->m_idPlayer == uLeaveId )
	{
		// I leave myself
		pWndEdit->SetString( prj.GetText( TID_DIAG_0084 ) );
	}
	else
	{
		// Leave selected by the leader
		pWndEdit->SetString( prj.GetText( TID_DIAG_0085 ) );
	}
	pWndEdit->EnableWindow( FALSE );
}
void CWndPartyLeaveConfirm::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndPartyLeaveConfirm::OnInitialUpdate() 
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
// The window opens when this function is called for the first time.
BOOL CWndPartyLeaveConfirm::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_PARTYLEAVE_CONFIRM, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
Used when opening the window directly 
BOOL CWndPartyLeaveConfirm::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
CRect rectWindow = m_pWndRoot->GetWindowRect(); 
CRect rect( 50 ,50, 300, 300 ); 
SetTitle( _T( "title" ) ); 
return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndPartyLeaveConfirm::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndPartyLeaveConfirm::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndPartyLeaveConfirm::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndPartyLeaveConfirm::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndPartyLeaveConfirm::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_NO || nID == WTBID_CLOSE ) // Cancel
	{
		Destroy( );
	}
	else if ( nID == WIDC_YES )
	{
		g_DPlay.SendRemovePartyMember( g_pPlayer->m_idPlayer, uLeaveId );
		Destroy( );
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
