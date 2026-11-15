
#include "StdAfx.h"
#include "WndTutorial.h"
#include "FLTable.h"

//sun: 12, Tutorial improvements
/****************************************************
  WndId : APP_TUTORIAL_VIEW - Tutorial
  CtrlId : WIDC_TREE1 -
  CtrlId : WIDC_TEXT1 -
  CtrlId : WIDC_TEXT2 -
****************************************************/

CWndTutorial::CWndTutorial()
{
	m_strKeyword.Empty();
}
CWndTutorial::~CWndTutorial()
{
	m_strKeyword.Empty();
}
void CWndTutorial::OnDraw( C2DRender* p2DRender )
{
	if(m_strKeyword.IsEmpty()) return;

	DWORD dwLeft = m_rectClient.Width() * 50 / 100;
	CRect rect;

	rect.SetRect( dwLeft + 5, 5, m_rectClient.Width() - 5, 23 );

	p2DRender->TextOut( rect.left + 12, rect.top + 10, m_strKeyword, m_dwColor );

}
void CWndTutorial::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	// Code here

	DWORD dwRight = m_rectClient.Width() * 50 / 100;

	LoadTutorial( MakePath( DIR_CLIENT, _T( "Tutorial.csv" ) ) );

	// Part that moves the window to the center.
	MoveParentCenter();
}
// Calling this function for the first time opens the window.
BOOL CWndTutorial::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ )
{
	// Opens the window with the resource set up in Daisy.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_TUTORIAL_VIEW, 0, CPoint( 0, 0 ), pWndParent );
}
/*
  Used when opening the window directly
BOOL CWndTutorial::Initialize( CWndBase* pWndParent, DWORD dwWndId )
{
	CRect rectWindow = m_pWndRoot->GetWindowRect();
	CRect rect( 50 ,50, 300, 300 );
	SetTitle( _T( "title" ) );
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId );
}
*/
BOOL CWndTutorial::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}
void CWndTutorial::OnSize( UINT nType, int cx, int cy )
{
	DWORD dwRight = m_rectClient.Width() * 50 / 100;
	CWndNeuz::OnSize( nType, cx, cy );
}
void CWndTutorial::OnLButtonUp( UINT nFlags, CPoint point )
{
}
void CWndTutorial::OnLButtonDown( UINT nFlags, CPoint point )
{
}
BOOL CWndTutorial::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult )
{
	switch(nID)
	{
		case WIDC_LIST1: // view ctrl
			{
				CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LIST1 );
				int sel = pWndListBox->GetCurSel();
				std::map<int, TUTORIAL_STRING>::iterator iter = m_mapTutorial.find(pWndListBox->GetCurSel());
				m_strKeyword = iter->second.strTitle;
				CWndText* pWndText = (CWndText*)GetDlgItem( WIDC_TEXT2 );
				pWndText->m_string.Init( m_pFont, FLTempAddr( pWndText->GetClientRect() ) );
				pWndText->m_string.SetString("");
				pWndText->m_string.AddParsingString(LPCTSTR(iter->second.strContents));
				pWndText->UpdateScrollBar();
			}
			break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}

BOOL CWndTutorial::LoadTutorial(LPCTSTR lpszFileName)
{

	int				nIndex = 0;
	TUTORIAL_STRING temp;

	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "title", FLColumn::STRING, FLColumn::REQUIRED }, { "content", FLColumn::STRING, FLColumn::REQUIRED } } ) == false )
		return FALSE;
	m_mapTutorial.clear();

	for( const FLRow& kRow : kTable )
	{
		temp.strTitle		= kRow.Text( "title" ).c_str();
		temp.strContents	= kRow.Text( "content" ).c_str();
		m_mapTutorial.insert(std::map<int, TUTORIAL_STRING>::value_type(nIndex, temp));

		// Add only up to the completed level
		if(g_Option.m_nTutorialLv >= nIndex + 1)
		{
			CWndListBox* pWndListBox	= (CWndListBox*)GetDlgItem( WIDC_LIST1 );
			pWndListBox->AddString( temp.strTitle );
		}
		++nIndex;
	}
	return TRUE;

}

BOOL CWndTutorial::AddToList(int nIndex)
{

	std::map<int, TUTORIAL_STRING>::iterator iter = m_mapTutorial.find(nIndex);

	if(iter != m_mapTutorial.end())
	{
		CWndListBox* pWndListBox	= (CWndListBox*)GetDlgItem( WIDC_LIST1 );
		pWndListBox->AddString(iter->second.strTitle);
		return TRUE;
	}
	else
		return FALSE;

}
