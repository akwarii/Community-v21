// PCBang.h: interface for the CPCBang class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PCBANG_H__DD46F01A_2342_4D10_9A65_C6F56352353C__INCLUDED_)
#define AFX_PCBANG_H__DD46F01A_2342_4D10_9A65_C6F56352353C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef __WORLDSERVER
#include "User.h"
#endif // __WORLDSERVER

class CPCBangInfo
{
#ifdef __WORLDSERVER
public:
	CPCBangInfo( DWORD dwPCBangClass, DWORD dwConnectTime );
	~CPCBangInfo();

	void	SetDisconnect( DWORD dwTime )	{ m_dwDisconnectTime = dwTime; }
	BOOL	ProcessRemove( DWORD dwPlayerId );
	void	UpdateInfo();
private:
	DWORD	m_dwUnitTime;
	DWORD	m_dwDisconnectTime;
#endif // __WORLDSERVER
public:
	DWORD	GetPCBangClass()			{ return m_dwPCBangClass; }
	float	GetExpFactor()				{ return m_fExpFactor; }
	float	GetPieceItemDropFactor()	{ return m_fPieceItemDropFactor; }
	DWORD	GetUnitTime()				{ return (g_tmCurrent - m_dwConnectTime)/MIN(60); }
	void	Serialize( CAr & ar );
#ifdef __CLIENT
	CPCBangInfo();
	~CPCBangInfo();
	static CPCBangInfo* GetInstance();
	DWORD	GetConnectTime()			{ return (g_tmCurrent - m_dwConnectTime)/SEC(1); }
#endif // __CLIENT
	
private:
	DWORD	m_dwPCBangClass;
	DWORD	m_dwConnectTime;
	float	m_fExpFactor;
	float	m_fPieceItemDropFactor;
};


#ifdef __WORLDSERVER
typedef std::map<DWORD, CPCBangInfo> MAPPBI;

class CPCBang  
{
public:
	CPCBang();
	~CPCBang();
	static CPCBang*	GetInstance();
	
	BOOL	LoadScript();		

	void	SetPCBangPlayer( FLWSUser* pUser, DWORD dwPCBangClass );	// add the PC cafe user to the list.
	void	DestroyPCBangPlayer( DWORD dwPlayerId );	// save the disconnect time.
	DWORD	GetPCBangClass( DWORD dwPlayerId );
	void	ProcessPCBang();							// reset users whose 10 minutes have elapsed since disconnecting.
	float	GetExpInfo( DWORD dwHour );
	float	GetExpFactor( FLWSUser* pUser );				// get the experience to be increased.
	float	GetPartyExpFactor( FLWSUser* apUser[], int nMemberSize );
	float	GetPieceItemDropInfo( DWORD dwHour );
	float	GetPieceItemDropFactor( FLWSUser* pUser );		// get the item drop rate to be increased.
	void	SetApply( BOOL bApply );
	BOOL	IsApply()				{ return m_bApply; }
	
private:
	CPCBangInfo*	GetPCBangInfo( DWORD dwPlayerId );			// is it a PC cafe user?
	int		GetPlayTime( DWORD dwConnectTime ) { return ( g_tmCurrent - dwConnectTime ) / MIN(60); }	// total play time since connecting
	
	MAPPBI m_mapPCBang;	// PC cafe user info
	std::vector<float>	m_vecfExp;			// experience by time period
	std::vector<float>	m_vecfDropRate;		// item drop rate by time period
	BOOL	m_bApply;
};
#endif // __WORLDSERVER


#endif // !defined(AFX_PCBANG_H__DD46F01A_2342_4D10_9A65_C6F56352353C__INCLUDED_)
