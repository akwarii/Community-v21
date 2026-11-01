
#include "StdAfx.h"

#ifdef __ENCHANT_BARUNA16
#include "WndEnchantBaruna.h"

//--------------------------------------------------------------------------------------------------------------
//CWndEnchantBaruna
CWndEnchantBaruna::CWndEnchantBaruna( ) : 
m_dwDeltaTime( 0 ),
m_bSendPacket(FALSE)
{
	for( int i = 0; i <= N_ITEM; ++i )
	{
		m_pItem[i] = NULL;
	}
}

CWndEnchantBaruna::~CWndEnchantBaruna( )
{
}

void CWndEnchantBaruna::OnDestroy()
{
	for( int i = 0; i <= N_ITEM; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
	
}


void CWndEnchantBaruna::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot_EnchantBaruna[N_CHASHITEM], point ) && m_pItem[N_CHASHITEM])
		{
			m_pItem[N_CHASHITEM]->SetExtra ( 0 );
			m_pItem[N_CHASHITEM] = NULL;
		}
		else if( PtInRect( &m_rectSlot_EnchantBaruna[N_OFFERSEED], point ) && m_pItem[N_OFFERSEED])
		{
			m_pItem[N_OFFERSEED]->SetExtra ( 0 );
			m_pItem[N_OFFERSEED] = NULL;
		}
		else if( PtInRect( &m_rectSlot_EnchantBaruna[N_ITEM], point ) && m_pItem[N_ITEM])
		{
			m_pItem[N_ITEM]->SetExtra ( 0 );
			m_pItem[N_ITEM] = NULL;
		}

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_OFFERSEED] != NULL &&
			m_pItem[N_ITEM] != NULL )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

void CWndEnchantBaruna::OnDraw( C2DRender* p2DRender ) 
{ 
	
//#ifdef BARUNA_ULTIMATE_UPDATE
//	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
//	CWndStatic* pWndSlot3 = (CWndStatic*)GetDlgItem( WIDC_STATIC4 );
//	if ( m_objID_EnchantBaruna[N_ITEM] != NULL_ID )
//	{
//		FLItemElem* pMainItem = g_pPlayer->m_Inventory.GetAtId( m_objID_EnchantBaruna[N_ITEM] );
//		
//		
//	
//		if ( pMainItem && pMainItem->GetAbilityOption() == 20 )
//		{
//			pWndSlot1->SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME,g_xFlyffConfig->GetMainLanguage(), "WndBarunaEnchant04.bmp" ) );
//			pWndSlot3->SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME,g_xFlyffConfig->GetMainLanguage(), "WndBarunaEnchant02.bmp" ) );
//		}
//		else
//		{
//			pWndSlot1->SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME,g_xFlyffConfig->GetMainLanguage(), "WndBarunaEnchant01.bmp" ) );
//			pWndSlot3->SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME,g_xFlyffConfig->GetMainLanguage(), "WndBarunaEnchant02.bmp" ) );
//		}
//		p2DRender->RenderTexture( m_rectSlot_EnchantBaruna[N_CHASHITEM].TopLeft(), pWndSlot1->GetTexture() );
//		p2DRender->RenderTexture( m_rectSlot_EnchantBaruna[N_OFFERSEED].TopLeft(), pWndSlot3->GetTexture() );
//	}
//	
//#endif

	for( int i = 0; i <= N_ITEM; ++i )
	{
		if( m_pItem[ i ] != NULL )
		{
			//if( IsUsableItem( pItem ) )
				p2DRender->RenderTexture( m_rectSlot_EnchantBaruna[i].TopLeft(), m_pItem[i]->GetTexture() );
		}
	}
} 

//---------------------------------------------------------------------------------------------------------
void CWndEnchantBaruna::InitCtrl()
{
	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndEnchantBaruna::InitCtrl()" ) );

	pBtnOK->EnableWindow( FALSE );
}

void CWndEnchantBaruna::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
	CWndStatic* pWndSlot2 = (CWndStatic*)GetDlgItem( WIDC_STATIC3 );
	CWndStatic* pWndSlot3 = (CWndStatic*)GetDlgItem( WIDC_STATIC4 );

	if( !( pWndSlot1 && pWndSlot2 && pWndSlot3 ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndEnchantBaruna::OnInitialUpdate()" ) );

	m_rectSlot_EnchantBaruna[N_CHASHITEM] = pWndSlot1->GetWndRect( );
	m_rectSlot_EnchantBaruna[N_ITEM]= pWndSlot2->GetWndRect( );
	m_rectSlot_EnchantBaruna[N_OFFERSEED] = pWndSlot3->GetWndRect( );
//#ifdef BARUNA_ULTIMATE_UPDATE
//	pWndSlot1->m_strTexture	= "back_Slotitem.tga";
//	pWndSlot3->m_strTexture	= "back_Slotitem.tga";
//#endif	
	
	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
	InitCtrl();
} 

// Calling this function for the first time opens the window.
BOOL CWndEnchantBaruna::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_ENCHANT, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndEnchantBaruna::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		DoModalConfirm( );
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		DoModalConfirm( );
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

void CWndEnchantBaruna::DoModalConfirm( )
{	
	if( m_pItem[N_ITEM] == NULL)
		return;

	int nEnchantCount = m_pItem[N_ITEM]->GetAbilityOption( );
//#ifdef BARUNA_ULTIMATE_UPDATE
//	if ( nEnchantCount == 20 )
//	{
//		//g_DPlay.SendUltimateTransWeapon(m_objID_EnchantBaruna[N_ITEM],m_objID_EnchantBaruna[N_OFFERSEED], m_objID_EnchantBaruna[N_CHASHITEM]);
//		SendUltimatePacket();
//	}
//	else
//	{
//#endif
	//flyingjin : Show a warning message from +3 and above
	if( nEnchantCount >= _EBARUNA_SAFE_LEVEL && m_pItem[ N_CHASHITEM ] == NULL )		//If refinement is +2 or higher and no refinement-protection cash item is used, a warning message ("may break") is shown
	{
		SAFE_DELETE( g_WndMng.m_pWndConfirmVis );
		g_WndMng.m_pWndConfirmVis = new CWndConfirmVis;
		CWndConfirmVis* pWnd = g_WndMng.m_pWndConfirmVis;
		if( pWnd )
		{
			pWnd->m_eSection = CWndConfirmVis::ETC_BARUNASMELT_NOTICE;	
			pWnd->m_dwItemIndex = 	m_pItem[N_ITEM]->m_dwItemId;
			//pWnd->Initialize( &g_WndMng );
			pWnd->Initialize( this );

			CRect myRect = GetWndRect();
			CRect childRect = pWnd->GetWndRect();
			int x = myRect.left + ( ( myRect.Width() - childRect.Width() ) / 2 );
			int y = myRect.top - ( childRect.Height() + 10 );
			pWnd->Move( x, y );
		}
	}
	else
		SendPacket( );
//#ifdef BARUNA_ULTIMATE_UPDATE
//	}
//#endif
}

BOOL CWndEnchantBaruna::SendPacket( )
{
	m_bSendPacket = TRUE;

	FLPacketItemUpgradeGeneralEnchantReq kPacket;
	
	kPacket.dwMainItemObjID			= m_pItem[N_ITEM]->m_dwObjId;			//Item
	kPacket.dwMaterialItemObjID		= m_pItem[N_OFFERSEED]->m_dwObjId;		//Material
	kPacket.dwProtectionItemObjID	= m_pItem[N_CHASHITEM] == NULL ? NULL_ID : m_pItem[N_CHASHITEM]->m_dwObjId;	//Cash

	if( m_pParentWnd )
	{
		kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
	}

	g_DPlay.SendPacket( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );
	
	return	TRUE;
}
//#ifdef BARUNA_ULTIMATE_UPDATE
//BOOL CWndEnchantBaruna::SendUltimatePacket()
//{
//	m_bSendPacket = TRUE;
//
//	FLPacketItemUpgradeUltimateTransReq kPacket;
//	
//	kPacket.dwMainItemObjID			= m_objID_EnchantBaruna[N_ITEM];			//Item
//	kPacket.dwMaterialItemObjID1	= m_objID_EnchantBaruna[N_OFFERSEED];		//Material1
//	kPacket.dwMaterialItemObjID2	= m_objID_EnchantBaruna[N_CHASHITEM];	//Material2
//
//	if( m_pParentWnd )
//	{
//		kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
//	}
//
//	g_DPlay.SendPacket( &kPacket );
//
//	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
//	if( pBtn )
//		pBtn->EnableWindow( FALSE );
//	
//	return	TRUE;
//}
//#endif

void CWndEnchantBaruna::ReceivedPacket( )
{
	m_bSendPacket = FALSE;

	for( int i = 0; i <= N_ITEM; ++i )
	{
		if(m_pItem[i])
		{
			m_pItem[i]->SetExtra(0);
			m_pItem[i] = NULL;
		}
	}
}

BOOL CWndEnchantBaruna::Process()
{
	return CWndBase::Process( );
}

BOOL CWndEnchantBaruna::SetItem(FLItemElem* pItemElem)
{
	if( !IsUsableItem( pItemElem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItemElem->GetProp();
	if( NULL == pProp )
		return FALSE;


	if( pProp->IsBaruna() && pItemElem->GetAbilityOption() < MAX_BARUNA_ENCHANT_LEVEL)	
	{
		if( m_pItem[N_ITEM] )
			m_pItem[N_ITEM]->SetExtra ( 0 );
		pItemElem->SetExtra(pItemElem->GetExtra() + 1);
		m_pItem[N_ITEM] = pItemElem;
	}
	else if( IK3_BARUNA_PROTECTION == pProp->dwItemKind3 || IK3_BARUNA_PROTECTION_KEEP == pProp->dwItemKind3 )
	{
		if( m_pItem[N_CHASHITEM] )
			m_pItem[N_CHASHITEM]->SetExtra ( 0 );
		pItemElem->SetExtra(pItemElem->GetExtra() + 1);
		m_pItem[N_CHASHITEM] = pItemElem;
	}
	else if( IK3_OPERCID == pProp->dwItemKind3 )	
	{
		if( m_pItem[N_OFFERSEED] )
			m_pItem[N_OFFERSEED]->SetExtra ( 0 );
		pItemElem->SetExtra(pItemElem->GetExtra() + 1);
		m_pItem[N_OFFERSEED] = pItemElem;
	}
	else
		return FALSE;

	
	

	if( m_pItem[N_OFFERSEED] != NULL && 
		m_pItem[N_ITEM] != NULL )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	
	return TRUE;
}

BOOL CWndEnchantBaruna::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	// Allow only items from the inventory
	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY != pWndFrame->GetWndId( ) && APP_BAG_EX != pWndFrame->GetWndId( ) )			
	{
		return FALSE;
	}
	
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );

	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;
//#ifdef BARUNA_ULTIMATE_UPDATE
//	FLItemElem* pMainItem;
//	
//	pMainItem = g_pPlayer->m_Inventory.GetAtId( m_objID_EnchantBaruna[N_ITEM] );
//#endif
	//check slot
	if( PtInRect( &m_rectSlot_EnchantBaruna[N_CHASHITEM], point ) )		// cash item
	{
//#ifdef BARUNA_ULTIMATE_UPDATE
//		if ( !pMainItem )
//		{
//			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT01) ); //"You must register a Baruna item 
//			return FALSE; 
//		}
//
//		if ( pMainItem && pMainItem->GetAbilityOption() == 20 )
//			m_objID_EnchantBaruna[N_CHASHITEM] = pShortcut->m_dwId;
//		else 
//#endif
		if( IK3_BARUNA_PROTECTION == pProp->dwItemKind3 || IK3_BARUNA_PROTECTION_KEEP == pProp->dwItemKind3 )
		{
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_CHASHITEM] = pItem;
		}
		else
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_GHOUSE_BARUNASMELPROT) ); //Register Baruna's Protection
			return FALSE;
		}
	}
	else 
	if( PtInRect( &m_rectSlot_EnchantBaruna[N_ITEM], point ) )		//item( weapon )
	{
		if( pItem->GetAbilityOption() >= MAX_BARUNA_ENCHANT_LEVEL )
			return FALSE;

		if( pProp->IsBaruna() )	
		{
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_ITEM] = pItem;
		}
		else						
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT01) ); //"You must register a Baruna item
			return FALSE; 
		}
	}
	else 
	if( PtInRect( &m_rectSlot_EnchantBaruna[N_OFFERSEED], point ) )		//offerseed
	{
//#ifdef BARUNA_ULTIMATE_UPDATE
//		if ( !pMainItem )
//		{
//			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT01) ); //"You must register a Baruna item 
//			return FALSE; 
//		}
//#endif
		if( IK3_OPERCID == pProp->dwItemKind3 )	
		{
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_OFFERSEED] = pItem;
		}
		else								
		{ 
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT02) ); //Register the Offer Seed item!
			return FALSE;
		}
	}

	

	//check enable button OK
//	for( int i = 0; i < N_MAX; ++i )
//	{
//		if( m_objID[ i ] == 0 )
//			return FALSE;
//	}
//#ifdef BARUNA_ULTIMATE_UPDATE
//
//	if ( m_objID_EnchantBaruna[N_ITEM] != NULL_ID )
//	{
//		pMainItem = g_pPlayer->m_Inventory.GetAtId( m_objID_EnchantBaruna[N_ITEM] );
//		CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
//		CWndStatic* pWndSlot3 = (CWndStatic*)GetDlgItem( WIDC_STATIC4 );
//pWndSlot1->SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME,g_xFlyffConfig->GetMainLanguage(), "WndBarunaEnchant02.bmp" ) );
//		if( !( pWndSlot1 && pWndSlot3 ) )
//		{
//			FLERROR_LOG( PROGRAM_NAME, _T( "CWndEnchantBaruna::OnDropIcon()" ) );
//			return FALSE;
//		}
//	
//		if ( pMainItem && pMainItem->GetAbilityOption() == 20 )
//		{
//			pWndSlot1->m_strTexture	= "WndBarunaEnchant02.bmp";
//			pWndSlot3->m_strTexture	= "WndBarunaEnchant01.bmp";
//		}
//		else
//		{
//			pWndSlot1->m_strTexture	= "WndBarunaEnchant01.bmp";
//			pWndSlot3->m_strTexture	= "WndBarunaEnchant02.bmp";
//		}
//	}
//#endif
	
	if( m_pItem[N_OFFERSEED] != NULL && 
		m_pItem[N_ITEM] != NULL )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;

	return TRUE;
}

#ifdef BARUNA_ULTIMATE_UPDATE
//--------------------------------------------------------------------------------------------------------------
//CWndBarunaUltimateTrans
CWndBarunaUltimateTrans::CWndBarunaUltimateTrans( ) : 
m_dwDeltaTime( 0 ),
m_bSendPacket(FALSE)
{
	memset( m_objID_Baruna, NULL_ID, sizeof( m_objID_Baruna ) );
}

CWndBarunaUltimateTrans::~CWndBarunaUltimateTrans( )
{
}

void CWndBarunaUltimateTrans::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot_Baruna[N_OFFERSEED], point ) )
		{
			m_objID_Baruna[N_OFFERSEED] = NULL_ID;
		}
		else if( PtInRect( &m_rectSlot_Baruna[N_ITEM], point ) )
		{
			m_objID_Baruna[N_ITEM] = NULL_ID;
		}
		else if( PtInRect( &m_rectSlot_Baruna[N_JEWELRY], point ) )
		{
			m_objID_Baruna[N_JEWELRY] = NULL_ID;
		}

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_objID_Baruna[N_OFFERSEED] != NULL_ID &&
			m_objID_Baruna[N_ITEM] != NULL_ID &&
			m_objID_Baruna[N_JEWELRY] != NULL_ID)
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

void CWndBarunaUltimateTrans::OnDraw( C2DRender* p2DRender ) 
{ 
	
	
	for( int i = 0; i <= N_JEWELRY; ++i )
	{
		if( m_objID_Baruna[ i ] != NULL_ID )
		{
			FLItemElem* pItem;
		
			pItem = g_pPlayer->m_Inventory.GetAtId( m_objID_Baruna[ i ] );
		
			if( IsUsableItem( pItem ) )
				p2DRender->RenderTexture( m_rectSlot_Baruna[i].TopLeft(), pItem->GetTexture() );
		}
	}
} 

//---------------------------------------------------------------------------------------------------------
void CWndBarunaUltimateTrans::InitCtrl()
{
	memset( m_objID_Baruna, NULL_ID, sizeof( m_objID_Baruna ) );

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndBarunaUltimateTrans::InitCtrl()" ) );

	pBtnOK->EnableWindow( FALSE );
}
void CWndBarunaUltimateTrans::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
	CWndStatic* pWndSlot2 = (CWndStatic*)GetDlgItem( WIDC_STATIC3 );
	CWndStatic* pWndSlot3 = (CWndStatic*)GetDlgItem( WIDC_STATIC4 );

	if( !( pWndSlot1 && pWndSlot2 && pWndSlot3 ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndBarunaUltimateTrans::OnInitialUpdate()" ) );

	m_rectSlot_Baruna[N_OFFERSEED] = pWndSlot1->GetWndRect( );
	m_rectSlot_Baruna[N_ITEM]= pWndSlot2->GetWndRect( );
	m_rectSlot_Baruna[N_JEWELRY] = pWndSlot3->GetWndRect( );

	
	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
	InitCtrl();
} 

// Calling this function for the first time opens the window.
BOOL CWndBarunaUltimateTrans::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_ULTIMATETRANS, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndBarunaUltimateTrans::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		DoModalConfirm( );
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		DoModalConfirm( );
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

void CWndBarunaUltimateTrans::DoModalConfirm( )
{
	FLItemElem* pItem;
	
	pItem = g_pPlayer->m_Inventory.GetAtId( m_objID_Baruna[N_ITEM] );
	
	if( !pItem )
		return;

	int nEnchantCount = pItem->GetAbilityOption( );

	if ( nEnchantCount == 20 )
	{
		//g_DPlay.SendUltimateTransWeapon(m_objID_Baruna[N_ITEM],m_objID_Baruna[N_OFFERSEED], m_objID_Baruna[N_JEWELRY]);
		SendPacket();
	}

}



BOOL CWndBarunaUltimateTrans::SendPacket()
{
	m_bSendPacket = TRUE;

	FLPacketItemUpgradeUltimateTransReq kPacket;
	
	kPacket.dwMainItemObjID			= m_objID_Baruna[N_ITEM];			//Item
	kPacket.dwMaterialItemObjID1	= m_objID_Baruna[N_OFFERSEED];		//Material1
	kPacket.dwMaterialItemObjID2	= m_objID_Baruna[N_JEWELRY];		//Material2

	if( m_pParentWnd )
	{
		kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
	}

	g_DPlay.SendPacket( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );
	
	return	TRUE;
}


void CWndBarunaUltimateTrans::ReceivedPacket( )
{
	m_bSendPacket = FALSE;
	memset( m_objID_Baruna, NULL_ID, sizeof( m_objID_Baruna ) );
}

BOOL CWndBarunaUltimateTrans::Process()
{
	return CWndBase::Process( );
}

BOOL CWndBarunaUltimateTrans::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	// Allow only items from the inventory
	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY != pWndFrame->GetWndId( ) && APP_BAG_EX != pWndFrame->GetWndId( ) )			
	{
		return FALSE;
	}
	
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );

	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;


	//check slot
	if( PtInRect( &m_rectSlot_Baruna[N_JEWELRY], point ) )		// cash item
	{
		//if( IK3_BARUNA_PROTECTION == pProp->dwItemKind3 || IK3_BARUNA_PROTECTION_KEEP == pProp->dwItemKind3 )
		if ( pItem->m_nItemNum >= 5 )
			m_objID_Baruna[N_JEWELRY] = pShortcut->m_dwId;
		/*else
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_GHOUSE_BARUNASMELPROT) ); //Register Baruna's Protection
			return FALSE;
		}*/
	}
	else 
	if( PtInRect( &m_rectSlot_Baruna[N_ITEM], point ) )		//item( weapon )
	{
		if( pProp->IsBaruna( ) )	
			m_objID_Baruna[N_ITEM] = pShortcut->m_dwId;
		else						
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT01) ); //"You must register a Baruna item
			return FALSE; 
		}
	}
	else 
	if( PtInRect( &m_rectSlot_Baruna[N_OFFERSEED], point ) )		//offerseed
	{

		if( IK3_OPERCID == pProp->dwItemKind3 )	
			m_objID_Baruna[N_OFFERSEED] = pShortcut->m_dwId; 
		else								
		{ 
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_NEWSMELT02) ); //Register the Offer Seed item!
			return FALSE;
		}
	}

	
	if( m_objID_Baruna[N_OFFERSEED] != NULL_ID && 
		m_objID_Baruna[N_ITEM] != NULL_ID )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;

	return TRUE;
}

//--------------------------------------------------------------------------------------------------------------
#endif	// BARUNA_ULTIMATE_UPDATE
//CWndProduceOfferSeed
CWndProduceOfferSeed::CWndProduceOfferSeed( ) : m_bSendPacket(FALSE)
{
	for( int i = 0; i <= N_MEAL; ++i )
	{
		m_pItem[i] = NULL;
	}
}

CWndProduceOfferSeed::~CWndProduceOfferSeed( )
{
}

void CWndProduceOfferSeed::OnDestroy()
{
	for( int i = 0; i <= N_MEAL; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}
void CWndProduceOfferSeed::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot[N_OFFER], point ) && m_pItem[N_OFFER])
		{
			m_pItem[N_OFFER]->SetExtra ( 0 );
			m_pItem[N_OFFER] = NULL;
		}
		else if( PtInRect( &m_rectSlot[N_CID], point ) && m_pItem[N_CID])
		{
			m_pItem[N_CID]->SetExtra ( 0 );
			m_pItem[N_CID] = NULL;
		} 
		else if( PtInRect( &m_rectSlot[N_MEAL], point ) && m_pItem[N_MEAL])
		{
			m_pItem[N_MEAL]->SetExtra ( 0 );
			m_pItem[N_MEAL] = NULL;
		} 

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_OFFER] && m_pItem[N_CID] && m_pItem[N_MEAL])
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}


void CWndProduceOfferSeed::OnDraw( C2DRender* p2DRender ) 
{
	for( int i = 0; i <= N_MEAL; ++i )
	{
		if( m_pItem[ i ] )
		{	
			//if( IsUsableItem( pItem ) )
			p2DRender->RenderTexture( m_rectSlot[i].TopLeft(), m_pItem[ i ]->GetTexture() );
		}
	}
} 

void CWndProduceOfferSeed::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC1 );
	CWndStatic* pWndSlot2 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );
	CWndStatic* pWndSlot3 = (CWndStatic*)GetDlgItem( WIDC_STATIC3 );

	if( !( pWndSlot1 && pWndSlot2 && pWndSlot3 ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOfferSeed::OnInitialUpdate()" ) );

	m_rectSlot[N_OFFER] = pWndSlot1->GetWndRect( );
	m_rectSlot[N_CID] = pWndSlot2->GetWndRect( );
	m_rectSlot[N_MEAL] = pWndSlot3->GetWndRect( );

	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOfferSeed::OnInitialUpdate()" ) );
	for( int i = 0; i <= N_MEAL; ++i )
	{
		m_pItem[i] = NULL;
	}

	pBtnOK->EnableWindow( FALSE );
} 

// Calling this function for the first time opens the window.
BOOL CWndProduceOfferSeed::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_OFFERSEED, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndProduceOfferSeed::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		SendPacket();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		SendPacket();
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

BOOL CWndProduceOfferSeed::SendPacket( )
{
	m_bSendPacket = TRUE;
	T_PACKET_OPERCID_CREATE kPacket = { 0 };
	//mem_set( &kPacket, 0, sizeof( kPacket ) );
	kPacket.dwOperObjid = m_pItem[N_OFFER]->m_dwObjId;
	kPacket.dwCidObjid = m_pItem[N_CID]->m_dwObjId;
	kPacket.dwBaryummealObjid = m_pItem[N_MEAL]->m_dwObjId;

	g_DPlay.SendReqOperCidCreate( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );

	return	TRUE;
}

void CWndProduceOfferSeed::ReceivedPacket( )
{
	m_bSendPacket = FALSE;
	for( int i = 0; i <= N_MEAL; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
}

BOOL CWndProduceOfferSeed::Process()
{
	return TRUE;
}

BOOL CWndProduceOfferSeed::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if( IK3_OPER == pProp->dwItemKind3 )
	{
		if( m_pItem[N_OFFER] )
			m_pItem[N_OFFER]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_OFFER] = pItem; 
	}
	else if( IK3_CID == pProp->dwItemKind3 )
	{
		if( m_pItem[N_CID] )
			m_pItem[N_CID]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_CID] = pItem; 
	}
	else if( IK3_MEAL == pProp->dwItemKind3 )
	{
		if( m_pItem[N_MEAL] )
			m_pItem[N_MEAL]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_MEAL] = pItem; 
	}
	else
		return FALSE;

	
	if( m_pItem[N_OFFER] && m_pItem[N_CID] && m_pItem[N_MEAL] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

BOOL CWndProduceOfferSeed::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY == pWndFrame->GetWndId( ) || APP_BAG_EX == pWndFrame->GetWndId( ) )	// Check conditions for items from the inventory
	{
		FLItemElem* pItem;
		pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
		
		if( !IsUsableItem( pItem ) )
			return FALSE;

		PT_ITEM_SPEC pProp = pItem->GetProp();
		if( !pProp )
			return FALSE;

       	//check slot
		if( PtInRect( &m_rectSlot[N_OFFER], point ) )		// offer
		{	
			if( IK3_OPER == pProp->dwItemKind3 )
			{
				if( m_pItem[N_OFFER] )
					m_pItem[N_OFFER]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);

				m_pItem[N_OFFER] = pItem; 
			}
			else									
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_OPERCID01) );		//Offer must be registered
				return FALSE; 
			}
		}
		else if( PtInRect( &m_rectSlot[N_CID], point ) )	//seed
		{
			if( IK3_CID == pProp->dwItemKind3 )	
			{
				if( m_pItem[N_CID] )
					m_pItem[N_CID]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);

				m_pItem[N_CID] = pItem; 
			}
			else									
			{ 
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_OPERCID02) );		//Seed must be registered
				return FALSE; 
			}
		}
		else if( PtInRect( &m_rectSlot[N_MEAL], point ) )	//Barium Powder
		{
			if( IK3_MEAL == pProp->dwItemKind3 )
			{
				if( m_pItem[N_CID] )
					m_pItem[N_CID]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);

				m_pItem[N_MEAL] = pItem; 
			}
			else									
			{ 
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_OPERCID03) );		//Barium Powder must be registered
				return FALSE; 
			}
		}

	}
	else
	{
		//AfxMessageBox( "No inventory item" );
		return FALSE;
	}

// 	//check enable button OK
// 	for( int i = 0; i < N_MAX; ++i )
// 	{
// 		if( m_objID[ i ] == 0 )
// 			return FALSE;
// 	}

	if( m_pItem[N_OFFER] && m_pItem[N_CID] && m_pItem[N_MEAL] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return FALSE;
	
	return TRUE;
}

//--------------------------------------------------------------------------------------------------------------
//CWndProduceOffer
CWndProduceOffer::CWndProduceOffer( ) : m_bSendPacket(FALSE)
{
	for( int i = 0; i <= N_OFFERMIX; ++i )
	{
		m_pItem[i] = NULL;
	}
}

CWndProduceOffer::~CWndProduceOffer( )
{
}

void CWndProduceOffer::OnDestroy()
{
	for( int i = 0; i <= N_OFFERMIX; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}
void CWndProduceOffer::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot[N_OFFER], point ) && m_pItem[N_OFFER])
		{
			m_pItem[N_OFFER]->SetExtra ( 0 );
			m_pItem[N_OFFER] = NULL;
		}
		else if( PtInRect( &m_rectSlot[N_OFFERMIX], point ) && m_pItem[N_OFFERMIX])
		{
			m_pItem[N_OFFERMIX]->SetExtra ( 0 );
			m_pItem[N_OFFERMIX] = NULL;
		} 
		

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_OFFER] && m_pItem[N_OFFERMIX] )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}


void CWndProduceOffer::OnDraw( C2DRender* p2DRender ) 
{
	for( int i = 0; i <= N_OFFERMIX; ++i )
	{
		if( m_pItem[i] )
		{
			//if( IsUsableItem( pItem ) )
				p2DRender->RenderTexture( m_rectSlot[i].TopLeft(), m_pItem[i]->GetTexture() );
		}
	}
} 

void CWndProduceOffer::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC1 );
	CWndStatic* pWndSlot2 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );

	if( !( pWndSlot1 && pWndSlot2 ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOfferSeed::OnInitialUpdate()" ) );

	m_rectSlot[N_OFFER] = pWndSlot1->GetWndRect( );
	m_rectSlot[N_OFFERMIX] = pWndSlot2->GetWndRect( );

	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOffer::OnInitialUpdate()" ) );
	for( int i = 0; i <= N_OFFERMIX; ++i )
	{
		m_pItem[i] = NULL;
	}

	pBtnOK->EnableWindow( FALSE );
} 

// Calling this function for the first time opens the window.
BOOL CWndProduceOffer::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_OFFER, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndProduceOffer::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		SendPacket();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		SendPacket();
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

BOOL CWndProduceOffer::SendPacket( )
{
	m_bSendPacket = TRUE;

	T_PACKET_OPER_CREATE kPacket = { 0 };
	//mem_set( &kPacket, 0, sizeof( kPacket ) );
	kPacket.dwOperPieceObjid= m_pItem[N_OFFER]->m_dwObjId;
	kPacket.dwOperPieceCombineObjid = m_pItem[N_OFFERMIX]->m_dwObjId;

	g_DPlay.SendReqOperCreate( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );

	return	TRUE;
}

BOOL CWndProduceOffer::Process()
{
	return TRUE;
}

BOOL CWndProduceOffer::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if( IK3_OPERCRYSTAL == pProp->dwItemKind3 )
	{
		if( m_pItem[N_OFFER] )
			m_pItem[N_OFFER]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_OFFER] = pItem; 
	}
	else if( IK3_OPERMIX == pProp->dwItemKind3 )
	{
		if( m_pItem[N_OFFERMIX] )
			m_pItem[N_OFFERMIX]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_OFFERMIX] = pItem; 
	}
	else
		return FALSE;

	
	if( m_pItem[N_OFFER] && m_pItem[N_OFFERMIX] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

BOOL CWndProduceOffer::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY == pWndFrame->GetWndId( ) || APP_BAG_EX == pWndFrame->GetWndId() )			// Check conditions for items from the inventory
	{
		FLItemElem* pItem;
	
		pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
			
		if( !IsUsableItem( pItem ) )
			return FALSE;

		PT_ITEM_SPEC pProp = pItem->GetProp();
		if( !pProp )
			return FALSE;

       	//check slot
		if( PtInRect( &m_rectSlot[N_OFFER], point ) )		// offer crystal
		{	
			if( IK3_OPERCRYSTAL == pProp->dwItemKind3 )
			{
				if( m_pItem[N_OFFER] )
					m_pItem[N_OFFER]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);
				m_pItem[N_OFFER] = pItem; 
			}
			else										
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_GHOUSE_OPERPIECE) );	//This item cannot be registered.
				return FALSE; 
			}
		}
		else if( PtInRect( &m_rectSlot[N_OFFERMIX], point ) )	//Offer fusion agent
		{
			if( IK3_OPERMIX == pProp->dwItemKind3 )
			{
				if( m_pItem[N_OFFERMIX] )
					m_pItem[N_OFFERMIX]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);
				m_pItem[N_OFFERMIX] = pItem; 
			}
			else									
			{
				g_WndMng.OpenMessageBox( prj.GetText( TID_MMI_GHOUSE_OPERMIX) );	//This item cannot be registered.
				return FALSE; 
			}
		}
	
	}
	else
	{
		//AfxMessageBox( "No inventory item" );
		return FALSE;
	}

// 	//check enable button OK
// 	for( int i = 0; i < N_MAX; ++i )
// 	{
// 		if( m_objID[ i ] == 0 )
// 			return FALSE;
// 	}

	if( m_pItem[N_OFFER] && m_pItem[N_OFFERMIX] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;
	
	return TRUE;
}

void CWndProduceOffer::ReceivedPacket( )
{
	m_bSendPacket = FALSE;
	for( int i = 0; i <= N_OFFERMIX; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
}


//--------------------------------------------------------------------------------------------------------------
//CWndProduceSeed
CWndProduceSeed::CWndProduceSeed( ) : m_bSendPacket(FALSE)
{
	for( int i = 0; i <= N_CIDMIX; ++i )
	{
		m_pItem[i] = NULL;
	}
}

CWndProduceSeed::~CWndProduceSeed( )
{
}

void CWndProduceSeed::OnDestroy()
{
	for( int i = 0; i <= N_CIDMIX; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}

void CWndProduceSeed::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot[N_CID], point ) && m_pItem[N_CID])
		{
			m_pItem[N_CID]->SetExtra ( 0 );
			m_pItem[N_CID] = NULL;
		}
		else if( PtInRect( &m_rectSlot[N_CIDMIX], point ) && m_pItem[N_CIDMIX])
		{
			m_pItem[N_CIDMIX]->SetExtra ( 0 );
			m_pItem[N_CIDMIX] = NULL;
		} 
		

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_CID] && m_pItem[N_CIDMIX] )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

void CWndProduceSeed::OnDraw( C2DRender* p2DRender ) 
{ 
	for( int i = 0; i <= N_CIDMIX; ++i )
	{
		if( m_pItem[ i ] )
		{
			//if( IsUsableItem( m_pItem[ i ] ) )
				p2DRender->RenderTexture( m_rectSlot[i].TopLeft(), m_pItem[ i ]->GetTexture() );
		}
	}
} 

void CWndProduceSeed::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC1 );
	CWndStatic* pWndSlot2 = (CWndStatic*)GetDlgItem( WIDC_STATIC2 );

	if( !( pWndSlot1 && pWndSlot2 ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOfferSeed::OnInitialUpdate()" ) );

	m_rectSlot[N_CID] = pWndSlot1->GetWndRect( );
	m_rectSlot[N_CIDMIX] = pWndSlot2->GetWndRect( );

	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceSeed::OnInitialUpdate()" ) );
	for( int i = 0; i <= N_CIDMIX; ++i )
	{
		m_pItem[i] = NULL;
	}

	pBtnOK->EnableWindow( FALSE );
} 

// Calling this function for the first time opens the window.
BOOL CWndProduceSeed::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_SEED, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndProduceSeed::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		SendPacket();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		SendPacket();
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

BOOL CWndProduceSeed::SendPacket( )
{
	m_bSendPacket = TRUE;

	if( !m_pItem[N_CID] )
		return FALSE;

	PT_ITEM_SPEC pProp = m_pItem[N_CID]->GetProp();
	if( !pProp )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceSeed::SendPacket" ) );

	//If the item level is greater than 1, request an upgrade to the next tier
	if( pProp->dwItemLV > 1 )	
	{
		T_PACKET_CIDPIECE_UPGRADE kPacket = { 0 };
		//mem_set( &kPacket, 0, sizeof( kPacket ) );
		kPacket.dwCidPieceObjid = m_pItem[N_CID]->m_dwObjId;
		kPacket.dwCidPieceCombineObjid = m_pItem[N_CIDMIX]->m_dwObjId;
		g_DPlay.SendReqCidPieceUpgrade( &kPacket );
	}
	// If it is 1, request seed creation
	else if ( pProp->dwItemLV == 1 )
	{
		T_PACKET_CID_CREATE kPacket = { 0 };
		//mem_set( &kPacket, 0, sizeof( kPacket ) );
		kPacket.dwCidObjid = m_pItem[N_CID]->m_dwObjId;
		kPacket.dwCidCombineObjid = m_pItem[N_CIDMIX]->m_dwObjId;

		g_DPlay.SendReqCidCreate( &kPacket );
	}
	//If it comes in here, it is a data error
	else 
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceSeed::SendPacket" ) );
		return FALSE;
	}

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );

	return	TRUE;
}

BOOL CWndProduceSeed::Process()
{
	return TRUE;
}

BOOL CWndProduceSeed::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if( IK3_CIDCRYSTAL == pProp->dwItemKind3 )	
	{		
		if( !pItem )
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID05) );	//Insufficient quantity ( must be 10 )
			return FALSE;
		}

		if( pProp->dwItemLV > 1 && 10 > pItem->m_nItemNum )
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID05) );	//Insufficient quantity ( must be 10 )
			return FALSE;
		}

		if( m_pItem[N_CID] )
			m_pItem[N_CID]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 10);
		m_pItem[N_CID] = pItem; 
	}
	else if( IK3_CIDMIX == pProp->dwItemKind3 )	
	{
		// If a crystal is registered, check the grade
		if( m_pItem[N_CID] )
		{
			PT_ITEM_SPEC pPropCry = m_pItem[N_CID]->GetProp();

			if( !(pPropCry && pProp) )
				return FALSE;

			//Cannot register if the crystal level and the fusion agent level differ
			if( pPropCry->dwItemLV != pProp->dwItemLV )
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID06) ); //This is a seed fusion agent of a grade that cannot be used with the registered seed crystal.
				return FALSE;
			}

			if( m_pItem[N_CIDMIX] )
				m_pItem[N_CIDMIX]->SetExtra ( 0 );
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_CIDMIX] = pItem; 
		}
	}
	else
		return FALSE;

	
	if( m_pItem[N_CID] && m_pItem[N_CIDMIX] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

BOOL CWndProduceSeed::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY == pWndFrame->GetWndId( ) || APP_BAG_EX == pWndFrame->GetWndId() )			// Check conditions for items from the inventory
	{
		FLItemElem* pItem;
		pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
		
		if( !IsUsableItem( pItem ) )
			return FALSE;

		PT_ITEM_SPEC pProp = pItem->GetProp();
		if( !pProp )
			return FALSE;

       	//check slot
		if( PtInRect( &m_rectSlot[N_CID], point ) )		// cid crystal
		{	
			if( IK3_CIDCRYSTAL == pProp->dwItemKind3 )	
			{
				FLItemElem* pItem;
				
				pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
				
				if( !pItem )
				{
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID05) );	//Insufficient quantity ( must be 10 )
					return FALSE;
				}

				if( pProp->dwItemLV > 1 && 10 > pItem->m_nItemNum )
				{
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID05) );	//Insufficient quantity ( must be 10 )
					return FALSE;
				}

				if( m_pItem[N_CID] )
					m_pItem[N_CID]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 10);
				m_pItem[N_CID] = pItem; 
			}
			else								
			{ 
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID01) );	//Item that cannot be registered
				return FALSE; 
			}
		}
		else if( PtInRect( &m_rectSlot[N_CIDMIX], point ) )	//cid fusion agent
		{
			if( IK3_CIDMIX == pProp->dwItemKind3 )	
			{
                // If a crystal is registered, check the grade
			
				if( m_pItem[N_CID] )
				{
					PT_ITEM_SPEC pPropCry = m_pItem[N_CID]->GetProp();

					if( !(pPropCry && pProp) )
						return FALSE;

					//Cannot register if the crystal level and the fusion agent level differ
					if( pPropCry->dwItemLV != pProp->dwItemLV )
					{
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID06) ); //This is a seed fusion agent of a grade that cannot be used with the registered seed crystal.
						return FALSE;
					}

					if( m_pItem[N_CIDMIX] )
						m_pItem[N_CIDMIX]->SetExtra ( 0 );
					pItem->SetExtra(pItem->GetExtra() + 1);
					m_pItem[N_CIDMIX] = pItem; 
				}

			}
			
			else							
			{ 
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_NEWSMELT_CID01) );	//Item that cannot be registered
				return FALSE; 
			}
		}
	
	}
	else
	{
//		AfxMessageBox( "No inventory item" );
		return FALSE;
	}

// 	//check enable button OK
// 	for( int i = 0; i < N_MAX; ++i )
// 	{
// 		if( m_objID[ i ] == 0 )
// 			return FALSE;
// 	}

	if( m_pItem[N_CID] && m_pItem[N_CIDMIX] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
	{
		return TRUE;
	}
	
	
	return TRUE;
}

void CWndProduceSeed::ReceivedPacket( )
{
	m_bSendPacket = FALSE;
	for( int i = 0; i <= N_CIDMIX; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
}

//--------------------------------------------------------------------------------------------------------------
//CWndExtractOffer
CWndExtractOffer::CWndExtractOffer( ) : m_bSendPacket(FALSE)
{
	for( int i = 0; i <= N_EXTOFFER; ++i )
	{
		m_pItem[i] = NULL;
	}
}

CWndExtractOffer::~CWndExtractOffer( )
{
}

void CWndExtractOffer::OnDestroy()
{
	for( int i = 0; i <= N_EXTOFFER; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}

void CWndExtractOffer::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot[N_EXTOFFER], point ) && m_pItem[N_EXTOFFER])
		{
			m_pItem[N_EXTOFFER]->SetExtra ( 0 );
			m_pItem[N_EXTOFFER] = NULL;
		}
		

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_EXTOFFER] )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

void CWndExtractOffer::OnDraw( C2DRender* p2DRender ) 
{
	for( int i = 0; i <= N_EXTOFFER; ++i )
	{
		if( m_pItem[i] )
		{		
//			if( IsUsableItem( m_pItem[i] ) )
				p2DRender->RenderTexture( m_rectSlot[i].TopLeft(), m_pItem[i]->GetTexture() );
		}
	}
} 

void CWndExtractOffer::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndStatic* pWndSlot1 = (CWndStatic*)GetDlgItem( WIDC_STATIC1 );

	if( !pWndSlot1 )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndProduceOfferSeed::OnInitialUpdate()" ) );

	m_rectSlot[N_EXTOFFER] = pWndSlot1->GetWndRect( );

	// Move the window to the center.
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndExtractOffer::OnInitialUpdate()" ) );
	for( int i = 0; i <= N_EXTOFFER; ++i )
	{
		m_pItem[i] = NULL;
	}

	pBtnOK->EnableWindow( FALSE );
} 

// Calling this function for the first time opens the window.
BOOL CWndExtractOffer::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_EXTRACT_OFFER, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndExtractOffer::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( EN_RETURN == message )
	{
		SendPacket();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BUTTON1:
		SendPacket();
		break;

	case WIDC_BUTTON2:
		Destroy();
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

BOOL CWndExtractOffer::SendPacket( )
{
	m_bSendPacket = TRUE;

	T_PACKET_OPER_EXTRACT kPacket = { 0 };
	//mem_set( &kPacket, 0, sizeof( kPacket ) );
	kPacket.dwMaterialObjid = m_pItem[N_EXTOFFER]->m_dwObjId;
	g_DPlay.SendReqOperExtract( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
	if( pBtn )
		pBtn->EnableWindow( FALSE );

	return	TRUE;
}

BOOL CWndExtractOffer::Process()
{
	return TRUE;
}

BOOL CWndExtractOffer::SetItem(FLItemElem* pItemElem)
{
	if( !IsUsableItem( pItemElem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItemElem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if( pProp->dwItemKind1 == IK1_ARMOR || pProp->dwReferStat1 == WEAPON_GENERAL)
	{
		if( pItemElem->IsAccessory( ) == TRUE || pProp->IsAccessory() == TRUE )
			return FALSE;
		else
		{
			if( m_pItem[N_EXTOFFER] )
				m_pItem[N_EXTOFFER]->SetExtra ( 0 );
			pItemElem->SetExtra(pItemElem->GetExtra() + 1);
			m_pItem[N_EXTOFFER] = pItemElem; 
		}
	}
	
	if(m_pItem[N_EXTOFFER])
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

BOOL CWndExtractOffer::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	//gmpbigsun( 20101116 ) : Added portable bag check
	if( APP_INVENTORY == pWndFrame->GetWndId( ) || APP_BAG_EX == pWndFrame->GetWndId() )			// Check conditions for items from the inventory
	{
		FLItemElem* pItem;

		pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
		
		if( !IsUsableItem( pItem ) )
			return FALSE;

		PT_ITEM_SPEC pProp = pItem->GetProp();
		if( !pProp )
			return FALSE;

       	//check slot
		if( PtInRect( &m_rectSlot[N_EXTOFFER], point ) )		// Normal item
		{	
			if( pProp->dwItemKind1 == IK1_ARMOR || pProp->dwReferStat1 == WEAPON_GENERAL)
			{
				if( pItem->IsAccessory( ) == TRUE || pProp->IsAccessory() == TRUE )
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_GHOUSE_OPERENCHANT) );	//Only weapons and armor of Unique grade or below can be extracted
				else
				{
					if( m_pItem[N_EXTOFFER] )
						m_pItem[N_EXTOFFER]->SetExtra ( 0 );
					pItem->SetExtra(pItem->GetExtra() + 1);
					m_pItem[N_EXTOFFER] = pItem; 
				}
			}
			else
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_GHOUSE_OPERENCHANT) );	//Only weapons and armor of Unique grade or below can be extracted
			}
		}
	
	}
	else
	{
	//	AfxMessageBox( "No inventory item" );
		return FALSE;
	}
// 
// 	//check enable button OK
// 	for( int i = 0; i < N_MAX; ++i )
// 	{
// 		if( m_objID[ i ] == 0 )
// 			return FALSE;
// 	}
	
	if(m_pItem[N_EXTOFFER])
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

void CWndExtractOffer::ReceivedPacket( )
{
	m_bSendPacket = FALSE;
	for( int i = 0; i <= N_EXTOFFER; ++i )
	{
		m_pItem[i] = NULL;
	}
}

//--------------------------------------------------------------------------------------------------------------
//CWndBarunaNPC
CWndBarunaNPC::CWndBarunaNPC( ) :
m_idNPC( 0 ),
m_bWait( FALSE ),
m_dwExpRatio( 100 ),
m_pGaugeEXP( NULL ),
m_nWidth( 0 )
{
	m_pEnchantBaruna = NULL;
	m_pOperCid = NULL;
	m_pOper = NULL;
	m_pCid = NULL;
	m_pExtractOper = NULL;
	//_JIN_NEW_BARUNA_PEARCING
	m_pPearcing = NULL;
	m_bNoCloseButton = TRUE;
	m_pWakeup = NULL;
	m_pWakeup_Cancel = NULL;
	m_pElement_Smelt = NULL;
#ifdef BARUNA_ULTIMATE_UPDATE
	m_pUltimateTrans = NULL;
#endif
}

CWndBarunaNPC::~CWndBarunaNPC( )
{
	SAFE_DELETE( m_pEnchantBaruna );
	SAFE_DELETE( m_pOperCid );
	SAFE_DELETE( m_pOper );
	SAFE_DELETE( m_pCid );
	SAFE_DELETE( m_pExtractOper );
	//_JIN_NEW_BARUNA_PEARCING
	SAFE_DELETE( m_pPearcing );
	SAFE_DELETE( m_pWakeup );
	SAFE_DELETE( m_pWakeup_Cancel );
	SAFE_DELETE( m_pElement_Smelt );
#ifdef BARUNA_ULTIMATE_UPDATE
	SAFE_DELETE( m_pUltimateTrans );
#endif
	DeleteDeviceObjects();
}

void CWndBarunaNPC::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	
	if(GetWndBase( APP_BAG_EX )) 
		GetWndBase( APP_BAG_EX )->Destroy();
	if(GetWndBase( APP_DROP_CONFIRM )) 
		GetWndBase( APP_DROP_CONFIRM )->Destroy();
	if(GetWndBase( APP_DROP_ITEM )) 
		GetWndBase( APP_DROP_ITEM )->Destroy();
	if(GetWndBase( APP_BANK)) 
		GetWndBase( APP_BANK )->Destroy();
	if(GetWndBase( APP_BANK_PASSWORD )) 
		GetWndBase( APP_BANK_PASSWORD )->Destroy();
	if(GetWndBase( APP_TRADE )) 
		GetWndBase( APP_TRADE )->Destroy();
	if(GetWndBase( APP_GUILD_BANK )) 
		GetWndBase( APP_GUILD_BANK )->Destroy();

	m_texGauFillNormal.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(),"GauEmptyNormal.bmp" ), 0xffff00ff, TRUE );
	
    
	CWndStatic* pWndLevel = (CWndStatic*)GetDlgItem( WIDC_STATIC3 );
	if( pWndLevel )
	{
		pWndLevel->SetTitle( "0" );
	}

	// Move the window to the center.
//	CRect rectRoot = m_pWndRoot->GetLayoutRect();
//	CRect rectWindow = GetWindowRect();
	CPoint point( 0, 110 );
	Move( point );
} 

// Calling this function for the first time opens the window.
BOOL CWndBarunaNPC::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Open the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_NPC, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndBarunaNPC::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

BOOL CWndBarunaNPC::Process()
{
	//The object is created after the window is created, so once the object is created, update the related info.
	if( m_bWait )
	{
		CMover* pBaruna = prj.GetMover( m_idNPC );
		if( pBaruna )
		{
			m_bWait = FALSE;
			SetNPCInfo( m_idNPC, m_dwLevel, m_dwExpRatio );
		}
	}

	return CWndBase::Process( );
}

BOOL CWndBarunaNPC::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	//The main window has nothing to handle.
	//This function is called if a child window's ::OnDropIcon returns FALSE.
	return FALSE;
}

void CWndBarunaNPC::OnDraw( C2DRender* p2DRender ) 
{ 
	//gauge
	m_pTheme->RenderGauge( p2DRender, &m_rectEXP, 0xff22ae11, m_pGaugeEXP, &m_texGauFillNormal );

	char szTemp[16] = { 0, };
	FLSPrintf(szTemp, _countof( szTemp ), "%d%%", m_dwExpRatio );
	p2DRender->TextOut( m_rectEXP.left + 20, m_rectEXP.top, szTemp, 0xffdd32ee, 0xff000000 );

	//face
	CMover* pBaruna = prj.GetMover( m_idNPC );
	if( !pBaruna )
		return;

	CModelObject* pModelNPC = (CModelObject*)pBaruna->GetModel( );
	if( !pModelNPC )
		return;

	LPWNDCTRL lpFace = GetWndCtrl( WIDC_CUSTOM2 );
	if( !lpFace )
		return;

	CPoint point;
	point = CPoint( lpFace->rect.left-12, lpFace->rect.top-22 );
	
//	if(m_pTexPetStatusBg != NULL)
//		m_pTexPetStatusBg->Render( p2DRender,  point );		

	LPDIRECT3DDEVICE9 pd3dDevice = p2DRender->m_pd3dDevice;
	pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0xffa08080, 1.0f, 0 ) ;

	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_FILLMODE, D3DFILL_SOLID );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );

	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
	pd3dDevice->SetSamplerState( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );		
	pd3dDevice->SetSamplerState( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );		

	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );

	// Viewport setup
	D3DVIEWPORT9 viewport;

	viewport.X      = p2DRender->m_ptOrigin.x + lpFace->rect.left;
	viewport.Y      = p2DRender->m_ptOrigin.y + lpFace->rect.top;
	viewport.Width  = lpFace->rect.Width();
	viewport.Height = lpFace->rect.Height();
	viewport.MinZ   = 0.0f;
	viewport.MaxZ   = 1.0f;

	pd3dDevice->SetViewport(&viewport);

	// Projection
	D3DXMATRIX matProj;
	D3DXMatrixIdentity( &matProj );
	FLOAT fAspect = ((FLOAT)viewport.Width) / (FLOAT)viewport.Height;

	//gmpbigsun(20110114) Set the model radius and fov value according to the model size ratio
	float fRadius = pModelNPC->GetRadius( );

	// Correct it if it is too small
	if( fRadius < 0.8f )
		fRadius = 0.8f;

	fRadius *= 3.0f;
	if( fRadius <= 0.0f || fRadius > 10.0f )		//If the value is invalid, just use 4.0
		fRadius = 4.0f;

	FLOAT fov = D3DX_PI/fRadius;//(4.0f) 796.0f;
	FLOAT h = cos(fov/2.0f) / sin(fov/2.0f);
	FLOAT w = h * fAspect;
	D3DXMatrixOrthoLH( &matProj, w, h, CWorld::m_fNearPlane - 0.01f, CWorld::m_fFarPlane );
	pd3dDevice->SetTransform( D3DTS_PROJECTION, &matProj );

	D3DXMATRIX  matView;

	// World
	D3DXMATRIXA16 matWorld;
//	D3DXMATRIXA16 matScale;
	D3DXMATRIXA16 matRot1, matRot2;
	D3DXMATRIXA16 matTrans;

	// Initialize
//	D3DXMatrixIdentity(&matScale);
	D3DXMatrixIdentity(&matRot1);
	D3DXMatrixIdentity(&matRot2);
	D3DXMatrixIdentity(&matTrans);
	D3DXMatrixIdentity(&matWorld);

	//Set according to the pet type.
	D3DXVECTOR3 vecEye( .0f, .0f, .0f );
	D3DXVECTOR3 vecLookAt;
//	float fScale = 1.0f;

	D3DXMATRIX* pMat = pModelNPC->GetMatrixBone( 0 );
	vecLookAt.x = pMat->_41;
	vecLookAt.y = pMat->_42;
	vecLookAt.z = pMat->_43;
	vecEye = vecLookAt;
	vecLookAt.z += 0.5f;

//	vecEye.x += 0.5f;
	vecEye.y += 0.5f;
	vecEye.z -= 3.0f; //* fRadius );

//	fScale = (1.0f / fRadius ) * 1.2f; // ( 2.0f * fRadius );	
//	D3DXMatrixScaling(&matScale, fScale, fScale, fScale);
	D3DXMatrixLookAtLH( &matView, &vecEye, &vecLookAt, &D3DXVECTOR3(0.0f,1.0f,0.0f) );
	pd3dDevice->SetTransform( D3DTS_VIEW, &matView );
	
//	D3DXMatrixMultiply(&matWorld,&matWorld,&matScale);
	D3DXMatrixMultiply(&matWorld, &matWorld,&matRot1);
	D3DXMatrixMultiply(&matWorld, &matWorld, &matTrans );
	pd3dDevice->SetTransform( D3DTS_WORLD, &matWorld );

	// Rendering
	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
	pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, CWorld::m_dwBgColor, 1.0f, 0 ) ;

	::SetTransformView( matView );
	::SetTransformProj( matProj );

	//gmpbigsun : window face fixed light
 	::SetLight( FALSE );
 	::SetFog( FALSE );
 	SetDiffuse( 1.0f, 1.0f, 1.0f );
 	SetAmbient( 1.0f, 1.0f, 1.0f );

	pModelNPC->SetTextureEx( pModelNPC->m_pModelElem->m_nTextureEx );
	pModelNPC->Render(pd3dDevice, &matWorld);
	
	pd3dDevice->SetRenderState( D3DRS_ZENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );
	pd3dDevice->SetRenderState( D3DRS_FOGENABLE, FALSE );
} 

void CWndBarunaNPC::SetNPCInfo( const OBJID id, DWORD level, DWORD expratio )
{
	m_idNPC = id;
	m_dwLevel = level;
	m_dwExpRatio = expratio;	// 0 ~ 100 

	CMover* pBaruna = prj.GetMover( id );
	if( !pBaruna )
	{
		m_bWait = TRUE;
		return;
	}

	//Window title
	SetTitle( pBaruna->GetName( ) );

	//Level
	CWndStatic* pWndLevel = (CWndStatic*)GetDlgItem( WIDC_STATIC3 );
	if( pWndLevel )
	{
		CString strTemp;
		strTemp.Format( "%d", m_dwLevel );
		pWndLevel->SetTitle( strTemp );
	}

	MakeGaugeRect( );
}

CWndNeuz* CWndBarunaNPC::CreateWnd( BARUNA_WNDS eWnd )
{
	//Check whether it is the player's own spirit, and do not create it if it is not
	if( !g_pPlayer )
		return NULL;

	CWorld* pWorld = g_pPlayer->GetWorld( );
	if( !pWorld )
		return NULL;

	CObj* pObj = pWorld->GetObjFocus( );
	if( !pObj )
		return NULL;

	if( pObj->m_dwType != OT_MOVER )
		return NULL;

	CMover* pFocusNpc = (CMover*)pObj;
	if( pFocusNpc->GetId() != m_idNPC )
		return NULL;
	
	//Remove the existing window and create a new one.
	switch( eWnd )
	{
	case BW_BARUNA:		
		SAFE_DELETE( m_pEnchantBaruna );
		m_pEnchantBaruna = new CWndEnchantBaruna;
		m_pEnchantBaruna->Initialize( this );
		return m_pEnchantBaruna;
	case BW_OPERCID:
		SAFE_DELETE( m_pOperCid );
		m_pOperCid = new CWndProduceOfferSeed;
		m_pOperCid->Initialize( this );
		return m_pOperCid;

	case BW_OPER:
		SAFE_DELETE( m_pOper );
		m_pOper = new CWndProduceOffer;
		m_pOper->Initialize( this );
		return m_pOper;

	case BW_CID:
		SAFE_DELETE( m_pCid );
		m_pCid = new CWndProduceSeed;
		m_pCid->Initialize( this );
		return m_pCid;

	case BW_EXTRACT_OPER:
		SAFE_DELETE( m_pExtractOper );
		m_pExtractOper = new CWndExtractOffer;
		m_pExtractOper->Initialize( this );
		return m_pExtractOper;
	case BW_BARUNA_PEARCING://_JIN_NEW_BARUNA_PEARCING
		SAFE_DELETE( m_pPearcing );
		m_pPearcing = new FLWndBarunaPearcing;
		m_pPearcing->Initialize( this );
		return m_pPearcing;
	case BW_BARUNA_WAKEUP:
		SAFE_DELETE( m_pWakeup );
		m_pWakeup = new CFLWndBaruna_Wakeup;
		m_pWakeup->Initialize( this );
		return m_pWakeup;
	case BW_BARUNA_WAKEUP_CANCEL:
		SAFE_DELETE( m_pWakeup_Cancel );
		m_pWakeup_Cancel = new CFLWndBaruna_Wakeup_Cancel;
		m_pWakeup_Cancel->Initialize( this );
		return m_pWakeup_Cancel;
	case BW_BARUNA_ELEMENT_SMELT:
		SAFE_DELETE( m_pElement_Smelt );
		m_pElement_Smelt = new CFLWndBaruna_Element_Smelt;
		m_pElement_Smelt->Initialize( this );
		return m_pElement_Smelt;
#ifdef BARUNA_ULTIMATE_UPDATE
	case BW_BARUNA_ULTIMATE_UPDATETRANS:
		SAFE_DELETE( m_pUltimateTrans );
		m_pUltimateTrans = new CWndBarunaUltimateTrans;
		m_pUltimateTrans->Initialize( this );
		return m_pUltimateTrans;
#endif
	default:
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndBarunaNPC::CreateWnd" ) );
		return NULL;
	}

	return NULL;
}

void CWndBarunaNPC::ReceivedPacket( BARUNA_WNDS eWnd, const DWORD dwResult )
{
	//Play a sound effect depending on success or failure
	//rst ? 

	PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());

	switch( eWnd )
	{
	case BW_BARUNA:												
		if( m_pEnchantBaruna )
			m_pEnchantBaruna->ReceivedPacket( );
		break; 
	case BW_OPERCID:		
		if( m_pOperCid )
			m_pOperCid->ReceivedPacket();		
		break;

	case BW_OPER:
		if( m_pOper )
			m_pOper->ReceivedPacket();			
		break;

	case BW_CID:			
		if( m_pCid )
			m_pCid->ReceivedPacket( );			
		break;

	case BW_EXTRACT_OPER:	
		if( m_pExtractOper )
			m_pExtractOper->ReceivedPacket( );	
		break;
	case BW_BARUNA_PEARCING://_JIN_NEW_BARUNA_PEARCING
		if( m_pPearcing )
			m_pPearcing->ReceivedPacket( dwResult );	
		break;
	case BW_BARUNA_WAKEUP:
		if( m_pWakeup )
			m_pWakeup->ReceivedPacket();	
		break;
	case BW_BARUNA_WAKEUP_CANCEL:
		if( m_pWakeup_Cancel )
			m_pWakeup_Cancel->ReceivedPacket();	
		break;
	case BW_BARUNA_ELEMENT_SMELT:
		if( m_pElement_Smelt )
			m_pElement_Smelt->ReceivedPacket();	
		break;
#ifdef BARUNA_ULTIMATE_UPDATE
	case BW_BARUNA_ULTIMATE_UPDATETRANS:
		if( m_pUltimateTrans )
			m_pUltimateTrans->ReceivedPacket();
		break;
#endif
	default:
		FLERROR_LOG( PROGRAM_NAME, _T( "CWndBarunaNPC::ReceivedPacket" ) );
		break;
	}
}

void CWndBarunaNPC::MakeGaugeRect( )
{
	LPWNDCTRL lpEXP   = GetWndCtrl( WIDC_CUSTOM1 );
	m_rectEXP = lpEXP->rect;

	int nWidthClient = lpEXP->rect.Width();
	float fOffsetRight = ( nWidthClient * m_dwExpRatio ) * 0.01f;

	m_rectEXP.right = m_rectEXP.left + (int)fOffsetRight;
	if( nWidthClient != m_nWidth )
	{
		m_pTheme->MakeGaugeVertex( m_pApp->m_pd3dDevice, &m_rectEXP, 0x64ff0000, m_pGaugeEXP, &m_texGauFillNormal );
		m_nWidth = nWidthClient;
	}
}

HRESULT CWndBarunaNPC::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pGaugeEXP == NULL )
	{
		m_pApp->m_pd3dDevice->CreateVertexBuffer( sizeof( TEXTUREVERTEX2 ) * 3 * 6, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 
			D3DFVF_TEXTUREVERTEX2, D3DPOOL_DEFAULT, &m_pGaugeEXP, NULL );
	}
	
	return S_OK;
}
HRESULT CWndBarunaNPC::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
    SAFE_RELEASE( m_pGaugeEXP );

	return S_OK;//return S_OK;
}
HRESULT CWndBarunaNPC::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	return InvalidateDeviceObjects();
}
//---------------------------------------------------------------------------------------------------------
//
//					Baruna piercing
//			  _JIN_NEW_BARUNA_PEARCING			
//
//---------------------------------------------------------------------------------------------------------
FLWndBarunaPearcing::FLWndBarunaPearcing() : m_bSendPacket(FALSE)
{
	m_bNoCloseButton = TRUE;
	for( int i = 0; i <= N_ITEM; ++i )
	{
		m_pItem[i] = NULL;
	}
}
//---------------------------------------------------------------------------------------------------------
FLWndBarunaPearcing::~FLWndBarunaPearcing()
{

}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::OnDestroy()
{
	for( int i = 0; i <= N_ITEM; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bSendPacket == FALSE)
	{
		if( PtInRect( &m_rectSlot_Pearcing[N_PEARCINGITEM], point ) && m_pItem[N_PEARCINGITEM])
		{
			m_pItem[N_PEARCINGITEM]->SetExtra ( 0 );
			m_pItem[N_PEARCINGITEM] = NULL;
		}
		else if( PtInRect( &m_rectSlot_Pearcing[N_RUNE], point ) && m_pItem[N_RUNE])
		{
			m_pItem[N_RUNE]->SetExtra ( 0 );
			m_pItem[N_RUNE] = NULL;
		} 
		else if( PtInRect( &m_rectSlot_Pearcing[N_PROTECT], point ) && m_pItem[N_PROTECT])
		{
			m_pItem[N_PROTECT]->SetExtra ( 0 );
			m_pItem[N_PROTECT] = NULL;
		} 
		else if( PtInRect( &m_rectSlot_Pearcing[N_ITEM], point ) && m_pItem[N_ITEM])
		{
			m_pItem[N_ITEM]->SetExtra ( 0 );
			m_pItem[N_ITEM] = NULL;
		} 
	

		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_PEARCINGITEM] && m_pItem[N_RUNE] )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::Initialize( CWndBase* pWndParent, DWORD nType)
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_PIERCE, 0, CPoint( 0, 0 ), pWndParent );
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::SendPacket( )
{
	m_bSendPacket = TRUE;
	FLPacketItemUpgradePiercingItemInsertReq kPacket;

	kPacket.dwMainItemObjID			= m_pItem[N_PEARCINGITEM]->m_dwObjId;		//Item to pierce
	kPacket.dwMaterialItemObjID		= m_pItem[N_RUNE]->m_dwObjId;				//Ancient rune stone
	kPacket.dwProtectionItemObjID	= m_pItem[N_PROTECT] == NULL ? NULL_ID : m_pItem[N_PROTECT]->m_dwObjId;			//Rune stone protection item
	
	if(m_pItem[N_ITEM])
	{
		kPacket.dwProbIncreaseItemObjID = m_pItem[N_ITEM]->m_dwObjId;	//Success rate increase item
	}

	if( m_pParentWnd )
	{
		kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
	}

	g_DPlay.SendPacket( &kPacket );

	CWndButton* pBtn = ( CWndButton* )GetDlgItem( WIDC_BT_START );
	if( pBtn )
		pBtn->EnableWindow( FALSE );

	return	TRUE;
}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::ReceivedPacket( const DWORD dwResult )
{
	m_bSendPacket = FALSE;
	for( int i = 0; i <= N_ITEM; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::OnCommand	( UINT nID ,DWORD dwMessage, CWndBase* pWndBase )
{
	switch(nID)
	{
	case IDOK:
		{
			SendPacket();
		}
		break;
	case IDCANCEL:
		break;
	}
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	if( EN_RETURN == message )
	{
		StartPearcing();
		Destroy();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BT_START:
		StartPearcing();
		break;

	case WIDC_BT_CANCEL:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::StartPearcing()
{
	if(m_pItem[N_PROTECT] == NULL)
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_QUESTION_MSG_1) ,MB_OKCANCEL,this);
	}	
	else
	{
		SendPacket();
	}
}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::OnDraw( C2DRender* p2DRender )
{
	for( int i = 0; i <= N_ITEM; ++i )
	{
		if( m_pItem[ i ] )
		{
			//if( IsUsableItem( pItem ) )
			p2DRender->RenderTexture( m_rectSlot_Pearcing[i].TopLeft(), m_pItem[ i ]->GetTexture() );
		}
	}
}

//---------------------------------------------------------------------------------------------------------
void FLWndBarunaPearcing::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate(); 
	CWndStatic* pWndBarunaPierce_01 = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNAPIERCE01);
	CWndStatic* pWndBarunaPierce_02 = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNAPIERCE02);
	CWndStatic* pWndBarunaPierce_03 = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNAPIERCE03);
	CWndStatic* pWndBarunaPierce_04 = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNAPIERCE04);

	if( !( pWndBarunaPierce_01 && pWndBarunaPierce_02 && pWndBarunaPierce_03 && pWndBarunaPierce_04) )
	{	
		FLERROR_LOG( PROGRAM_NAME, _T( "FLWndBarunaPearcing::OnInitialUpdate()" ) );
	}

	m_rectSlot_Pearcing[N_PEARCINGITEM] = pWndBarunaPierce_01->GetWndRect( );
	m_rectSlot_Pearcing[N_RUNE] = pWndBarunaPierce_02->GetWndRect( );
	m_rectSlot_Pearcing[N_PROTECT] = pWndBarunaPierce_03->GetWndRect( );
	m_rectSlot_Pearcing[N_ITEM] = pWndBarunaPierce_04->GetWndRect( );


	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_START );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "FLWndBarunaPearcing::OnInitialUpdate()" ) );

	pBtnOK->EnableWindow( FALSE );
	for( int i = 0; i <= N_ITEM; ++i )
	{
		m_pItem[i] = NULL;
	}

}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::Process()
{
	return FALSE;
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if( pProp->IsBaruna( ) )	
	{
		//Check the remaining piercing count to see whether piercing is possible
		int nPRSize = pItem->GetGeneralPiercingSize();
		int nCount = 0;
		for( size_t j = 0; j < pItem->GetGeneralPiercingSize(); j++ )
		{
			if(pItem->GetGeneralPiercingItemID( j ) != 0 )
				nCount++;
		}
		if(nPRSize != 0)
		{
			if(nPRSize == nCount)
			{
				g_WndMng.OpenMessageBox(prj.GetText(TID_BW_PEARCING_ERROR_MSG_3));
				return FALSE;
			}
		}			
		else//The item to pierce was placed in the slot, and
		{
			if(m_pItem[N_RUNE])//If an ancient rune stone is in the slot
			{
				PT_ITEM_SPEC pProp_Slot = m_pItem[N_RUNE]->GetProp();
				switch(pProp->dwItemKind1)
				{
				case IK1_WEAPON: //If it is a weapon and
					{
						if(pProp_Slot->dwItemKind3 == IK3_BARUNAWEA_PIERCE_RUNE)
						{
							if( m_pItem[N_PEARCINGITEM] )
								m_pItem[N_PEARCINGITEM]->SetExtra ( 0 );
							pItem->SetExtra(pItem->GetExtra() + 1);
							m_pItem[N_PEARCINGITEM] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						else
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_4) );
							return FALSE; 
						}
					}
					break;
				case IK1_ARMOR://Armor
					{
						if(pProp_Slot->dwItemKind3 == IK3_BARUNAAMO_PIERCE_RUNE)
						{
							if( m_pItem[N_PEARCINGITEM] )
								m_pItem[N_PEARCINGITEM]->SetExtra ( 0 );
							pItem->SetExtra(pItem->GetExtra() + 1);
							m_pItem[N_PEARCINGITEM] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						else
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_4) );
							return FALSE; 
						}						
					}
					break;
				}
			}
			else//If there is no ancient rune stone in the slot, just fill the slot
			{
				m_pItem[N_PEARCINGITEM] = pItem;
				PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
			}
		}				
	}
	else if(pProp->dwItemKind3 == IK3_BARUNAAMO_PIERCE_RUNE || pProp->dwItemKind3 == IK3_BARUNAWEA_PIERCE_RUNE )
	{
		if(m_pItem[N_PEARCINGITEM])
		{
			PT_ITEM_SPEC pProp_Slot = m_pItem[N_PEARCINGITEM]->GetProp();
			switch(pProp->dwItemKind3)
			{
			case IK3_BARUNAWEA_PIERCE_RUNE:
				{
					if(pProp_Slot->dwItemKind1 == IK1_WEAPON)
					{
						if( m_pItem[N_RUNE] )
							m_pItem[N_RUNE]->SetExtra ( 0 );
						pItem->SetExtra(pItem->GetExtra() + 1);
						m_pItem[N_RUNE] = pItem;
						PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
					}
					else
					{
						g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_6) );
						return FALSE; 
					}
				}
				break;
			case IK3_BARUNAAMO_PIERCE_RUNE:
				{
					if(pProp_Slot->dwItemKind1 == IK1_ARMOR)
					{
						if( m_pItem[N_RUNE] )
							m_pItem[N_RUNE]->SetExtra ( 0 );
						pItem->SetExtra(pItem->GetExtra() + 1);
						m_pItem[N_RUNE] = pItem;
						PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
					}
					else
					{
						g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_6) );
						return FALSE; 
					}
				}
				break;
			}
		}
		else
		{
			if( m_pItem[N_RUNE] )
				m_pItem[N_RUNE]->SetExtra ( 0 );
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_RUNE] = pItem; 
			PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
		}
	}
	else if(pItem->GetProp()->dwItemKind3 == IK3_BARUNA_PROTECTION_RUNE)
	{
		if( m_pItem[N_PROTECT] )
			m_pItem[N_PROTECT]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_PROTECT] = pItem; 
		PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
	}
	else if(pItem->GetProp()->dwItemKind3 == IK3_BARUNA_PIERCE_RATE)
	{
		if( m_pItem[N_ITEM] )
			m_pItem[N_ITEM]->SetExtra ( 0 );
		pItem->SetExtra(pItem->GetExtra() + 1);
		m_pItem[N_ITEM] = pItem; 
		PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
	}
	else
		return FALSE;

	
	if( m_pItem[N_PEARCINGITEM] && m_pItem[N_RUNE] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BUTTON1 );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

//---------------------------------------------------------------------------------------------------------
BOOL FLWndBarunaPearcing::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}


	// Allow only items from the inventory
	if( APP_INVENTORY != pWndFrame->GetWndId( ) )			
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_BARUNAPEARCING_ERRORMSG) );
		return FALSE;
	}

	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );
		
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	//check slot
	if( PtInRect( &m_rectSlot_Pearcing[N_PEARCINGITEM], point ) )		// Item to pierce
	{
		if( pProp->IsBaruna( ) )	
		{
			//Check the remaining piercing count to see whether piercing is possible
			int nPRSize = pItem->GetGeneralPiercingSize();
			int nCount = 0;
			for( size_t j = 0; j < pItem->GetGeneralPiercingSize(); j++ )
			{
				if(pItem->GetGeneralPiercingItemID( j ) != 0 )
					nCount++;
			}
			if(nPRSize != 0)
			{
				if(nPRSize == nCount)
				{
					g_WndMng.OpenMessageBox(prj.GetText(TID_BW_PEARCING_ERROR_MSG_3));
					return FALSE;
				}
			}			
			else//The item to pierce was placed in the slot, and
			{
				if(m_pItem[N_RUNE])//If an ancient rune stone is in the slot
				{
					PT_ITEM_SPEC pProp_Slot = m_pItem[N_RUNE]->GetProp();
					switch(pProp->dwItemKind1)
					{
					case IK1_WEAPON: //If it is a weapon and
						{
							if(pProp_Slot->dwItemKind3 == IK3_BARUNAWEA_PIERCE_RUNE)
							{
								if( m_pItem[N_PEARCINGITEM] )
									m_pItem[N_PEARCINGITEM]->SetExtra ( 0 );
								pItem->SetExtra(pItem->GetExtra() + 1);
								m_pItem[N_PEARCINGITEM] = pItem;
								PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
							}
							else
							{
								g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_4) );
								return FALSE; 
							}
						}
						break;
					case IK1_ARMOR://Armor
						{
							if(pProp_Slot->dwItemKind3 == IK3_BARUNAAMO_PIERCE_RUNE)
							{
								if( m_pItem[N_PEARCINGITEM] )
									m_pItem[N_PEARCINGITEM]->SetExtra ( 0 );
								pItem->SetExtra(pItem->GetExtra() + 1);
								m_pItem[N_PEARCINGITEM] = pItem;
								PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
							}
							else
							{
								g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_4) );
								return FALSE; 
							}						
						}
						break;
					}
				}
				else//If there is no ancient rune stone in the slot, just fill the slot
				{
					m_pItem[N_PEARCINGITEM] = pItem;
					PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
				}
			}				
		}
		else						
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_2) ); //"You must register a Baruna item
			return FALSE; 
		}		
		
	}
	else if( PtInRect( &m_rectSlot_Pearcing[N_RUNE], point ) )		//Ancient rune stone
	{
		if(pProp->dwItemKind3 == IK3_BARUNAAMO_PIERCE_RUNE ||  
			pProp->dwItemKind3 == IK3_BARUNAWEA_PIERCE_RUNE )
		{
			if(m_pItem[N_PEARCINGITEM])
			{
				PT_ITEM_SPEC pProp_Slot = m_pItem[N_PEARCINGITEM]->GetProp();
				switch(pProp->dwItemKind3)
				{
				case IK3_BARUNAWEA_PIERCE_RUNE:
					{
						if(pProp_Slot->dwItemKind1 == IK1_WEAPON)
						{
							if( m_pItem[N_RUNE] )
								m_pItem[N_RUNE]->SetExtra ( 0 );
							pItem->SetExtra(pItem->GetExtra() + 1);
							m_pItem[N_RUNE] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						else
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_6) );
							return FALSE; 
						}
					}
					break;
				case IK3_BARUNAAMO_PIERCE_RUNE:
					{
						if(pProp_Slot->dwItemKind1 == IK1_ARMOR)
						{
							if( m_pItem[N_RUNE] )
								m_pItem[N_RUNE]->SetExtra ( 0 );
							pItem->SetExtra(pItem->GetExtra() + 1);
							m_pItem[N_RUNE] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						else
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_6) );
							return FALSE; 
						}
					}
					break;
				}
			}
			else
			{
				if( m_pItem[N_RUNE] )
					m_pItem[N_RUNE]->SetExtra ( 0 );
				pItem->SetExtra(pItem->GetExtra() + 1);
				m_pItem[N_RUNE] = pItem; 
				PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
			}
		}			
		else
		{
			g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_5) );
			return FALSE; 
		}
	}
	else if( PtInRect( &m_rectSlot_Pearcing[N_PROTECT], point ) )		//Rune stone protection item
	{
		if(pItem->GetProp()->dwItemKind3 == IK3_BARUNA_PROTECTION_RUNE)
		{
			if( m_pItem[N_PROTECT] )
				m_pItem[N_PROTECT]->SetExtra ( 0 );
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_PROTECT] = pItem; 
			PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
		}
	}
	else if( PtInRect( &m_rectSlot_Pearcing[N_ITEM], point ) )		//Success rate increase item
	{
		if(pItem->GetProp()->dwItemKind3 == IK3_BARUNA_PIERCE_RATE)
		{
			if( m_pItem[N_ITEM] )
				m_pItem[N_ITEM]->SetExtra ( 0 );
			pItem->SetExtra(pItem->GetExtra() + 1);
			m_pItem[N_ITEM] = pItem; 
			PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
		}
	}

	if( m_pItem[N_PEARCINGITEM] && m_pItem[N_RUNE] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_START );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;

	return TRUE;
}
//---------------------------------------------------------------------------------------------------------
//			Baruna awakening
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Wakeup::CFLWndBaruna_Wakeup():
m_pVertexBufferGauge(NULL),
m_nCurrGauage( 0 ),
m_pTexGuage( NULL ),
m_bGauageBarState(FALSE)
{
	m_bNoCloseButton = TRUE;

	m_pItem = NULL;
}
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Wakeup::~CFLWndBaruna_Wakeup()
{

}

void CFLWndBaruna_Wakeup::OnDestroy()
{
	if(m_pItem)
	{
		if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem ) )
			m_pItem->SetExtra(0);
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::Initialize		( CWndBase* pWndParent, DWORD nType )
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_WAKEUP, 0, CPoint( 0, 0 ), pWndParent );
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if(m_bGauageBarState == FALSE)
	{
		if( PtInRect( &m_rectSlot_BrunaITem, point ) )// Item to awaken
		{
			InitCtrl();
		}
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult )
{
	switch( nID )
	{
	case WIDC_BT_OK:
		m_bGauageBarState = TRUE;
		break;

	case WIDC_BT_CANCEL:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 

}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup::SetWakeup(BOOL bSend)
{
	ULONGLONG ulUserCost = g_pPlayer->GetGold();
	if( ulUserCost < 100000 )
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT05) );
	}
	else
	{
		if( bSend == TRUE)
		{
			FLPacketItemUpgradeRandomOptionGenerateReq kPacket;

			kPacket.dwMainItemObjID			= m_pItem->m_dwObjId;

			if( m_pParentWnd )
			{
				kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
			}

			g_DPlay.SendPacket( &kPacket );
		}		
	}
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup::InitCtrl()
{
	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}

	m_strPenya.Format("0");
	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup::OnInitialUpdate()" ) );

		if(m_pItem)
			m_pItem->SetExtra(0);
		m_pItem = NULL;

	pBtnOK->EnableWindow( FALSE );
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup::OnDraw			( C2DRender* p2DRender )
{

	if( m_pItem )
	{
		m_pWndBarunaPenya->SetTileColor(m_dwColor);
		m_pWndBarunaPenya->SetTitle(m_strPenya);

		//if( IsUsableItem( pItem ) )
			p2DRender->RenderTexture( m_rectSlot_BrunaITem.TopLeft(), m_pItem->GetTexture() );
	}


	FLItemElem* pItemElem = NULL;
	CPoint pointMouse = GetMousePoint();
	//Show tooltip on the slot

	if(m_rectSlot_BrunaITem.PtInRect(pointMouse))
	{
		CPoint pointA = pointMouse;
		CRect m_Rect_TempA = m_rectSlot_BrunaITem;

		ClientToScreen( &pointA );
		ClientToScreen( &m_Rect_TempA );

		if(m_pItem)
		{
			g_WndMng.PutToolTip_Item( m_pItem,  pointA, &m_Rect_TempA, APP_BARUNA_WAKEUP );
		}
	}


	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	CRect rect;

	if(m_bGauageBarState == TRUE)
	{
		 rect = pWndGauage->GetWndRect();
		if( pWndGauage )
		{
			m_nCurrGauage += 3;
			if(m_nCurrGauage > rect.Width()+18)
			{
                m_nCurrGauage = rect.Width()+18;
				SetWakeup(TRUE);
				m_bGauageBarState = FALSE;
			}
			
			rect.right = m_nCurrGauage;	
			m_pTheme->RenderGauge(p2DRender, &rect, 0xffffffff, m_pVertexBufferGauge, m_pTexGuage);
		}
	}
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pVertexBufferGauge == NULL )
		m_pApp->m_pd3dDevice->CreateVertexBuffer(sizeof(TEXTUREVERTEX2) * 3 * 6, 
		D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 
		D3DFVF_TEXTUREVERTEX2, 
		D3DPOOL_DEFAULT, 
		&m_pVertexBufferGauge, 
		NULL);
	FLASSERT(m_pVertexBufferGauge != NULL);

	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup::OnInitialUpdate( )
{
	CWndNeuz::OnInitialUpdate(); 


	//------------- Delay gauge setup ----------------
	m_pTexGuage = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(),"WndBar02.tga"   ), 0xffff00ff );

	if( !m_pTexGuage )
		FLERROR_LOG( PROGRAM_NAME, _T( "m_pTexGuage(WndBar02.tga) is NULL" ) );

	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}
	//--------------------------------------------------

    // ------------ UI control setup ----------------------
	CWndStatic* pWndBarunaItem = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNA02 );	// Item slot
	m_pWndBarunaPenya = (CWndStatic*)GetDlgItem( WIDC_ST_PENYA );				// Required Penya
	
	//If even one is not set, error log!
	if( !( pWndBarunaItem && m_pWndBarunaPenya ) )
	{	
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup::OnInitialUpdate()" ) );
	}

	// Position of the slot for the item to awaken
	m_rectSlot_BrunaITem = pWndBarunaItem->GetWndRect( );

	// Place the UI window at the center of the screen
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	//Initialize the required Penya
	m_strPenya.Format("0");

	// Disable the button
	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup::OnInitialUpdate()" ) );

	// Empty the item in the slot.
	m_pItem = NULL;

	pBtnOK->EnableWindow( FALSE );
	//--------------------------------------------------
	InitCtrl();
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::Process( )
{
	return FALSE;
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if(pProp->IsBaruna())
	{
		if(pItem->IsSetRandomOptionExtension() == false)
		{
			switch(pProp->dwItemKind1)
			{
			case IK1_WEAPON: //If it is a weapon and
				{
					m_pItem = pItem;
					PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
					m_strPenya.Format("100000");
				}
				break;
			case IK1_ARMOR:
				{
					m_pItem = pItem;
					PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
					m_strPenya.Format("100000");
				}
				break;
			default:
				//Only weapons and armor can be registered
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
				break;
			}
		}
		else 
		{
			//	This item is already awakened. Please cancel the awakening and then use it.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT04) );
		}
	}
	else
	{
		//Only Baruna items can be registered. Please check the item and try again.
		g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_2) );
	}
	
	if( m_pItem )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::OnDropIcon		( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	// Allow only items from the inventory
	if( APP_INVENTORY != pWndFrame->GetWndId( ) )			
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_BARUNAPEARCING_ERRORMSG) );
		return FALSE;
	}
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );

	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;
	if( PtInRect( &m_rectSlot_BrunaITem, point ) )// Item to awaken
	{
		if(m_pItem == NULL)
		{
			if(pProp->IsBaruna())
			{
				if(pItem->IsSetRandomOptionExtension() == false)
				{
					switch(pProp->dwItemKind1)
					{
					case IK1_WEAPON: //If it is a weapon and
						{
							m_pItem = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
							m_strPenya.Format("100000");
						}
						break;
					case IK1_ARMOR:
						{
							m_pItem = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
							m_strPenya.Format("100000");
						}
						break;
					default:
						//Only weapons and armor can be registered
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
						break;
					}
				}
				else 
				{
					//	This item is already awakened. Please cancel the awakening and then use it.
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT04) );
				}
			}
			else
			{
				//Only Baruna items can be registered. Please check the item and try again.
				g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_2) );
			}
		}
		else
		{
			//There is already an item
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT02) );
		}
	}


	if( m_pItem )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;
	return TRUE;
}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup::OnCommand		( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{	
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
}

void CFLWndBaruna_Wakeup::ReceivedPacket()
{
	InitCtrl();
}

//---------------------------------------------------------------------------------------------------------
//			Baruna awakening cancel
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Wakeup_Cancel::CFLWndBaruna_Wakeup_Cancel():
m_nCurrGauage(0),
m_pVertexBufferGauge(NULL),
m_pTexGuage( NULL ),
m_bGauageBarState(FALSE)
{
	m_bNoCloseButton = TRUE;
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		m_pItem[i] = NULL;
	}
}
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Wakeup_Cancel::~CFLWndBaruna_Wakeup_Cancel()
{

}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::OnDestroy()
{
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::Initialize		( CWndBase* pWndParent, DWORD nType )
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_WAKEUP_CANCEL, 0, CPoint( 0, 0 ), pWndParent );

}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if( m_bGauageBarState == FALSE )
	{
		if( PtInRect( &m_rectSlot_BrunaITem_Cancel[N_WAKEUP_CANCEL], point ) )// Item to cancel awakening
		{
			if(m_pItem[N_WAKEUP_CANCEL])
				m_pItem[N_WAKEUP_CANCEL]->SetExtra ( 0 );
			m_pItem[N_WAKEUP_CANCEL] = NULL;
			InitCtrl();
		}
		else if( PtInRect( &m_rectSlot_BrunaITem_Cancel[N_OBLIVION], point ) )
		{
			if(m_pItem[N_OBLIVION])
				m_pItem[N_OBLIVION]->SetExtra ( 0 );
			m_pItem[N_OBLIVION] = NULL;
			InitCtrl();
		}
	}
}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult )
{
	switch( nID )
	{
	case WIDC_BT_OK:
		m_bGauageBarState = TRUE;
		break;

	case WIDC_BT_CANCEL:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 

}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::OnDraw			( C2DRender* p2DRender )
{
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		if( m_pItem[ i ] )
		{
			//if( IsUsableItem( pItem ) )
				p2DRender->RenderTexture( m_rectSlot_BrunaITem_Cancel[i].TopLeft(), m_pItem[ i ]->GetTexture() );
		}
	}

	FLItemElem* pItemElem = NULL;
	CPoint pointMouse = GetMousePoint();
	//Show tooltip on the slot
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		if(m_rectSlot_BrunaITem_Cancel[i].PtInRect(pointMouse))
		{
			CPoint pointA = pointMouse;
			CRect m_Rect_TempA = m_rectSlot_BrunaITem_Cancel[i];

			ClientToScreen( &pointA );
			ClientToScreen( &m_Rect_TempA );

			if(m_pItem[ i ])
			{
				g_WndMng.PutToolTip_Item( m_pItem[ i ],  pointA, &m_Rect_TempA, APP_BARUNA_WAKEUP_CANCEL );
			}
		}
	}

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	CRect rect;

	if(m_bGauageBarState == TRUE)
	{
		rect = pWndGauage->GetWndRect();
		if( pWndGauage )
		{
			m_nCurrGauage += 3;
			if(m_nCurrGauage > rect.Width()+18)
			{
				m_nCurrGauage = rect.Width()+18;
				SendWakeupCancel(TRUE);				
				m_bGauageBarState = FALSE;
			}

			rect.right = m_nCurrGauage;	
			m_pTheme->RenderGauge(p2DRender, &rect, 0xffffffff, m_pVertexBufferGauge, m_pTexGuage);
		}
	}
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::SendWakeupCancel(BOOL bSend)
{
	if( bSend == TRUE)
	{
		FLPacketItemUpgradeRandomOptionInitializeReq kPacket;

		kPacket.dwMainItemObjID			= m_pItem[N_WAKEUP_CANCEL]->m_dwObjId;
		kPacket.dwMaterialItemObjID		= m_pItem[N_OBLIVION]->m_dwObjId;

		if( m_pParentWnd )
		{
			kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
		}

		g_DPlay.SendPacket( &kPacket );
		InitCtrl();
	}		
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::InitCtrl()
{
	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup_Cancel::OnInitialUpdate()" ) );

	pBtnOK->EnableWindow( FALSE );
}

//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup_Cancel::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pVertexBufferGauge == NULL )
		m_pApp->m_pd3dDevice->CreateVertexBuffer(sizeof(TEXTUREVERTEX2) * 3 * 6, 
		D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 
		D3DFVF_TEXTUREVERTEX2, 
		D3DPOOL_DEFAULT, 
		&m_pVertexBufferGauge, 
		NULL);
	FLASSERT(m_pVertexBufferGauge != NULL);

	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup_Cancel::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Wakeup_Cancel::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::OnInitialUpdate( )
{
	CWndNeuz::OnInitialUpdate(); 

	//------------- Delay gauge setup ----------------
	m_pTexGuage = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(),"WndBar02.tga"   ), 0xffff00ff );

	if( !m_pTexGuage )
		FLERROR_LOG( PROGRAM_NAME, _T( "m_pTexGuage(Wndguage.tga) is NULL" ) );

	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}
	//--------------------------------------------------

	// ------------ UI control setup ----------------------
	CWndStatic* pWndBarunaItem = (CWndStatic*)GetDlgItem( WIDC_PC_BARUNA );		// Baruna equipment slot
	CWndStatic* pWndBarunaItem_Oblivion = (CWndStatic*)GetDlgItem( WIDC_PC_OBLIVION );	// Oblivion agent

	//If even one is not set, error log!
	if( !( pWndBarunaItem && pWndBarunaItem_Oblivion ) )
	{	
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup_Cancel::OnInitialUpdate()" ) );
	}

	// Position of the slot for the item to awaken
	m_rectSlot_BrunaITem_Cancel[N_WAKEUP_CANCEL] = pWndBarunaItem->GetWndRect( );
	m_rectSlot_BrunaITem_Cancel[N_OBLIVION] = pWndBarunaItem_Oblivion->GetWndRect( );

	// Place the UI window at the center of the screen
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	// Disable the button
	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup_Cancel::OnInitialUpdate()" ) );

	// Empty the item in the slot.
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		m_pItem[i] = NULL;
	}

	pBtnOK->EnableWindow( FALSE );
	InitCtrl();
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Wakeup_Cancel::ReceivedPacket()
{
	InitCtrl();
	for( int i = 0; i <= N_OBLIVION; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::Process		( )
{
	return FALSE;

}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	if(pProp->IsBaruna())
	{
		if(pItem->IsSetRandomOptionExtension() == true)
		{
			switch(pProp->dwItemKind1)
			{
			case IK1_WEAPON: //If it is a weapon and
				{
					m_pItem[N_WAKEUP_CANCEL] = pItem;
					PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
				}
				break;
			case IK1_ARMOR:
				{
					m_pItem[N_WAKEUP_CANCEL] = pItem;
					PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
				}
				break;
			default:
				//Only weapons and armor can be registered
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
				break;
			}
		}
		else 
		{
			//	Only awakened equipment can be registered. Please check the item.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUPCANCEL_E_TEXT01) );
		}
	}
	else if(pProp->dwItemKind3 == IK3_BARUNA_RANDOMOPTION_INIT)
	{
		m_pItem[N_OBLIVION] = pItem;
		PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
	}
	else
		return FALSE;

	
	if( m_pItem[N_WAKEUP_CANCEL] && m_pItem[N_OBLIVION] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::OnDropIcon		( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	// Allow only items from the inventory
	if( APP_INVENTORY != pWndFrame->GetWndId( ) )			
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_BARUNAPEARCING_ERRORMSG) );
		return FALSE;
	}
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );

	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;
	
	if( PtInRect( &m_rectSlot_BrunaITem_Cancel[N_WAKEUP_CANCEL], point ) )// Item to awaken
	{
		if(m_pItem[N_WAKEUP_CANCEL] == NULL)
		{
			if(pProp->IsBaruna())
			{
				if(pItem->IsSetRandomOptionExtension() == true)
				{
					switch(pProp->dwItemKind1)
					{
					case IK1_WEAPON: //If it is a weapon and
						{
							m_pItem[N_WAKEUP_CANCEL] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						break;
					case IK1_ARMOR:
						{
							m_pItem[N_WAKEUP_CANCEL] = pItem;
							PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
						}
						break;
					default:
						//Only weapons and armor can be registered
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
						break;
					}
				}
				else 
				{
					//	Only awakened equipment can be registered. Please check the item.
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUPCANCEL_E_TEXT01) );
				}
			}
			else
			{
				//Only Baruna items can be registered. Please check the item and try again.
				g_WndMng.OpenMessageBox( prj.GetText(TID_BW_PEARCING_ERROR_MSG_2) );
			}
		}
		else
		{
			//There is already an item
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT02) );
		}
	}
	else if(PtInRect( &m_rectSlot_BrunaITem_Cancel[N_OBLIVION], point ))//Oblivion agent
	{
		if(m_pItem[N_OBLIVION] == NULL)
		{
			if(pProp->dwItemKind3 == IK3_BARUNA_RANDOMOPTION_INIT)
			{
				m_pItem[N_OBLIVION] = pItem;
				PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
			}
			else 
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUPCANCEL_E_TEXT02) );
			}
		}
	}

	if( m_pItem[N_WAKEUP_CANCEL] && m_pItem[N_OBLIVION] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;

	return FALSE;
}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Wakeup_Cancel::OnCommand		( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	return FALSE;

}

//---------------------------------------------------------------------------------------------------------
//			Baruna element refinement
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Element_Smelt::CFLWndBaruna_Element_Smelt():
m_nCurrGauage(0),
m_pVertexBufferGauge(NULL),
m_pTexGuage(NULL),
m_bGauageBarState(FALSE)
{
	m_bNoCloseButton = TRUE;

	for( int i = 0; i <= N_REJU; ++i )
	{
		m_pItem[i] = NULL;
	}
}
//---------------------------------------------------------------------------------------------------------
CFLWndBaruna_Element_Smelt::~CFLWndBaruna_Element_Smelt()
{
	
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::OnDestroy()
{
	for( int i = 0; i <= N_REJU; ++i )
	{
		if(m_pItem[i])
		{
			if( !g_pPlayer->m_vtInfo.IsTrading( m_pItem[i] ) )
				m_pItem[i]->SetExtra(0);
		}
	}
}

//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Element_Smelt::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pVertexBufferGauge == NULL )
		m_pApp->m_pd3dDevice->CreateVertexBuffer(sizeof(TEXTUREVERTEX2) * 3 * 6, 
		D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 
		D3DFVF_TEXTUREVERTEX2, 
		D3DPOOL_DEFAULT, 
		&m_pVertexBufferGauge, 
		NULL);
	FLASSERT(m_pVertexBufferGauge != NULL);

	return S_OK;

}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Element_Smelt::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
HRESULT CFLWndBaruna_Element_Smelt::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	SAFE_RELEASE( m_pVertexBufferGauge );
	return S_OK;
}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::Initialize		( CWndBase* pWndParent, DWORD nType )
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_BARUNA_ELEMENT_SMELT, 0, CPoint( 0, 0 ), pWndParent );

}
//---------------------------------------------------------------------------------------------------------
void	CFLWndBaruna_Element_Smelt::StartSmelt()
{

	if( !m_pItem[N_BARUNA_ITEM] )
		return;

	int nEnchantCount = m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption( );
	//flyingjin : Show a warning message from +3 and above
	if( nEnchantCount >= _EBARUNA_SAFE_LEVEL && m_pItem[ N_GRACE ] == NULL )		//If refinement is +2 or higher and no refinement-protection cash item is used, a warning message ("may break") is shown
	{
		SAFE_DELETE( g_WndMng.m_pWndConfirmVis );
		g_WndMng.m_pWndConfirmVis = new CWndConfirmVis;
		CWndConfirmVis* pWnd = g_WndMng.m_pWndConfirmVis;
		if( pWnd )
		{
			pWnd->m_eSection = CWndConfirmVis::ETC_BARUNAELEMENT_SMELT_NOTICE;	
			pWnd->m_dwItemIndex = 	m_pItem[N_BARUNA_ITEM]->m_dwItemId;
			pWnd->Initialize( this );

			CRect myRect = GetWndRect();
			CRect childRect = pWnd->GetWndRect();
			int x = myRect.left + ( ( myRect.Width() - childRect.Width() ) / 2 );
			int y = myRect.top - ( childRect.Height() + 10 );
			pWnd->Move( x, y );
		}
	}
	else 
	{
		SetGauageBarState(TRUE);
	}
}
//---------------------------------------------------------------------------------------------------------
void	CFLWndBaruna_Element_Smelt::SendPacket(BOOL bSend)
{
	if(bSend)
	{
		FLPacketItemUpgradeAttributeEnchantReq kPacket;

		kPacket.dwMainItemObjID			= m_pItem[N_BARUNA_ITEM]->m_dwObjId;
		kPacket.dwMaterialItemObjID		= m_pItem[N_ORB]->m_dwObjId;
		kPacket.dwProtectionItemObjID   = m_pItem[N_GRACE] == NULL ? NULL_ID : m_pItem[N_GRACE]->m_dwObjId;
		kPacket.dwProbIncreaseItemObjID	= m_pItem[N_REJU] == NULL ? NULL_ID : m_pItem[N_REJU]->m_dwObjId;

		if( m_pParentWnd )
		{
			kPacket.dwUpgradeNpcObjID	= ((CWndBarunaNPC*)m_pParentWnd)->GetNpcID( );
		}

		g_DPlay.SendPacket( &kPacket );
		InitCtrl();
	}	
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::InitCtrl()
{
	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}

	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Element_Smelt::InitCtrl()" ) );

	pBtnOK->EnableWindow( FALSE );
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult )
{
	if( EN_RETURN == message )
	{
		Destroy();
		return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
	}

	switch( nID )
	{
	case WIDC_BT_OK:
		StartSmelt();
		break;

	case WIDC_BT_CANCEL:
		Destroy();
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::OnDraw			( C2DRender* p2DRender )
{
	for( int i = 0; i <= N_REJU; ++i )
	{
		if( m_pItem[ i ] )
		{

			//if( IsUsableItem( pItem ) )
			p2DRender->RenderTexture( m_rect_Element_Smelt[i].TopLeft(), m_pItem[ i ]->GetTexture() );
		}
	}

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	CRect rect;

	CPoint pointMouse = GetMousePoint();
	//Show tooltip on the slot
	for( int i = 0; i < N_MAX; ++i )
	{
		if(m_rect_Element_Smelt[i].PtInRect(pointMouse))
		{
			CPoint pointA = pointMouse;
			CRect m_Rect_TempA = m_rect_Element_Smelt[i];

			ClientToScreen( &pointA );
			ClientToScreen( &m_Rect_TempA );

			if(m_pItem[ i ] != NULL)
			{
				g_WndMng.PutToolTip_Item( m_pItem[ i ],  pointA, &m_Rect_TempA, APP_BARUNA_WAKEUP );
			}
		}
	}


	if(GetGauageBarState() == TRUE)
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( !pBtnOK )
			FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Element_Smelt::OnDraw()" ) );
		pBtnOK->EnableWindow( FALSE );

		CWndButton* pBtnCancel  = ( CWndButton* )GetDlgItem( WIDC_BT_CANCEL );
		if( !pBtnCancel )
			FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup::OnDraw()" ) );
		pBtnCancel->EnableWindow( FALSE );

		rect = pWndGauage->GetWndRect();
		if( pWndGauage )
		{
			m_nCurrGauage += 3;
			if(m_nCurrGauage > rect.Width()+18)
			{	
				m_nCurrGauage = rect.Width()+18;
				SendPacket(TRUE);
				SetGauageBarState(FALSE);
			}

			rect.right = m_nCurrGauage;	
			m_pTheme->RenderGauge(p2DRender, &rect, 0xffffffff, m_pVertexBufferGauge, m_pTexGuage);
		}
	}
}
void CFLWndBaruna_Element_Smelt::ReceivedPacket( )
{
	InitCtrl();
	for( int i = 0; i <= N_REJU; ++i )
	{
		if( m_pItem[i] )
			m_pItem[i]->SetExtra ( 0 );
		m_pItem[i] = NULL;
	}
	m_objID_Confirm = NULL_ID;
	CWndButton* pBtnCancel  = ( CWndButton* )GetDlgItem( WIDC_BT_CANCEL );
	if( !pBtnCancel )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup::OnDraw()" ) );
	pBtnCancel->EnableWindow( TRUE );

}
//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	if( m_bGauageBarState == FALSE )
	{
		if( PtInRect( &m_rect_Element_Smelt[N_BARUNA_ITEM], point ) )//Baruna equipment
		{
			if( m_pItem[N_BARUNA_ITEM] )
				m_pItem[N_BARUNA_ITEM]->SetExtra ( 0 );
			m_pItem[N_BARUNA_ITEM] = NULL;
		}
		else if( PtInRect( &m_rect_Element_Smelt[N_ORB], point ) )//Element orb
		{
			if( m_pItem[N_ORB] )
				m_pItem[N_ORB]->SetExtra ( 0 );
			m_pItem[N_ORB] = NULL;
		}
		else if( PtInRect( &m_rect_Element_Smelt[N_GRACE], point ) )//Baruna's Grace
		{
			if( m_pItem[N_GRACE] )
				m_pItem[N_GRACE]->SetExtra ( 0 );
			m_pItem[N_GRACE] = NULL;
		}
		else if( PtInRect( &m_rect_Element_Smelt[N_REJU], point ) )//Elemental Vitalizer
		{
			if( m_pItem[N_REJU] )
				m_pItem[N_REJU]->SetExtra ( 0 );
			m_pItem[N_REJU] = NULL;
		}


		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( m_pItem[N_BARUNA_ITEM] && m_pItem[N_ORB] )
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( TRUE );
		}
		else 
		{
			if( pBtnOK ) 
				pBtnOK->EnableWindow( FALSE );
		}
	}
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::OnInitialUpdate( )
{
	CWndNeuz::OnInitialUpdate(); 
	//------------- Delay gauge setup ----------------
	m_pTexGuage = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(),"WndBar02.tga"   ), 0xffff00ff );

	if( !m_pTexGuage )
		FLERROR_LOG( PROGRAM_NAME, _T( "m_pTexGuage(Wndguage.tga) is NULL" ) );

	RestoreDeviceObjects( );

	CWndStatic* pWndGauage = (CWndStatic*)GetDlgItem( WIDC_PC_DELAY );
	if( pWndGauage )
	{
		CRect rect = pWndGauage->GetWndRect();
		m_nCurrGauage = rect.top;
	}
	//--------------------------------------------------

	// ------------ UI control setup ----------------------
	CWndStatic* pWndBarunaItem			= (CWndStatic*)GetDlgItem( WIDC_PC_BARUNA );	// Baruna equipment slot
	CWndStatic* pWndBarunaItem_Orb		= (CWndStatic*)GetDlgItem( WIDC_PC_ORB );		// Element orb
	CWndStatic* pWndBarunaItem_Grace	= (CWndStatic*)GetDlgItem( WIDC_PC_GRACE );		// Baruna's Grace
	CWndStatic* pWndBarunaItem_Reju		= (CWndStatic*)GetDlgItem( WIDC_PC_REJU );		// Elemental Vitalizer

	//If even one is not set, error log!
	if( !( pWndBarunaItem && 
		   pWndBarunaItem_Orb &&
	       pWndBarunaItem_Grace &&
		   pWndBarunaItem_Reju ) )
	{	
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Element_Smelt::OnInitialUpdate( )" ) );
	}

	// Position of the slot for the item to awaken
	m_rect_Element_Smelt[N_BARUNA_ITEM]	= pWndBarunaItem->GetWndRect( );
	m_rect_Element_Smelt[N_ORB]			= pWndBarunaItem_Orb->GetWndRect( );
	m_rect_Element_Smelt[N_GRACE]		= pWndBarunaItem_Grace->GetWndRect( );
	m_rect_Element_Smelt[N_REJU]		= pWndBarunaItem_Reju->GetWndRect( );

	// Place the UI window at the center of the screen
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	// Disable the button
	CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
	if( !pBtnOK )
		FLERROR_LOG( PROGRAM_NAME, _T( "CFLWndBaruna_Wakeup_Cancel::OnInitialUpdate()" ) );

	// Empty the item in the slot.
	for( int i = 0; i <= N_REJU; ++i )
	{
		m_pItem[i] = NULL;
	}
	m_objID_Confirm = NULL_ID;

	pBtnOK->EnableWindow( FALSE );
	InitCtrl();

}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::Process		( )
{
	return FALSE;
}

//---------------------------------------------------------------------------------------------------------
void	CFLWndBaruna_Element_Smelt::Element_Smelt_Check_Orb(FLItemElem* pItemBaruna)
{


	PT_ITEM_SPEC pPropBaruna = pItemBaruna->GetProp();
	if( NULL == pPropBaruna )
		return;

	if(m_pItem[N_ORB])
	{

		PT_ITEM_SPEC pPropOrb = m_pItem[N_ORB]->GetProp();

		if(pItemBaruna->m_byItemResist == SAI79::NO_PROP)
		{
			//If the element of the element orb item and the Baruna item is the same
			switch(pPropBaruna->dwItemKind1)
			{
			case IK1_WEAPON:
				{
					ItemRegister(N_BARUNA_ITEM, pItemBaruna);
				}
				break;
			case IK1_ARMOR:
				{
					if(pPropBaruna->dwItemKind3 == IK3_SUIT)
					{
						ItemRegister(N_BARUNA_ITEM, pItemBaruna);
					}
					else
					{
						//  Only a suit among Baruna armor can be registered in this slot.
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT12) );
					}
				}
				break;
			default: 
				//Only weapons and armor can be registered
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
				break;
			}
		}
		else if(pPropOrb->eItemType == pItemBaruna->m_byItemResist)
		{									
			//If the element of the element orb item and the Baruna item is the same
			switch(pPropBaruna->dwItemKind1)
			{
			case IK1_WEAPON:
				{
					ItemRegister(N_BARUNA_ITEM, pItemBaruna);
				}
				break;
			case IK1_ARMOR:
				{
					if(pPropBaruna->dwItemKind3 == IK3_SUIT)
					{
						ItemRegister(N_BARUNA_ITEM, pItemBaruna);
					}
					else
					{
						//  Only a suit among Baruna armor can be registered in this slot.
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT12) );
					}
				}
				break;
			default: 
				//Only weapons and armor can be registered
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
				break;
			}
		}
		else 
		{
			//	The element of this item differs from the already registered element orb. Please check and try again
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT05) );
			return;
		}
		
	}
	else// If there is no item in the element orb slot
	{
		//If the element of the element orb item and the Baruna item is the same
		switch(pPropBaruna->dwItemKind1)
		{
		case IK1_WEAPON:
			{
				ItemRegister(N_BARUNA_ITEM, pItemBaruna);
			}
			break;
		case IK1_ARMOR:
			{
				if(pPropBaruna->dwItemKind3 == IK3_SUIT)
				{
					ItemRegister(N_BARUNA_ITEM, pItemBaruna);
				}
				else
				{
					//  Only a suit among Baruna armor can be registered in this slot.
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT12) );
				}
			}
			break;
		default: 
			//Only weapons and armor can be registered
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
			break;
		}
	}
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::SetItem(FLItemElem* pItem)
{
	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	m_objID_Confirm = pItem->m_dwObjId;

	if(pProp->IsBaruna())//Is it a Baruna item?
	{
		if(pProp->IsUpgradeAble( IUTYPE_ENCHANT_ATTRIBUTE ) == TRUE)//Can element refinement be done?
		{
			if(pItem->GetResistAbilityOption() < 20)
			{
				if( pItem->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )
				{
					if( m_pItem[N_GRACE] )//If there is a Grace
					{
						g_WndMng.OpenMessageBox( _T( prj.GetText(TID_MMI_BARUNA_ELESMELT_Q_TEXT01) ) ,MB_OKCANCEL, this);	
					}
					else
					{
						Element_Smelt_Check_Orb( pItem );
					}
				}
				else //If the refinement value is 3 or more
				{
					if(m_pItem[N_REJU])//If an Elemental Vitalizer is registered
					{
						if(pItem->GetResistAbilityOption() >= 10)//Check the refinement value; if it is 10 or more
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT11) );
							return FALSE;
						}
						else 
						{
							Element_Smelt_Check_Orb( pItem );
						}

					}
					else
					{
						Element_Smelt_Check_Orb( pItem );
					}
				}
			}
			else 
			{
				//	This item has already been element-refined up to 20 and cannot be refined any further.
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT04) );
				return FALSE;
			}
		}
		else 
		{
			//	This item cannot be refined. Please check the item info.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT03) );
			return FALSE;
		}
	}
	else if(pProp->dwItemKind3 == IK3_ELEORB)//Is it an element orb
	{
		if( m_pItem[N_BARUNA_ITEM] )// If a Baruna item is registered
		{
			if(m_pItem[N_BARUNA_ITEM]->m_byItemResist == SAI79::NO_PROP)
			{
				ItemRegister(N_ORB, pItem);
			}
			else if(m_pItem[N_BARUNA_ITEM]->m_byItemResist == pProp->eItemType)//Check whether the elements are the same
			{
				ItemRegister(N_ORB, pItem);
			}
			else
			{
				//	The element of this item differs from the registered equipment item. Please check and try again
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT08) );
				return FALSE;
			}			
		}
		else // If the Baruna item slot is empty, just register it
		{
			ItemRegister(N_ORB, pItem);
		}
	}
	else if(pProp->dwItemKind3 == IK3_BARUNA_ELE_PROPTECTION || pProp->dwItemKind3 == IK3_BARUNA_ELE_PROPTECTION_KEEP )//Is it a Grace item?
	{
		if( m_pItem[N_BARUNA_ITEM] )
		{
			if(m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )
			{
				g_WndMng.OpenMessageBox( _T( prj.GetText(TID_MMI_BARUNA_ELESMELT_Q_TEXT01) ) ,MB_OKCANCEL, this);	
			}
			else
			{
				ItemRegister(N_GRACE, pItem);
			}	
		}
		else 
		{
			ItemRegister(N_GRACE, pItem);
		}				
	}
	else if( pProp->dwItemKind3 == IK3_BARUNA_ELE_PROP_INCREASE)//Is it an Elemental Vitalizer item?
	{
		if( m_pItem[N_BARUNA_ITEM] )
		{
			if( m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() >= 10 )//If the refinement value is 10 or more
			{
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT06) );
				return FALSE;
			}
			else
			{
				if( m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )// If the refinement value is below 3, a message saying there is no need to use it
				{
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_TEXT01 ) );

				}
				ItemRegister(N_REJU, pItem);
			}
		}
		else
		{
			ItemRegister(N_REJU, pItem);
		}
	}
	else
		return FALSE;

	
	if( m_pItem[N_BARUNA_ITEM] && m_pItem[N_ORB] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK ) 
			pBtnOK->EnableWindow( TRUE );
	}

	return TRUE;
}

//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::OnDropIcon		( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame	= pShortcut->m_pFromWnd->GetFrameWnd();
	if( !pWndFrame )
	{
		FLASSERT( 0 );
		return FALSE;
	}

	// Allow only items from the inventory
	if( APP_INVENTORY != pWndFrame->GetWndId( ) )			
	{
		g_WndMng.OpenMessageBox( prj.GetText(TID_BARUNAPEARCING_ERRORMSG) );
		return FALSE;
	}
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( pShortcut->m_dwId );

	if( !IsUsableItem( pItem ) )
		return FALSE;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return FALSE;

	m_objID_Confirm = pShortcut->m_dwId;
	
	if( PtInRect( &m_rect_Element_Smelt[N_BARUNA_ITEM], point ) )//Baruna equipment
	{
		if(m_pItem[N_BARUNA_ITEM] == NULL)// Whether the slot is empty
		{	
			if(pProp->IsBaruna())//Is it a Baruna item?
			{
				if(pProp->IsUpgradeAble( IUTYPE_ENCHANT_ATTRIBUTE ) == TRUE)//Can element refinement be done?
				{
					if(pItem->GetResistAbilityOption() < 20)
					{
						if( pItem->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )
						{
							if( m_pItem[N_GRACE] )//If there is a Grace
							{
								g_WndMng.OpenMessageBox( _T( prj.GetText(TID_MMI_BARUNA_ELESMELT_Q_TEXT01) ) ,MB_OKCANCEL, this);	
							}
							else
							{
								Element_Smelt_Check_Orb( pItem );
							}
						}
						else //If the refinement value is 3 or more
						{
							if(m_pItem[N_REJU])//If an Elemental Vitalizer is registered
							{
								if(pItem->GetResistAbilityOption() >= 10)//Check the refinement value; if it is 10 or more
								{
									g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT11) );
									return FALSE;
								}
								else 
								{
									Element_Smelt_Check_Orb( pItem );
								}

							}
							else
							{
								Element_Smelt_Check_Orb( pItem );
							}
						}
					}
					else 
					{
						//	This item has already been element-refined up to 20 and cannot be refined any further.
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT04) );
						return FALSE;
					}
				}
				else 
				{
					//	This item cannot be refined. Please check the item info.
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT03) );
					return FALSE;
				}
			}
			else 
			{
				//	Only Baruna items can be registered in this slot.
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT01) );
				return FALSE;
			}
		}
		else 
		{
			//	There is already a registered item.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT02) );
			return FALSE;
		}
	}
	else if(PtInRect( &m_rect_Element_Smelt[N_ORB], point ))//Element orb
	{
		if(m_pItem[N_ORB] == NULL)// Whether the slot is empty
		{
			if(pProp->dwItemKind3 == IK3_ELEORB)//Is it an element orb
			{
				if( m_pItem[N_BARUNA_ITEM] )// If a Baruna item is registered
				{
					if(m_pItem[N_BARUNA_ITEM]->m_byItemResist == SAI79::NO_PROP)
					{
						ItemRegister(N_ORB, pItem);
					}
					else if(m_pItem[N_BARUNA_ITEM]->m_byItemResist == pProp->eItemType)//Check whether the elements are the same
					{
						ItemRegister(N_ORB, pItem);
					}
					else
					{
						//	The element of this item differs from the registered equipment item. Please check and try again
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT08) );
						return FALSE;
					}			
				}
				else // If the Baruna item slot is empty, just register it
				{
					ItemRegister(N_ORB, pItem);
				}
			}
			else
			{
				//	Only element orbs can be registered in this slot.
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT07) );
				return FALSE;
			}
		}
		else
		{
			//	There is already a registered item.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT02) );
			return FALSE;
		}
	}
	else if(PtInRect( &m_rect_Element_Smelt[N_GRACE], point ))//Grace
	{
		if(m_pItem[N_GRACE] == NULL)// Whether the slot is empty
		{
			if(pProp->dwItemKind3 == IK3_BARUNA_ELE_PROPTECTION || pProp->dwItemKind3 == IK3_BARUNA_ELE_PROPTECTION_KEEP )//Is it a Grace item?
			{
				if( m_pItem[N_BARUNA_ITEM] )
				{
					if(m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )
					{
						g_WndMng.OpenMessageBox( _T( prj.GetText(TID_MMI_BARUNA_ELESMELT_Q_TEXT01) ) ,MB_OKCANCEL, this);	
					}
					else
					{
						ItemRegister(N_GRACE, pItem);
					}	
				}
				else 
				{
					ItemRegister(N_GRACE, pItem);
				}				
			}
			else 
			{
				//	Only Baruna's Grace or Blessed Baruna's Grace can be registered for this item.
				g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT09) );
				return FALSE;
			}
		}
		else 
		{
			//	There is already a registered item.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT02) );
			return FALSE;
		}
	}
	else if(PtInRect( &m_rect_Element_Smelt[N_REJU], point ))//Elemental Vitalizer
	{
		if( m_pItem[N_REJU] == NULL )// Whether the slot is empty
		{
			if( m_pItem[N_BARUNA_ITEM] )
			{
				if( m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() >= 10 )//If the refinement value is 10 or more
				{
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT06) );
					return FALSE;
				}
				else 
				{
					if( pProp->dwItemKind3 == IK3_BARUNA_ELE_PROP_INCREASE )//Is it an Elemental Vitalizer item?
					{
						if( m_pItem[N_BARUNA_ITEM]->GetResistAbilityOption() < _EBARUNA_SAFE_LEVEL )// If the refinement value is below 3, a message saying there is no need to use it
						{
							g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_TEXT01 ) );

						}
						ItemRegister(N_REJU, pItem);
					}
					else 
					{
						//	Only Elemental Vitalizer types can be registered for this item.
						g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT10) );
						return FALSE;
					}
				}				
			}
			else 
			{
				if( pProp->dwItemKind3 == IK3_BARUNA_ELE_PROP_INCREASE )//Is it an Elemental Vitalizer item?
				{
					ItemRegister(N_REJU, pItem);
				}
			}
		}
		else 
		{
			//	There is already a registered item.
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT02) );
			return FALSE;
		}
	}


	if( m_pItem[N_BARUNA_ITEM] && m_pItem[N_ORB] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK ) 
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return TRUE;

	return FALSE;
}

//---------------------------------------------------------------------------------------------------------
void CFLWndBaruna_Element_Smelt::ItemRegister(int nSlotID, FLItemElem* pItem)
{

	if( m_pItem[nSlotID] )
		m_pItem[nSlotID]->SetExtra ( 0 );
	pItem->SetExtra(pItem->GetExtra() + 1);
	m_pItem[nSlotID] = pItem; 

	PLAYSND(SND_INF_EQUIPACCESSORY, &g_pPlayer->GetPos());
}

//---------------------------------------------------------------------------------------------------------
void	CFLWndBaruna_Element_Smelt::ItemConfirmRegister(DWORD dwItemID)
{
	//check valid item
	FLItemElem* pItem;
	pItem = g_pPlayer->m_Inventory.GetAtId( dwItemID );

	if( !IsUsableItem( pItem ) )
		return;

	PT_ITEM_SPEC pProp = pItem->GetProp();
	if( NULL == pProp )
		return;
	
	if(pProp->IsBaruna())
	{
		switch(pProp->dwItemKind1)
		{
		case IK1_WEAPON:
			{
				ItemRegister(N_BARUNA_ITEM, pItem);
			}
			break;
		case IK1_ARMOR:
			{
				if(pProp->dwItemKind3 == IK3_SUIT)
				{
					ItemRegister(N_BARUNA_ITEM, pItem);
				}
				else
				{
					//  Only a suit among Baruna armor can be registered in this slot.
					g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_ELESMELT_E_TEXT12) );
					return;
				}
			}
			break;
		default: 
			//Only weapons and armor can be registered
			g_WndMng.OpenMessageBox( prj.GetText(TID_MMI_BARUNA_WAKEUP_E_TEXT01) );
			break;
		}
	}
	else 
	{
		ItemRegister(N_GRACE, pItem);
	}

	if( m_pItem[N_BARUNA_ITEM] && m_pItem[N_ORB] )
	{
		CWndButton* pBtnOK  = ( CWndButton* )GetDlgItem( WIDC_BT_OK );
		if( pBtnOK )
			pBtnOK->EnableWindow( TRUE );
	}
	else 
		return;
}
//---------------------------------------------------------------------------------------------------------
BOOL CFLWndBaruna_Element_Smelt::OnCommand		( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	switch(nID)
	{
	case IDOK:
		ItemConfirmRegister(m_objID_Confirm);
		break;
	case IDCANCEL:
		break;
	}

	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
}

#endif //__ENCHANT_BARUNA16
