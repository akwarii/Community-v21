
#include "StdAfx.h"

#include "WndPartyQuick.h"
#include "party.h"
#include "WndParty.h"
#include "WndManager.h"
#include "playerdata.h"		

int StaticID[MAX_PARTY_MEMBER] = {	WIDC_STATIC_MEM1,
									WIDC_STATIC_MEM2,
									WIDC_STATIC_MEM3,
									WIDC_STATIC_MEM4,
									WIDC_STATIC_MEM5,
									WIDC_STATIC_MEM6,
									WIDC_STATIC_MEM7,
									WIDC_STATIC_MEM8	};

//---------------------------------------------------------------------------------------------
// Constructor
//---------------------------------------------------------------------------------------------
CWndPartyQuick::CWndPartyQuick() 
:	m_pVBGauge( NULL )
,	m_MemberCount( NULL )
,	m_pWndParty( NULL )
,	m_pFocusMember( NULL )
,	m_pBtnParty( NULL )
,	m_pGauEmptyNormal( NULL )
,	m_pGauFillNormal( NULL )
{ 
	ZeroMemory( m_pWndMemberStatic, sizeof( CWndStatic* ) * MAX_PARTY_MEMBER );
} 


//---------------------------------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------------------------------
CWndPartyQuick::~CWndPartyQuick() 
{ 
	DeleteDeviceObjects();
} 


//---------------------------------------------------------------------------------------------
// Restore device objects
// param	: void
// return	: void 
//---------------------------------------------------------------------------------------------
HRESULT CWndPartyQuick::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();

	if( m_pVBGauge == NULL )
		return m_pApp->m_pd3dDevice->CreateVertexBuffer( sizeof( TEXTUREVERTEX2 ) * 3 * 6, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_TEXTUREVERTEX2, D3DPOOL_DEFAULT, &m_pVBGauge, NULL );

	return S_OK;
}


//---------------------------------------------------------------------------------------------
// Invalidate device objects
// param	: void
// return	: void 
//---------------------------------------------------------------------------------------------
HRESULT CWndPartyQuick::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
    SAFE_RELEASE( m_pVBGauge );

	return S_OK;
}


//---------------------------------------------------------------------------------------------
// Delete device objects
// param	: void
// return	: void 
//---------------------------------------------------------------------------------------------
HRESULT CWndPartyQuick::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	SAFE_RELEASE( m_pVBGauge );

	return S_OK;
}


//---------------------------------------------------------------------------------------------
// Initialize
// param	: parent window, window ID
// return	: void 
//---------------------------------------------------------------------------------------------
BOOL CWndPartyQuick::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	if( g_Party.GetSizeofMember() < 2 ) // If opened at startup, do not open the Quick window. Cannot set up because there is no Party info.
		return FALSE;

	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_PARTY_QUICK, 0, CPoint( 0, 0 ), pWndParent );
} 


//---------------------------------------------------------------------------------------------
// Initialize update
// param	: void
// return	: void 
//---------------------------------------------------------------------------------------------
void CWndPartyQuick::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	m_pBtnParty = (CWndButton*)GetDlgItem( WIDC_BUTTON1 );

	for(int i=0; i<MAX_PARTY_MEMBER; i++)
		m_pWndMemberStatic[i] = (CWndStatic*)GetDlgItem( StaticID[i] );

	if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
	{
		m_texGauEmptyNormal.LoadTexture(	m_pApp->m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(), _T("GauEmptySmall.bmp") ), WNDCOLOR_DEFAULT_KEY, TRUE );
		m_texGauFillNormal.LoadTexture(		m_pApp->m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(), _T("GauFillSmall.bmp") ), WNDCOLOR_DEFAULT_KEY, TRUE );
	}
	if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
	{
		m_pGauEmptyNormal	= m_textureMng.AddTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(), _T("BarBg.tga") ), WNDCOLOR_DEFAULT_KEY, TRUE );
		m_pGauFillNormal	= m_textureMng.AddTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, g_xFlyffConfig->GetMainLanguage(), _T("BarRed.tga") ), WNDCOLOR_DEFAULT_KEY, TRUE );
	}
	
	SetActiveMember( g_Party.m_nSizeofMember );
	
	CRect	rectRoot( m_pWndRoot->GetLayoutRect() );
	CPoint	point( 30, (rectRoot.bottom - rectRoot.top) / 4);
	Move( point );
} 


void CWndPartyQuick::OnDraw( C2DRender* p2DRender ) 
{ 
	PFLCOLOR_WNDPARTYINFO		pColorPartyInfo( g_FLColorManager->GetWndPartyInfo() ); 
	PFONTCOLOR_WNDPARTYINFO		pFontColorWndPartyInfo = g_WndFontColorManager->GetWndPartyInfo();

	int							nMax( g_Party.m_nSizeofMember );
	CRect						rtMember( 0, 0, 0, 0 );
	DWORD						dwColor( NULL ); 		

	SetActiveMember(nMax);

	for( int nIndex = 0; nIndex < g_Party.m_nSizeofMember; nIndex++ )
	{
		dwColor = m_dwColor;
		
		LPWNDCTRL lpWndCtrl = GetWndCtrl( StaticID[nIndex] );
		FLERROR_ASSERT_LOG_DO( lpWndCtrl, continue, _T("[Window Party Quick] Window control pointer is invalid.") );
		
		rtMember = lpWndCtrl->rect;

		CString strMember( _T("") );
		CMover* pObjMember = prj.GetUserByID( g_Party.m_aMember[nIndex].m_uPlayerId );
		
		if( m_pFocusMember == pObjMember )
			p2DRender->RenderFillRect( rtMember, pColorPartyInfo->m_stSelectMember.GetColor() );

		u_long  nLeadMember = g_Party.m_aMember[nIndex].m_uPlayerId;
		if( IsValidObj(pObjMember) )
		{

			if(g_Party.IsLeader(nLeadMember)) 
			{
				dwColor = pFontColorWndPartyInfo->m_stLeader.GetFontColor();

				if( pObjMember->GetHitPoint() == 0 ) 
				{
					dwColor = pColorPartyInfo->m_stStatusBoxFill_Die.GetColor();
				}
				else if( ((FLOAT)pObjMember->GetHitPoint()) / ((FLOAT)pObjMember->GetMaxHitPoint()) <.1f )
				{
					dwColor = pColorPartyInfo->m_stStatusBoxFill_LowHP.GetColor();
				}

				if(pObjMember->IsMaster())
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_MASTER ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else if(pObjMember->IsHero())
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_HERO ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else if( pObjMember->IsLegendHero( ) )
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_HERO ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else 
				{
					strMember.Format( "%d. %s", pObjMember->GetLevel(), pObjMember->GetName() );
				}
			}
			else
			{
				if( pObjMember->GetHitPoint() == 0 ) 
				{
					dwColor = pColorPartyInfo->m_stStatusBoxFill_Die.GetColor();
				}
				else if( ((FLOAT)pObjMember->GetHitPoint()) / ((FLOAT)pObjMember->GetMaxHitPoint()) <.1f ) 
				{
					dwColor = pColorPartyInfo->m_stStatusBoxFill_LowHP.GetColor();
				}
				
				if(pObjMember->IsMaster())
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_MASTER ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else if(pObjMember->IsHero())
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_HERO ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else if( pObjMember->IsLegendHero( ) )
				{
					strMember.Format( prj.GetText( TID_GAME_QUICK_MARK_HERO ), pObjMember->GetLevel(), pObjMember->GetName() );
				}
				else 
				{
					strMember.Format( "%d. %s", pObjMember->GetLevel(), pObjMember->GetName() );
				}
			}
		}
		else
		{
			dwColor = pColorPartyInfo->m_stStatusBoxFill_NotFoundFromAround.GetColor(); // Default is one not nearby

			if( g_Party.m_aMember[nIndex].m_bRemove ) 
				dwColor = pColorPartyInfo->m_stStatusBoxFill_Disconnect.GetColor();

			const char* pszPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( g_Party.m_aMember[nIndex].m_uPlayerId );

			CString	strTemp2( _T("") );
			PlayerData* pPlayerData	= CPlayerDataCenter::GetInstance()->GetPlayerData( g_Party.m_aMember[nIndex].m_uPlayerId );
			int nLevel	= pPlayerData->data.nLevel;
			int nJob	= pPlayerData->data.nJob;
		
			if( MAX_PROFESSIONAL <= nJob && nJob < MAX_MASTER )
				strTemp2.Format( "%d%s", nLevel, prj.GetText( TID_GAME_TOOLTIP_MARK_MASTER ) );
			else if( MAX_MASTER <= nJob )
				strTemp2.Format( "%d%s", nLevel, prj.GetText( TID_GAME_TOOLTIP_MARK_HERO ) );
			else 
				strTemp2.Format( "%d", nLevel );

			if(g_Party.IsLeader(nLeadMember)) //Leader Set must be bold...
				strMember.Format( "%s. %s", strTemp2.GetString(),pszPlayer );
			else
				strMember.Format( "%s. %s", strTemp2.GetString(),pszPlayer );

		}
		//Member - Level, Name Draw
		//Long names become ...
		if( strMember.GetLength() > 13 ) 
		{
			int	nReduceCount = 0;

			for( nReduceCount=0; nReduceCount <13; )
			{
				if( IsDBCSLeadByte( strMember[ nReduceCount ] ) )
					nReduceCount+=2;
				else
					nReduceCount++;
			}

			strMember = strMember.Left( nReduceCount );
			strMember+="...";
		}

		p2DRender->TextOut( rtMember.TopLeft().x+5, rtMember.TopLeft().y+5, strMember, dwColor );

		//Member - Gauge Draw
		rtMember.TopLeft().y += 18;
		rtMember.TopLeft().x += 2;
		rtMember.BottomRight().x -= 2;
		int nWidth	= pObjMember ? pObjMember->GetHitPointPercent( rtMember.Width() ) : 0;
		CRect rectTemp = rtMember; 
		rectTemp.right = rectTemp.left + nWidth;
		if( rtMember.right < rectTemp.right )
			rectTemp.right = rtMember.right;

		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_pTheme->RenderGauge( p2DRender, &rtMember, WNDCOLOR_WHITE, m_pVBGauge, &m_texGauEmptyNormal );
			m_pTheme->RenderGauge( p2DRender, &rectTemp, 0x64ff0000, m_pVBGauge, &m_texGauFillNormal );

		}
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			if( m_pGauEmptyNormal )
				m_pTheme->RenderGauge( p2DRender, &rtMember, WNDCOLOR_WHITE, m_pVBGauge, m_pGauEmptyNormal );

			if( IsValidObj(pObjMember) )
			{
				if( m_pGauFillNormal )
					m_pTheme->RenderGauge( p2DRender, &rectTemp, WNDCOLOR_WHITE, m_pVBGauge, m_pGauFillNormal );
			}
		}
	}
} 



void CWndPartyQuick::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	CRect rect;
	LPWNDCTRL lpWndCtrl;
	int nMax = g_Party.m_nSizeofMember;

//sun: 11, Change target display method
	CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
	if(((CWndWorld*)g_WndMng.m_pWndWorld)->m_bAutoAttack || pTaskBar->m_nExecute != 0)
		return;
	
	for(int i=0; i<nMax; i++) 
	{
		lpWndCtrl = GetWndCtrl( StaticID[i] );
		rect = lpWndCtrl->rect;
		if( rect.PtInRect( point ) )
		{
			((CWndWorld*)g_WndMng.m_pWndWorld)->m_pSelectRenderObj = NULL; //Clear the one drawn due to mouse hover before setting the target so they don't overlap..
			m_pFocusMember = prj.GetUserByID( g_Party.m_aMember[ i ].m_uPlayerId );
			if( g_pPlayer != m_pFocusMember ) 
			{
				if( IsValidObj( m_pFocusMember ) ) 
				{
					g_WorldMng()->SetObjFocus( m_pFocusMember );
					CWndWorld* pWndWorld = g_WndMng.m_pWndWorld;
					if(pWndWorld)
						pWndWorld->m_pRenderTargetObj = NULL;
				}
			}
			else
				g_WorldMng()->SetObjFocus( NULL );
			return;
		}
	}
} 



BOOL CWndPartyQuick::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == WIDC_BUTTON1 ) 
	{
		m_pWndParty = (CWndParty*)g_WndMng.GetApplet( APP_PARTY );
		if(m_pWndParty == NULL)
			m_pWndParty = (CWndParty*)g_WndMng.CreateApplet( APP_PARTY );
		else
		{
			m_pWndParty->Destroy();
			m_pWndParty = NULL;
		}
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}

void CWndPartyQuick::SetActiveMember(int MemberNum)
{
	int i, height;
	CRect rect;
	
	if(m_MemberCount != MemberNum)
	{
		rect = GetWindowRect(TRUE);
		height = 60;

		for(i=0; i<MemberNum; i++)
		{
			CWndStatic* lpWndStatic;
			lpWndStatic = (CWndStatic*) GetDlgItem( StaticID[i] );
			lpWndStatic->EnableWindow(TRUE);
			lpWndStatic->SetVisible(TRUE);
			height += 34;
		}
		for(i=MemberNum; i<MAX_PARTY_MEMBER; i++)
		{
			CWndStatic* lpWndStatic;
			lpWndStatic = (CWndStatic*) GetDlgItem( StaticID[i] );
			lpWndStatic->EnableWindow(FALSE);
			lpWndStatic->SetVisible(FALSE);
		}
		rect.bottom = rect.top + height;
		//Button Move
		CRect btnRect;
		btnRect.top = height - 50;
		btnRect.bottom = btnRect.top + 10;
		btnRect.left = 114;
		btnRect.right = btnRect.left + 10;
		m_pBtnParty->SetWndRect(btnRect);

		SetWndRect(rect);
		AdjustWndBase();
		m_MemberCount = MemberNum;
	}
}

