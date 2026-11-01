#include "stdafx.h"
#include "WndGuildName.h"
#include "WndManager.h"

/****************************************************
  WndId : APP_GUILDNAME - Guild name setting window
  CtrlId : WIDC_EDIT1 - 
  CtrlId : WIDC_STATIC1 - Please enter the guild name.
  CtrlId : WIDC_OK - Button
  CtrlId : WIDC_CANCEL - Button
****************************************************/

CWndGuildName::CWndGuildName() 
{ 
	m_nId	= 0xff;
} 
CWndGuildName::~CWndGuildName() 
{ 
} 

void CWndGuildName::OnDraw( C2DRender* p2DRender ) 
{ 
	if( g_WndMng.m_bAllAction == FALSE )
	{
		CRect rectRoot = m_pWndRoot->GetLayoutRect();
		CRect rectWindow = GetWindowRect();
		CPoint point( rectRoot.right - rectWindow.Width(), 110 );
		Move( point );
		MoveParentCenter();		
	}
} 
void CWndGuildName::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	CGuild* pGuild = g_pPlayer->GetGuild();
	if( pGuild )
	{
		CWndEdit *pWndEdit = (CWndEdit *)GetDlgItem( WIDC_EDIT1 );
		pWndEdit->SetString( pGuild->m_szGuild );		// Put the default name in the edit box.
	}
	else
	{
		Destroy();
	}

	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildName::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILDNAME, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndGuildName::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildName::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildName::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildName::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildName::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_OK )
	{
		CWndEdit *pWndEdit = (CWndEdit *)GetDlgItem( WIDC_EDIT1 );
		LPCTSTR szName = pWndEdit->GetString();

		// Put the code that sends szName to the server here.
		CString strGuild = szName;
		strGuild.TrimLeft();
		strGuild.TrimRight();
		CHAR c = strGuild.GetAt( 0 );
		
		int nLength = strGuild.GetLength();
		if( nLength < 3 || nLength > 32 )
		{
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0011) ) );
			//				g_WndMng.OpenMessageBox( _T( "Enter a name of 3 to 16 characters." ) );
			return TRUE;
		}
		else
		if( isdigit2( c ) && !IsDBCSLeadByte( strGuild.GetAt( 0 ) ) )
		{
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0012) ) );
			//				g_WndMng.OpenMessageBox( _T( "The first character of the name cannot be a digit." ) );
			return TRUE;
		}
		else
		for( int i = 0; i < strGuild.GetLength(); i++ )
		{
			c = strGuild.GetAt( i );
			// Be suspicious if it is not a digit or alphabet.
			if( IsDBCSLeadByte( c ) == TRUE ) 
			{
				CHAR c2 = strGuild.GetAt( ++i );
				WORD word = ( ( c << 8 ) & 0xff00 ) | ( c2 & 0x00ff );
				if( g_xFlyffConfig->GetMainLanguage() == LANG_KOR )
				{
					if( IsHangul( word ) == FALSE ) 
					{
						g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0014) ) );
						return TRUE;
					}
				}
			}
			else
			if( !IsCyrillic( c ) && ( isalnum( c ) == FALSE || iscntrl( c ) )  )
			{
				// It is not a special character either (i.e. a control or !@#$%^&**()... character)
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0013) ) );
				return TRUE;
			}
		}

		if( prj.IsInvalidName( szName ) 
			|| prj.IsAllowedLetter( szName ) == FALSE	//sun: 10, __RULE_0615
			)
		{
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0020) ) );
			return TRUE;
		}

		if( m_nId == 0xff )
			g_DPlay.SendGuildSetName( (LPCSTR)strGuild );
		else
			g_DPlay.SendQuerySetGuildName( (LPCSTR)strGuild, m_nId );

		Destroy();
	}
	else if( nID == WIDC_CANCEL || nID == WTBID_CLOSE )
	{
		if( g_WndMng.m_bAllAction == FALSE )
			return TRUE;

		Destroy();
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 


/****************************************************
  WndId : APP_GUILD_NICKNAME - Guild nickname assignment
  CtrlId : WIDC_OK - OK
  CtrlId : WIDC_CANCEL - Cancel
  CtrlId : WIDC_STATIC1 - Please enter the nickname to assign.
  CtrlId : WIDC_EDIT1 - 
****************************************************/

CWndGuildNickName::CWndGuildNickName() 
{ 
	m_idPlayer = 0;
} 
CWndGuildNickName::~CWndGuildNickName() 
{ 
} 
void CWndGuildNickName::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildNickName::OnInitialUpdate() 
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
BOOL CWndGuildNickName::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILD_NICKNAME, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndGuildNickName::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildNickName::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildNickName::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildNickName::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildNickName::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{
	if( nID == WIDC_OK )
	{
		CWndEdit *pEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT1 );
		CString strNickName = pEdit->GetString();
		
		strNickName.TrimLeft();
		strNickName.TrimRight();
		LPCTSTR lpszString = strNickName;
		if( strNickName.IsEmpty() == FALSE )
		{
			CHAR c = strNickName[ 0 ];
			
			int nLength = strNickName.GetLength();
		
			int nMaxLen = 0;
			int nMinLen = 0;

			// Korean nicknames can be 3~12 characters...
			{
				nMinLen = 2;
				nMaxLen = 12;
			}
									
			if( nLength < nMinLen || nLength > nMaxLen )
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0011_01) ) );
//				g_WndMng.OpenMessageBox( _T( "Enter a name of 3 to 16 characters." ) );
				return TRUE;
			}
			else
			if( IsDBCSLeadByte( c ) == FALSE && isdigit2( c ) ) 
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0012) ) );
//				g_WndMng.OpenMessageBox( _T( "The first character of the name cannot be a digit." ) );
				return TRUE;
			}
			else
			{
				for( int i = 0; i < strNickName.GetLength(); i++ )
				{
					c = strNickName[ i ];
					// Be suspicious if it is not a digit or alphabet.
					if( IsDBCSLeadByte( c ) == TRUE ) 
					{
						CHAR c2 = strNickName[ ++i ];
						WORD word = ( ( c << 8 ) & 0xff00 ) | ( c2 & 0x00ff );
						if( g_xFlyffConfig->GetMainLanguage() == LANG_KOR )
						{
							if( IsHangul( word ) == FALSE ) 
							{
								g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0014) ) );
								return TRUE;
							}
						}
					}
					else
						if( !IsCyrillic( c ) && ( isalnum( c ) == FALSE || iscntrl( c ) )  )
						{
							// It is not a special character either (i.e. a control or !@#$%^&**()... character)
							g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0013) ) );
							return TRUE;
						}
				}

			}
			
			if( prj.IsInvalidName( strNickName ) 
				|| prj.IsAllowedLetter( strNickName ) == FALSE	//sun: 10, __RULE_0615
				)
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0020) ) );
				//				g_WndMng.OpenMessageBox( _T( "This name cannot be used" ) );
				return TRUE;
			}
			CGuild* pGuild = g_pPlayer->GetGuild();
			if( pGuild )
			{
				CGuildMember* pGuildMember = pGuild->GetMember( g_pPlayer->m_idPlayer );
				if( pGuildMember )
				{
					if( strcmp( pGuildMember->m_szAlias, strNickName ) )
					{
						g_DPlay.SendGuildNickName( m_idPlayer, strNickName );
						Destroy();	
					}
				}
			}
		}
		else
		{
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0011) ) );
		}
	}
	else if( nID == WIDC_CANCEL )
	{
		Destroy();
		//		g_WndMng.OpenMessageBox( _T( "You must set the Advanced Party name." ) );
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}