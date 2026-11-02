

#include "StdAfx.h"
#include "WndInventoryItem.h"
#include "WndVendor.h"

/// Let's close all open inventory windows before a map move, got it? It's probably already coded, though...

namespace WndInventoryItem
{
	static const BYTE	MAXITEMCOUNT_OF_ONE_PAGE( 42 );
	static const BYTE	HORIZON_ITEMCOUNT( 6 );
	static const BYTE	VERTICAL_ITEMCOUNT( MAXITEMCOUNT_OF_ONE_PAGE / HORIZON_ITEMCOUNT );	
};

using namespace WndInventoryItem;


//---------------------------------------------------------------------------------------------
// Constructor
//---------------------------------------------------------------------------------------------
CWndInventoryItem::CWndInventoryItem()
:	m_eCurrentItemType( eItemType_Normal )
,	m_eCurrentItemSlot( eItemSlot_1 )
,	m_pButtonItemArrange( NULL )
,	m_pWndConfirmBuy( NULL )
{
	ZeroMemory( m_pButtonItemType,	sizeof( CWndButton* ) * eItemType_Max );
	ZeroMemory( m_pButtonItemSlot,	sizeof( CWndButton* ) * eItemSlot_Max );

	m_vecItemInfo.reserve( MAXITEMCOUNT_OF_ONE_PAGE );
}


//---------------------------------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------------------------------
CWndInventoryItem::~CWndInventoryItem()
{
	SAFE_DELETE( m_pWndConfirmBuy );
}


//---------------------------------------------------------------------------------------------
// Initialization
// param	: parent window, created window ID
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndInventoryItem::Initialize( CWndBase* pWndParent, DWORD dwWndId )
{
	FLERROR_ASSERT_LOG_RETURN( pWndParent,	FALSE, _T("[Window Inventory (Item)] Parent window pointer is invalid.") );
	FLERROR_ASSERT_LOG_RETURN( dwWndId,		FALSE, _T("[Window Inventory (Item)] Creation window ID is invalid.") );

	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), dwWndId, 0, CPoint( 0, 0 ), pWndParent );
}


//---------------------------------------------------------------------------------------------
// Get the window control area
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
CRect CWndInventoryItem::GetWndCtrlRect( DWORD dwWndId )
{
	CRect rtWndCtrl( 0, 0, 0 ,0 );

	LPWNDCTRL pWndCtrl( GetWndCtrl( dwWndId ) );
	FLERROR_ASSERT_LOG_RETURN( pWndCtrl, rtWndCtrl, _T("[Window Inventory (Item)] Window control pointer is invalid. ID - [ %u ]"), dwWndId ); 

	return pWndCtrl->rect;
}


//---------------------------------------------------------------------------------------------
// Update initialization
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	m_pButtonItemType[eItemType_Normal]		= static_cast<CWndButton*>( GetDlgItem(WIDC_INV_ITEM_ICON) );
	m_pButtonItemType[eItemType_Pet]		= static_cast<CWndButton*>( GetDlgItem(WIDC_INV_PET_ICON) );
	m_pButtonItemType[eItemType_Costume]	= static_cast<CWndButton*>( GetDlgItem(WIDC_INV_COSTUME_ICON) );
	m_pButtonItemType[eItemType_Quest]		= static_cast<CWndButton*>( GetDlgItem(WIDC_INV_QUEST_ICON) );

	m_pButtonItemSlot[eItemSlot_1]			= static_cast<CWndButton*>( GetDlgItem(WIDC_BUTT_INV_SLOT1) );
	m_pButtonItemSlot[eItemSlot_2]			= static_cast<CWndButton*>( GetDlgItem(WIDC_BUTT_INV_SLOT2) );
	m_pButtonItemSlot[eItemSlot_3]			= static_cast<CWndButton*>( GetDlgItem(WIDC_BUTT_INV_SLOT3) );
	m_pButtonItemSlot[eItemSlot_4]			= static_cast<CWndButton*>( GetDlgItem(WIDC_BUTT_INV_SLOT4) );

	m_pButtonItemArrange					= static_cast<CWndButton*>( GetDlgItem(WIDC_INV_SORT_ICON) );

	SetSelectedButtonFromItemType();
	SetSelectedButtonFromItemSlot();

	CalculationItemRect();
}  


//---------------------------------------------------------------------------------------------
// Calculates the item rectangle area.
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::CalculationItemRect()
{
	CRect	rtItemTotalSpace( GetWndCtrlRect( WIDC_ITEM_TOTAL_SPACE ) );  
	CRect	rtItemDrawSpace( GetWndCtrlRect( WIDC_ITEM_DRAW_SPACE ) );  
	CRect	rtItemOrgDrawSpace( rtItemDrawSpace );  

	WORD	wOffsetVertical( rtItemTotalSpace.Width() - rtItemDrawSpace.Width() );
	WORD	wOffsetHorizon( rtItemTotalSpace.Height() - rtItemDrawSpace.Height() );

	WORD	wCount( NULL );

	for( BYTE byVerticalCount = 0; byVerticalCount < VERTICAL_ITEMCOUNT; byVerticalCount++ )
	{
		rtItemDrawSpace = rtItemOrgDrawSpace;
		rtItemDrawSpace.OffsetRect( 0, (rtItemDrawSpace.Height() + wOffsetVertical) * byVerticalCount );

		for( BYTE byHorizonCount = 0; byHorizonCount < HORIZON_ITEMCOUNT; byHorizonCount++ )
		{
			ITEMINFO stItemInfo;
			stItemInfo.rtDrawItemSpace = rtItemDrawSpace;

			m_vecItemInfo.push_back( stItemInfo );
			
			rtItemDrawSpace.OffsetRect( rtItemDrawSpace.Width() + wOffsetHorizon, 0 );
			wCount++;
		}
	}

	if( m_vecItemInfo.size() > MAXITEMCOUNT_OF_ONE_PAGE )
		FLERROR_ASSERT_LOG_RETURN_VOID( NULL, _T("[Window Inventory (Item)] More entries were created than the number of items one page can show.") );
}


//---------------------------------------------------------------------------------------------
// Sets the buttons according to the current item type.
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::SetSelectedButtonFromItemType()
{
	for( BYTE byCount = eItemType_Normal; byCount < eItemType_Max; byCount++ )
	{
		FLERROR_ASSERT_LOG_DO( m_pButtonItemType[byCount], continue, _T("[Window Inventory (Item)] Item type button pointer is invalid : [ %d ]"), byCount );
		m_pButtonItemType[byCount]->SetCheck( NULL );

		if( byCount == m_eCurrentItemType )
			m_pButtonItemType[byCount]->SetCheck( 2 );
	}
}



//---------------------------------------------------------------------------------------------
// Sets the buttons according to the current item slot number.
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::SetSelectedButtonFromItemSlot()
{
	for( BYTE byCount = eItemSlot_1; byCount < eItemSlot_Max; byCount++ )
	{
		FLERROR_ASSERT_LOG_DO( m_pButtonItemSlot[byCount], continue, _T("[Window Inventory (Item)] Slot button pointer is invalid : [ %d ]"), byCount );
		m_pButtonItemSlot[byCount]->SetCheck( NULL );

		if( byCount == m_eCurrentItemSlot )
			m_pButtonItemSlot[byCount]->SetCheck( 2 );
	}
}


//---------------------------------------------------------------------------------------------
// Refreshes the item list ( general )
// param	: void
// return	: success / failure
// Description		: Items are currently created in a one-dimensional array... so we have to access the matching array index
//			  to fetch the item and put it in.
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::UpdateItemList_Normal()
{
	if( eItemType_Normal != m_eCurrentItemType )
		return false;

	WORD wStartCount( MAX_HUMAN_PARTS );
	WORD wEndCount( MAX_INVENINDEX_GENERAL );

	WORD nCurrentCount( NULL );

	for( WORD wCount = wStartCount; wCount < wEndCount; wCount++ )
	{
		FLItemElem* pItemElem( g_pPlayer->m_Inventory.GetAt( wCount ) );
		if( pItemElem )
			m_vecItemInfo[nCurrentCount].pItemElem = pItemElem;

		m_vecItemInfo[nCurrentCount].dwOrgArrayIndex = wCount;
		nCurrentCount++;
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Refreshes the item list ( pet )
// param	: void
// return	: success / failure
// Description		: Items are currently created in a one-dimensional array... so we have to access the matching array index
//			  to fetch the item and put it in.
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::UpdateItemList_Pet()
{
	if( eItemType_Pet != m_eCurrentItemType )
		return false;

	WORD wStartCount( MAX_INVENINDEX_GENERAL );
	WORD wEndCount( MAX_INVENINDEX_PET );

	WORD nCurrentCount( NULL );

	for( WORD wCount = wStartCount; wCount < wEndCount; wCount++ )
	{
		FLItemElem* pItemElem( g_pPlayer->m_Inventory.GetAt( wCount ) );
		if( pItemElem )
			m_vecItemInfo[nCurrentCount].pItemElem = pItemElem;

		m_vecItemInfo[nCurrentCount].dwOrgArrayIndex = wCount;
		nCurrentCount++;
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Refreshes the item list ( costume )
// param	: void
// return	: success / failure
// Description		: Items are currently created in a one-dimensional array... so we have to access the matching array index
//			  to fetch the item and put it in.
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::UpdateItemList_Costume()
{
	if( eItemType_Costume != m_eCurrentItemType )
		return false;

	WORD wStartCount( MAX_INVENINDEX_PET );
	WORD wEndCount( MAX_INVENINDEX_COSTUME );

	WORD nCurrentCount( NULL );

	for( WORD wCount = wStartCount; wCount < wEndCount; wCount++ )
	{
		FLItemElem* pItemElem( g_pPlayer->m_Inventory.GetAt( wCount ) );
		if( pItemElem )
			m_vecItemInfo[nCurrentCount].pItemElem = pItemElem;

		m_vecItemInfo[nCurrentCount].dwOrgArrayIndex = wCount;
		nCurrentCount++;
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Refreshes the item list ( quest )
// param	: void
// return	: success / failure
// Description		: Items are currently created in a one-dimensional array... so we have to access the matching array index
//			  to fetch the item and put it in.
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::UpdateItemList_Quest()
{
	if( eItemType_Quest != m_eCurrentItemType )
		return false;

	WORD wStartCount( MAX_INVENINDEX_COSTUME );
	WORD wEndCount( MAX_INVENINDEX_QUEST );

	WORD nCurrentCount( NULL );

	for( WORD wCount = wStartCount; wCount < wEndCount; wCount++ )
	{
		FLItemElem* pItemElem( g_pPlayer->m_Inventory.GetAt( wCount ) );
		if( pItemElem )
			m_vecItemInfo[nCurrentCount].pItemElem = pItemElem;

		m_vecItemInfo[nCurrentCount].dwOrgArrayIndex = wCount;
		nCurrentCount++;
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Initializes the item list.
// param	: void
// return	: success / failure
// Description		: The item area does not change, so only the item pointers are initialized.
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::ClearItemList()
{
	for( UINT nCount = 0; nCount < m_vecItemInfo.size(); nCount++ )
		m_vecItemInfo[nCount].pItemElem = NULL;
}


//---------------------------------------------------------------------------------------------
// Processing
// param	: void
// return	: success / failure
//---------------------------------------------------------------------------------------------
BOOL CWndInventoryItem::Process()
{
	if( NULL == g_pPlayer )
		return FALSE;

	ClearItemList();
	UpdateItemList_Normal();
	UpdateItemList_Pet();
	UpdateItemList_Costume();
	UpdateItemList_Quest();

	return TRUE;
}


//---------------------------------------------------------------------------------------------
// Event handling when a command arrives
// param	: window ID, message, base window
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndInventoryItem::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	return CWndBase::OnCommand( nID, dwMessage, pWndBase );
}
 

//---------------------------------------------------------------------------------------------
// Message passed from a child
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndInventoryItem::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
		case WIDC_INV_ITEM_ICON:	
			m_eCurrentItemType = eItemType_Normal;
			break;

		case WIDC_INV_PET_ICON:	
			m_eCurrentItemType = eItemType_Pet;
			break;

		case WIDC_INV_COSTUME_ICON:	
			m_eCurrentItemType = eItemType_Costume;
			break;

		case WIDC_INV_QUEST_ICON:	
			m_eCurrentItemType = eItemType_Quest;
			break;

		case WIDC_BUTT_INV_SLOT1:	
			m_eCurrentItemSlot = eItemSlot_1;
			break;

		case WIDC_BUTT_INV_SLOT2:	
			m_eCurrentItemSlot = eItemSlot_2;
			break;

		case WIDC_BUTT_INV_SLOT3:	
			m_eCurrentItemSlot = eItemSlot_3;
			break;

		case WIDC_BUTT_INV_SLOT4:	
			m_eCurrentItemSlot = eItemSlot_4;
			break;

		default:
			break;
	}

	SetSelectedButtonFromItemType();
	SetSelectedButtonFromItemSlot();

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 


//---------------------------------------------------------------------------------------------
// Draw item icon
// param	: renderer
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::DrawItemIcon( C2DRender* const p2DRender )
{
	CPoint	ptMouse( GetMousePoint() );

	for( UINT nCount = 0; nCount < m_vecItemInfo.size(); nCount++ )
	{
		ITEMINFO	stItemInfo( m_vecItemInfo[nCount] );
		bool		bChangeTextureSize( false );
		
		FLItemElem* pItemElem( stItemInfo.pItemElem );
		if( NULL == pItemElem )
			continue;

		PT_ITEM_SPEC pItemSpec( pItemElem->GetProp() );
		if( NULL == pItemSpec )
			continue;

		CTexture* pTexture = m_textureMng.AddTexture( p2DRender->m_pd3dDevice, MakePath( DIR_ITEM, pItemSpec->szIcon ), WNDCOLOR_DEFAULT_KEY );
		if( NULL == pTexture )
			continue;

		if( stItemInfo.rtDrawItemSpace.PtInRect( ptMouse ) )
		{
			pTexture->m_size.cx += 4;
			pTexture->m_size.cy += 4;
			bChangeTextureSize = true;
		}
		
		CPoint	ptTexture( 0, 0 );
		CRect	rtOrgItemDrawSpace( GetWndCtrlRect( WIDC_ITEM_DRAW_SPACE ) );  

		long nOffsetX = static_cast<long>( ( rtOrgItemDrawSpace.Width() - pTexture->m_size.cx ) * 0.5f );
		long nOffsetY = static_cast<long>( ( rtOrgItemDrawSpace.Width() - pTexture->m_size.cx ) * 0.5f );

		ptTexture.x = stItemInfo.rtDrawItemSpace.left + nOffsetX;
		ptTexture.y = stItemInfo.rtDrawItemSpace.top + nOffsetY;

		if( pItemElem->IsFlag( FLItemElem::expired ) )
			pTexture->Render2( p2DRender, ptTexture, D3DCOLOR_ARGB( 255, 255, 100, 100 ) );
		else
			pTexture->Render( p2DRender, ptTexture );

		if( bChangeTextureSize )
		{
			pTexture->m_size.cx -= 4;
			pTexture->m_size.cy -= 4;
		}
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Draw
// param	: renderer
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnDraw( C2DRender* p2DRender )
{
	if( NULL == p2DRender )
		return ;

	DrawItemIcon( p2DRender );
}


//---------------------------------------------------------------------------------------------
// When the mouse hovers over the window
// param	: mouse position
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnMouseWndSurface(  CPoint point  )
{
	if( m_vecItemInfo.empty() )
		return;

	for( UINT nCount = 0; nCount < m_vecItemInfo.size(); nCount++ )
	{
		ITEMINFO stItemInfo( m_vecItemInfo[nCount] );
		
		if( stItemInfo.rtDrawItemSpace.PtInRect( point ) )
		{
			FLItemBase* pItemBase( stItemInfo.pItemElem );
			if( NULL == pItemBase )
				return ;

			CPoint	ptConvert( point );
			CRect	rtConvert( stItemInfo.rtDrawItemSpace );

			ClientToScreen( &ptConvert );
			ClientToScreen( &rtConvert );
		
			g_toolTip.SetSubToolTipNumber( 0 );
			g_WndMng.PutToolTip_Item( pItemBase, ptConvert, &rtConvert, APP_INVENTORY );

			return;
		}
	}
}

//---------------------------------------------------------------------------------------------
// When the left mouse button is pressed
// param	: flags, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnLButtonDown( UINT nFlags, CPoint point )
{
}


//---------------------------------------------------------------------------------------------
// When the left mouse button is double-clicked ( equip item )
// param	: flags, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnLButtonDblClk( UINT nFlags, CPoint point )
{
}


//---------------------------------------------------------------------------------------------
// Pick up the item.
// param	: flags, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::PickItem( const CPoint point )
{
	if( false == m_bLButtonDown )
		return ;

	if( FALSE == m_GlobalShortcut.IsEmpty() )
		return ;

	for( UINT nCount = 0; nCount < m_vecItemInfo.size(); nCount++ )
	{
		ITEMINFO stItemInfo( m_vecItemInfo[nCount] );
		
		if( stItemInfo.rtDrawItemSpace.PtInRect( point ) )
		{
			FLItemElem* pItemElem( stItemInfo.pItemElem ); 
			
			if( NULL == pItemElem )
				return ;
			
			if( FALSE == IsUsableItem( pItemElem ) )
				return ;
			
			///& What is this m_useDieFlag? Supposedly related to item lock; it seems to check situations where an item can be used.
			/// What is this !pWndInventory->m_bRemoveJewel now....
			/// if( ((pItemElem != NULL && m_useDieFlag) || IsUsableItem( pItemElem )) && !pWndInventory->m_bRemoveJewel) ( original code )

			m_GlobalShortcut.Empty();
			m_GlobalShortcut.m_pFromWnd   = this;
			m_GlobalShortcut.m_dwShortcut = SHORTCUT_ITEM;
			m_GlobalShortcut.m_dwType     = ITYPE_ITEM;
			m_GlobalShortcut.m_dwId       = pItemElem->m_dwObjId;
			m_GlobalShortcut.m_dwIndex    = stItemInfo.dwOrgArrayIndex;
			m_GlobalShortcut.m_pTexture   = pItemElem->GetTexture();
			m_GlobalShortcut.m_dwData     = (DWORD)pItemElem;
				
			FLStrcpy( m_GlobalShortcut.m_szString, _countof( m_GlobalShortcut.m_szString ), pItemElem->GetName() );
		}
	}
}



//---------------------------------------------------------------------------------------------
// When the mouse moves
// param	: flags, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
void CWndInventoryItem::OnMouseMove( UINT nFlags, CPoint point )
{
	PickItem( point );
}


//---------------------------------------------------------------------------------------------
// Is it valid shortcut icon info?
// param	: selected item info
// return	: yes / no
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::IsValidShortCutInfo( LPSHORTCUT pShortcut )
{
	FLERROR_ASSERT_LOG_RETURN( pShortcut, false, _T("[Window Inventory (Item)] Selected item info is invalid.") );

	if( SHORTCUT_ITEM != pShortcut->m_dwShortcut )
		return false;

	if( ITYPE_ITEM != pShortcut->m_dwType )	/// Couldn't it also be a card, a pet, or a cube?
		return false;

	if( NULL == pShortcut->m_pFromWnd )
		return false;

	CWndBase* pWndFromWnd( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFromWnd )
		return false;

	return true;
}


//---------------------------------------------------------------------------------------------
// When an icon is dropped on it
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
BOOL CWndInventoryItem::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	/// Let's think about whether to block this during a trade or bank transaction

	if( false == IsValidShortCutInfo( pShortcut ) )
		FLERROR_ASSERT_LOG_RETURN( NULL, FALSE, _T("[Window Inventory (Item)] Selected item info is invalid.") );

	ProcessItemMove_FromInventoryItem( pShortcut, point );	
	ProcessItemMove_FromPrivateBank( pShortcut, point );
	ProcessItemMove_FromGuildBank( pShortcut, point );
	ProcessItemMove_FromMobileBag( pShortcut, point );
	ProcessItemMove_FromVendor( pShortcut, point );
	ProcessItemMove_FromPost( pShortcut, point );

	return CWndBase::OnDropIcon( pShortcut, point );
}



//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the item inventory [itself] )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromInventoryItem( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_INVENTORY_ITEM != pWndFrame->GetWndId() )
		return false;

	/// Shouldn't we judge whether it is money or not and handle it accordingly?

	for( UINT nCount = 0; nCount < m_vecItemInfo.size(); nCount++ )
	{
		ITEMINFO stItemInfo( m_vecItemInfo[nCount] );
		
		if( stItemInfo.rtDrawItemSpace.PtInRect( point ) )
		{
			FLItemElem* pItemElem( g_pPlayer->m_Inventory.GetAt( pShortcut->m_dwIndex ) );
			
			if( NULL == pItemElem )
				return false;
			
			if( FALSE == IsUsableItem( pItemElem ) )
				return false;

			if( IsUsingItem( pItemElem ) )
				return false;
			
			g_DPlay.SendMoveItem( pShortcut->m_dwIndex, stItemInfo.dwOrgArrayIndex );
			return true;
		}
	}

	return false;
}


//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the personal bank )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromPrivateBank( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_COMMON_BANK != pWndFrame->GetWndId() )
		return false;

	FLERROR_ASSERT_LOG_RETURN( g_WndMng.m_pWndBank, false, _T("[Window Inventory (Item)] No bank window. Ignoring item move.") )

	BYTE byBankItemSlotIndex( g_WndMng.m_pWndBank->GetCurrentItemSlotIndex() );
	BYTE byBankMoneySlotIndex( g_WndMng.m_pWndBank->GetCurrentMoneySlotIndex() );

	DWORD dwItemElem( pShortcut->m_dwData );
	FLItemElem* pItemElem = (FLItemElem*)(dwItemElem );
	if( pItemElem )	// Item
	{
		if( pItemElem->m_nItemNum > 1 )
		{
			CWndCommonInputCount* pWndCommonInputCount( g_WndMng.GetWndCommonInputCount( this ) );
			FLERROR_ASSERT_LOG_RETURN( pWndCommonInputCount, false, _T("[Window Inventory (Item)] General quantity input window pointer is invalid.") );
				
			pWndCommonInputCount->SetInputCountInfo( pShortcut, byBankItemSlotIndex );
		}
		else
			g_DPlay.SendGetItemBank( byBankItemSlotIndex, static_cast<BYTE>( pShortcut->m_dwId ), pItemElem->m_nItemNum );

		return true;
	
	}
	else // Money
	{
		CWndCommonInputCount* pWndCommonInputCount( g_WndMng.GetWndCommonInputCount( this ) );
		FLERROR_ASSERT_LOG_RETURN( pWndCommonInputCount, false, _T("[Window Inventory (Item)] General quantity input window pointer is invalid.") );
			
		pWndCommonInputCount->SetInputCountInfo( pShortcut, byBankMoneySlotIndex );
		return true;
	}

	return false;
}


//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the guild bank )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromGuildBank( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_GUILD_BANK != pWndFrame->GetWndId() )
		return false;

	FLERROR_ASSERT_LOG_RETURN( g_WndMng.m_pWndGuildBank, false, _T("[Window Inventory (Item)] No guild bank window. Ignoring item move.") )

	CGuild* pGuild( g_pPlayer->GetGuild() );
	FLERROR_ASSERT_LOG_RETURN( pGuild, false, _T("[Window Inventory (Item)] Character does not belong to a guild.") )

	if( FALSE == pGuild->IsGetItem( g_pPlayer->m_idPlayer ) )
		return false;

	DWORD dwItemElem( pShortcut->m_dwData );
	FLItemElem* pItemElem = (FLItemElem*)(dwItemElem );
	if( pItemElem )	// Item
	{
		if( pItemElem->m_nItemNum > 1 )
		{
			CWndCommonInputCount* pWndCommonInputCount( g_WndMng.GetWndCommonInputCount( this ) );
			FLERROR_ASSERT_LOG_RETURN( pWndCommonInputCount, false, _T("[Window Inventory (Item)] General quantity input window pointer is invalid.") );
				
			pWndCommonInputCount->SetInputCountInfo( pShortcut );
		}
		else
			g_DPlay.SendGetItemGuildBank( static_cast<BYTE>( pShortcut->m_dwId ), 1, 1 );

		return true;
	
	}
	else // Money
	{
		CWndCommonInputCount* pWndCommonInputCount( g_WndMng.GetWndCommonInputCount( this ) );
		FLERROR_ASSERT_LOG_RETURN( pWndCommonInputCount, false, _T("[Window Inventory (Item)] General quantity input window pointer is invalid.") );
			
		pWndCommonInputCount->SetInputCountInfo( pShortcut );
		return true;
	}

	return false;
}


//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the mail )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromPost( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_POST_READ != pWndFrame->GetWndId() )
		return false;

	CWndPostRead* pWndPostRead = static_cast<CWndPostRead*>( pWndFrame );
	FLERROR_ASSERT_LOG_RETURN( pWndPostRead, false, _T("[Window Inventory (Item)] No inbox window. Ignoring item move.") )

	if( pShortcut->m_dwData != 0 )
		pWndPostRead->MailReceiveItem();
	else
		pWndPostRead->MailReceiveGold();
					
	return true;
}


//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the portable bag )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromMobileBag( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_BAG_EX != pWndFrame->GetWndId() )
		return false;

	if( pShortcut->m_dwData == 0 )
		return false;

	DWORD dwItemElem( pShortcut->m_dwData );
	FLItemElem* pItemElem = (FLItemElem*)(dwItemElem );
	FLERROR_ASSERT_LOG_RETURN( pItemElem, false, _T("[Window Inventory (Item)] Shortcut item info item pointer is invalid.") );

	BYTE		bySlot( NULL );
	CWndBase*	pWndSlot( pWndFrame->m_pCurFocus );
	
	if( pWndSlot->m_pParentWnd->GetWndId() == WIDC_BASIC )
	{
		bySlot = 0;
	}
	else if( pWndSlot->m_pParentWnd->GetWndId() == WIDC_EXBAG1 )
	{
		if( FALSE == g_pPlayer->m_Pocket.IsAvailable(1) )
			return false;
		else		
			bySlot = 1;
	}
	else
	{
		if( FALSE == g_pPlayer->m_Pocket.IsAvailable(2) )
			return false;
		else		
			bySlot = 2;
	}

	if( pItemElem->m_nItemNum > 1 )
	{
		CWndCommonInputCount* pWndCommonInputCount( g_WndMng.GetWndCommonInputCount( this ) );
		FLERROR_ASSERT_LOG_RETURN( pWndCommonInputCount, false, _T("[Window Inventory (Item)] General quantity input window pointer is invalid.") );
			
		pWndCommonInputCount->SetInputCountInfo( pShortcut, bySlot );
	}
	else
		g_DPlay.SendMoveItem_Pocket( bySlot, pShortcut->m_dwId, 1 , -1 );

	return true;
}


//---------------------------------------------------------------------------------------------
// Item move handling ( when it came from the personal shop )
// param	: selected item info, mouse position
// return	: void
//---------------------------------------------------------------------------------------------
bool CWndInventoryItem::ProcessItemMove_FromVendor( const SHORTCUT* const pShortcut, const CPoint point )
{
	CWndBase* pWndFrame( pShortcut->m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFrame )
		return false;

	if( APP_VENDOR_REVISION != pWndFrame->GetWndId() )
		return false;

	if( pShortcut->m_dwData == 0 )
		return false;

	CWndVendor* pWndVendor( static_cast<CWndVendor*>( pWndFrame ) ); 
	FLERROR_ASSERT_LOG_RETURN( pWndVendor, false, _T("[Window Inventory (Item)] Personal shop window pointer is invalid.") );

	if( pWndVendor->m_pVendor == g_pPlayer )
		g_DPlay.SendUnregisterPVendorItem( static_cast<BYTE>( pShortcut->m_dwIndex ) );
	else
	{
		SAFE_DELETE( pWndVendor->m_pWndVendorBuy );
		pWndVendor->m_pWndVendorBuy	= new CWndVendorBuy( (FLItemBase*)pShortcut->m_dwData, pShortcut->m_dwIndex );
		FLERROR_ASSERT_LOG_RETURN( pWndVendor, false, _T("[Window Inventory (Item)] Failed to create personal shop purchase window.") );
		pWndVendor->m_pWndVendorBuy->Initialize( pWndVendor, APP_VENDOR_BUY );
	}

	return true;
}
