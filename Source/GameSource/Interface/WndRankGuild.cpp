
#include "stdafx.h"
#include "WndRankGuild.h"

/****************************************************
  WndId : APP_RANK_GUILDTABBEST - Strongest guild
  CtrlId : WIDC_STATIC1 - Rank
  CtrlId : WIDC_STATIC3 - Guild name
  CtrlId : WIDC_STATIC4 - Guild master name
  CtrlId : WIDC_STATIC5 - Win
  CtrlId : WIDC_STATIC6 - /
  CtrlId : WIDC_STATIC7 - Loss
****************************************************/

CWndRankTabBest::CWndRankTabBest() 
{
} 
CWndRankTabBest::~CWndRankTabBest() 
{ 
} 
void CWndRankTabBest::OnDraw( C2DRender* p2DRender ) 
{ 
	int		i, sx, sy;
	DWORD	dwColor( m_dwColor );
	int		nFlag = CGuildRank::R1;
	
	sx = 8;
	sy = 32;	
	
	CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
	CGuildRank* pGuildRank = CGuildRank::Instance();
	
	TEXTUREVERTEX2* pVertex = new TEXTUREVERTEX2[ pGuildRank->m_Total[nFlag] * 6 ];
	TEXTUREVERTEX2* pVertices = pVertex;
	
	for( i = m_nCurrentList; i < m_nCurrentList + 10; ++i )
	{
		if( i >= pGuildRank->m_Total[nFlag] )
			break;
		
		// Guild ranking log
		int nNo = i + 1;
		if( nNo < 2 )
			nNo = 0;
		else if( nNo < 4 )
			nNo = 1;
		else if( nNo < 8 )
			nNo = 2;
		else if( nNo < 13 )
			nNo = 3;
		else
			nNo = 4;
		pWndWorld->m_texMsgIcon.MakeVertex( p2DRender, CPoint( sx +  0, sy-3 ), 49 + nNo, &pVertices, 0xffffffff );	
		
		// Guild ranking
		p2DRender->TextOut( sx +   20, sy, i+1, dwColor  );
		
		// Guild log
		
		if( pGuildRank->m_Ranking[nFlag][i].m_dwLogo != 0 )
		{
			
			CPoint point = CPoint( sx + 42, sy - 5 );
			
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
			pWndWorld->m_pTextureLogo[pGuildRank->m_Ranking[nFlag][i].m_dwLogo-1].Render( &g_Neuz.m_2DRender, point, 255 );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
		}
		
		// Guild name
		CString guildname = pGuildRank->m_Ranking[nFlag][i].m_szGuild;
		p2DRender->TextOut( sx + 72, sy, guildname, dwColor );
				
		// Master name (use ... if long)
		CString strMasterName;
		strMasterName.Format("%s", pGuildRank->m_Ranking[nFlag][i].m_szName);
		strMasterName.TrimRight();
		
		if( strMasterName.GetLength() > 12 ) 
		{
			int	nReduceCount = 0;

			for( nReduceCount=0; nReduceCount <12; )
			{
				if( IsDBCSLeadByte( strMasterName[ nReduceCount ] ) )
					nReduceCount+=2;
				else
					nReduceCount++;
			}

			strMasterName = strMasterName.Left( nReduceCount );
			strMasterName+="...";
		}
		p2DRender->TextOut( sx + 210, sy, strMasterName, dwColor );
		
		// Win / Loss
		CString strWin;
		strWin.Format( "%5d  /  %5d", pGuildRank->m_Ranking[nFlag][i].m_nWin, pGuildRank->m_Ranking[nFlag][i].m_nLose );
		p2DRender->TextOut( sx + 330, sy, strWin, dwColor );
		
		sy += 25;
	}
	
	pWndWorld->m_texMsgIcon.Render( m_pApp->m_pd3dDevice, pVertex, ( (int) pVertices - (int) pVertex ) / sizeof( TEXTUREVERTEX2 ) );
	//	delete pVertex;
	SAFE_DELETE_ARRAY( pVertex );
} 
void CWndRankTabBest::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	m_nCurrentList = 0;
	m_nMxOld = m_nMyOld = 0;	

	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 

// Calling this function the first time opens the window.
BOOL CWndRankTabBest::Initialize( CWndBase* pWndParent, DWORD ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_RANK_GUILDTABBEST, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndRankTabBest::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndRankTabBest::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndRankTabBest::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndRankTabBest::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 

void CWndRankTabBest::OnRButtonDown( UINT nFlags, CPoint point ) 
{ 
	OnLButtonDown( nFlags, point );
} 

BOOL CWndRankTabBest::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

void CWndRankTabBest::OnMouseMove(UINT nFlags, CPoint point )
{
	if( nFlags & MK_LBUTTON )
	{
		int		nDistY = (m_nMyOld - point.y) / 5;		// Difference from the previous coordinates.
		int		nFlag = CGuildRank::R1;
		
		m_nCurrentList += nDistY;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
		if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
		{
			m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
			if( m_nCurrentList < 0 )
				m_nCurrentList = 0;
		}
		
	}
	
	m_nMxOld = point.x;
	m_nMyOld = point.y;
}

BOOL CWndRankTabBest::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	int		nZoom = 64;
	int		nFlag = CGuildRank::R1;
	
	if( zDelta > 0 )
		m_nCurrentList -= 3;
	else
		m_nCurrentList += 3;
	
	if( m_nCurrentList < 0 )
		m_nCurrentList = 0;
	if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
	{
		m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
	}
	
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

/****************************************************
  WndId : APP_RANK_GUILDTABUNITED - Max unity
  CtrlId : WIDC_STATIC1 - Rank
  CtrlId : WIDC_STATIC2 - Guild name
  CtrlId : WIDC_STATIC3 - Guild master name
  CtrlId : WIDC_STATIC4 - Win
  CtrlId : WIDC_STATIC5 - /
  CtrlId : WIDC_STATIC6 - Loss
****************************************************/
CWndRankTabUnited::CWndRankTabUnited() 
{ 
} 
CWndRankTabUnited::~CWndRankTabUnited() 
{ 
} 
void CWndRankTabUnited::OnDraw( C2DRender* p2DRender ) 
{ 
	int		i, sx, sy;
	DWORD	dwColor( m_dwColor );
	int		nFlag = CGuildRank::R5;
	
	sx = 8;
	sy = 32;	
	
	CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
	CGuildRank* pGuildRank = CGuildRank::Instance();
	
	TEXTUREVERTEX2* pVertex = new TEXTUREVERTEX2[ pGuildRank->m_Total[nFlag] * 6 ];
	TEXTUREVERTEX2* pVertices = pVertex;
	
	for( i = m_nCurrentList; i < m_nCurrentList + 10; ++i )
	{
		if( i >= pGuildRank->m_Total[nFlag] )
			break;
		
		// Guild ranking log
		int nNo = i + 1;
		if( nNo < 2 )
			nNo = 0;
		else if( nNo < 4 )
			nNo = 1;
		else if( nNo < 8 )
			nNo = 2;
		else if( nNo < 13 )
			nNo = 3;
		else
			nNo = 4;
		pWndWorld->m_texMsgIcon.MakeVertex( p2DRender, CPoint( sx +  0, sy-3 ), 49 + nNo, &pVertices, 0xffffffff );	
		
		// Guild ranking
		p2DRender->TextOut( sx +   20, sy, i+1, dwColor  );
		
		// Guild log
		
		if( pGuildRank->m_Ranking[nFlag][i].m_dwLogo != 0 )
		{
			
			CPoint point = CPoint( sx + 42, sy - 5 );
			
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
			pWndWorld->m_pTextureLogo[pGuildRank->m_Ranking[nFlag][i].m_dwLogo-1].Render( &g_Neuz.m_2DRender, point, 255 );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
		}
		
		// Guild name
		CString guildname = pGuildRank->m_Ranking[nFlag][i].m_szGuild;
		p2DRender->TextOut( sx + 72, sy, guildname, dwColor );
				
		// Master name (use ... if long)
		CString strMasterName;
		strMasterName.Format("%s", pGuildRank->m_Ranking[nFlag][i].m_szName);
		strMasterName.TrimRight();
		
		if( strMasterName.GetLength() > 12 ) 
		{
			int	nReduceCount = 0;

			for( nReduceCount=0; nReduceCount <12; )
			{
				if( IsDBCSLeadByte( strMasterName[ nReduceCount ] ) )
					nReduceCount+=2;
				else
					nReduceCount++;
			}

			strMasterName = strMasterName.Left( nReduceCount );
			strMasterName+="...";
		}
		p2DRender->TextOut( sx + 210, sy, strMasterName, dwColor );
		
		// Win / Loss
		CString strWin;
		strWin.Format( "%5d  /  %5d", pGuildRank->m_Ranking[nFlag][i].m_nWin, pGuildRank->m_Ranking[nFlag][i].m_nLose );
		p2DRender->TextOut( sx + 330, sy, strWin, dwColor );
		
		sy += 25;
	}
	
	pWndWorld->m_texMsgIcon.Render( m_pApp->m_pd3dDevice, pVertex, ( (int) pVertices - (int) pVertex ) / sizeof( TEXTUREVERTEX2 ) );
	//	delete pVertex;
	SAFE_DELETE_ARRAY( pVertex );
} 
void CWndRankTabUnited::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	//	m_nSelect = 0;
	m_nCurrentList = 0;
	m_nMxOld = m_nMyOld = 0;

	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function the first time opens the window.
BOOL CWndRankTabUnited::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_RANK_GUILDTABUNITED, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndRankTabUnited::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndRankTabUnited::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndRankTabUnited::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndRankTabUnited::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 

void CWndRankTabUnited::OnRButtonDown( UINT nFlags, CPoint point ) 
{ 
	OnLButtonDown( nFlags, point );
} 

void CWndRankTabUnited::OnMouseMove(UINT nFlags, CPoint point )
{
	if( nFlags & MK_LBUTTON )
	{
		int		nDistY = (m_nMyOld - point.y) / 5;		// Difference from the previous coordinates.
		int		nFlag = CGuildRank::R5;
		
		m_nCurrentList += nDistY;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
		if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
		{
			m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
			if( m_nCurrentList < 0 )
				m_nCurrentList = 0;
		}
		
	}
	
	m_nMxOld = point.x;
	m_nMyOld = point.y;
	
}

BOOL CWndRankTabUnited::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	int		nZoom = 64;
	int		nFlag = CGuildRank::R5;
	
	if( zDelta > 0 )
		m_nCurrentList -= 3;
	else
		m_nCurrentList += 3;
	
	if( m_nCurrentList < 0 )
		m_nCurrentList = 0;
	if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
	{
		m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
	}
	
	return TRUE;
}

BOOL CWndRankTabUnited::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/****************************************************
  WndId : APP_RANK_GUILDTABPENYA - Max wealth
  CtrlId : WIDC_STATIC1 - Rank
  CtrlId : WIDC_STATIC2 - Guild name
  CtrlId : WIDC_STATIC3 - Guild master name
****************************************************/
CWndRankTabPenya::CWndRankTabPenya() 
{ 
} 
CWndRankTabPenya::~CWndRankTabPenya() 
{ 
} 
void CWndRankTabPenya::OnDraw( C2DRender* p2DRender ) 
{ 
	int		i, sx, sy;
	DWORD	dwColor( m_dwColor );
	int		nFlag = CGuildRank::R6;
	
	sx = 8;
	sy = 32;	
	
	CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
	CGuildRank* pGuildRank = CGuildRank::Instance();

	TEXTUREVERTEX2* pVertex = new TEXTUREVERTEX2[ pGuildRank->m_Total[nFlag] * 6 ];
	TEXTUREVERTEX2* pVertices = pVertex;
	
	for( i = m_nCurrentList; i < m_nCurrentList + 10; ++i )
	{
		if( i >= pGuildRank->m_Total[nFlag] )
			break;

		// Guild ranking log
		int nNo = i + 1;
		if( nNo < 2 )
			nNo = 0;
		else if( nNo < 4 )
			nNo = 1;
		else if( nNo < 8 )
			nNo = 2;
		else if( nNo < 13 )
			nNo = 3;
		else
			nNo = 4;
		pWndWorld->m_texMsgIcon.MakeVertex( p2DRender, CPoint( sx +  0, sy-3 ), 49 + nNo, &pVertices, 0xffffffff );	
		
		// Guild ranking
		p2DRender->TextOut( sx +   20, sy, i+1, dwColor  );
		
		// Guild log
		
		if( pGuildRank->m_Ranking[nFlag][i].m_dwLogo != 0 )
		{
			
			CPoint point = CPoint( sx + 42, sy - 5 );
			
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
			pWndWorld->m_pTextureLogo[pGuildRank->m_Ranking[nFlag][i].m_dwLogo-1].Render( &g_Neuz.m_2DRender, point, 255 );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
			p2DRender->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
		}
		
		// Guild name
		CString guildname = pGuildRank->m_Ranking[nFlag][i].m_szGuild;
		p2DRender->TextOut( sx + 72, sy, guildname, dwColor );
				
		// Master name (use ... if long)
		CString strMasterName;
		strMasterName.Format("%s", pGuildRank->m_Ranking[nFlag][i].m_szName);
		strMasterName.TrimRight();
		
		if( strMasterName.GetLength() > 12 ) 
		{
			int	nReduceCount = 0;

			for( nReduceCount=0; nReduceCount <12; )
			{
				if( IsDBCSLeadByte( strMasterName[ nReduceCount ] ) )
					nReduceCount+=2;
				else
					nReduceCount++;
			}

			strMasterName = strMasterName.Left( nReduceCount );
			strMasterName+="...";
		}
		p2DRender->TextOut( sx + 210, sy, strMasterName, dwColor );
		
		sy += 25;
	}
	
	pWndWorld->m_texMsgIcon.Render( m_pApp->m_pd3dDevice, pVertex, ( (int) pVertices - (int) pVertex ) / sizeof( TEXTUREVERTEX2 ) );
	//	delete pVertex;
	SAFE_DELETE_ARRAY( pVertex );
} 
void CWndRankTabPenya::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here
	
	//	m_nSelect = 0;
	m_nCurrentList = 0;
	m_nMxOld = m_nMyOld = 0;


	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function the first time opens the window.
BOOL CWndRankTabPenya::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_RANK_GUILDTABPENYA, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndRankTabPenya::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndRankTabPenya::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndRankTabPenya::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndRankTabPenya::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 

void CWndRankTabPenya::OnRButtonDown( UINT nFlags, CPoint point ) 
{ 
	OnLButtonDown( nFlags, point );
} 

void CWndRankTabPenya::OnMouseMove(UINT nFlags, CPoint point )
{
	if( nFlags & MK_LBUTTON )
	{
		int		nDistY = (m_nMyOld - point.y) / 5;		// Difference from the previous coordinates.
		int		nFlag = CGuildRank::R6;
		
		m_nCurrentList += nDistY;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
		if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
		{
			m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
			if( m_nCurrentList < 0 )
				m_nCurrentList = 0;
		}
		
	}
	
	m_nMxOld = point.x;
	m_nMyOld = point.y;
}

BOOL CWndRankTabPenya::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	int		nZoom = 64;
	int		nFlag = CGuildRank::R6;
	
	if( zDelta > 0 )
		m_nCurrentList -= 3;
	else
		m_nCurrentList += 3;
	
	if( m_nCurrentList < 0 )
		m_nCurrentList = 0;
	if( (m_nCurrentList + 10 - 1) >= CGuildRank::Instance()->m_Total[nFlag] )
	{
		m_nCurrentList = CGuildRank::Instance()->m_Total[nFlag] - 10;
		if( m_nCurrentList < 0 )
			m_nCurrentList = 0;
	}
	
	return TRUE;
}

BOOL CWndRankTabPenya::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/****************************************************
  WndId : APP_RANK_GUILD - Guild ranking window
  CtrlId : WIDC_TABCTRL1 - 
****************************************************/

CWndRankGuild::CWndRankGuild() 
{ 
} 
CWndRankGuild::~CWndRankGuild() 
{ 
} 
void CWndRankGuild::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndRankGuild::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	// Code here

	CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_TABCTRL1 );
	CRect rect = GetClientRect();
	rect.left = 5;
	rect.top = 0;
	
	m_WndRankTabBest.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_RANK_GUILDTABBEST );
	m_WndRankTabUnited.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_RANK_GUILDTABUNITED );
	m_WndRankTabPenya.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_RANK_GUILDTABPENYA );
	
	WTCITEM tabTabItem;
	
	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;
	tabTabItem.pszText = prj.GetText( TID_GAME_TOOLTIP_RANKBEST );
	tabTabItem.pWndBase = &m_WndRankTabBest;
	pWndTabCtrl->InsertItem( 0, &tabTabItem );
	
	
	tabTabItem.pszText = prj.GetText( TID_GAME_TOOLTIP_RANKUNITED );
	tabTabItem.pWndBase = &m_WndRankTabUnited;
	pWndTabCtrl->InsertItem( 1, &tabTabItem );
	
	tabTabItem.pszText = prj.GetText( TID_GAME_TOOLTIP_RANKPENYA );
	tabTabItem.pWndBase = &m_WndRankTabPenya;
	pWndTabCtrl->InsertItem( 2, &tabTabItem );
	
	// Part that moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// Calling this function the first time opens the window.
BOOL CWndRankGuild::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Opens the window with the resource set in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_RANK_GUILD, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndRankGuild::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndRankGuild::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndRankGuild::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndRankGuild::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndRankGuild::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

