#include "StdAfx.h"
#include ".\RainbowRaceDBCtrl.h"
#include "dptrans.h"
extern AppInfo g_appInfo;

/////////////////////////////////////////////////////////////////////////
/// CRainbowRaceDBCtrl //////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
CRainbowRaceDBCtrl::CRainbowRaceDBCtrl(void)
: m_nTimes( 0 )
{
}
CRainbowRaceDBCtrl::~CRainbowRaceDBCtrl(void)
{
}

void CRainbowRaceDBCtrl::Handler( LPDB_OVERLAPPED_PLUS pov, ULONG_PTR dwCompletionKey )
{
	switch( pov->nQueryMode )
	{
		case QUERY_RR_LOAD :
			{
				LoadRainbowRace( dwCompletionKey );
				break;
			}

		case QUERY_RR_APPLICATION : 
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				DWORD dwPlayerId;
				ar >> dwPlayerId;
				Application( dwPlayerId );
				break;
			}

		case QUERY_RR_FAILEDUSER : 
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				DWORD dwPlayerId;
				ar >> dwPlayerId;
				FailedUser( dwPlayerId );
				break;
			}

		case QUERY_RR_RANKING :
			{
				CAr ar( pov->lpBuf, pov->uBufSize );
				DWORD dwPlayerId;
				int nRanking;
				ar >> dwPlayerId >> nRanking;
				if( dwPlayerId != NULL_ID )
					UpdateRanking( dwPlayerId, nRanking );
				else
				{
					UpdateWinnersLosers();
					m_nTimes++;
				}
				break;
			}
	}
}

void CRainbowRaceDBCtrl::LoadRainbowRace( DPID dpId )
{
	CQuery* pQuery = GetQueryObject();
	char szQuery[MAX_QUERY_SIZE] = {0,};

	// Get m_nTimes info.. 0 if none
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'S1', '%02d', 0, '0000000', 0", g_appInfo.dwSys );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }

	if( pQuery->Fetch() )
		m_nTimes = pQuery->GetInt( "nTimes" );
	if( m_nTimes == 0 )
	{
		m_nTimes = 1;
		return;
	}

	// Applicant list
	std::vector<DWORD> vec_dwNowPlayerId;
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'S2', '%02d', %d, '0000000', 0", g_appInfo.dwSys, m_nTimes );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }

	while( pQuery->Fetch() )
		vec_dwNowPlayerId.push_back( static_cast<DWORD>( pQuery->GetInt( "m_idPlayer" ) ) );
	
	if( vec_dwNowPlayerId.empty() == true ) 		// If there are currently no applicants, proceed to the next round...
		m_nTimes++;

	// Previous tournament ranking
	std::vector<DWORD> vec_dwPrevRanking;
	if( m_nTimes > 1 )	// Only when the current round is 2 or more.. ( if it has run 1 or more times )
	{
		FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'S3', '%02d', %d, '0000000', 0", g_appInfo.dwSys, m_nTimes );
		if( pQuery->Exec( szQuery ) == FALSE )
		{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }

		while( pQuery->Fetch() )
			vec_dwPrevRanking.push_back( static_cast<DWORD>( pQuery->GetInt( "m_idPlayer" ) ) );
	}

	CDPTrans::GetInstance()->SendRainbowRaceInfo( vec_dwNowPlayerId, vec_dwPrevRanking, dpId );
}

void CRainbowRaceDBCtrl::Application( DWORD dwPlayerId )
{
	CQuery* pQuery = GetQueryObject();
	char szQuery[MAX_QUERY_SIZE] = {0,};

	// Save the registered applicants to the DB.
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'I1', '%02d', %d, '%07d', 0", g_appInfo.dwSys, m_nTimes, dwPlayerId );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
}

void CRainbowRaceDBCtrl::FailedUser( DWORD dwPlayerId )
{
	CQuery* pQuery = GetQueryObject();
	char szQuery[MAX_QUERY_SIZE] = {0,};

	// Treat users who were not connected at Rainbow Race start as failed
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'U3', '%02d', %d, '%07d', 0", g_appInfo.dwSys, m_nTimes, dwPlayerId );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
}


void CRainbowRaceDBCtrl::UpdateRanking( DWORD dwPlayerId, int nRanking )
{
	CQuery* pQuery = GetQueryObject();
	char szQuery[MAX_QUERY_SIZE] = {0,};

	// Reserve ranking for users who finished the race.
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'U1', '%02d', %d, '%07d', %d", g_appInfo.dwSys, m_nTimes, dwPlayerId, nRanking );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
}

void CRainbowRaceDBCtrl::UpdateWinnersLosers()
{
	CQuery* pQuery = GetQueryObject();
	char szQuery[MAX_QUERY_SIZE] = {0,};

	// Save the ranking reservations and the users who failed to finish.
	FLSPrintf( szQuery, _countof( szQuery ), "RAINBOWRACE_STR 'U2', '%02d', %d, '0000000', 0", g_appInfo.dwSys, m_nTimes );
	if( pQuery->Exec( szQuery ) == FALSE )
	{ FLERROR_LOG( PROGRAM_NAME, _T( "%s" ), szQuery ); return; }
}


/////////////////////////////////////////////////////////////////////////
/// CRainbowRaceDBMng ///////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
CRainbowRaceDBMng::CRainbowRaceDBMng(void)
{
	if( !m_RRDbCtrl.CreateDbHandler() )
		FLERROR_LOG( PROGRAM_NAME, _T( "m_RRDbCtrl.CreateDbHandler()" ) );
}

CRainbowRaceDBMng::~CRainbowRaceDBMng(void)
{
	m_RRDbCtrl.CloseDbHandler();
}

CRainbowRaceDBMng* CRainbowRaceDBMng::GetInstance()
{
	static CRainbowRaceDBMng sRainbowRaceDBMng;
	return & sRainbowRaceDBMng;
}
