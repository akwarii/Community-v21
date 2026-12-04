
#ifndef __FLDOS_H__
#define	__FLDOS_H__


#include "FLNetworkCommon.h"

#include <map>

typedef struct	_CONNECTIONREQUEST
{
	u_long	ip;
	DWORD	dwHit;
	int		nHit;
	BOOL	b;

} CONNECTIONREQUEST,	*PCONNECTIONREQUEST;


#define	MAX_ADDR	1024
#undef MAX_HIT
#define	MAX_HIT		50


class	CDos2 : public std::map< u_long, PCONNECTIONREQUEST >
{
private:

	enum
	{
		DOS_TIMEOUT	= (10*60*1000),	// 10 minutes
	};

public:

	CDos2();
	~CDos2();

	int		IsOver( u_long addr );

private:

	void				Add( u_long addr );
	PCONNECTIONREQUEST	Get( u_long addr );
	void				Release();

private:


	DWORD						m_dwStartTick;
	DWORD						m_adwAddr[MAX_ADDR];
	int							m_nAddr;

};

#endif	// __DOS2_H__
