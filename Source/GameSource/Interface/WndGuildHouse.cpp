
#include "StdAfx.h"

#include "WndGuildHouse.h"
#include "GuildHouse.h"

static const int MAX_LIST_VIEW_CAPACITY = 10;

CWndGHMainMenu::CWndGHMainMenu( )
{
	m_bNoCloseButton = TRUE;
}

CWndGHMainMenu::~CWndGHMainMenu( )
{
	// Leave the guild house.
	CWndBase* pWnd = NULL;
	pWnd = (CWndGuildHousing*)g_WndMng.GetApplet( APP_GH_FURNITURE_STORAGE );
	if( pWnd )	
		pWnd->Destroy( ); 

	pWnd = (CWndGuild*)g_WndMng.GetApplet( APP_GUILD );
	if( pWnd )	
		pWnd->Destroy( ); 

	if( g_WndMng.m_pWndGuildBank )	
		SAFE_DELETE( g_WndMng.m_pWndGuildBank ); 

	if( GuildDeploy()->IsReady( ) )
		GuildDeploy()->EndDeploy( );
}

BOOL CWndGHMainMenu::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GH_MAIN, 0, CPoint( 0, 0 ), NULL );
} 

void CWndGHMainMenu::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pSetupPower = (CWndButton*)GetDlgItem( WIDC_BTN_SETUPPOWER );
	m_pFurniture = (CWndButton*)GetDlgItem( WIDC_BTN_FURNITURE);
	m_pStorage = (CWndButton*)GetDlgItem( WIDC_BTN_STORAGE );
	m_pTeleporter = (CWndButton*)GetDlgItem( WIDC_BTN_TELEPORTER );
	m_pUpkeep = (CWndButton*)GetDlgItem( WIDC_BTN_UPKEEP );
}


BOOL CWndGHMainMenu::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult )
{
	switch( nID )
	{
	case WIDC_BTN_SETUPPOWER:	//Permission
		{
			CWndGuild* pWnd = (CWndGuild*)g_WndMng.GetApplet( APP_GUILD );
			if( pWnd )	
				pWnd->Destroy( ); 
			else		
			{
				g_WndMng.CreateApplet( APP_GUILD ); 
				pWnd = (CWndGuild*)g_WndMng.GetApplet( APP_GUILD );
				FLASSERT( pWnd );

				pWnd->SetCurTab( 4 ); //To the permission tab!
			}
		}
		
		break;	

	case WIDC_BTN_FURNITURE:	//Furniture window 		
		{
			CWndGuildHousing* pWnd = (CWndGuildHousing*)g_WndMng.GetApplet( APP_GH_FURNITURE_STORAGE );
			if( pWnd )	
			{
				if( pWnd->IsSection( CWndGuildHousing::GS_FURNITURE ) )
					pWnd->Destroy( ); 
				else 
				if( pWnd->IsSection( CWndGuildHousing::GS_TELEPORTER ) )			//Since it uses the same window as the teleporter, kill the teleporter window and open the furniture window.
					pWnd->InitBySection( CWndGuildHousing::GS_FURNITURE );
				
			}
			else		
			{ 
				g_WndMng.CreateApplet( APP_GH_FURNITURE_STORAGE ); 
				CWndGuildHousing* pWnd = (CWndGuildHousing*)g_WndMng.GetApplet( APP_GH_FURNITURE_STORAGE );
				FLASSERT( pWnd );

				pWnd->InitBySection( CWndGuildHousing::GS_FURNITURE );

			}
		}
		break;

	case WIDC_BTN_STORAGE:		//Storage		
		{
 			if( g_WndMng.m_pWndGuildBank )	
			{
				g_DPlay.SendCloseGuildBankWnd(); 
				g_WndMng.m_pWndGuildBank->Destroy( );
				g_WndMng.m_pWndGuildBank = NULL;
			}
			else
				g_DPlay.SendOpenGuildBankWnd();

			break;
		}

		break;	

	case WIDC_BTN_TELEPORTER:	//Teleporter 
		{
			CWndGuildHousing* pWnd = (CWndGuildHousing*)g_WndMng.GetApplet( APP_GH_FURNITURE_STORAGE );
			if( pWnd ) 
			{
				if( pWnd->IsSection( CWndGuildHousing::GS_TELEPORTER ) )
					pWnd->Destroy( ); 
				else
				if( pWnd->IsSection( CWndGuildHousing::GS_FURNITURE ) )
					pWnd->InitBySection( CWndGuildHousing::GS_TELEPORTER );
			}
			else				
			{
				g_WndMng.CreateApplet( APP_GH_FURNITURE_STORAGE ); 
				pWnd = (CWndGuildHousing*)g_WndMng.GetApplet( APP_GH_FURNITURE_STORAGE );
				FLASSERT( pWnd );

				pWnd->InitBySection( CWndGuildHousing::GS_TELEPORTER );
			}
		}
		break;

	case WIDC_BTN_UPKEEP:		//Upkeep 
		{
			BOOL bAuthority = FALSE;
			CGuild* pGuild = g_pPlayer->GetGuild( );
			if( pGuild )
				bAuthority = pGuild->IsAuthority( g_pPlayer->m_idPlayer, PF_GUILDHOUSE_UPKEEP );

			if( !bAuthority )		//If there is no upkeep permission 
			{
				g_WndMng.PutString( GETTEXT( TID_GAME_GUILDHOUSE_TAX_LEVEL ) );
				break;
			}
	

			if( !g_WndMng.m_pWndUpkeep )
			{
				g_WndMng.m_pWndUpkeep = new CWndGHUpkeep;
				g_WndMng.m_pWndUpkeep->Initialize(&g_WndMng, APP_CONFIRM_BUY_);
				
			}else
			{
				g_WndMng.m_pWndUpkeep->Destroy( );
				g_WndMng.m_pWndUpkeep = NULL;
			}
		
		}
		break;

	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}

BOOL CWndGHMainMenu::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	return TRUE;
}

BOOL CWndGHMainMenu::Process()
{
	CWndStatic* pEndTime   = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
	if( !pEndTime )
		return FALSE;

	time_t	t = (time_t)GuildHouse->GetUpkeepTime() - time_null();
	if(t < 0)	
	{
		pEndTime->SetTitle( GETTEXT( TID_GAME_GUILDHOUSE_EXPIRATION ) );
		return TRUE;
	}
		
	CTimeSpan	ts( t );
	static CString	strDays, strHours, strMins, strSecs;
	CString strBind;
	const CString strSpace = " ";

	if( ts.GetDays( ) )
	{
		strDays.Format( prj.GetText( TID_PK_LIMIT_DAY ), ts.GetDays() );
		strBind += ( strSpace + strDays );
	}
	if( ts.GetHours( ) )
	{
		strHours.Format( prj.GetText(TID_PK_LIMIT_HOUR ), ts.GetHours() );
		strBind += ( strSpace + strHours );
	}
	if( ts.GetMinutes( ) )
	{
		strMins.Format( prj.GetText(TID_PK_LIMIT_MINUTE ), ts.GetMinutes() );
		strBind += ( strSpace + strMins );
	}
	if( ts.GetSeconds( ) )
	{
		strSecs.Format( prj.GetText(TID_PK_LIMIT_SECOND ), ts.GetSeconds() );
		strBind += ( strSpace + strSecs );
	}

	pEndTime->SetTitle( strBind );

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CWndGHTeleporter
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
static const int EMPTY_SLOT = 999;

CWndGHTeleporter::CWndGHTeleporter( )
{
	m_pOK = NULL;
	m_pFire = NULL;
	m_nSelectedSlot = -1;
}

CWndGHTeleporter::~CWndGHTeleporter( )
{
	DeleteDeviceObjects();
}

HRESULT CWndGHTeleporter::RestoreDeviceObjects()
{
	CWndNeuz::RestoreDeviceObjects();
	return S_OK;
}

HRESULT CWndGHTeleporter::InvalidateDeviceObjects()
{
	CWndNeuz::InvalidateDeviceObjects();
	return S_OK;
}

HRESULT CWndGHTeleporter::DeleteDeviceObjects()
{
	CWndNeuz::DeleteDeviceObjects();
	return InvalidateDeviceObjects();
}


BOOL CWndGHTeleporter::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_GH_TELEPORTER, 0, CPoint( 0, 0 ), pWndParent );
} 

void CWndGHTeleporter::OnInitialUpdate()	
{
	CWndNeuz::OnInitialUpdate();

	RestoreDeviceObjects();
	
	m_pOK = (CWndButton*)GetDlgItem( WIDC_BUTTON_OK );
	m_pFire = (CWndButton*)GetDlgItem( WIDC_BUTTON_FIRE );

	m_nCtrlId[0] = WIDC_SLOT1;
	m_nCtrlId[1] = WIDC_SLOT2;
	m_nCtrlId[2] = WIDC_SLOT3;
	m_nCtrlId[3] = WIDC_SLOT4;
	m_nCtrlId[4] = WIDC_SLOT5;

	HOUSING_ITEM kItem;
	kItem.m_nType = EMPTY_SLOT;
	m_cWndItems.resize( MAX_TELEPORTER_SLOT, kItem );

	RefreshItems( );

	// Moves the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
}

BOOL CWndGHTeleporter::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult )
{
	switch( nID )
	{
	case WIDC_BUTTON_OK:			
		{
			HOUSING_ITEM& kItem = m_cWndItems[ m_nSelectedSlot ];
			if( EMPTY_SLOT == kItem.m_nType )
				break;

			GH_Fntr_Info* pItem = GuildHouse->GetFurnitureInfoPtr( kItem.m_nSlotIndex );
			FLASSERT( pItem );
			
			GuildHouse->SendClientToWorld( GUILDHOUSE_PCKTTYPE_SETUP, *pItem, kItem.m_nSlotIndex );

			m_nSelectedSlot = -1;
		}
		break;

	case WIDC_BUTTON_FIRE:			
		{
			HOUSING_ITEM& kItem = m_cWndItems[ m_nSelectedSlot ];
			if( EMPTY_SLOT == kItem.m_nType )
				break;

			GH_Fntr_Info* pItem = GuildHouse->GetFurnitureInfoPtr( kItem.m_nSlotIndex );
			FLASSERT( pItem );

			GuildHouse->SendClientToWorld( GUILDHOUSE_PCKTTYPE_LISTDROP, *pItem, kItem.m_nSlotIndex );

			m_nSelectedSlot = -1;
		}

		break;
	case WTBID_CLOSE:				
		Destroy( );
		break;
	}

	return CWndBase::OnChildNotify( message, nID, pLResult );
}

void CWndGHTeleporter::OnLButtonDown( UINT nFlags, CPoint point )
{
	//Identify the slot and put the info into the shortcut.
	int selectedSlot = GetSlotIndexByPoint( point );
 	if( selectedSlot < 0 || selectedSlot >= MAX_TELEPORTER_SLOT )
 		return;

	m_nSelectedSlot = selectedSlot;
// 
// 	size_t size = m_cWndItems.size();
// 	if( size == 0 )
// 		return;
// 
// 	HOUSING_ITEM& kFirst =  m_cWndItems[ 0 ];
// 	if( !kFirst.m_bDeploy )
// 		--selectedSlot;
// 
// 	if( selectedSlot > size -1 )
// 		return;
// 
// 	HOUSING_ITEM& kItem = m_cWndItems[ selectedSlot ];
// 	
// 	m_GlobalShortcut.m_pFromWnd = this;
// 	m_GlobalShortcut.m_dwShortcut = SHORTCUT_ITEM;
// 	m_GlobalShortcut.m_dwType     = ITYPE_ITEM;
// 	m_GlobalShortcut.m_dwId       = 0;
// 	m_GlobalShortcut.m_dwIndex    = kItem.m_nIndex;
// 	m_GlobalShortcut.m_pTexture   = m_pTexture[ selectedSlot ];
// 	m_GlobalShortcut.m_dwData     = selectedSlot;
}

void CWndGHTeleporter::OnDraw(C2DRender* p2DRender)
{
	DrawSlotItems( p2DRender );

	if( m_nSelectedSlot > -1 && m_nSelectedSlot < MAX_TELEPORTER_SLOT )
	{
		LPWNDCTRL wndCtrl = NULL;
		wndCtrl = GetWndCtrl( m_nCtrlId[ m_nSelectedSlot ] );
		CRect rect = wndCtrl->rect;

		p2DRender->RenderFillRect( rect, 0x55ff2277 );
	}
}

int CWndGHTeleporter::GetSlotIndexByPoint( const CPoint& point )
{
	LPWNDCTRL wndCtrl = NULL;
	CRect rect;
	for( int i = 0; i < MAX_TELEPORTER_SLOT; ++i )
	{
		wndCtrl = GetWndCtrl( m_nCtrlId[i] );		// For windows made of slots 
		rect  = wndCtrl->rect;

		if( rect.PtInRect( point ) )
			return i;		
	}

	return -1;
}

int CWndGHTeleporter::GetCountListUp( )
{
	int count = 0;
	for( int i = 0; i < MAX_TELEPORTER_SLOT; ++i )
	{
		HOUSING_ITEM& kItem = m_cWndItems[ i ];
		if( EMPTY_SLOT != kItem.m_nType && !kItem.m_bDeploy )		//If it is on a slot and not installed ( only listed up )
			++count;
	}

	return count;
}

extern	CDPClient		g_DPlay;
BOOL CWndGHTeleporter::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	if( APP_INVENTORY == pWndFrame->GetWndId( ) )			// Check conditions for items coming from the inventory 
	{
		FLItemElem* pItem;
		
		pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
		
		if( !IsUsableItem( pItem ) )
			return FALSE;

		// Only for teleporter items 
		if( IK3_TELEPORTER != pItem->GetProp( )->dwItemKind3  )
			return FALSE;

		g_DPlay.SendDoUseItem( MAKELONG( ITYPE_ITEM, pItem->m_dwObjId ), g_pPlayer->GetId( ) );
	}

	return TRUE;
}

void CWndGHTeleporter::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	//Destroy 
	int selectedSlot = GetSlotIndexByPoint( point );
	if( selectedSlot < 0 || selectedSlot >= MAX_TELEPORTER_SLOT )
		return;

	HOUSING_ITEM& kWndItem = m_cWndItems[ selectedSlot ];
	if( EMPTY_SLOT == kWndItem.m_nType )
		return;
	GH_Fntr_Info* pItem = GuildHouse->GetFurnitureInfoPtr( kWndItem.m_nSlotIndex );
	FLASSERT( pItem );
	
	GuildHouse->SendClientToWorld( GUILDHOUSE_PCKTTYPE_LISTDROP, *pItem, kWndItem.m_nSlotIndex );
}

void CWndGHTeleporter::OnMouseWndSurface( CPoint point )
{
	CRect rect;
	LPWNDCTRL wndCtrl = NULL;
	if( m_cWndItems.empty( ) )
		return;
	
// 	for(int i=0; i<MAX_VIS; i++)
// 	{
// 		wndCtrl = GetWndCtrl( m_nCtrlId[i] );
// 		rect = wndCtrl->rect;
// 		if( rect.PtInRect( point ) )
// 		{
// 			ClientToScreen( &point );
// 			ClientToScreen( &rect );
// 
// 			DWORD dwIndex = pItem->GetGeneralPiercingItemID( i );
// 			if(  0 != dwIndex )	
// 			{
// 				if( NULL == m_pItemElem[ i ] )
// 					m_pItemElem[ i ] = new FLItemElem;
// 			
// 				m_pItemElem[ i ]->m_dwItemId = dwIndex;
// 
// 				time_t endTime = pItem->GetVisPetPiercingItemKeepTime( i );
// 				//DWORD remainTime = endTime - timeGetTime( );
// 				m_pItemElem[ i ]->m_dwKeepTime = endTime;
// 			
// 			}else
// 			{
// 				SAFE_DELETE( m_pItemElem[ i ] );
// 				continue;
// 			}
// 
// 			g_WndMng.PutToolTip_Item( (FLItemBase*)m_pItemElem[i], point, &rect );
// 		}
// 
// 	}
}

GH_Fntr_Info* CWndGHTeleporter::GetInstalledItem( int& serverSlot )
{
	for( int i = 0; i < GuildHouse->GetFurnitureListSize( ); ++i )
	{
		GH_Fntr_Info* pItem = GuildHouse->GetFurnitureInfoPtr( i );
		FLASSERT( pItem );

		PT_ITEM_SPEC pProp = g_xSpecManager->GetSpecItem( pItem->dwItemId );
		FLASSERT( pProp );

		if( IK3_TELEPORTER != pProp->dwItemKind3 )
			continue;

		if( pItem->bSetup )
		{
			serverSlot = i;
			return pItem;
		}
	}

	return NULL;
}
void CopySGHtoCGH( GH_Fntr_Info* pSeverData, HOUSING_ITEM& kWndItem )
{
	kWndItem.dwItemId = pSeverData->objId;
	kWndItem.m_bDeploy = pSeverData->bSetup;
	kWndItem.m_dwTime = pSeverData->tKeepTime;
	kWndItem.m_fAngle = pSeverData->fAngle;
	kWndItem.m_vPos = pSeverData->vPos;
	kWndItem.m_nIndex = pSeverData->dwItemId;

	kWndItem.m_nType = 0;
}

void CWndGHTeleporter::RefreshItems( )
{
	for( int set = 0; set < MAX_TELEPORTER_SLOT; ++set )
		m_cWndItems[ set ].m_nType = EMPTY_SLOT;

	
	PT_ITEM_SPEC pProp = NULL;
	
	// Fill slot 0 ( teleporter and installed )
	int serverSlot = -1;
	GH_Fntr_Info* pItem = GetInstalledItem( serverSlot );
	if( pItem )
	{
		HOUSING_ITEM& kItem = m_cWndItems[ 0 ];
		CopySGHtoCGH( pItem, kItem );
		kItem.m_nSlotIndex = serverSlot;
		kItem.m_nTeleIndex = 0;
	
		pProp = g_xSpecManager->GetSpecItem( pItem->dwItemId );
		FLASSERT( pProp );
		kItem.m_strName = pProp->szName;
	}
	
	// Fill slots 1~4 
	int telSlot = 1;
	for( int i = 0; i < GuildHouse->GetFurnitureListSize( ); ++i )
	{
		 GH_Fntr_Info* pItem = GuildHouse->GetFurnitureInfoPtr( i );
		 FLASSERT( pItem );

		 PT_ITEM_SPEC pProp = g_xSpecManager->GetSpecItem( pItem->dwItemId );
		 FLASSERT( pProp );

		 if( IK3_TELEPORTER != pProp->dwItemKind3 )
			 continue;

		 if( pItem->bSetup )		// Teleporter item that is installed: data was already inserted before, so skip 
			 continue;	
		 
		 HOUSING_ITEM& kItem = m_cWndItems[ telSlot ];

		 if( telSlot > 4 )
		 {
			 FLASSERT( 0 );
			 continue;
		 }

		 CopySGHtoCGH( pItem, kItem );
		 kItem.m_nSlotIndex = i;
		 kItem.m_nTeleIndex = telSlot;
		 ++telSlot;
		 kItem.m_strName = pProp->szName;
	}
}

void CWndGHTeleporter::DrawSlotItems( C2DRender* p2DRender )
{
	if( !g_pPlayer )
		return;

	LPWNDCTRL wndCtrl = NULL;
	for( int i=0; i<MAX_TELEPORTER_SLOT; ++i )
	{
		HOUSING_ITEM& kItem = m_cWndItems[ i ];

		if( EMPTY_SLOT == kItem.m_nType )			//Empty slot 
			continue;
	
		PT_ITEM_SPEC pProp = g_xSpecManager->GetSpecItem( kItem.m_nIndex );
		if( !pProp )
			continue;

		m_pTexture[ i ] = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, pProp->szIcon), 0xffff00ff );
			
		if(m_pTexture[ i ] != NULL)
		{
			wndCtrl = GetWndCtrl( m_nCtrlId[i] );
			if( wndCtrl )
			{
				CPoint pt2 = CPoint( wndCtrl->rect.left, wndCtrl->rect.top );
				if( 0 == i )
					m_pTexture[ i ]->Render2( p2DRender, CPoint( wndCtrl->rect.left, wndCtrl->rect.top ), 0xffffff00 );
				else
					m_pTexture[ i ]->Render2( p2DRender, CPoint( wndCtrl->rect.left, wndCtrl->rect.top ), 0xffffffff );
			}
		}

	}	
}

void CWndGHTeleporter::UpdateButtons( )
{
	if( m_nSelectedSlot > -1 && m_nSelectedSlot < MAX_TELEPORTER_SLOT )
	{
		if( 0 == m_nSelectedSlot )	//If an installed slot was selected
			m_pOK->EnableWindow( FALSE );
		else m_pOK->EnableWindow( TRUE );
	
	}
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CWndUpkeep
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
static const int MAX_UPKEEP_DAY_CLIENT = MAX_UPKEEP_DAY - 1;


CWndGHUpkeep::CWndGHUpkeep() 
{ 
	m_pEdit = NULL;
	m_pStatic = NULL;

	FLASSERT( MAX_UPKEEP_DAY_CLIENT > 0 );
} 

CWndGHUpkeep::~CWndGHUpkeep() 
{ 

} 

void CWndGHUpkeep::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
} 


void CWndGHUpkeep::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 

void CWndGHUpkeep::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 

void CWndGHUpkeep::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 

// When the quantity to buy changes, the price display is updated too.
void CWndGHUpkeep::OnChangeBuyCount( DWORD dwBuy )
{
	if( dwBuy > MAX_UPKEEP_DAY_CLIENT )
		return;

	CString szString;

	if( dwBuy != atoi(m_pEdit->GetString()) )
	{
		szString.Format("%u", dwBuy);
		m_pEdit->SetString( szString );
	}

	DWORD dwCost = 0;

	// Calculate upkeep by the currently owned guild house level
	switch( GuildHouse->GetType() )
	{
	case WI_GUILDHOUSE_SMALL:
		dwCost = UPKEEP_DAY_PENYA_SMALL;
		break;

	case WI_GUILDHOUSE_MIDDLE:
		dwCost = UPKEEP_DAY_PENYA_MIDDLE;
		break;

	case WI_GUILDHOUSE_LARGE:
		FLASSERT( 0 );
		break;

	default:
		FLASSERT( 0 );
		break;
	}
		 
	DWORD dwTotalBuy = dwBuy * dwCost;
	
	szString.Format("%u", dwTotalBuy);
	m_pStaticGold->SetTitle( szString );
}

BOOL CWndGHUpkeep::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	InitDialog( g_Neuz.GetSafeHwnd(), APP_CONFIRM_BUY_, 0, 0, pWndParent );
	MoveParentCenter();

	SetTitle( GETTEXT( TID_GAME_GUILDHOUSE_TAXUI01 ) );					//Upkeep 

	CWndStatic* pLabel  = (CWndStatic  *)GetDlgItem( WIDC_STATIC );
	pLabel->SetTitle( "" );

	pLabel  = (CWndStatic  *)GetDlgItem( WIDC_STATIC1 );
	pLabel->SetTitle( GETTEXT( TID_GAME_GUILDHOUSE_TAXUI03 ) );			//Payment amount

	m_pEdit   = (CWndEdit  *)GetDlgItem( WIDC_CONTROL2 );
	m_pStatic	= (CWndStatic *)GetDlgItem( WIDC_CONTROL1 );
	m_pStatic->SetTitle( GETTEXT( TID_GAME_GUILDHOUSE_TAXUI02 ) );		//Upkeep period 
	m_pStaticGold = (CWndStatic *)GetDlgItem( WIDC_STATIC2 );
	m_pStaticGold->AddWndStyle(WSS_MONEY);
	
	OnChangeBuyCount( 1 );
	return TRUE;
}

void CWndGHUpkeep::OnDraw( C2DRender* p2DRender ) 
{ 
	return;
} 

const int MAX_BUY_UPKEEP = 200;

BOOL CWndGHUpkeep::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	int nBuyNum = 0;

	switch( nID )
	{
	case WIDC_PLUS:
		nBuyNum = atoi(m_pEdit->GetString());
		++nBuyNum;

		if ( nBuyNum > MAX_UPKEEP_DAY_CLIENT )
			nBuyNum = MAX_UPKEEP_DAY_CLIENT;
			
		OnChangeBuyCount(nBuyNum);
		break;

	case WIDC_MINUS:
		nBuyNum = atoi(m_pEdit->GetString());
		if ( --nBuyNum < 1 )
			nBuyNum = 1;

		OnChangeBuyCount(nBuyNum);
		break;

	case WIDC_MAX:
		OnChangeBuyCount( MAX_UPKEEP_DAY_CLIENT );
		break;

	case WIDC_CONTROL2:
		if( EN_CHANGE == message )
		{
			if( m_pEdit == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "m_pEdit == NULL" ) );
				FLERROR_LOG( PROGRAM_NAME, _T( "more info(%d, %d)" ), pLResult, GetDlgItem( WIDC_CONTROL2 ) );

				nBuyNum = 1;
			}
			else
				nBuyNum = atoi(m_pEdit->GetString());

			nBuyNum = max( nBuyNum, 0 );
			DWORD dwMAXCount = MAX_BUY_UPKEEP;

			nBuyNum = min( nBuyNum, (int)( dwMAXCount ) );

			OnChangeBuyCount(nBuyNum);
		}
		break;

	case WIDC_CANCEL:
		Destroy();
		break;

	case WIDC_OK:
		OnOK();
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

void CWndGHUpkeep::OnOK()
{
	int nBuy = atoi( m_pEdit->GetString() );

	FLASSERT( nBuy > 0 && nBuy <= MAX_UPKEEP_DAY_CLIENT );
	GH_Fntr_Info data;
	data.dwItemId = nBuy; //Period (days)
	GuildHouse->SendClientToWorld( GUILDHOUSE_PCKTTYPE_UPKEEP, data, NULL_ID );

//	PLAYSND( SND_INF_TRADE );
}
