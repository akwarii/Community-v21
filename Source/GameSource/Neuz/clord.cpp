#include "stdafx.h"

//sun: 12, Lord

#include "clord.h"
#include "playerdata.h"
#include "DPClient.h"
extern	CDPClient	g_DPlay;

////////////////////////////////////////////////////////////////////////////////
// Lord class for the client
CCLord::CCLord()
:
CLord()
{
}

CCLord::~CCLord()
{
}

CCLord* CCLord::Instance( void )
{
	static CCLord sLord;
	return &sLord;
}

void CCLord::CreateColleagues( void )
{
	// Create
	CCElection * pElection	= new CCElection( this );
	CLEvent* pEvent		= new CLEvent( this );
	CLordSkill* pSkills		= new CLordSkill( this );
	// Load script
	pEvent->Initialize( "lordevent.script" );
	pSkills->Initialize( "lordskill.csv" );
	// Setting
	m_pElection		= pElection;
	m_pEvent	= pEvent;
	m_pSkills	= pSkills;
}

void CCLord::DestroyColleagues( void )
{	// Remove cooperation objects
	SAFE_DELETE( m_pElection );
	SAFE_DELETE( m_pEvent );
	SAFE_DELETE( m_pSkills );
}

////////////////////////////////////////////////////////////////////////////////
// Election class for the client
CCElection::CCElection( CLord* pLord )
:
IElection( pLord )
{
}

CCElection::~CCElection()
{
}

void CCElection::PrintCaption( const char* lpCaption )
{
	CWndWorld* pWndWorld	= static_cast<CWndWorld*>( g_WndMng.GetWndBase( APP_WORLD ) );
	if( !pWndWorld )
		return;
	if( g_xFlyffConfig->GetMainLanguage() != LANG_JAP )
		g_Caption1.AddCaption( lpCaption, pWndWorld->m_pFontAPICaption );
	else
		g_Caption1.AddCaption( lpCaption, NULL );
}

BOOL CCElection::DoTestBeginCandidacy( void )
{	// Lord candidacy start
	PrintCaption( prj.GetText( TID_GAME_ELECTION_CAPTION_BEGIN_CANDIDACY_01 ) );
	UpdateUI();
	return TRUE;
}

BOOL CCElection::DoTestBeginVote( int & nRequirement )
{	// Lord candidate confirmed
	// Voting start
	PrintCaption( prj.GetText( TID_GAME_ELECTION_CAPTION_BEGIN_VOTE_01 ) );
	PrintCaption( prj.GetText( TID_GAME_ELECTION_CAPTION_BEGIN_VOTE_02 ) );
	for( VSPC::iterator i = m_vCandidates.begin(); i != m_vCandidates.end(); ++i )
	{
		SPC ptr	= *i;
		if( election::IsActivePlayer( ptr->GetIdPlayer() ) )
			g_WndMng.OpenMessageBoxUpper( prj.GetText( TID_GAME_ELECTION_BEGIN_VOTE_S001 ) );	// "Congratulations. You are now one of the final 10 lord candidates. You can set your pledges through the Lord Aide NPC."
	}
	UpdateUI();
	return TRUE;
}

BOOL CCElection::DoTestEndVote( u_long idPlayer )
{	// Voting end
	PrintCaption( prj.GetText( TID_GAME_ELECTION_CAPTION_END_VOTE_01 ) );
	char lpString[100]	= { 0,};
	DWORD dwColor	= 0xffffffff;
	if( idPlayer != NULL_ID )
	{
		// OOO has been elected as lord. 
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_ELECTION_CAPTION_END_VOTE_02 ), CPlayerDataCenter::GetInstance()->GetPlayerString( idPlayer ) );
		PrintCaption( lpString );
		// OOO has been elected and will rule as lord for the next 2 weeks.
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_ELECTION_END_VOTE_S000 ), CPlayerDataCenter::GetInstance()->GetPlayerString( idPlayer ) );
		dwColor		= prj.GetTextColor( TID_GAME_ELECTION_END_VOTE_S000 );
	}
	else
	{
		// This lord election is void, so there will be no lord for 2 weeks. 
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_ELECTION_END_VOTE_S001 ) );
		dwColor		= prj.GetTextColor( TID_GAME_ELECTION_END_VOTE_S001 );
	}
	g_WndMng.PutString( lpString, NULL, dwColor );

	UpdateUI();
	return TRUE;
}

BOOL CCElection::DoTestAddDeposit( u_long idPlayer, __int64 iDeposit, time_t tCreate )
{	// Lord bid
	if( election::IsActivePlayer( idPlayer ) )
	{
		CCandidate* pCandidate	= GetCandidate( idPlayer );
		__int64 iOld	= ( pCandidate? pCandidate->GetDeposit(): 0 );
		char szText[260]	= { 0,};
		if( iOld )
			FLSPrintf( szText, _countof( szText ), prj.GetText( TID_GAME_ELECTION_ADD_DEPOSIT_S001 ), iOld, iDeposit, iOld + iDeposit );
		else
			FLSPrintf( szText, _countof( szText ), prj.GetText( TID_GAME_ELECTION_ADD_DEPOSIT_S002 ), iDeposit );
		g_WndMng.OpenMessageBoxUpper( szText );
		g_WndMng.PutString( prj.GetText( TID_GAME_ELECTION_ADD_DEPOSIT_S003 ), NULL, prj.GetTextColor( TID_GAME_ELECTION_ADD_DEPOSIT_S003 ) );
	}
	return TRUE;
}

void CCElection::DoAddDepositComplete( u_long idPlayer, __int64 iDeposit, time_t tCreate )
{
	if(g_WndMng.m_pWndLordTender) g_WndMng.m_pWndLordTender->RefreshDeposit();
	UpdateUI();
}

void CCElection::DoSetPlegeComplete( void )
{
	UpdateUI();
}

BOOL CCElection::DoTestIncVote( u_long idPlayer, u_long idElector )
{
	if( election::IsActivePlayer( idElector ) )
	{
		const char* szPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( idPlayer );
		//  The voting window closes and a confirmation window is created saying 'You voted for OOO.'
		if(g_WndMng.m_pWndLordVote)g_WndMng.m_pWndLordVote->Destroy();
		CString			string;
		string.Format(prj.GetText(TID_GAME_VOTE_COMPLETE), szPlayer);
		g_WndMng.OpenMessageBox(string);
	}
	return TRUE;
}

void CCElection::DoIncVoteComplete( void )
{
	UpdateUI();
}

void CCElection::DoEndVoteComplete( void )
{
	if( !g_pPlayer )
		return;
	if( !CCLord::Instance()->IsLord( g_pPlayer->m_idPlayer ) )
	{
		// Remove lord-related shortcuts - hotkeys
		CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
		for(int nSlot = 0; nSlot < MAX_SLOT_ITEM_COUNT; ++nSlot)
		{
			for(int nIndex = 0; nIndex < MAX_SLOT_ITEM; ++nIndex)
			{
				if(pTaskBar->m_aSlotItem[nSlot][nIndex].m_dwShortcut == SHORTCUT_LORDSKILL)
				{
					g_DPlay.SendRemoveItemTaskBar( nSlot, nIndex );
					pTaskBar->m_aSlotItem[nSlot][nIndex].Empty();

				}
			}
		}
		// Remove lord-related shortcuts - quick slots
		for(int nSlot = 0; nSlot < MAX_SLOT_APPLET; ++nSlot)
		{
			if(pTaskBar->m_aSlotApplet[nSlot].m_dwShortcut == SHORTCUT_LORDSKILL)
			{
				g_DPlay.SendRemoveAppletTaskBar(nSlot);
				pTaskBar->m_aSlotApplet[nSlot].Empty();
			}
			
		}
		// Remove lord skill window
		CWndLordSkill* pWndLordSkill = (CWndLordSkill*)g_WndMng.GetWndBase( APP_LORD_SKILL );
		if(pWndLordSkill) pWndLordSkill->Destroy();
		// Remove lord event window
		if(g_WndMng.m_pWndLordEvent) g_WndMng.m_pWndLordEvent->Destroy();
	}
}


void CCElection::UpdateUI( void )
{
#ifdef __INTERNALSERVER
	State();
#endif	// __INTERNALSERVER
}

void CCElection::State( void )
{	// Print election status
#ifdef _DEBUG
	char lpString[100]	= { 0,};
	ELECTION_STATE eState	= GetState();
	FLSPrintf( lpString, _countof( lpString ), "state: %d", eState );
	g_WndMng.PutString( lpString, NULL, 0xff00ff00 );
	FLSPrintf( lpString, _countof( lpString ), "candidates list" );
	g_WndMng.PutString( lpString, NULL, 0xff00ff00 );
	for( int i = 0; i < (int)( m_vCandidates.size() ); i++ )
	{
		SPC ptr		= m_vCandidates[i];
		FLSPrintf( lpString, _countof( lpString ), "%02d: %07d: %I64d: %s: %d: %d", i, ptr->GetIdPlayer(), ptr->GetDeposit(), ptr->GetPledge(), ptr->GetVote(), ptr->GetCreate() );
		g_WndMng.PutString( lpString, NULL, 0xff00ff00 );
	}
#endif	// _DEBUG
}

SPC CCElection::GetRanker(int nRanking)
{
	SPC ptr;

	if(nRanking <= (int)( m_vCandidates.size() ) && nRanking > 0)
	{
		ptr	= m_vCandidates[nRanking - 1];
	}
	
	return ptr;
}

////////////////////////////////////////////////////////////////////////////////
// Lord event class for the client
CLEvent::CLEvent( CLord* pLord )
:
ILordEvent( pLord )
{
}

CLEvent::~CLEvent()
{
}

BOOL CLEvent::DoTestInitialize( void )
{
	return TRUE;
}

BOOL CLEvent::DoTestAddComponent( CLEComponent* pComponent )
{	// Show event start screen
	char lpString[255]	= { 0,};
	char lpCaption[255]		= { 0,};
	
	if( pComponent->GetEFactor() > 0.0F && pComponent->GetIFactor() > 0.0F )
	{
		FLStrcpy( lpCaption, _countof( lpCaption ), prj.GetText( TID_GAME_L_EVENT_CREATE_S001 ) );
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_L_EVENT_CREATE_S004 ), CPlayerDataCenter::GetInstance()->GetPlayerString( m_pLord->Get() ), pComponent->GetEFactor() * 100, pComponent->GetIFactor() * 100 );
	}
	else if( pComponent->GetEFactor() > 0.0F )
	{
		FLStrcpy( lpCaption, _countof( lpCaption ), prj.GetText( TID_GAME_L_EVENT_CREATE_S002 ) );
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_L_EVENT_CREATE_S005 ), CPlayerDataCenter::GetInstance()->GetPlayerString( m_pLord->Get() ), pComponent->GetEFactor() * 100 );
	}
	else if( pComponent->GetIFactor() > 0.0F )
	{
		FLStrcpy( lpCaption, _countof( lpCaption ), prj.GetText( TID_GAME_L_EVENT_CREATE_S003 ) );
		FLSPrintf( lpString, _countof( lpString ), prj.GetText( TID_GAME_L_EVENT_CREATE_S006 ), CPlayerDataCenter::GetInstance()->GetPlayerString( m_pLord->Get() ), pComponent->GetIFactor() * 100 );
	}
	
//	if( g_xFlyffConfig->GetMainLanguage() != LANG_GER && g_xFlyffConfig->GetMainLanguage() != LANG_FRE )
	{
		CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
		if( pWndWorld )
			g_Caption1.AddCaption( lpCaption, pWndWorld->m_pFontAPITitle, FALSE, D3DCOLOR_ARGB( 255, 255, 255, 153 ) );
	}

	g_WndMng.PutString( lpString, NULL, prj.GetTextColor( TID_ADMIN_ANNOUNCE ), CHATSTY_SYSTEM );
	UpdateUI();
	return TRUE;
}

void CLEvent::UpdateUI( void )
{
}

////////////////////////////////////////////////////////////////////////////////
namespace	election
{

BOOL IsActivePlayer( u_long idPlayer )
{
	CMover* pPlayer		= CMover::GetActiveMover();
	return( IsValidObj( pPlayer ) && pPlayer->m_idPlayer == idPlayer );
}

////////////////////////////////////////////////////////////////////////////////

};
