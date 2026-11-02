#include "StdAfx.h"

#include "rangda.h"
#include <worldmng.h>
#include <lord.h>
extern	CWorldMng	g_WorldMng;

CRangda::CRangda( DWORD dwMonster )
:
m_dwMonster( dwMonster ),
m_nInterval( 0 ),
m_nReplace( 0 ),
m_bActiveAttack( FALSE ),
m_nGenerateCountdown( 0 ),
m_nReplaceCountdown( 0 ),
m_bReplaceable( TRUE ),
m_nOldPos( -1 ),
m_objid( NULL_ID )
{
}

CRangda::CRangda( DWORD dwMonster, int nInterval, int nReplace, BOOL bActiveAttack )
:
m_dwMonster( dwMonster ),
m_nInterval( nInterval ),
m_nReplace( nReplace ),
m_bActiveAttack( bActiveAttack ),
m_nGenerateCountdown( 0 ),
m_nReplaceCountdown( 0 ),
m_bReplaceable( TRUE ),
m_nOldPos( -1 ),
m_objid( NULL_ID )
{
}

CRangda::~CRangda()
{
}

void CRangda::AddPos( const RANGDA_POS & vPos )
{	// Add coordinates
	m_vvPos.push_back( vPos );
}

RANGDA_POS CRangda::GetRandomPos( void )
{	// Return one of the added coordinates at random
	FLASSERT( !m_vvPos.empty() );
	
	// If only one coordinate was added, the rule below
	// cannot be followed, so return it as is
	if( m_vvPos.size() == 1 )
		return m_vvPos[0];
	
	int nPos;
	do	{	// The output coordinate must differ from the existing coordinate
		nPos	= xRandom( 0, m_vvPos.size() );
	}	while( nPos == m_nOldPos );

	m_nOldPos	= nPos;
	return m_vvPos[nPos];
}

void CRangda::SetObj( OBJID objid )
{	// Set the currently created real object
	m_objid		= objid;
	m_nGenerateCountdown	= m_nInterval;
	m_nReplaceCountdown		= m_nReplace;
	m_bReplaceable	= TRUE;
}

void CRangda::OnTimer( void )
{
	CMover* pMonster	= GetMonster();
	if( IsValidObj( pMonster ) )	// If the object exists
		ProcessReplace( pMonster );		// If the condition is met, move it to a random coordinate
	else	// If the object does not exist, respawn
		ProcessGenerate();
}

CMover* CRangda::GetMonster( void )
{	// Return the pointer of the real object
	if( m_objid != NULL_ID )
	{
		CMover* pMonster	= prj.GetMover( m_objid );
		if( IsValidObj( pMonster ) )
			return pMonster;
		m_objid		= NULL_ID;
	}
	return NULL;
}

void CRangda::ProcessReplace( CMover* pMonster )
{	// Move to a random coordinate
	if( m_bReplaceable )
	{
		if( IsDamaged( pMonster ) )		// If wounded
			m_bReplaceable	= FALSE;	// Do not move it
		else if( HavetoReplace() )	// If the move condition is met
		{
			FLTRACE_LOG( PROGRAM_NAME, _T( "CRangda.ProcessReplace:" ) );
			pMonster->Delete();		// Remove it and
			CreateMonster();	// Create a new one
		}
	}
}

void CRangda::ProcessGenerate( void )
{
	if( HavetoGenerate() )	// If the respawn condition is met
	{
		CreateMonster();	// Create a new one
	}
}

BOOL CRangda::IsDamaged( CMover* pMonster )
{	// Is it wounded?
	return ( pMonster->GetHitPoint() < pMonster->GetMaxHitPoint() );
}

BOOL CRangda::HavetoReplace( void )
{	// Is it time to change coordinates?
	if( m_nReplaceCountdown > 0 )
		m_nReplaceCountdown--;
	return ( m_nReplaceCountdown == 0 );
}

BOOL CRangda::HavetoGenerate( void )
{	// Is it time to respawn?
	if( m_nGenerateCountdown > 0 )
		m_nGenerateCountdown--;
	return ( m_nGenerateCountdown == 0 );
}

void CRangda::CreateMonster( void )
{	// Create monster
	RANGDA_POS pos	= GetRandomPos();
	CWorld* pWorld	= g_WorldMng.GetWorld( pos.dwWorldId );
	if( !pWorld )
		return;
	CMover* pMonster	= static_cast<CMover*>( ::CreateObj( D3DDEVICE, OT_MOVER, m_dwMonster ) );
	if( pMonster )
	{
		pMonster->m_bActiveAttack	= m_bActiveAttack;
		pMonster->SetPos( pos.vPos );
		pMonster->InitMotion( MTI_STAND );
		pMonster->UpdateLocalMatrix();
		pMonster->AddItToGlobalId();
		if( pWorld->ADDOBJ( pMonster, FALSE, nDefaultLayer ) == TRUE )
		{
			SetObj( pMonster->GetId() );
			FLTRACE_LOG( PROGRAM_NAME, _T( "CRangda.CreateMonster: monster = %d, x = %0.2f, y = %0.2f, z = %0.2f" ),
				pMonster->GetIndex(), pMonster->GetPos().x, pMonster->GetPos().y, pMonster->GetPos().z );
		}
		else
		{
			SAFE_DELETE( pMonster );
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// Random event monster control class
CRangdaController::CRangdaController()
{
}

CRangdaController::~CRangdaController()
{
	for( VR::iterator i = m_vRangda.begin(); i != m_vRangda.end(); ++i )
		SAFE_DELETE( *i );
	m_vRangda.clear();
}

CRangdaController* CRangdaController::Instance( void )
{
	static CRangdaController sRangdaController;
	return &sRangdaController;
}

void CRangdaController::AddRangda( CRangda* pRangda )
{
	m_vRangda.push_back( pRangda );
}

void CRangdaController::OnTimer( void )
{
	for( VR::iterator i = m_vRangda.begin(); i != m_vRangda.end(); ++i )
		( *i )->OnTimer();
}

BOOL CRangdaController::LoadScript( const char* szFile )
{
	CScript s;

	TCHAR szFullPath[ MAX_PATH ]	= { 0, };
	g_pScriptFileManager->GetScriptFileFullPath( szFullPath, _countof( szFullPath ), szFile );

	if( s.Load( szFullPath ) == FALSE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFullPath );
		return FALSE;
	}

	DWORD dwMonster		= s.GetNumber();		// subject or FINISHED
	while( s.tok != FINISHED )
	{
		CRangda* pRangda	= new CRangda( dwMonster );
		AddRangda( pRangda );
		s.GetToken();	// {
		s.GetToken();	// subject or '}'
		
		while( *s.token != '}' )
		{
			if( s.Token == _T( "nInterval" ) )
				pRangda->SetInterval( s.GetNumber() );
			else if( s.Token == _T( "nReplace" ) )
				pRangda->SetReplace( s.GetNumber() );
			else if( s.Token == _T( "bActiveAttack" ) )
				pRangda->SetActiveAttack( static_cast<BOOL>( s.GetNumber() ) );
			else if( s.Token == _T( "vRangda" ) )
			{
				RANGDA_POS pos;
				s.GetToken();	// {
				pos.dwWorldId	= s.GetNumber();
				while( *s.token != '}' )
				{
					pos.vPos.x	= s.GetFloat();
					pos.vPos.y	= s.GetFloat();
					pos.vPos.z	= s.GetFloat();
					pRangda->AddPos( pos );
					pos.dwWorldId	= s.GetNumber();
				}
			}
			s.GetToken();
		}
		dwMonster	= s.GetNumber();
	}
	return TRUE;
}

