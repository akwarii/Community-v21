#include "StdAfx.h"
#include "FLToml.h"

#include "FLPeriodRepetitionAlarm.h"



FLTm					IPeriodRepetitionAlarm::getStartDate() const
{
	return m_startDate;
}

FLTm					IPeriodRepetitionAlarm::getStartTime() const
{
	return m_startTime;
}

FLTm					IPeriodRepetitionAlarm::getEndDate() const
{
	return m_endDate;
}

FLTm					IPeriodRepetitionAlarm::getEndTime() const
{
	return m_endTime;
}

void IPeriodRepetitionAlarm::Update( const FLTm kCurrTm )
{
	if( m_checkTime == INVALID_DATETIME )
		return;

	if( m_checkTime <= kCurrTm )
		OnAlarm();
}


//----------------------------------------------------------------------------------------------------------------------------------//

//----------------------------------------------------------------------------------------------------------------------------------//

FLPeriodRepetitionAlarm_RealDateTime::FLPeriodRepetitionAlarm_RealDateTime()
{
	m_bStartProcess		= FALSE;
	m_checkTime = INVALID_DATETIME;
	m_tTimeDistSecond	= 0;

	m_startDate			= INVALID_DATETIME;
	m_endDate			= INVALID_DATETIME;

	m_startTime			= INVALID_DATETIME;
	m_endTime			= INVALID_DATETIME;
}

FLPeriodRepetitionAlarm_RealDateTime::~FLPeriodRepetitionAlarm_RealDateTime()
{

}

BOOL FLPeriodRepetitionAlarm_RealDateTime::Initialize( const FLTm startDate, const FLTm endDate, const FLTm startTime, const FLTm endTime )
{
	// check arg
	if( startDate == INVALID_DATETIME || endDate == INVALID_DATETIME || startTime == INVALID_DATETIME || endTime == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	if( startDate > endDate || startTime == endTime )
	{
		OnError();
		return FALSE;
	}

	if( m_bStartProcess == TRUE )		//Prevent duplicate alarms
	{
		OnError();
		return FALSE;
	}

	// Calculate the interval between start time and end time
	const long startSecond	= FLTimeToSecond( startTime.hour, startTime.minute, startTime.second );
	long endSecond			= FLTimeToSecond( endTime.hour, endTime.minute, endTime.second );
	if( endTime < startTime )
		endSecond	+= FLTm::ONE_DAY_SECOND;

	const long tTimeDistSecond		= endSecond - startSecond;
	if( tTimeDistSecond <= 0 )
	{
		OnError();
		return FALSE;
	}

	// assign
	m_tTimeDistSecond	= tTimeDistSecond;
	m_startDate			= startDate;
	m_endDate			= endDate;

	m_startTime			= startTime;
	m_endTime			= endTime;
	return TRUE;
}

BOOL FLPeriodRepetitionAlarm_RealDateTime::Start()
{
	// check not initialize and prevent infinite loop
	if( m_tTimeDistSecond == 0 )
	{
		OnError();
		return FALSE;
	}

	// Check period expiry
	const FLTm tmCurr		= DATE_TIMER().GetCurrentTime();
	if( isExpired( tmCurr ) == TRUE )
	{
		OnExpired();
		return FALSE;
	}

	// Get the actual start time
	const FLTm tmStart		= getStartAlarm_RealTime( tmCurr );
	if( tmStart == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	// Register
	m_bStartProcess		= TRUE;
	m_checkTime			= tmStart;

	DEBUG_EXCUTE( FLTRACE_LOG( PROGRAM_NAME, _T( "[ year(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), m_checkTime.year, m_checkTime.month, m_checkTime.day, m_checkTime.hour, m_checkTime.minute, m_checkTime.second ) );
	return TRUE;
}

void FLPeriodRepetitionAlarm_RealDateTime::OnAlarm()
{
	if( m_bStartProcess == TRUE )
	{
		if( OnStart() == FALSE )
		{
			OnError();
			return;
		}

		// Register end alarm
		m_bStartProcess		= FALSE;
		FLTm endDateTime	= m_checkTime;
		if( FLAddDateTime( endDateTime, m_tTimeDistSecond ) == FALSE )
		{
			OnError();
			return;
		}
#ifdef _DEBUG
		FLTRACE_LOG( PROGRAM_NAME, _T( "[ End calc : dist(%d) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), m_tTimeDistSecond, endDateTime.year, endDateTime.month, endDateTime.day, endDateTime.hour, endDateTime.minute, endDateTime.second );
#endif //_DEBUG
		m_checkTime			= endDateTime;
	}
	else
	{
		if( OnEnd() == FALSE )
		{
			OnError();
			return;
		}

		// Expiry check
		const FLTm tmCurr		= DATE_TIMER().GetCurrentTime();
		if( isExpired( tmCurr ) == TRUE )
		{
			OnExpired();
			return;
		}

		// Register start alarm
		if( FLAddDateTime( m_checkTime, FLTm::ONE_DAY_SECOND - m_tTimeDistSecond ) == FALSE )
		{
			OnError();
			return;
		}
		m_bStartProcess		= TRUE;
	}
}

FLTm FLPeriodRepetitionAlarm_RealDateTime::getStartAlarm_RealTime( const FLTm & tmCurr ) /*Gets the datetime to be started or the datetime that has started. */
{
	const FLTm tmCurrDate		= FLExtractDate( tmCurr );
	const FLTm tmCurrTime		= FLExtractTime( tmCurr );

	//Expiry check
	if( isExpired( tmCurr ) == TRUE )
	{
		return INVALID_DATETIME;
	}

	if( m_startTime == m_endTime )
	{
		return INVALID_DATETIME;
	}

	FLTm realStartDateTime;
	if( m_startTime < m_endTime )					//If the time setting does not span past a day ex) 09:00:00 ~ 13:00:00
	{
		if( tmCurrTime < m_endTime )						//Condition to ring the Alarm today
		{
			realStartDateTime		= FLMergeTm( tmCurrDate, m_startTime );

		}
		else// if( startTime >= tmCurrTime )		//Condition to ring the Alarm tomorrow
		{
			realStartDateTime		= FLMergeTm( tmCurrDate, m_startTime );
			FLAddDateTime( realStartDateTime, FLTm::ONE_DAY_SECOND );

		}
	}
	else //if( startTime > endTime )			//If the time setting spans past a day ex) 18:00:00 ~ 03:00:00
	{
		//Starts the day after the original time
		if( /*FLStringToFLTm( "00:00:00", FLTm::E_FORMAT::HHMMSS ) < tmCurrTime && */ tmCurrTime <= m_endTime )
		{
			realStartDateTime		= FLMergeTm( tmCurrDate, m_startTime );
			FLAddDateTime( realStartDateTime, - FLTm::ONE_DAY_SECOND );

		}
		else	//If it is the day of the original start time
		{
			realStartDateTime		= FLMergeTm( tmCurrDate, m_startTime );

		}
	}

	return realStartDateTime;
}

BOOL					FLPeriodRepetitionAlarm_RealDateTime::isExpired( const FLTm & tmCurr )
{
	const FLTm tmCurrDate		= FLExtractDate( tmCurr );
	const FLTm tmCurrTime		= FLExtractTime( tmCurr );

	if( ( m_endDate == tmCurrDate && m_endTime <= tmCurrTime ) || m_endDate < tmCurrDate )
	{
		return TRUE;
	}

	return FALSE;
}

//---------------------------------------------------------------------------------------------------------------------------//



FLPeriodRepetitionAlarm_RealDateGameTime::FLPeriodRepetitionAlarm_RealDateGameTime() /*Almost the same as before. */
{
	m_bStartProcess			= FALSE;
	m_tTimeDistGameSecond	= 0;

	m_startDate				= INVALID_DATETIME;
	m_endDate				= INVALID_DATETIME;

	m_startTime				= INVALID_DATETIME;
	m_endTime				= INVALID_DATETIME;
}

FLPeriodRepetitionAlarm_RealDateGameTime::~FLPeriodRepetitionAlarm_RealDateGameTime()
{

}

BOOL FLPeriodRepetitionAlarm_RealDateGameTime::Initialize( const FLTm startDate, const FLTm endDate, const FLTm startGameTime, const FLTm endGameTime ) /*Same as before. */
{
	// check arg
	if( startDate == INVALID_DATETIME || endDate == INVALID_DATETIME || startGameTime == INVALID_DATETIME || endGameTime == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	if( startDate > endDate || startGameTime == endGameTime )
	{
		OnError();
		return FALSE;
	}

	if( m_bStartProcess == TRUE )		//Prevent duplicate alarms
	{
		OnError();
		return FALSE;
	}

	// Calculate the interval between start time and end time
	const long startGameSecond	= FLTimeToSecond( startGameTime.hour, startGameTime.minute, startGameTime.second );
	long endGameSecond			= FLTimeToSecond( endGameTime.hour, endGameTime.minute, endGameTime.second );
	if( endGameTime < startGameTime )
		endGameSecond	+= FLTm::ONE_DAY_SECOND;

	const long tTimeDistGameSecond	= ( endGameSecond - startGameSecond );//* GAME_TIMER().GetMultiple();		//@@@@@@@@@@@@@@@@@@ /byMultiple
	if( tTimeDistGameSecond <= 0 )
	{
		OnError();
		return FALSE;
	}

	// assign
	m_tTimeDistGameSecond	= tTimeDistGameSecond;
	m_startDate				= startDate;
	m_endDate				= endDate;

	m_startTime				= startGameTime;
	m_endTime				= endGameTime;
	return TRUE;
}

BOOL FLPeriodRepetitionAlarm_RealDateGameTime::Start()
{
	// check not initialize and prevent infinite loop
	if( m_tTimeDistGameSecond == 0 )
	{
		OnError();
		return FALSE;
	}

	// Check period expiry
	const FLGameTimerCommon::FLGameTime gtmCurr	= GAME_TIMER().GetCurrentGameTime();
	const FLTm tmCurr						= GAME_TIMER().ToRealTime( gtmCurr );
	if( tmCurr == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	if( isExpired( tmCurr ) == TRUE )
	{
		OnExpired();
		return FALSE;
	}

	// Get the actual start time
	//FLGameTimerCommon::FLGameTime	m_AlarmStartGameTime;
	const BOOL bRet = getStartAlarm_GameDateTime( m_AlarmStartGameTime, gtmCurr );
	if( bRet == FALSE )
	{
		OnError();
		return FALSE;
	}

	// Convert to real time
	const FLTm tmStart	= GAME_TIMER().ToRealTime( m_AlarmStartGameTime );
	if( tmStart == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	if( isExpired( tmStart ) == TRUE )
	{
		OnExpired();
		return FALSE;
	}

	//Does the end time pass the expiry time?
	FLGameTimerCommon::FLGameTime gtmEnd	= m_AlarmStartGameTime;
	GAME_TIMER().AddSecond( gtmEnd, m_tTimeDistGameSecond );
	const FLTm endDateTime		= GAME_TIMER().ToRealTime( gtmEnd );
	if( endDateTime == INVALID_DATETIME )
	{
		OnError();
		return FALSE;
	}

	if( isExpired( endDateTime ) )
	{
		DEBUG_EXCUTE( FLTRACE_LOG( PROGRAM_NAME, _T( "[ End calc : (%u) dist(%d) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), (DWORD)this, m_tTimeDistGameSecond, endDateTime.year, endDateTime.month, endDateTime.day, endDateTime.hour, endDateTime.minute, endDateTime.second ) );
		OnExpired();
		return FALSE;
	}

	// Register
	m_bStartProcess			= TRUE;
	m_checkTime				= tmStart;
	return TRUE;
}

void FLPeriodRepetitionAlarm_RealDateGameTime::OnAlarm()
{
	if( m_bStartProcess == TRUE )
	{
		if( OnStart() == FALSE )
		{
			OnError();
			return;
		}

		// Register end alarm
		m_bStartProcess				= FALSE;

		FLGameTimerCommon::FLGameTime gtmEnd	= m_AlarmStartGameTime;
		GAME_TIMER().AddSecond( gtmEnd, m_tTimeDistGameSecond );
		const FLTm endDateTime		= GAME_TIMER().ToRealTime( gtmEnd );
		if( endDateTime == INVALID_DATETIME )
		{
			OnError();
			return;
		}

#ifdef _DEBUG
		FLTRACE_LOG( PROGRAM_NAME, _T( "[ End calc : (%u) dist(%d) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), (DWORD)this, m_tTimeDistGameSecond, endDateTime.year, endDateTime.month, endDateTime.day, endDateTime.hour, endDateTime.minute, endDateTime.second );
#endif //_DEBUG
		m_checkTime				= endDateTime;
	}
	else
	{
#ifdef _DEBUG
		FLGameTimerCommon::FLGameTime gtmCurr	= GAME_TIMER().GetCurrentGameTime();
		const FLTm tmCurrD = DATE_TIMER().GetCurrentTime();
		FLTRACE_LOG( PROGRAM_NAME, _T( "[ End r: (%u) dist(%d) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), (DWORD)this, m_tTimeDistGameSecond, tmCurrD.year, tmCurrD.month, tmCurrD.day, tmCurrD.hour, tmCurrD.minute, tmCurrD.second );
		FLTRACE_LOG( PROGRAM_NAME, _T( "[ End g: (%u) day(%u) hour(%u) minute(%u) second(%u) ]" ), (DWORD)this, gtmCurr.wAccumulatedDay, gtmCurr.time.hour, gtmCurr.time.minute, gtmCurr.time.second );
#endif //_DEBUG
		if( OnEnd() == FALSE )
		{
			OnError();
			return;
		}

		// Expiry check
		const FLTm tmCurr		= DATE_TIMER().GetCurrentTime();
		if( isExpired( tmCurr ) == TRUE )
		{
			OnExpired();
			return;
		}

		//Does the end time pass the expiry time?
		++m_AlarmStartGameTime.wAccumulatedDay;

		FLGameTimerCommon::FLGameTime gtmEnd	= m_AlarmStartGameTime;
		GAME_TIMER().AddSecond( gtmEnd, m_tTimeDistGameSecond );
		const FLTm endDateTime		= GAME_TIMER().ToRealTime( gtmEnd );
		if( endDateTime == INVALID_DATETIME )
		{
			OnError();
			return;
		}

		if( isExpired( endDateTime ) )
		{
			OnExpired();
			return;
		}

		m_checkTime			= GAME_TIMER().ToRealTime( m_AlarmStartGameTime );
		if( m_checkTime == INVALID_DATETIME )
		{
			OnError();
			return;
		}

		m_bStartProcess		= TRUE;
	}
}

BOOL					FLPeriodRepetitionAlarm_RealDateGameTime::isExpired( const FLTm & tmRealCurr )
{
	const FLTm tmRealCurrDate		= FLExtractDate( tmRealCurr );
	if( /*( m_endDate == tmCurrDate && m_endGameTime <= tmCurrTime ) ||*/ m_endDate < tmRealCurrDate )	//Last day, last game date, last game time
	{
		return TRUE;
	}

	return FALSE;
}

BOOL
FLPeriodRepetitionAlarm_RealDateGameTime::getStartAlarm_GameDateTime( FLGameTimerCommon::FLGameTime & o_AlarmStartGameTime, const FLGameTimerCommon::FLGameTime & tmGameCurr )
{
	////1 If the expiry date has not been passed
	const FLTm tmCurr		= GAME_TIMER().ToRealTime( tmGameCurr );

#ifdef _DEBUG
	const FLTm curr			= DATE_TIMER().GetCurrentTime();
	FLTRACE_LOG( PROGRAM_NAME, _T( "[ compare r : (%u) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), (DWORD)this, curr.year, curr.month, curr.day, curr.hour, curr.minute, curr.second );
	FLTRACE_LOG( PROGRAM_NAME, _T( "[ compare g : (%u) y(%I64u) month(%I64u) day(%I64u) hour(%I64u) minute(%I64u) second(%I64u) ]" ), (DWORD)this, tmCurr.year, tmCurr.month, tmCurr.day, tmCurr.hour, tmCurr.minute, tmCurr.second );
#endif //_DEBUG


	if( tmCurr == INVALID_DATETIME )
	{
		return FALSE;
	}
	if( isExpired( tmCurr ) == TRUE )
	{
		return FALSE;
	}

	if( m_startTime == m_endTime )
	{
		return FALSE;
	}

	o_AlarmStartGameTime	= tmGameCurr;
	if( m_startTime < m_endTime )					//If the time setting does not span past a day ex) 09:00:00 ~ 13:00:00
	{
		if( tmGameCurr.time < m_endTime )						//Condition to ring the Alarm today
		{
			o_AlarmStartGameTime.time		= m_startTime;


		}
		else// if( startTime >= tmCurrTime )		//Condition to ring the Alarm tomorrow
		{
			++o_AlarmStartGameTime.wAccumulatedDay;
			o_AlarmStartGameTime.time		= m_startTime;

		}
	}
	else //if( m_AlarmStartGameTime > m_endGameTime )			//If the time setting spans past a day ex) 18:00:00 ~ 03:00:00
	{
		//Starts the day after the original time
		if( /*FLStringToFLTm( "00:00:00", FLTm::E_FORMAT::HHMMSS ) < tmCurrTime && */ tmGameCurr.time < m_endTime )			//@@@@@ It is divided by 6, so it may be equal
		{
			--o_AlarmStartGameTime.wAccumulatedDay;		//@@@@@@@@ Dangerous.
			o_AlarmStartGameTime.time		= m_startTime;

		}
		else	//If it is the day of the original start time
		{
			o_AlarmStartGameTime.time		= m_startTime;

		}
	}

	return TRUE;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------//
#include "../WorldServer/FLRandomRespawnNPC.hpp"
#include "../Common/FLGameTimer.h"

FLPeriodRepetitionAlarm_Mng::FLPeriodRepetitionAlarm_Mng()
{
	this->LoadRandomRespawn();
}

namespace
{
	// Data types needed to read the NPC file
	struct MonsterData
	{
		BOOL				bGameTime;
		FLTm				startTime;
		FLTm				endTime;
		DWORD				dwMoverIndex;
		BOOL				bActiveAttack;
	};

	struct DialogNPCData
	{
		BOOL				bGameTime;
		FLTm				startTime;
		FLTm				endTime;
		DWORD				dwMoverIndex;
		std::string			strCharacterKey;
	};
}


namespace
{
	// a TOML date or time as the FLTm of the old date strings (INVALID_DATETIME when missing)
	FLTm ReadDate( const FLTomlTable& kTable, const char* szKey )
	{
		int nYear = 0, nMonth = 0, nDay = 0;
		if( kTable.Date( szKey, nYear, nMonth, nDay ) == false )
			return INVALID_DATETIME;
		char szDate[ 16 ];
		_snprintf_s( szDate, _countof( szDate ), _TRUNCATE, "%04d-%02d-%02d", nYear, nMonth, nDay );
		return FLStringToFLTm( szDate, FLTm::E_FORMAT::YYYYMMDD );
	}

	FLTm ReadTime( const FLTomlTable& kTable, const char* szKey )
	{
		int nHour = 0, nMinute = 0, nSecond = 0;
		if( kTable.Time( szKey, nHour, nMinute, nSecond ) == false )
			return INVALID_DATETIME;
		char szTime[ 16 ];
		_snprintf_s( szTime, _countof( szTime ), _TRUNCATE, "%02d:%02d:%02d", nHour, nMinute, nSecond );
		return FLStringToFLTm( szTime, FLTm::E_FORMAT::HHMMSS );
	}
}

void					FLPeriodRepetitionAlarm_Mng::LoadRandomRespawn()
{
	FLToml kToml;
	if( kToml.Load( "NPC/PeriodRepetitionEvent.toml" ) == false )
		return;

	for( const FLTomlTable& kEvent : kToml.Tables( "event" ) )
	{
		const std::string strTitle	= kEvent.String( "name" );

		FLTm startDate			= INVALID_DATETIME;
		FLTm endDate			= INVALID_DATETIME;

		typedef					std::vector< MonsterData >	VecMonsterData;
		typedef					std::vector< DialogNPCData > VecDialogNPCData;

		VecMonsterData vecMonsterData;
		VecDialogNPCData vecDialogNPCData;

		// Random position list
		FLRandomRespawnNPC_Data::VecRandomPos vecPos;

		for( const FLTomlTable& kPeriod : kEvent.Tables( "period" ) )
		{
			const int iLang		= kPeriod.Symbol( "language", LANG_MAX, "LANG_" );
			const FLTm sDate	= ReadDate( kPeriod, "start" );
			if( sDate == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : startDate of %s ]" ), strTitle.c_str() );
			const FLTm eDate	= ReadDate( kPeriod, "end" );
			if( eDate == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : endDate of %s ]" ), strTitle.c_str() );

			// set period
			if( iLang == g_xFlyffConfig->GetMainLanguage() || iLang == LANG_MAX )
			{
				RELEASE_ASSERT( startDate == INVALID_DATETIME && endDate == INVALID_DATETIME ); //Duplicate setting check
				startDate		= sDate;
				endDate			= eDate;
			}
		}

		for( const FLTomlTable& kMonster : kEvent.Tables( "monster" ) )
		{
			MonsterData data;
			data.bGameTime		= kMonster.Bool( "game_time" ) ? TRUE : FALSE;
			data.dwMoverIndex	= kMonster.Symbol( "mover", 0, "MI_" );
			data.bActiveAttack	= kMonster.Int( "active_attack" ) != 0;
			data.startTime		= ReadTime( kMonster, "start" );
			if( data.startTime == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : startTime of %s ]" ), strTitle.c_str() );
			data.endTime		= ReadTime( kMonster, "end" );
			if( data.endTime == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : endTime of %s ]" ), strTitle.c_str() );

			const int iLang		= kMonster.Symbol( "language", LANG_MAX, "LANG_" );
			if( iLang == g_xFlyffConfig->GetMainLanguage() || iLang == LANG_MAX )
				vecMonsterData.push_back( data );
		}

		for( const FLTomlTable& kDialog : kEvent.Tables( "dialog_npc" ) )
		{
			DialogNPCData data;
			data.bGameTime		= kDialog.Bool( "game_time" ) ? TRUE : FALSE;
			data.dwMoverIndex	= kDialog.Symbol( "mover", 0, "MI_" );
			data.strCharacterKey	= kDialog.String( "character" );
			data.startTime		= ReadTime( kDialog, "start" );
			if( data.startTime == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : startTime of %s ]" ), strTitle.c_str() );
			data.endTime		= ReadTime( kDialog, "end" );
			if( data.endTime == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : endTime of %s ]" ), strTitle.c_str() );

			const int iLang		= kDialog.Symbol( "language", LANG_MAX, "LANG_" );
			if( iLang == g_xFlyffConfig->GetMainLanguage() || iLang == LANG_MAX )
				vecDialogNPCData.push_back( data );
		}

		for( const FLTomlTable& kPos : kEvent.Tables( "position" ) )
		{
			FLRandomRespawnNPC_Data::Pos pos;
			pos.worldID			= kPos.Symbol( "world", 0, "WI_" );
			pos.pos.x			= kPos.Float( "x" );
			pos.pos.y			= kPos.Float( "y" );
			pos.pos.z			= kPos.Float( "z" );
			vecPos.push_back( pos );
		}

		// Register alarm
		if( startDate == INVALID_DATETIME || endDate == INVALID_DATETIME )			//No registered period
			continue;

		typedef		FLRandomRespawnNPCAlarm< FLPeriodRepetitionAlarm_RealDateGameTime >		GameTimeAlarm;
		typedef		FLRandomRespawnNPCAlarm< FLPeriodRepetitionAlarm_RealDateTime >			RealTimeAlarm;

		for( VecMonsterData::iterator it = vecMonsterData.begin(); it != vecMonsterData.end(); ++it )
		{
			MonsterData & data	= *it;

			if( data.bGameTime == TRUE )
			{
				GameTimeAlarm * p = new GameTimeAlarm;
				if( p->SetData( strTitle, startDate, endDate, data.startTime, data.endTime, data.dwMoverIndex, std::string(""), data.bActiveAttack, vecPos ) == TRUE )
					m_vecIAlarm.push_back( p );
				else
					delete p;
			}
			else
			{
				RealTimeAlarm * p = new RealTimeAlarm;
				if( p->SetData( strTitle, startDate, endDate, data.startTime, data.endTime, data.dwMoverIndex, std::string(""), data.bActiveAttack, vecPos ) == TRUE )
					m_vecIAlarm.push_back( p );
				else
					delete p;
			}
		}


		for( VecDialogNPCData::iterator it = vecDialogNPCData.begin(); it != vecDialogNPCData.end(); ++it )
		{
			DialogNPCData & data= *it;
			if( data.bGameTime == TRUE )
			{
				GameTimeAlarm * p = new GameTimeAlarm;
				if( p->SetData( strTitle, startDate, endDate, data.startTime, data.endTime, data.dwMoverIndex, data.strCharacterKey, FALSE, vecPos ) == TRUE )
					m_vecIAlarm.push_back( p );
				else
					delete p;
			}
			else
			{
				RealTimeAlarm * p = new RealTimeAlarm;
				if( p->SetData( strTitle, startDate, endDate, data.startTime, data.endTime, data.dwMoverIndex, data.strCharacterKey, FALSE, vecPos ) == TRUE )
					m_vecIAlarm.push_back( p );
				else
					delete p;
			}
		}

	}

	kToml.ReportUnused();
}

//------------------------------------------------------------------------------------------------------------------//
FLPeriodRepetitionAlarm_Mng & FLPeriodRepetitionAlarm_Mng::GetInstance()
{
	static FLPeriodRepetitionAlarm_Mng inst;
	return inst;
}

FLPeriodRepetitionAlarm_Mng::~FLPeriodRepetitionAlarm_Mng()
{
	for( VecIAlarm::iterator it = m_vecIAlarm.begin(); it != m_vecIAlarm.end(); ++it )
	{
		SAFE_DELETE( *it );
	}
	m_vecIAlarm.clear();
}

void FLPeriodRepetitionAlarm_Mng::Start()
{
	for( VecIAlarm::iterator it = m_vecIAlarm.begin(); it != m_vecIAlarm.end(); ++it )
	{
		IPeriodRepetitionAlarm * p = *it;
		DEBUG_EXCUTE( FLTRACE_LOG( PROGRAM_NAME, _T( "[ 2 : %u ]" ), ( DWORD )p ) );
		p->Start();
	}
}

void FLPeriodRepetitionAlarm_Mng::Update()
{
	const FLTm tmCurr		= DATE_TIMER().GetCurrentTime();
	for( VecIAlarm::iterator it = m_vecIAlarm.begin(); it != m_vecIAlarm.end(); ++it )
	{
		IPeriodRepetitionAlarm * p = *it;
		p->Update( tmCurr );
	}
}



//
//
//FLPeriodRepetitionAlarm_RealDateTime::FLPeriodRepetitionAlarm_RealDateTime()
//
//
//
//FLPeriodRepetitionAlarm_RealDateTime::~FLPeriodRepetitionAlarm_RealDateTime()
//
//
//BOOL FLPeriodRepetitionAlarm_RealDateTime::Initialize( const FLTm startDate, const FLTm endDate, const FLTm startTime, const FLTm endTime )
//	// check arg
//
//
//	if( m_bStartProcess == TRUE )		//Prevent duplicate alarms
//
//	// Calculate the interval between start time and end time
//
//
//	// assign
//
//
//BOOL FLPeriodRepetitionAlarm_RealDateTime::Start()
//	// check not initialize and prevent infinite loop
//
//	// Check period expiry
//
//	// Get the actual start time
//
//	// Register
//
//void FLPeriodRepetitionAlarm_RealDateTime::OnAlarm()
//
//		// Register end alarm
//#ifdef _DEBUG
//#endif //_DEBUG
//
//		// Expiry check
//
//		// Register start alarm
//
//FLTm FLPeriodRepetitionAlarm_RealDateTime::getStartAlarm_RealTime( const FLTm & tmCurr ) /*Gets the datetime to be started or the datetime that has started. */
//
//	//Expiry check
//
//
//	FLTm realStartDateTime;
//	if( m_startTime < m_endTime )					//If the time setting does not span past a day ex) 09:00:00 ~ 13:00:00
//		if( tmCurrTime < m_endTime )						//Condition to ring the Alarm today
//
//		else// if( startTime >= tmCurrTime )		//Condition to ring the Alarm tomorrow
//
//	else //if( startTime > endTime )			//If the time setting spans past a day ex) 18:00:00 ~ 03:00:00
//		//Starts the day after the original time
//
//		else	//If it is the day of the original start time
//
//
//
//BOOL					FLPeriodRepetitionAlarm_RealDateTime::isExpired( const FLTm & tmCurr )
//
//
//
////---------------------------------------------------------------------------------------------------------------------------//
//
//
//
//FLPeriodRepetitionAlarm_RealDateGameTime::FLPeriodRepetitionAlarm_RealDateGameTime() /*Almost the same as before. */
//	//m_AlarmStartGameTime = INVALID_DATETIME;
//
//
//
//FLPeriodRepetitionAlarm_RealDateGameTime::~FLPeriodRepetitionAlarm_RealDateGameTime()
//
//
//BOOL FLPeriodRepetitionAlarm_RealDateGameTime::Initialize( const FLTm startDate, const FLTm endDate, const FLTm startGameTime, const FLTm endGameTime ) /*Same as before. */
//	// check arg
//
//
//	if( m_bStartProcess == TRUE )		//Prevent duplicate alarms
//
//	// Calculate the interval between start time and end time
//
//
//	// assign
//
//
//BOOL FLPeriodRepetitionAlarm_RealDateGameTime::Start()
//	// check not initialize and prevent infinite loop
//
//	// Check period expiry
//
//
//	// Get the actual start time
//
//	// Convert to real time
//
//
//	//Does the end time pass the expiry time?
//
//
//	// Register
//
//void FLPeriodRepetitionAlarm_RealDateGameTime::OnAlarm()
//
//		// Register end alarm
//
//
//#ifdef _DEBUG
//#endif //_DEBUG
//#ifdef _DEBUG
//#endif //_DEBUG
//
//		// Expiry check
//
//		// Register start alarm
//
//BOOL					FLPeriodRepetitionAlarm_RealDateGameTime::isExpired( const FLTm & tmRealCurr )
//	if( /*( m_endDate == tmCurrDate && m_endGameTime <= tmCurrTime ) ||*/ m_endDate < tmRealCurrDate )	//Last day, last game date, last game time
//
//
//BOOL
//FLPeriodRepetitionAlarm_RealDateGameTime::getStartAlarm_GameDateTime( FLGameTimerCommon::FLGameTime & o_AlarmStartGameTime, const FLGameTimerCommon::FLGameTime & tmGameCurr )
//	////1 If the expiry date has not been passed
//
//#ifdef _DEBUG
//#endif //_DEBUG
//
//
//
//
//	if( m_startTime < m_endTime )					//If the time setting does not span past a day ex) 09:00:00 ~ 13:00:00
//		if( tmGameCurr.time < m_endTime )						//Condition to ring the Alarm today
//
//
//		else// if( startTime >= tmCurrTime )		//Condition to ring the Alarm tomorrow
//
//	else //if( m_AlarmStartGameTime > m_endGameTime )			//If the time setting spans past a day ex) 18:00:00 ~ 03:00:00
//		//Starts the day after the original time
//		if( /*FLStringToFLTm( "00:00:00", FLTm::E_FORMAT::HHMMSS ) < tmCurrTime && */ tmGameCurr.time < m_endTime )			//@@@@@ It is divided by 6, so it may be equal
//			--o_AlarmStartGameTime.wAccumulatedDay;		//@@@@@@@@ Dangerous.
//
//		else	//If it is the day of the original start time
//
//
//
////---------------------------------------------------------------------------------------------------------------------------------------------------------//
//#include "../WorldServer/FLRandomRespawnNPC.hpp"
//#include "../Common/FLGameTimer.h"
//
//FLPeriodRepetitionAlarm_Mng::FLPeriodRepetitionAlarm_Mng()
//
//namespace
//	// Data types needed to read the NPC file
//	struct MonsterData
//		FLTm				startTime;
//		FLTm				endTime;
//
//	struct DialogNPCData
//		FLTm				startTime;
//		FLTm				endTime;
//
//
//void					FLPeriodRepetitionAlarm_Mng::LoadRandomRespawn()
//	const char * szFileName	= "NPC/PeriodRepetitionEvent.txt";		//Relative to the execution folder
//	CScript script;
//
//		// Start : title
//
//
//		// {
//
//		//
//
//
//		VecMonsterData vecMonsterData;
//		VecDialogNPCData vecDialogNPCData;
//
//		// Random position list
//		FLRandomRespawnNPC_Data::VecRandomPos vecPos;
//
//			//Done }
//
//			//Period
//
//
//
//
//
//				// set period
//			//Data outside of time
//				MonsterData data;
//
//				//read
//
//
//				data.bActiveAttack	= ( script.GetNumber() != 0 );			//Aggressive or not
//
//
//
//
//				//add
//				DialogNPCData data;
//
//				//read
//
//
//
//
//
//
//				//add
//					// Dialogue NPC DATA
//			//Position
//				//read
//				FLRandomRespawnNPC_Data::Pos pos;
//
//
//
//
//
//
//				// add
//
//		// Register alarm
//		if( startDate == INVALID_DATETIME || endDate == INVALID_DATETIME )			//No registered period
//
//
//
//
//
//
//
//
//
//
//FLPeriodRepetitionAlarm_Mng::~FLPeriodRepetitionAlarm_Mng()
//
//void FLPeriodRepetitionAlarm_Mng::Start()
