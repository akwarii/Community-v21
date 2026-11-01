#ifndef __ACCOUNT_H__
#define	__ACCOUNT_H__

#include <memory/FLMemPooler.h>
#include <map>
#include <string>

#define	MAX_CERTIFIER			32
const int LEFTIME_NOTIFIED		= 1;

//Billing result value 
enum BILLING_RETURN
{
	SUCCESS				= 0,
	BILLING_INFO_FAILED = 1,
	DATABASE_ERROR		= 2,
	OTHER_ERROR			= 3,
	TIME_OVER			= 11
};

//struct BILLING_INFO
//{
//	const char*		szAccount;
//	DWORD			dwKey;
//	long			lResult;				// Billing result value 
//	const CTime*	pTimeOverDays; 
//	char			cbLastOneLogon;			// Flag used in Taiwan; the 30-minute notice is given only if 'Y'. 
//
//	BILLING_INFO() : 
//		szAccount( NULL ), 
//		dwKey( 0 ),
//		lResult( OTHER_ERROR ),
//		cbLastOneLogon( 'N' )		
//	{
//	}
//};

enum ACCOUNT_STATUS
{
	ACCOUNT_STATUS_INITIAL,			// Initial state 
	ACCOUNT_STATUS_NOTIFIED,		// State where the remaining time was reported 
	ACCOUNT_STATUS_SECONDQUERY,		// State waiting for the 2nd query result   
};

class CAccount
{
public:
//	Constructions
	CAccount();
	CAccount( LPCTSTR lpszAccount, DWORD dpid1, DWORD dpid2, BYTE b18, int fCheck, const CTime & tmBirthDate, const TCHAR* pAddress );
	virtual	~CAccount();

	BOOL	IsAdult();
	void	SetTimeOverDays(  const CTime* pOverDays );
	//void	SendBillingResult( BILLING_INFO* pResult );

//	Attributes
public:
	const CTime		m_tmBirthDate;

	DWORD			m_dpid1;
	DWORD			m_dpid2;
	DWORD			m_dwIdofServer;
	BYTE			m_cbAccountFlag;
	DWORD			m_dwBillingClass;
	CTime			m_TimeOverDays;
	TCHAR			m_lpszAccount[MAX_ACCOUNT];
	BOOL			m_fRoute;
	DWORD			m_dwPing;
	DWORD			m_dwAuthKey;
	int				m_cbRef;
	int				m_fCheck;
	ACCOUNT_STATUS	m_nStatus;				// ACCOUNT_STATUS_INITIAL, ...
	char			m_cbLastOneLogon;		// Flag used in Taiwan; the 30-minute notice is given only if 'Y'. 
	u_long			m_uIdofMulti;
	BOOL			m_bCertify;

	TCHAR			m_address[MAX_ADDRESS_LEN];

public:

	MEMPOOLER_DECLARE( CAccount );

};

class CAccountMng
{
private:
	std::map<std::string, CAccount*>	m_stringToPAccount;
	std::map<DWORD, int>			m_dpidToIndex;
	std::map<DWORD, CAccount*>	m_adpidToPAccount[MAX_CERTIFIER];
	int		m_nSizeof;
	int		m_nOldHour;
public:
	int						m_nCount;
	std::map<DWORD, DWORD>		m_2IdofServer;

	int		m_nYear;
	int		m_nMonth;
	int		m_nDay;
	int		m_nHour;
	int		m_nMinute;
public:
//	Constructions
	CAccountMng();
	virtual	~CAccountMng();
public:
//	Attributes
	int			GetIndex( DWORD dpid1 );
	int			GetIdofServer( DWORD dpid );
	CAccount*	GetAccount( LPCTSTR lpszAccount );
	CAccount*	GetAccount( DWORD dpid1, DWORD dpid2 );
	CAccount*	GetAccount( LPCTSTR lpszAccount, DWORD dwSerial );

	std::map<std::string, CAccount*> GetMapAccount();

//	Operations
	void	Clear( void );
	void	AddConnection( DWORD dpid );
	void	RemoveConnection( DWORD dpid );
	void	AddIdofServer( DWORD dpid, DWORD dwIdofServer );
	void	RemoveIdofServer( DWORD dpid, BOOL bRemoveConnection = TRUE );

	BYTE	AddAccount( LPCTSTR lpszAccount, DWORD dpid1, DWORD dpid2, DWORD* pdwAuthKey, BYTE b18, int fCheck, const CTime & tmBirthDate, const TCHAR* pAddress );
	void	RemoveAccount( LPCTSTR lpszAccount );	
	void	RemoveAccount( DWORD dpid1, DWORD dpid2 );
	void	PreventExcess();
	BOOL	IsTimeCheckAddr();
	//void	SendBillingResult( BILLING_INFO* pResult );

public:
	CMclCritSec		m_AddRemoveLock;

	void	PushPCBangPlayer( DWORD dwAuthKey, DWORD dwClass )	{ m_mapPCBang.insert( std::map<DWORD, DWORD>::value_type( dwAuthKey, dwClass ) ); }
	DWORD	PopPCBangPlayer( DWORD dwAuthKey );

private:
	std::map<DWORD, DWORD>	m_mapPCBang;

};

#endif	// __ACCOUNT_H__