#include "stdafx.h"
#include "WndManager.h"

#include "Guild.h"

#include "WndGuildMerit.h"

#ifdef __CLIENT
#include "../Neuz/DPClient.h"
extern	CDPClient	g_DPlay;
#endif 

/****************************************************
  WndId : APP_GUILD_MERIT - Guild contribution window
  CtrlId : WIDC_EDIT1 - 
  CtrlId : WIDC_STATIC1 - PXP support:
  CtrlId : WIDC_CHECK1 - 
  CtrlId : WIDC_STATIC2 - Support fund:
  CtrlId : WIDC_BUTTON1 - Button
  CtrlId : WIDC_BUTTON2 - Button
****************************************************/

CWndGuildMerit::CWndGuildMerit() 
{ 
	m_nPenya = 0;
	m_nItem = 0;
} 
CWndGuildMerit::~CWndGuildMerit() 
{ 
	m_nPenya = 0;
	m_nItem = 0;
} 
void CWndGuildMerit::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndGuildMerit::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	LPWNDCTRL lpWndCtrl = GetWndCtrl( WIDC_LISTBOX1 );
	
	m_wndctrlMerit.Create( WLVS_ICON | WBS_NODRAWFRAME, lpWndCtrl->rect, this, 100 );
	
	
	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	TCHAR szNumber[ 64 ];
	CWndEdit* pWndEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT1 );
	
	FLIntToString( 0, szNumber, _countof( szNumber ), 10 );
	pWndEdit->SetString( szNumber );
	pWndEdit->SetFocus();
} 
// Calling this function for the first time opens the window.
BOOL CWndGuildMerit::Initialize( CWndBase* pWndParent, DWORD ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GUILD_MERIT1, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndGuildMerit::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndGuildMerit::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndGuildMerit::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndGuildMerit::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 

/*
TID_GAME_GUILDNEEDGOLD Cannot create the cloak because the guild bank lacks Penya. 
TID_GAME_GUILDMERITSTUFF Contributed Penya and experience to the guild. 
TID_GAME_GUILDMERITMAXLEVEL The guild level can no longer rise, so no contribution was made. 
TID_GAME_GUILDMERITLOWPXP PXP is not at 100%, so contribution did not increase. 
TID_GAME_GUILDMERITMAXGOLD Exceeded the maximum contribution. 
TID_GAME_GUILDMAXBANKGOLD The guild bank holds more than 4.2 billion Penya. 
TID_GAME_GUILDNOTENGGOLD Could not deposit Penya because the inventory has insufficient Penya. 
TID_GAME_GUILDMERITSYSERROR Contribution failed due to a system error.  
*/
// Error messages.
void CGuild::MeritResultMsg( CONTRIBUTION_RESULT cbResult )
{
	switch( cbResult )
	{
	case CONTRIBUTION_OK:	// Contribution success - send this after the server has checked it.
		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITSTUFF ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITSTUFF ) );
		break;
	case CONTRIBUTION_FAIL_MAXLEVEL:	// When the guild has already reached max level.
		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITMAXLEVEL ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITMAXLEVEL ) );
		break;
//	case CONTRIBUTION_FAIL_GUILD_OVERFLOW_PXP:	// When guild PXP exceeds the limit (4.2 billion).
//		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITMAXLEVEL ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITMAXLEVEL ) );
//		break;
	case CONTRIBUTION_FAIL_GUILD_OVERFLOW_PENYA:// When guild Penya exceeds the limit (4.2 billion).
		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMAXBANKGOLD ), NULL, prj.GetTextColor( TID_GAME_GUILDMAXBANKGOLD ) );
		break;
	case CONTRIBUTION_FAIL_INVALID_CONDITION:	// Contribution failed due to a server error.
		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITSYSERROR ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITSYSERROR ) );
		break;
//	case CONTRIBUTION_FAIL_OVERFLOW_PXP:	// When personal PXP exceeds the limit (4.2 billion).
//		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITMAXLEVEL ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITMAXLEVEL ) );
//		break;
	case CONTRIBUTION_FAIL_OVERFLOW_PENYA:	// When personal Penya exceeds the limit (4.2 billion).
		g_WndMng.PutString( prj.GetText( TID_GAME_GUILDMERITMAXGOLD ), NULL, prj.GetTextColor( TID_GAME_GUILDMERITMAXGOLD ) );
		break;
	}
}


BOOL CWndGuildMerit::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if ( message == EN_RETURN )
	{
		nID = WIDC_BUTTON1;
	}

	switch( nID )
	{
	case WIDC_CHECK2:	
		{
			CWndButton* pChk = (CWndButton*)GetDlgItem( WIDC_CHECK2 );
			
			m_nItem = pChk->GetCheck();

			if( m_nItem )
			{
				if( g_pPlayer )
				{
					FLItemElem* pItemElem = NULL;

					for( DWORD i=0; i<g_pPlayer->m_Inventory.GetMax() ; i++ )
					{
						pItemElem = g_pPlayer->m_Inventory.GetAtId(i);

						if( pItemElem == NULL )
							continue;

						if( pItemElem->GetProp()->dwItemKind3 == IK3_GEM )
						{
							pItemElem->SetExtra( pItemElem->m_nItemNum );
							m_wndctrlMerit.AddItem(pItemElem);
						}
					}				
				}
			}
			else
			{
				m_wndctrlMerit.RestoreItem();
				m_wndctrlMerit.ClearItem();
			}
		}
		break;

	case WIDC_BUTTON1:		// OK
		{
			CWndEdit *pWndEdit = (CWndEdit *)GetDlgItem( WIDC_EDIT1 );
			m_nPenya = atoi( pWndEdit->GetString() );		// Convert string to number.
			if( m_nPenya < 0 )
				m_nPenya = 0;
			CGuild* pGuild = g_pPlayer->GetGuild();
			if( pGuild )
			{
				// Check whether Penya can be contributed.
				if( m_nPenya )
				{
					CONTRIBUTION_RESULT cbResult = pGuild->CanContribute( 0, (DWORD)m_nPenya, g_pPlayer->m_idPlayer );
					if( cbResult == CONTRIBUTION_OK )	// Penya can be contributed.
						g_DPlay.SendGuildContribution( 0, m_nPenya );
					pGuild->MeritResultMsg( cbResult );	// Notice message.
				}
				
				//*
				// Contribution item
				if( m_nItem )
				{
					CONTRIBUTION_RESULT cbResult = pGuild->CanContribute( m_wndctrlMerit.GetTotalCount(), 0, g_pPlayer->m_idPlayer );
					if( cbResult == CONTRIBUTION_OK )	// Item can be contributed
						g_DPlay.SendGuildContribution( 0, 0,  1);

					pGuild->MeritResultMsg( cbResult );	// Notice message.
				}
				
				/**/


			} // pGuild
			Destroy();
		}
		break;
	case 10000:
	case WIDC_BUTTON2:		// NO
		m_wndctrlMerit.RestoreItem();
		Destroy();			// Just close the window and leave.
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 


CTextureMng	CWndGuildMeritCtrl::m_textureMng;
CWndGuildMeritCtrl::CWndGuildMeritCtrl()
{
	m_nWndColor		= D3DCOLOR_TEMP( 255,  0x5 << 3,  0x5 << 3,  0x5 << 3 );
	m_nFontColor	= D3DCOLOR_TEMP( 255, 255, 255, 255 );
	m_nSelectColor	= D3DCOLOR_TEMP( 255, 255, 255, 0   );
	m_nCurSel	= -1;
	m_pFocusItem	= NULL;
	m_pItemContainer.clear();
	m_bDrag		= FALSE;
}

CWndGuildMeritCtrl::~CWndGuildMeritCtrl()
{
	RestoreItem();
}

void CWndGuildMeritCtrl::Create( DWORD dwListCtrlStyle, RECT & rect, CWndBase* pParentWnd, UINT nID )
{
	m_dwListCtrlStyle	= dwListCtrlStyle;
	CWndBase::Create( m_dwListCtrlStyle | WBS_CHILD, rect, pParentWnd, nID );
}
void CWndGuildMeritCtrl::OnInitialUpdate( void )
{
	CRect rect	= GetWindowRect();
	rect.left	= rect.right - 15;

	m_wndScrollBar.AddWndStyle( WBS_DOCKING );
	m_wndScrollBar.Create( WBS_VERT, rect, this, 1000 );//,m_pSprPack,-1);
}
	
void CWndGuildMeritCtrl::OnDraw( C2DRender* p2DRender )
{
	if( m_pItemContainer.size() <= 0 )
		return;

	CRect rect	= GetClientRect();
	int nWidth	= rect.Width() / 32;
	int nHeight		= rect.Height() / 32;

	// Scroll bar related   
	CPoint pt( 0, 0 );

	nWidth = 6;
	int nPage = nHeight;
	int nRange = m_pItemContainer.size() / nWidth;// - nPage;
	if( m_pItemContainer.size() % nWidth )
		nRange++;

	m_wndScrollBar.SetScrollRange( 0, nRange );
	m_wndScrollBar.SetScrollPage( nPage );
	
	pt.y = 0;
	pt.y += m_wndScrollBar.GetScrollPos() * nWidth;

	PFONTCOLOR_WNDGUILDMETRICCTRL pFontColorWndGuildMetricCtrl = g_WndFontColorManager->GetWndGuildMetricCtrl();

	for( int i = pt.y; i < (int)( m_pItemContainer.size() ); i++ )
	{
		int x	= ( i - pt.x ) % 6;
		int y	= ( i - pt.y ) / 6;
		FLItemBase* pItemBase	= m_pItemContainer[i];
		if( pItemBase )
		{
			pItemBase->GetTexture()->Render( p2DRender, CPoint( x * 32 + 13, y * 32 + 7 ) );
			CRect rectHittest	= CRect( x * 32 + 13, y * 32  + 7, x * 32  + 13 + 32, y * 32 + 32 + 7 );
			CPoint point	= GetMousePoint();
			if( rectHittest.PtInRect( point ) )
			{
				CPoint point2 = point;
				ClientToScreen( &point2 );
				ClientToScreen( &rectHittest );
				g_WndMng.PutToolTip_Item( pItemBase, point2, &rectHittest, APP_VENDOR );
			}
			if( i == m_nCurSel )
				p2DRender->RenderRect( CRect( x * 32 + 7, y * 32 + 11, x * 32 + 32 + 5, y * 32 + 32 + 9 ), 0xff00ffff );
			FLItemElem* pItemElem	= (FLItemElem*)pItemBase;
			if( pItemElem->GetProp()->dwPackMax > 1 )
			{
				int nItemNum	= pItemBase->GetExtra();
				TCHAR szTemp[32];
				FLSPrintf( szTemp, _countof( szTemp ), "%d", nItemNum );
				CSize size	= p2DRender->m_pFont->GetTextExtent( szTemp );
	
				if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
					p2DRender->TextOut( x * 32 + 32 - size.cx + 17, y * 32 + 32 - size.cy + 10, szTemp, 0xff1010ff );
				if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
				{
					p2DRender->TextOut( x * 32 + 32 - size.cx + 17,
										y * 32 + 32 - size.cy + 10, 
										szTemp, 
										pFontColorWndGuildMetricCtrl->m_stItemCount.GetFontColor(), 
										pFontColorWndGuildMetricCtrl->m_stItemCountShadow.GetFontColor() );
				}
			}
		}
	}
}

void CWndGuildMeritCtrl::OnMouseMove( UINT nFlags, CPoint point )
{
	if( m_bDrag == FALSE )
		return;
	m_bDrag		= FALSE;
	CPoint pt( 3, 3 );
	CRect rect;

	FLItemBase* pItemBase	= m_pFocusItem;
	if( pItemBase && pItemBase->GetExtra() > 0 )
	{
		m_GlobalShortcut.m_pFromWnd		= this;
		m_GlobalShortcut.m_dwShortcut	= SHORTCUT_ITEM;
		m_GlobalShortcut.m_dwIndex	= m_nCurSel;
		m_GlobalShortcut.m_dwType	= 0;
		m_GlobalShortcut.m_dwId		= pItemBase->m_dwObjId;
		m_GlobalShortcut.m_pTexture		= pItemBase->GetTexture();
		m_GlobalShortcut.m_dwData	= (DWORD)pItemBase;
		FLStrcpy( m_GlobalShortcut.m_szString, _countof( m_GlobalShortcut.m_szString ), pItemBase->GetProp()->szName );
	}
}

BOOL CWndGuildMeritCtrl::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	return TRUE;
}

void CWndGuildMeritCtrl::OnRButtonUp( UINT nFlags, CPoint point )
{

}

void CWndGuildMeritCtrl::OnRButtonDown( UINT nFlags, CPoint point )
{

}

void CWndGuildMeritCtrl::OnLButtonDblClk( UINT nFlags, CPoint point )
{
}

void CWndGuildMeritCtrl::OnRButtonDblClk( UINT nFlags, CPoint point )
{

}

void CWndGuildMeritCtrl::OnSize( UINT nType, int cx, int cy )
{
	CWndBase::OnSize( nType, cx, cy );
}

void CWndGuildMeritCtrl::SetWndRect( CRect rectWnd, BOOL bOnSize )
{
	m_rectWindow	= rectWnd;
	m_rectClient	= m_rectWindow;

	if( bOnSize )
		OnSize( 0, m_rectClient.Width(), m_rectClient.Height() );
}

void CWndGuildMeritCtrl::PaintFrame( C2DRender* p2DRender )
{
	CRect rect	= GetWindowRect();

	DWORD dwColor1	= D3DCOLOR_ARGB( 100, 0, 0,  0 );
	DWORD dwColor2	= D3DCOLOR_ARGB( 255, 240, 240,  240 );
	DWORD dwColor3	= D3DCOLOR_ARGB( 100, 200, 200,  200 );

	p2DRender->RenderFillRect ( rect, dwColor1 );
	p2DRender->RenderRoundRect( rect, dwColor2 );
	rect.DeflateRect( 1 , 1 );
	p2DRender->RenderRect( rect, dwColor2 );
	rect.DeflateRect( 1 , 1 );
	p2DRender->RenderRect( rect, dwColor3 );
}

BOOL CWndGuildMeritCtrl::OnEraseBkgnd( C2DRender* p2DRender )
{
	return TRUE;
}

int CWndGuildMeritCtrl::HitTest( CPoint point )
{
	CRect rect	= GetClientRect();
	int nWidth	= rect.Width() / 32;
	int nHeight		= rect.Height() / 32;
	
	CPoint pt( 0, 0 );
	
	pt.y = 0;
	pt.y += m_wndScrollBar.GetScrollPos() * nWidth;
	
	for( int i = pt.y; i < 50; i++ )
	{
		int x	= ( i - pt.y ) % 6;
		int y	= ( i - pt.y ) / 6;
		rect.SetRect( x * 32, y * 32, x * 32 + 32, y * 32 + 32 );
		if( rect.PtInRect( point ) )
			return i;
	}
	return -1;
}

void CWndGuildMeritCtrl::AddItem(FLItemBase *pItemContainer)
{
	m_pItemContainer.push_back(pItemContainer);
}

void CWndGuildMeritCtrl::ClearItem()
{
	m_pItemContainer.clear();
}

int CWndGuildMeritCtrl::GetItemSize()
{
	return m_pItemContainer.size();
}

void CWndGuildMeritCtrl::RestoreItem()
{
	FLItemElem* pItemElem = NULL;

	for( int i=0; i<(int)( m_pItemContainer.size() ); i++ )
	{
		pItemElem = (FLItemElem*)m_pItemContainer[i];

		if( pItemElem )
			pItemElem->SetExtra( 0 );
	}
}

int CWndGuildMeritCtrl::GetTotalCount()
{
	int nCount = 0;
	FLItemElem* pItemElem = NULL;
	
	for( int i=0; i<(int)( m_pItemContainer.size() ); i++ )
	{
		pItemElem = (FLItemElem*)m_pItemContainer[i];		
		if( pItemElem )
			nCount += pItemElem->GetExtra();
	}

	return nCount;
}


