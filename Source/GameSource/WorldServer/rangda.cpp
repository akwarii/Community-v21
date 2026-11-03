#include "StdAfx.h"

#include "rangda.h"
#include "../Common/FLTable.h"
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

BOOL CRangdaController::LoadScript()
{
	FLTable kMonsters;
	if( kMonsters.Load( "Event/randomEventMonster.csv", { { "monster", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "interval", FLColumn::INT, FLColumn::NOT_REQUIRED },
		{ "replace", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "activeAttack", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	std::map< DWORD, CRangda* > mapRangda;
	for( const FLRow& kRow : kMonsters )
	{
		CRangda* pRangda	= new CRangda( kRow.Symbol( "monster" ) );
		AddRangda( pRangda );
		pRangda->SetInterval( kRow.Int( "interval" ) );
		pRangda->SetReplace( kRow.Int( "replace" ) );
		pRangda->SetActiveAttack( static_cast<BOOL>( kRow.Int( "activeAttack" ) ) );
		mapRangda[ kRow.Symbol( "monster" ) ]	= pRangda;
	}

	FLTable kPositions;
	if( kPositions.Load( "Event/randomEventMonsterPos.csv", { { "monster", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "world", FLColumn::SYMBOL, FLColumn::REQUIRED, "WI_" },
		{ "x", FLColumn::FLOAT }, { "y", FLColumn::FLOAT }, { "z", FLColumn::FLOAT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kPositions )
	{
		std::map< DWORD, CRangda* >::iterator it	= mapRangda.find( kRow.Symbol( "monster" ) );
		if( it == mapRangda.end() )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Event/randomEventMonsterPos.csv row %d: monster %s is not in randomEventMonster.csv ]" ), (int)kRow.Index() + 1, kRow.String( "monster" ).c_str() );
			return FALSE;
		}
		RANGDA_POS pos;
		pos.dwWorldId	= kRow.Symbol( "world" );
		pos.vPos.x		= kRow.Float( "x" );
		pos.vPos.y		= kRow.Float( "y" );
		pos.vPos.z		= kRow.Float( "z" );
		it->second->AddPos( pos );
	}

	return TRUE;
}
