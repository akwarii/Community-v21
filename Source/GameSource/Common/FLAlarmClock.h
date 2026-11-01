#ifndef __FLALARMCLOCK_H__
#define __FLALARMCLOCK_H__

#include "../CommonDefine/FLPriorityQueue.hpp"

//Downside : //The same object cannot be registered twice in one container

template < class _Key >
class FLAlarmClock
{
public:
	class IAlarm : public FLPriorityQueue< _Key, IAlarm * >::FLNode			
	{
	public:
	//	IAlarm() {}
	//	virtual ~IAlarm() {}

		virtual void		OnAlarm() = 0;
	};

public:
	FLAlarmClock();
	virtual ~FLAlarmClock();

	BOOL					Regist( const _Key & key, IAlarm * pAlarm );
	BOOL					Unregist( IAlarm * pAlarm );

	void					Update( const _Key & currTime );

private:
	FLPriorityQueue< _Key, IAlarm * > m_PriorityQ;
};

//---------------------------------------------------------------------------------------------------------------------------//


#include "../CommonDefine/FLTm.h"
#include "../CommonDefine/FLSingleton.h"
class FLDateTimeAlarmClock : public FLAlarmClock< FLTm >//, public FLSingleton< FLDateTimeAlarmClock >
{
public:
	static FLDateTimeAlarmClock & GetInstance()
	{
		static FLDateTimeAlarmClock inst;
		return inst;
	}

};

inline static			FLDateTimeAlarmClock & DATETIME_ALARMCLOCK()		{	return FLDateTimeAlarmClock::GetInstance();	}

//---------------------------------------------------------------------------------------------------------------------------//


#endif //__FLALARMCLOCK_H__