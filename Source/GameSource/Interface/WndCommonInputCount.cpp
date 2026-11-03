

#include "StdAfx.h"
#include "WndCommonInputCount.h"

//---------------------------------------------------------------------------------------------
// Constructor
//---------------------------------------------------------------------------------------------
CWndCommonInputCount::CWndCommonInputCount()
:	m_pWndEditCount( NULL )
,	m_bySlot( -1 )
,	m_nCount( NULL )
{
}


//---------------------------------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------------------------------
CWndCommonInputCount::~CWndCommonInputCount()
{
}


//---------------------------------------------------------------------------------------------
// Initialization
// param	: parent window, created window ID
// return	: BOOL
// Description		: Uses the money exchange window as a base. Making a new UI would waste resources, and it was already being done this way... (T_T)a
//---------------------------------------------------------------------------------------------
BOOL CWndCommonInputCount::Initialize( CWndBase* pWndParent, DWORD dwWndId )
{
	FLERROR_ASSERT_LOG_RETURN( pWndParent,	FALSE, _T("[Generic Quantity Input Window] Parent window pointer is invalid.") );
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_TRADE_GOLD, WBS_MODAL, 0, pWndParent );
}


//---------------------------------------------------------------------------------------------
// Update initialization
// param	: none
// return	: void
//---------------------------------------------------------------------------------------------
void CWndCommonInputCount::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	CWndButton* pWndButtonOk( static_cast<CWndButton*>( GetDlgItem( WIDC_OK ) ) );
	FLERROR_ASSERT_LOG_RETURN_VOID( pWndButtonOk, _T("[Generic Quantity Input Window] Edit control pointer is invalid.") );

	pWndButtonOk->SetDefault( TRUE );

	m_pWndEditCount = ( static_cast<CWndEdit*>( GetDlgItem( WIDC_EDIT ) ) );
	FLERROR_ASSERT_LOG_RETURN_VOID( m_pWndEditCount, _T("[Generic Quantity Input Window] Edit control pointer is invalid.") );

	m_pWndEditCount->SetString( _T("0") );
	m_pWndEditCount->SetFocus();

	MoveParentCenter();
}


//---------------------------------------------------------------------------------------------
// Is this valid shortcut icon info ?
// param	: selected item info
// return	: yes / no
//---------------------------------------------------------------------------------------------
bool CWndCommonInputCount::IsValidShortCutInfo()
{
	if( SHORTCUT_NONE == m_stShortcut.m_dwShortcut )
		return false;

	if( NULL == m_stShortcut.m_pFromWnd )
		return false;

	CWndBase* pWndFromWnd( m_stShortcut.m_pFromWnd->GetFrameWnd() );
	if( NULL == pWndFromWnd )
		return false;

	return true;
}


//---------------------------------------------------------------------------------------------
// Handling ( came from the bank )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndCommonInputCount::ProcessPrivateBank()
{
	if( false == IsValidShortCutInfo() )
		return FALSE;

	if( APP_COMMON_BANK != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return FALSE;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return FALSE;

	CString strCount( m_pWndEditCount->GetString() );
	m_nCount = _ttoi( strCount );

	if( m_stShortcut.m_dwData == 0 ) // Money
	{
		if( m_nCount > static_cast<int>( g_pPlayer->m_dwGoldBank[m_bySlot] ) )
			m_nCount = g_pPlayer->m_dwGoldBank[m_bySlot];

		strCount.Format( _T("%d"), m_nCount );
		m_pWndEditCount->SetString( strCount );
	}
	else
	{
		FLItemBase* pItemBase( g_pPlayer->GetItemBankId( m_bySlot, m_stShortcut.m_dwId ) );
		if( NULL == pItemBase )
			return FALSE;

		if( m_nCount > ( (FLItemElem*)pItemBase )->m_nItemNum )
			m_nCount = ( (FLItemElem*)pItemBase )->m_nItemNum;

		strCount.Format( _T("%d"), m_nCount );
		m_pWndEditCount->SetString( strCount );
	}

	return TRUE;
}


//---------------------------------------------------------------------------------------------
// Handling ( came from the guild bank )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndCommonInputCount::ProcessGuildBank()
{
	if( false == IsValidShortCutInfo() )
		return FALSE;

	if( APP_GUILD_BANK != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return FALSE;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return FALSE;

	CString strCount( m_pWndEditCount->GetString() );
	m_nCount = _ttoi( strCount );

	if( m_stShortcut.m_dwData == 0 ) // Money
	{
		if( m_nCount > static_cast<int>( g_pPlayer->GetGuild()->m_nGoldGuild ) )
			m_nCount = g_pPlayer->GetGuild()->m_nGoldGuild;

		strCount.Format( _T("%d"), m_nCount );
		m_pWndEditCount->SetString( strCount );
	}
	else
	{
		FLItemBase* pItemBase( g_pPlayer->GetGuild()->m_GuildBank.GetAtId( m_stShortcut.m_dwId ) );
		if( NULL == pItemBase )
			return FALSE;

		if( m_nCount > ( (FLItemElem*)pItemBase )->m_nItemNum )
			m_nCount = ( (FLItemElem*)pItemBase )->m_nItemNum;

		strCount.Format( _T("%d"), m_nCount );
		m_pWndEditCount->SetString( strCount );
	}

	return TRUE;
}


//---------------------------------------------------------------------------------------------
// Handling ( came from the portable bag )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndCommonInputCount::ProcessMobileBag()
{
	if( false == IsValidShortCutInfo() )
		return FALSE;

	if( APP_GUILD_BANK != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return FALSE;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return FALSE;

	CString strCount( m_pWndEditCount->GetString() );
	m_nCount = _ttoi( strCount );

	if( m_stShortcut.m_dwData == 0 ) // Money
		return FALSE;

	FLItemBase* pItemBase( g_pPlayer->GetGuild()->m_GuildBank.GetAtId( m_stShortcut.m_dwId ) );
	if( NULL == pItemBase )
		return FALSE;

	if( m_nCount > ( (FLItemElem*)pItemBase )->m_nItemNum )
		m_nCount = ( (FLItemElem*)pItemBase )->m_nItemNum;

	strCount.Format( _T("%d"), m_nCount );
	m_pWndEditCount->SetString( strCount );

	return TRUE;
}


//---------------------------------------------------------------------------------------------
// Message handling ( came from the bank )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
bool CWndCommonInputCount::ProcessChildNotifyFromPrivateBank()
{
	if( false == IsValidShortCutInfo() )
		return false;

	if( static_cast< BYTE >( -1 ) == m_bySlot )
		FLERROR_ASSERT_LOG_RETURN( NULL, false, _T("[Generic Quantity Input Window] Slot index info is invalid.") );

	if( APP_COMMON_BANK != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return false;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return false;

	if( m_stShortcut.m_dwData == 0 )	// Money
	{
		if( m_nCount > 0 )
			g_DPlay.SendGetGoldBank( m_bySlot, m_nCount );
	}
	else								// Item
	{
		if( ITYPE_ITEM != m_stShortcut.m_dwType )
			FLERROR_ASSERT_LOG_RETURN( NULL, false, _T("[Generic Quantity Input Window] Item type info in shortcut item info is invalid.") );

		g_DPlay.SendGetItemBank( m_bySlot, (BYTE)( m_stShortcut.m_dwId ), m_nCount );
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Message handling ( came from the guild bank )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
bool CWndCommonInputCount::ProcessChildNotifyFromGuildBank()
{
	if( false == IsValidShortCutInfo() )
		return false;

	if( APP_GUILD_BANK != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return false;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return false;

	if( m_stShortcut.m_dwData == 0 )	// Money
	{
		if( m_nCount > 0 )
			g_DPlay.SendGetItemGuildBank( static_cast<BYTE>( m_stShortcut.m_dwId ), m_nCount, NULL );
	}
	else								// Item
	{
		if( ITYPE_ITEM != m_stShortcut.m_dwType )
			FLERROR_ASSERT_LOG_RETURN( NULL, false, _T("[Generic Quantity Input Window] Item type info in shortcut item info is invalid.") );

		g_DPlay.SendGetItemGuildBank( static_cast<BYTE>( m_stShortcut.m_dwId ), m_nCount, 1 );
	}

	return true;
}


//---------------------------------------------------------------------------------------------
// Message handling ( came from the portable bag )
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
bool CWndCommonInputCount::ProcessChildNotifyFromMobileBag()
{
	if( false == IsValidShortCutInfo() )
		return false;

	if( APP_BAG_EX != m_stShortcut.m_pFromWnd->GetFrameWnd()->GetWndId() )
		return false;

	if( APP_INVENTORY_ITEM != m_pParentWnd->GetWndId() )
		return false;

	if( m_stShortcut.m_dwData == 0 )
		return false;

	if( ITYPE_ITEM != m_stShortcut.m_dwType )
		FLERROR_ASSERT_LOG_RETURN( NULL, false, _T("[Generic Quantity Input Window] Item type info in shortcut item info is invalid.") );

		g_DPlay.SendMoveItem_Pocket( m_bySlot, m_stShortcut.m_dwId, m_nCount , -1 );

	return true;
}


//---------------------------------------------------------------------------------------------
// Message passed from child
// param	: message, ID, result
// return	: BOOL
//---------------------------------------------------------------------------------------------
BOOL CWndCommonInputCount::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult )
{
	if( NULL == m_pWndEditCount )
		return CWndNeuz::OnChildNotify( message, nID, pLResult );

	if( false == IsValidShortCutInfo() )
		return CWndNeuz::OnChildNotify( message, nID, pLResult );

	if( nID == WIDC_OK || message == EN_RETURN )
	{
		FLERROR_ASSERT_LOG_RETURN( m_stShortcut.m_pFromWnd, FALSE, _T("[Generic Quantity Input Window] From window pointer in shortcut item info is invalid.") );
		FLERROR_ASSERT_LOG_RETURN( m_stShortcut.m_pFromWnd->GetFrameWnd(), FALSE, _T("[Generic Quantity Input Window] From window pointer in shortcut item info is invalid.") );

		ProcessChildNotifyFromPrivateBank();
		ProcessChildNotifyFromGuildBank();
		ProcessChildNotifyFromMobileBag();

		m_stShortcut.Empty();
		Destroy();
	}

	if( WIDC_EDIT == nID )
	{
		ProcessPrivateBank();
		ProcessGuildBank();
		ProcessMobileBag();
	}

	if( WIDC_CANCEL == nID )
		Destroy();

	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}


//---------------------------------------------------------------------------------------------
// Set the info to output
// param	: void
// return	: success / failure
//---------------------------------------------------------------------------------------------
void CWndCommonInputCount::SetInputCountInfo( const SHORTCUT* const pShortcut, const BYTE bySlot /*= 0*/ )
{
	FLERROR_ASSERT_LOG_RETURN_VOID( pShortcut, _T("[Generic Quantity Input Window] Shortcut item info pointer is invalid.") );

	m_stShortcut	= (*pShortcut);
	m_bySlot		= bySlot;

	if( m_stShortcut.m_dwData == 0 ) // Money
	{
		SetTitle( prj.GetText( TID_MMI_BANK_SAVEMONEY ) );

		CWndStatic* pStaticDesc( (CWndStatic*)GetDlgItem( WIDC_STATIC ) );
		if( pStaticDesc )
			pStaticDesc->m_strTitle = prj.GetText( TID_GAME_MOVEPENYA );

		CWndStatic* pStaticCount( (CWndStatic*)GetDlgItem( WIDC_CONTROL1 ) );
		if( pStaticCount )
			pStaticCount->m_strTitle = prj.GetText( TID_GAME_PENYACOUNT );
	}
	else
	{
		SetTitle( prj.GetText( TID_MMI_BANK_SAVEITEM ) );

		CWndStatic* pStaticDesc( (CWndStatic*)GetDlgItem( WIDC_STATIC ) );
		if( pStaticDesc )
			pStaticDesc->m_strTitle = prj.GetText( TID_GAME_MOVECOUNT );

		CWndStatic* pStaticCount( (CWndStatic*)GetDlgItem( WIDC_CONTROL1 ) );
		if( pStaticCount )
			pStaticCount->m_strTitle = prj.GetText( TID_GAME_NUMCOUNT );
	}
}
