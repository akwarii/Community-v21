// AccountTimeLimitDBCtrl.cpp: implementation of the CAccountTimeLimitDBCtrl class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "AccountTimeLimitDBCtrl.h"

#include "dptrans.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAccountTimeLimitDBCtrl::CAccountTimeLimitDBCtrl()
{

}

CAccountTimeLimitDBCtrl::~CAccountTimeLimitDBCtrl()
{

}


void CAccountTimeLimitDBCtrl::Handler( LPDB_OVERLAPPED_PLUS pov, ULONG_PTR dwCompletionKey )
{
	CAr ar( pov->lpBuf, pov->uBufSize );

	switch( pov->nQueryMode )
	{
		case QUERY_TIMELIMIT_LOAD:
		{
			DWORD	dwPlayerId;
			int		nPlayTime = -1;
			char	szAccount[MAX_ACCOUNT];

			ar >> dwPlayerId;
			ar.ReadString( szAccount, _countof( szAccount ) );

			CQuery* pQuery = GetQueryObject();
			if( pQuery->Execute( "USP_AccountPlay_Select '%s'", szAccount ) )
			{
				if( pQuery->Fetch() )
				{
					nPlayTime = pQuery->GetInt( "PlayTime" ) * SEC( 1 );	// Convert seconds to ms
					DWORD dwLastPlayDate	= static_cast<DWORD>( pQuery->GetInt( "PlayDate" ) );
					int nYear = dwLastPlayDate/10000;	dwLastPlayDate%=10000;
					int nMonth = dwLastPlayDate/100;	dwLastPlayDate%=100;
					int nDay = dwLastPlayDate;
					CTime time( nYear, nMonth, nDay+1, 0, 0, 0 );	// If the value with one day added is smaller, reset..
					if( time < CTime::GetCurrentTime() )
						nPlayTime = 0;

					if( !prj.m_ScheduledEvents.IsTimeLimit() )		// the Vietnam play time limit (Event/ScheduledEvents.toml vietnam_play_time_limit)
						nPlayTime = 0;
				}
			}

			if( nPlayTime < 0 )
				FLERROR_LOG( PROGRAM_NAME, _T( "PlayTime is wrong - PlayerId : %d, PlayTime : %d" ), dwPlayerId, nPlayTime );
			CDPTrans::GetInstance()->SendTimeLimitAck( dwPlayerId, nPlayTime, dwCompletionKey );
		}
		break;

		case QUERY_TIMELIMIT_UPDATE:
		{
			char	szAccount[MAX_ACCOUNT];
			int		nPlayTime;

			ar.ReadString( szAccount, _countof( szAccount ) );
			ar >> nPlayTime;
			nPlayTime /= SEC( 1 );	// Convert ms to seconds

			CTime time = CTime::GetCurrentTime();
			DWORD dwLastDate = (time.GetYear()*10000) + (time.GetMonth()*100) + time.GetDay();

			GetQueryObject()->Execute( "USP_AccountPlay_Update '%s', %d, %d", szAccount, dwLastDate, nPlayTime );
		}
		break;
	}
}

void CAccountTimeLimitDBCtrl::OnTimer()
{
	CTime time = CTime::GetCurrentTime();
	if( time.GetHour() == 0 && time.GetMinute() == 0 )
		CDPTrans::GetInstance()->SendTimeLimitReset();
}


////////////////////////////////////////////////////////////////////////////////////////////////
CAccountTimeLimitDBMng::CAccountTimeLimitDBMng()
{
	if( !m_AccTimeLimitDBDtrl.CreateDbHandler( MIN(1) ) )
		FLERROR_LOG( PROGRAM_NAME, _T( "m_HousingDBCtrl.CreateDbHandler()" ) );
}

CAccountTimeLimitDBMng::~CAccountTimeLimitDBMng()
{
	m_AccTimeLimitDBDtrl.CloseDbHandler();
}

CAccountTimeLimitDBMng* CAccountTimeLimitDBMng::GetInstance()
{
	static CAccountTimeLimitDBMng sAccTmLmtDBMng;
	return & sAccTmLmtDBMng;
}
