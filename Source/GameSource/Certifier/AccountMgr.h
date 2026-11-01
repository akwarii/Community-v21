// AccountMgr.h: interface for the CAccountMgr class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_)
#define AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "FLDBOverlappedPlus.h"

enum ACCOUNT_CHECK {
	CHECK_OK,				// Never wrong, or first time 
	CHECK_1TIMES_ERROR,		// Wrong once
	CHECK_3TIMES_ERROR,		// Wrong 3 times 
};

struct ACCOUNT_CACHE 
{
	TCHAR	szAccount[MAX_ACCOUNT];
	DWORD	m_dwIP;
	int		m_nError;
	time_t	m_tmError;

	ACCOUNT_CACHE()
	{
		szAccount[0]	= '\0';
		m_dwIP			= 0;
		m_nError		= 0;
		m_tmError		= 0;
	}
};

//////////////////////////////////////////////////////////////////////////
// Class that manages password errors above a certain count
// Since it is based only on the client's public IP, there is a subtle error.
// If multiple clients behind a router make password errors,
// they share the error count since they have the same public IP.
// (Of course, DB threads are split by Account name, so there is a condition that they must run on the same thread.)
// Whether error detection is per Account or per machine must be specified exactly to build correct logic.
class CAccountMgr
{
public:

	std::list< ACCOUNT_CACHE* >	m_cache;		// Cache info maintained as LRU 

public:

	CAccountMgr();
	~CAccountMgr();

	ACCOUNT_CHECK	Check( const AUTH_INFO & kAuthInfo );

	void			IncErrorCount();
	void			ResetErrorCount();

};

#endif // !defined(AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_)
