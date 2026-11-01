#include "stdafx.h"
#include "WndGuildTabInfo.h"
#include "WndManager.h"
#include "MsgHdr.h"
#include "playerdata.h"	//sun: 11, character info integration
#include "guild.h"
extern	CGuildMng	g_GuildMng;
#include "eveschool.h"
extern CGuildCombat g_GuildCombatMng;

/****************************************************
  WndId : APP_GUILD_DISMISS
****************************************************/
CWndGuildDisMiss::CWndGuildDisMiss() 
{ 
} 
CWndGuildDisMiss::~CWndGuildDisMiss() 
{ 
} 
void CWndGuildDisMiss::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildDisMiss::OnInitialUpdate() 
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
BOOL CWndGuildDisMiss::Initialize( CWndBase* pWndParent ) 
{ 
	LPWNDAPPLET lpWndApplet = m_resMng.GetAt ( APP_GUILD_DISMISS );
	CRect rect = CRect( 0, 0, lpWndApplet->size.cx, lpWndApplet->size.cy );
	return CWndNeuz::Create( /*WBS_THICKFRAME |*/ WBS_MOVE | WBS_SOUND | WBS_CAPTION | WBS_MODAL, rect, pWndParent, APP_GUILD_DISMISS ); 
} 

BOOL CWndGuildDisMiss::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildDisMiss::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildDisMiss::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildDisMiss::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildDisMiss::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
		case WIDC_YES:
			{
				if( g_GuildCombatMng.m_bRequest )
					g_WndMng.OpenMessageBox( prj.GetText( TID_GAME_GUILDCOMBAT_NOT_DISSOLVE_GUILD ) );	// "Needs fixing: a guild that applied for guild battle cannot be disbanded" );
				else
					g_DPlay.SendDestroyGuild( g_pPlayer->m_idPlayer );
				Destroy();
			}
			break;
		case WIDC_NO:
			{
				Destroy();
			}
			break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 



/****************************************************
  WndId : APP_GUILD_NOTICE
****************************************************/
CWndGuildNotice::CWndGuildNotice() 
{ 
} 
CWndGuildNotice::~CWndGuildNotice() 
{ 
} 
void CWndGuildNotice::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildNotice::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	// Code here
	CGuild* pGuild = g_pPlayer->GetGuild();
	if( pGuild )
	{
		CWndEdit* pNotice = (CWndEdit*) GetDlgItem( WIDC_EDIT1 );
		pNotice->AddWndStyle( EBS_WANTRETURN );
		pNotice->AddWndStyle( EBS_AUTOVSCROLL );
		
		LPWNDCTRL pWndCtrl = GetWndCtrl( WIDC_EDIT1 );
		if(pWndCtrl)
			pNotice->SetWndRect(pWndCtrl->rect);

		pNotice->SetString( pGuild->m_szNotice );		// Output notice.
	}
		
/*	pNotice->EnableModeChange( FALSE );
	//pNotice->AddWndStyle( WBS_NODRAWFRAME );
	pNotice->SetTabStop( TRUE );
	pNotice->SetString( "Notice" );
	pNotice->SetFocus(); */
	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildNotice::Initialize( CWndBase* pWndParent ) 
{ 
	LPWNDAPPLET lpWndApplet = m_resMng.GetAt ( APP_GUILD_NOTICE );
	CRect rect = CRect( 0, 0, lpWndApplet->size.cx, lpWndApplet->size.cy );
	return CWndNeuz::Create( /*WBS_THICKFRAME |*/ WBS_MOVE | WBS_SOUND | WBS_CAPTION | WBS_MODAL, rect, pWndParent, APP_GUILD_NOTICE ); 
} 

BOOL CWndGuildNotice::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildNotice::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildNotice::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildNotice::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildNotice::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndEdit* pNotice = (CWndEdit*) GetDlgItem( WIDC_EDIT1 );

	switch( nID )
	{
	case WIDC_BUTTON2:		// Start notice
		{
			LPCTSTR szNotice = pNotice->GetString();

			if( strlen(szNotice) < MAX_BYTE_NOTICE )
			{
				g_DPlay.SendGuildNotice( szNotice );
				Destroy();		// Close window.
			}
			else
			{
				g_WndMng.OpenMessageBox( prj.GetText( TID_GUILD_NOTICE_ERROR ) );
			}
			break;
		}
	case WIDC_BUTTON1:		// New notice.
		pNotice->SetString( "" );		// Clear edit box contents
		break;
	case WIDC_BUTTON3:
		pNotice->SetFocus();			// Leave the contents alone and only move focus to the edit box.
		break;
	}
		
	
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 


/****************************************************
  WndId : APP_GUILD_SETLOGO
****************************************************/
CWndGuildSetLogo::CWndGuildSetLogo() 
{ 
} 
CWndGuildSetLogo::~CWndGuildSetLogo() 
{ 
} 
void CWndGuildSetLogo::OnDraw( C2DRender* p2DRender ) 
{ 
	{
		if( m_nSelectLogo )
		{
			CRect rect = m_rect[m_nSelectLogo-1];
			
			rect.left -= 1;
			rect.top  -= 1;
			rect.right  += 1;
			rect.bottom += 1;
			
			p2DRender->RenderRect( rect, D3DCOLOR_XRGB( 255, 0, 255) );
			
			rect.left -= 1;
			rect.top  -= 1;
			rect.right  += 1;
			rect.bottom += 1;
			
			p2DRender->RenderRect( rect, D3DCOLOR_XRGB( 255, 0, 255) );
		}
		
		CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
		
		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
		
		if( pWndWorld )
		{
			for( int i=0; i<CUSTOM_LOGO_MAX - 7; i++ )  // GM Guild Log output blocked
			{
				CPoint pt = CPoint( m_rect[i].left, m_rect[i].top );
				p2DRender->RenderTexture( pt, &pWndWorld->m_pTextureLogo[i] );
			}
		}
		
		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
		
	}
} 
void CWndGuildSetLogo::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	
	m_nSelectLogo = 0;
	
	{
		CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );

		if( pWndWorld == NULL )
			return;

		// Specify output position
		CPoint pt;
		int index = 0;
		
		for( int y=0; y<4; y++ )
		{
			for( int x=0; x<5; x++ )
			{
				pt = CPoint( x+24, y+18 );
				
				pt.x += (x*(pWndWorld->m_pTextureLogo[index].m_size.cx+5));
				pt.y += (y*(pWndWorld->m_pTextureLogo[index].m_size.cy+5));
				
				SetRect( m_rect[index], pt.x, pt.y, pt.x+pWndWorld->m_pTextureLogo[index].m_size.cx, pt.y+pWndWorld->m_pTextureLogo[index].m_size.cy );
				index++;
			}
		}

		CGuild* pGuild = g_pPlayer->GetGuild();
		
		if( pGuild )
			m_nSelectLogo = pGuild->m_dwLogo;
	}
	// Check Game Master
	if(!g_pPlayer->IsAuthHigher(AUTH_GAMEMASTER))
	{
		CWndButton* pWndButton = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
		if(pWndButton)
		{
			pWndButton->SetVisible(FALSE);
			pWndButton->EnableWindow(FALSE);
		}
		CRect rectWindow = GetWindowRect();
		rectWindow.bottom = 208;
		SetWndRect(rectWindow);
	}
	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
	
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildSetLogo::Initialize( CWndBase* pWndParent ) 
{ 
	LPWNDAPPLET lpWndApplet = m_resMng.GetAt ( APP_GUILD_SETLOGO );
	CRect rect = CRect( 0, 0, lpWndApplet->size.cx, lpWndApplet->size.cy );

	return CWndNeuz::Create( /*WBS_THICKFRAME |*/ WBS_MOVE | WBS_SOUND | WBS_CAPTION | WBS_MODAL, rect, pWndParent, APP_GUILD_SETLOGO ); 
} 

BOOL CWndGuildSetLogo::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildSetLogo::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildSetLogo::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	{
		for( int i=0; i<CUSTOM_LOGO_MAX - 7; i++ ) // GM Guild Log selection blocked
		{
			if( PtInRect( &m_rect[i], point) )
			{
				m_nSelectLogo = i+1;
				return;
			}
		}
	}
} 
void CWndGuildSetLogo::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndGuildSetLogo::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
		case WIDC_OK:
		{
			CWndListBox* pListCtrl = (CWndListBox*) GetDlgItem( WIDC_LISTBOX1 );
			CGuild* pGuild = g_pPlayer->GetGuild();
			
			if( pGuild )
			{
				g_DPlay.SendGuildLogo( m_nSelectLogo );
			}
			
			Destroy();
			break;
		}
		case WIDC_CANCEL:
		{
			Destroy();
			break;
		}
		case WIDC_BUTTON1:
		{
			CGuild* pGuild = g_pPlayer->GetGuild();
			
			if( pGuild && g_WndMng.m_pWndWorld )
			{
				if(g_WndMng.m_pWndWorld->GetGMLogoIndex() != -1)
					g_DPlay.SendGuildLogo( g_WndMng.m_pWndWorld->GetGMLogoIndex() );
				else
					g_WndMng.OpenMessageBox(prj.GetText(TID_GAME_DONOTHAVE_GMLOGO));
			}
			
			Destroy();
			break;
		}
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 



/****************************************************
  WndId : APP_GUILD_TABINFO
****************************************************/
CWndGuildTabInfo::CWndGuildTabInfo() 
{ 
	m_pwndGuildName = NULL;
	m_pwndGuildNotice = NULL;
	m_pwndGuildSetLogo = NULL;
	m_pwndGuildDisMiss = NULL;
	
#ifdef _DEBUG
	m_nMx = m_nMy = 0;
#endif

} 
CWndGuildTabInfo::~CWndGuildTabInfo() 
{ 
	SAFE_DELETE(m_pwndGuildName);
	SAFE_DELETE(m_pwndGuildNotice);
	SAFE_DELETE(m_pwndGuildSetLogo);
	SAFE_DELETE(m_pwndGuildDisMiss);
} 
void CWndGuildTabInfo::OnDraw( C2DRender* p2DRender ) 
{ 
	CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
	
	CGuild* pGuild = g_pPlayer->GetGuild();

	if( pWndWorld && pGuild )
	{
		if( pGuild->m_dwLogo != 0 )
		{
			LPWNDCTRL lpWndCtrl = GetWndCtrl( WIDC_CUSTOM1 );

			CPoint point = lpWndCtrl->rect.TopLeft();

			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
			
			pWndWorld->m_pTextureLogo[pGuild->m_dwLogo-1].Render( &g_Neuz.m_2DRender, point, 255 );

			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
			
		}
	}
} 

void CWndGuildTabInfo::UpdateData()
{
	CGuild* pGuild = g_pPlayer->GetGuild();
	if( pGuild )
	{
		CString strText;
		CWndBase *pWndText;
		
		pWndText = GetDlgItem( WIDC_GUILDNAME );
		pWndText->SetTitle( pGuild->m_szGuild );		// Guild name
		pWndText = GetDlgItem( WIDC_GUILDLEVEL );
		strText.Format( "%d", pGuild->m_nLevel );
		pWndText->SetTitle( strText );					// Guild level.
		pWndText = GetDlgItem( WIDC_GUILDMASTER );

		LPCTSTR szMaster	= CPlayerDataCenter::GetInstance()->GetPlayerString( pGuild->m_idMaster );	//sun: 11, character info integration
		
//sun: 11, character info integration
		pWndText->SetTitle( szMaster );

		pWndText = GetDlgItem( WIDC_GUILDNUMBER );
		
		strText.Format( "%d / %d", pGuild->GetSize(), CGuildTable::GetInstance().GetMaxMemeber(pGuild->m_nLevel) );	
//		strText.Format( "%d / %d", pGuild->GetSize(), prj.GetExpCompany(pGuild->m_nLevel-1)->nMaxMember );	
		pWndText->SetTitle( strText );  // Guild members
		pWndText = GetDlgItem( WIDC_GUILDEXPMERIT );
		strText.Format( "%u", pGuild->m_dwContributionPxp );
		pWndText->SetTitle( strText );	// Contribution pxp
		pWndText = GetDlgItem( WIDC_GUILDPENYAMERIT );
		strText.Format( "%u", pGuild->m_nGoldGuild );
		pWndText->SetTitle( strText );	// Contribution Penya
		
		CWndText* pNotice = (CWndText*) GetDlgItem( WIDC_TEXT1 );
		if( pNotice )
			pNotice->SetString( pGuild->m_szNotice );
	}
	else
	{
		CString strText;
		CWndBase *pWndText;
		
		pWndText = GetDlgItem( WIDC_GUILDNAME );
		pWndText->SetTitle( "" );		// Guild name
		pWndText = GetDlgItem( WIDC_GUILDLEVEL );
		pWndText->SetTitle( "" );					// Guild level.
		pWndText = GetDlgItem( WIDC_GUILDMASTER );
		pWndText->SetTitle( "" );		// Guild leader.
		pWndText = GetDlgItem( WIDC_GUILDNUMBER );
		pWndText->SetTitle( "" );  // Guild members
		pWndText = GetDlgItem( WIDC_GUILDEXPMERIT );
		pWndText->SetTitle( "" );	// Contribution pxp
		pWndText = GetDlgItem( WIDC_GUILDPENYAMERIT );
		pWndText->SetTitle( "" );	// Contribution Penya
		
		CWndText* pNotice = (CWndText*) GetDlgItem( WIDC_TEXT1 );
		if( pNotice )
			pNotice->SetString( "" );
	}
}
void CWndGuildTabInfo::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	UpdateData();

	// Moves the window to the center.
	MoveParentCenter();
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildTabInfo::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILD_TABINFO, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndGuildTabInfo::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildTabInfo::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildTabInfo::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildTabInfo::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildTabInfo::OnMouseMove(UINT nFlags, CPoint point )
{
}


BOOL CWndGuildTabInfo::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CGuild* pGuild = g_pPlayer->GetGuild();

	if( pGuild == NULL )
		return FALSE;
		
	if( !pGuild->IsMaster(g_pPlayer->m_idPlayer) )
		return FALSE;

	switch( nID )
	{
	case WIDC_BUTTON4:		// Change guild name
		{
			if( strlen(pGuild->m_szGuild) == 0 )
			{
				CWndGuildName *pWndGuildName	= (CWndGuildName*)g_WndMng.GetWndBase( APP_GUILDNAME );
				if( !pWndGuildName )
				{
					pWndGuildName	= new CWndGuildName;
					pWndGuildName->Initialize( &g_WndMng );
				}
				pWndGuildName->SetData();
			}
			else
			g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDNOTCHGNAME ), MB_OK, this );
			
		}
		break;
	case WIDC_BUTTON1:		// Notice
		{
			SAFE_DELETE(m_pwndGuildNotice);
			m_pwndGuildNotice = new CWndGuildNotice;
			m_pwndGuildNotice->Initialize( this );
		}
		break;
	case WIDC_BUTTON2:		// Set logo
		{
			if( g_pPlayer->m_idWar )
			{
				// Cannot change the logo during war.
				g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDWARERRORLOGO), MB_OK, this );
				return FALSE;
			}
			if( pGuild->m_dwLogo )
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDSTILLLOGO), MB_OK, this );
				return FALSE;
			}
			if( pGuild->m_nLevel < 2 )
			{
				g_WndMng.OpenMessageBox( prj.GetText( TID_GAME_GUILDNOTLEVEL ), MB_OK, this );
				return FALSE;
			}

			SAFE_DELETE(m_pwndGuildSetLogo);
			m_pwndGuildSetLogo = new CWndGuildSetLogo;
			m_pwndGuildSetLogo->Initialize( this );
		}
		break;
	case WIDC_BUTTON3:		// Break up guild.
		{
			if( g_WndMng.m_pWndGuildBank )
			{
				return FALSE;
			}
			if( g_pPlayer->m_idWar )
			{
				// Cannot break up the guild during war.
				g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDWARERRORDISBAND), MB_OK, this );
				return FALSE;
			} else

			if( pGuild->GetQuest( QUEST_INDEX( 1, QUEST_WARMON_LV1 ) ) != NULL && pGuild->GetQuest( QUEST_INDEX( 1, QUEST_WARMON_LV1 ) )->nState == QS_BEGIN )	// Cannot disband the guild during a Clockworks quest
			{
				QuestProp* pQuestProp = prj.m_aPropQuest.GetAt( QUEST_INDEX( 1, QUEST_WARMON_LV1 ) );
				if( pQuestProp )
				{
					g_WndMng.OpenMessageBox(prj.GetText( TID_GUILD_QUEST_LEAVEERROR ), MB_OK, this );
				}
				return FALSE;
			} 
			else
			{
				SAFE_DELETE(m_pwndGuildDisMiss);
				m_pwndGuildDisMiss = new CWndGuildDisMiss;
				m_pwndGuildDisMiss->Initialize( this );
			}
		}
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
	
