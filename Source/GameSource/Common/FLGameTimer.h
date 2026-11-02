#ifndef	__FLGAMETIMER_H__
#define	__FLGAMETIMER_H__


#include "../CommonDefine/FLTm.h"
//#include "../CommonDefine/FLSingleton.h"

//class FLGameTimer : public FLSingleton< FLGameTimer >
//public:
//	FLGameTimer() : m_wMultiple( 1 )		{}
//
//	void					Initialize( const BYTE byMultiple )
////#undef max
//
//	void					Update()
//
//
//		//m_accumulated_day		= //nGameSecond / 60 / 60 / 24;
//
//	int						GetTotDay() const		{	return m_accumulated_day;		}
//	int						GetHour() const			{	return m_accumulated_day;		}
//	int						GetMiniute() const		{	return m_accumulated_day;		}
//	int						GetSecond() const		{	return m_accumulated_day;		}
//
//private:
//
//
//inline static	FLGameTimer &		GAME_TIMER()		{		return FLGameTimer::GetInstance();	}


//neodeath comment :  would a template be better
//class FLGameTimerCommon
//public:
//	struct FLGameTime
//		FLGameTime() : wAccumulatedDay( 1 ), time( INVALID_DATETIME )		{}	//, hour( 0 ), minute( 0 ), second( 0 )		{}
//		~FLGameTime()	{}
//
//		bool operator == ( const FLGameTime & r	) const		{	return ( wAccumulatedDay == r.wAccumulatedDay && time < r.time );  }
//		bool operator != ( const FLGameTime & r	) const		{	return ( wAccumulatedDay != r.wAccumulatedDay || time != r.time );  }
//		bool operator > ( const FLGameTime & r ) const		{	return ( wAccumulatedDay > r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time > r.time );  }	
//		bool operator >= ( const FLGameTime & r ) const		{	return ( wAccumulatedDay > r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time >= r.time );  }	
//		bool operator < ( const FLGameTime & r ) const		{	return ( wAccumulatedDay < r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time < r.time );  }
//		bool operator <= ( const FLGameTime & r ) const 	{	return ( wAccumulatedDay < r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time <= r.time );  }
//		
//		FLTm					time;
//
//public:
//
//
//
//
//
//protected: 
//
//protected:
//	
//	FLGameTime				m_StartGameTime;	// game time	
//
//
//class FLGameTimer_Server : public FLGameTimerCommon, public FLSingleton< FLGameTimer_Server >
//public:
//
//
//private:
//\t__time64_t\t\t\t\tm_tStart;\t\t\t\t\t// For ToRealTime\t\tOnlyServer;
//
//inline static	FLGameTimer_Server &		GAME_TIMER()		{		return FLGameTimer_Server::GetInstance();	}
//
//
//class FLGameTimer_Client : public FLGameTimerCommon
//public:
//


//
////---------------------------------------------------------------------------------------------------------------------------------------------------------------------------//


class FLGameTimerCommon //: public FLSingleton< FLGameTimerCommon >
{
public:
	enum					{ TIME_SPEED_MULTIPLE	= 6,		};				//6x speed time

	struct FLGameTime
	{
		FLGameTime() : wAccumulatedDay( 1 ), time( INVALID_DATETIME )		{}	//, hour( 0 ), minute( 0 ), second( 0 )		{}
		~FLGameTime()	{}

		bool operator == ( const FLGameTime & r	) const		{	return ( wAccumulatedDay == r.wAccumulatedDay && time < r.time );  }
		bool operator != ( const FLGameTime & r	) const		{	return ( wAccumulatedDay != r.wAccumulatedDay || time != r.time );  }
		bool operator > ( const FLGameTime & r ) const		{	return ( wAccumulatedDay > r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time > r.time );  }	
		bool operator >= ( const FLGameTime & r ) const		{	return ( wAccumulatedDay > r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time >= r.time );  }	
		bool operator < ( const FLGameTime & r ) const		{	return ( wAccumulatedDay < r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time < r.time );  }
		bool operator <= ( const FLGameTime & r ) const 	{	return ( wAccumulatedDay < r.wAccumulatedDay ) || ( wAccumulatedDay == r.wAccumulatedDay && time <= r.time );  }

		WORD					wAccumulatedDay;	
		FLTm					time;
	};

public:
	FLGameTimerCommon();
	virtual ~FLGameTimerCommon();

	static FLGameTimerCommon &		GetInstance()	
	{
		static FLGameTimerCommon inst;
		return inst;
	}



	void					Initialize( /*const WORD wMultiple, */FLGameTimerCommon::FLGameTime & CurrGameTime );
	FLGameTime				GetCurrentGameTime();


	static void				GameSecondToGameDateTime( FLGameTime & o_GameTime, const __int64 nnGameSecond );
	static long				ToGameSecond( const FLGameTime & GameTime );
	static void				AddSecond( FLGameTime & o_GameTime, const __int64 nnSecond );

	FLTm					ToRealTime( const FLGameTime & gameTime );

protected: 
	void					gameSecondToGameTime( FLGameTime & o_GameTime, const __int64 nnGameTick );

protected:

	FLTm					m_tmStart;					// For ToRealTime\t// For real time progress calculation.
	FLGameTime				m_StartGameTime;			// For ToRealTime\t// For game time progress calculation.
	DWORD					m_dwStartTick;
};

inline static	FLGameTimerCommon &		GAME_TIMER()		{		return FLGameTimerCommon::GetInstance(); }

//
//
//class FLGameTimer_Server : public FLGameTimerCommon, public FLSingleton< FLGameTimer_Server >
//public:
//	//void					Initialize( const WORD wMultiple );
//
//
//class FLGameTimer_Client : public FLGameTimerCommon, public FLSingleton< FLGameTimer_Client >
//public:
//
//	
//
//#ifdef __CLIENT
//	inline static	FLGameTimer_Client &		GAME_TIMER()		{		return FLGameTimer_Client::GetInstance(); }
//#else 
//	inline static	FLGameTimer_Server &		GAME_TIMER()		{		return FLGameTimer_Server::GetInstance();	}
//#endif 


//#include "../CommonDefine/FLTm.h"
//
//class FLDateTimeWithGameTime
//public:
//	FLDateTimeWithGameTime() : m_tm( INVALID_DATETIME )	{}
//	virtual ~FLDateTimeWithGameTime()					{}
//
//	bool operator == ( const FLDateTimeWithGameTime & r	) const		{	return ( m_tm == r.m_tm && m_GameTime < r.m_GameTime );  }
//	bool operator != ( const FLDateTimeWithGameTime & r	) const		{	return ( m_tm != r.m_tm || m_GameTime != r.m_GameTime );  }
//	bool operator > ( const FLDateTimeWithGameTime & r ) const		{	return ( m_tm > r.m_tm ) || ( m_tm == r.m_tm && m_GameTime > r.m_GameTime );  }	
//	bool operator >= ( const FLDateTimeWithGameTime & r ) const		{	return ( m_tm > r.m_tm ) || ( m_tm == r.m_tm && m_GameTime >= r.m_GameTime );  }	
//	bool operator < ( const FLDateTimeWithGameTime & r ) const		{	return ( m_tm < r.m_tm ) || ( m_tm == r.m_tm && m_GameTime < r.m_GameTime );  }
//	bool operator <= ( const FLDateTimeWithGameTime & r ) const 	{	return ( m_tm < r.m_tm ) || ( m_tm == r.m_tm && m_GameTime <= r.m_GameTime );  }
//
//private:
//	FLTm					m_tm;
//	FLGameTimer::FLGameTime	m_GameTime;
//
////---------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//
//#include "../CommonDefine/FLSingleton.h"
//
//class FLGameTimeAlarmClock : public FLAlarmClock< FLDateTimeWithGameTime >, public FLSingleton< FLGameTimeAlarmClock >
//{};
//
//inline static		FLGameTimeAlarmClock & GAMETIME_ALARMCLOCK()		{ return FLGameTimeAlarmClock::GetInstance();	}
//
////---------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//



#endif			//__FLGAMETIMER_H__