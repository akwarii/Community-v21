#ifndef __TIMELIMIT_H__
#define __TIMELIMIT_H__

// Class that handles attempt limits such as 'only 3 times allowed within 5 seconds'  
class CTimeLimit
{
private:
	DWORD	m_dwTick;
	int		m_nRequest;

public:
	CTimeLimit();
	CTimeLimit( int nLimit, DWORD dwPeriod );

	BOOL Check();  // Check whether the limit is exceeded  ( TRUE - limit exceeded )
	static void	SetLimitation( int nLimit, DWORD dwPeriod );
};


#endif // __TIMELIMIT_H__