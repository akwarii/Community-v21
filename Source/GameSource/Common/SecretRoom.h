// SecretRoom.h: interface for the CSecretRoom class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SECRETROOM_H__E848C037_E4D5_44ED_BC88_2CDBE643B64F__INCLUDED_)
#define AFX_SECRETROOM_H__E848C037_E4D5_44ED_BC88_2CDBE643B64F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//sun: 12, Secret Room
#include "Continent.h"
#include "FLWeeklySchedule.h"
////////////////////////////////////////////////////////////////

enum { SRMNG_CLOSE = 1, SRMNG_OPEN, SRMNG_LINEUP, SRMNG_ENTRANCE, SRMNG_WARWAIT, SRMNG_WAR };
enum { SRCONT_CLOSE = 101, SRCONT_OPEN, SRCONT_WAR, SRCONT_CLOSEWAIT };

#define MONSTER_FAILED	0
#define MONSTER_NORMAL	1
#define MONSTER_MIDBOSS	2
#define MONSTER_BOSS	3
#define MONSTER_WIN		4



struct __SECRETROOM_MONSTER
{
	DWORD	dwId;
	int		nNum;
	BOOL	bRed;
	int		x1, z1, x2, z2, y;
	__SECRETROOM_MONSTER()
	{
		dwId = NULL_ID;
		bRed = FALSE;
		nNum = x1 = z1 = x2 = z2 = y = 0;
	}
};


struct __SECRETROOM_TENDER
{
	DWORD	dwGuildId;
	int		nPenya;
	int		nKillCount;
	DWORD	dwWorldId;
	int		nWarState;
	std::vector<DWORD>	vecLineUpMember;
	std::vector<__SECRETROOM_MONSTER> vecMonster;
	__SECRETROOM_TENDER()
	{
		dwGuildId = NULL_ID;
		nPenya = 0;
		nKillCount = 0;
		dwWorldId = NULL_ID;
		nWarState = MONSTER_NORMAL;
	}

	bool operator ==( DWORD dwGuildId )
	{
		return this->dwGuildId == dwGuildId;
	}
};

class CSecretRoomContinent;
class CSecretRoom;

class CSecretRoomMng
{
public:
	CSecretRoomMng();
	virtual ~CSecretRoomMng();

	static CSecretRoomMng*	GetInstance( void );

	BYTE GetContinent( CMover* pMover );
	BOOL IsInTheSecretRoom( CMover* pMover );

	std::map<BYTE, CSecretRoomContinent*>	m_mapSecretRoomContinent;

	int	m_nMinGuildLevel;			// Min guild level to participate
	int m_nMinGuildMemberLevel;		// Min level of participating guild members
	int m_nMinPenya;				// Min bid Penya
	int m_nMinGuildNum;				// Number of guilds that can participate
	int m_nMaxGuildNum;				// Number of guilds that can participate
	int m_nMinGuildMemberNum;		// Min number of participating guild members
	int m_nMaxGuildMemberNum;		// Max number of participating guild members
	int m_nCancelReturnRate;		// Bid cancellation Penya refund rate
	int m_nDropoutReturnRate;		// Bid failure Penya refund rate

	int m_nMonsterGenNum;			// Monster count condition for mid-boss appearance

	int		m_nState;				// Current state
	DWORD	m_dwRemainTime;			// Remaining time of the current state

	std::map<int, int>	m_mapMonsterNum;	// Count per monster species (needed because they are created in the specified counts.)
#ifdef __CLIENT
	CSecretRoomContinent* m_pSRCont;
#endif // __CLIENT
#ifdef __WORLDSERVER
	BOOL LoadScript();
	void Process();			//  The progress order is defined here, so if modifying the code is hard, check from here!!!
	BOOL CheckOpenTime();	// Check whether it is Secret Room open time
	void SendNowState( FLWSUser* pUser, int nState, DWORD dwRemainTime );
	void SendNowStateAllMember( BYTE nCont = CONT_NODATA, int nState = 0, DWORD dwRemainTime = 0 );
	void GetAllInfo( FLWSUser* pUser );				// On login, if the member is currently in progress, send the current Secret Room info
	BOOL IsPossibleGuild( FLWSUser* pUser );			// Is it a guild that can bid?
	BOOL IsGuildMaster( FLWSUser* pUser );				// Is it the guild master?
	BOOL IsOtherTenderGuild( FLWSUser* pUser );		// Is it a guild that bid on another continent?
	void SetTenderOpenWnd( FLWSUser* pUser );			// Send info needed when opening the Secret Room application window
	void SetTender( FLWSUser* pUser, int nPenya );		// Bid
	void SetTenderCancelReturn( FLWSUser* pUser );		// On bid cancellation, refund the application fee minus the commission.
	void SetLineUpOpenWnd( FLWSUser* pUser );			// Send info needed when opening the participant composition window
	void SetLineUp( FLWSUser* pUser, std::vector<DWORD> vecLineUpMember );	// Participant composition
	void GetTenderView( FLWSUser* pUser );				// When opening the bid status window
	void SecretRoomOpen();							// Open this week's Secret Room.
	void SetTeleportSecretRoom( FLWSUser* pUser );		// Teleport to the Secret Room...
	void SetSecretRoomKill( DWORD dwWorldId, DWORD dwMonsterId );	// Handling when a monster is killed in the Secret Room
	void SetFailGuild( FLWSUser* pUser );				// Treat as defeat when the guild master dies or logs out
	D3DXVECTOR3 GetRevivalPos( FLWSUser* pUser );		// Revive position of each character on death, end, or logout

	int  GetSecondsToOpen( time_t tNow ) const;			// seconds until the next opening (the old GetNextOpenTime)

	FLWeeklyTime m_kOpenTime;		// when the war opens (SecretRoom/SecretRoom.toml [open], to the second)
	DWORD	m_dwLineUpTime;			// durations of the steps, in milliseconds
	DWORD	m_dwEntranceTime;
	DWORD	m_dwWarWaitTime;
	DWORD	m_dwWarTime;
	DWORD	m_dwCloseWaitTime;

	std::vector<__SECRETROOM_MONSTER> m_vecNormalMonster;	// Normal monster type, position, count, aggressive attribute
	std::vector<__SECRETROOM_MONSTER> m_vecMidBossMonster;	// Mid-boss monster type, position, count, aggressive attribute
	std::vector<__SECRETROOM_MONSTER> m_vecBossMonster;		// Final boss monster type, position, count, aggressive attribute
#endif // __WORLDSERVER
};


class CSecretRoomContinent
{
public:
	CSecretRoomContinent( BYTE nCont );
	virtual ~CSecretRoomContinent();

	// Most functions come in through CSecretRoomMng.

	int		m_nState;
	DWORD	m_dwRemainTime;
	BYTE	m_nContinent;	// Continent the currently active Secret Room belongs to (east, west)
	std::vector<__SECRETROOM_TENDER> m_vecSecretRoomTender;		// Applied guild list

	int		GetTenderGuild( DWORD dwGuildId );			// If it is a guild that applied, return its index in m_vecSecretRoomTender.
#ifdef __WORLDSERVER
	void	Process( DWORD dwTick );
	BOOL	IsLineUpMember( FLWSUser* pUser );				// Is it a composed participant?
	void	SetContTender( FLWSUser* pUser, int nPenya );	// Actually bid on that continent
	void	SortTenderGuild();							// Sort by bid amount
	void	SetContTenderCancelReturn( FLWSUser* pUser );	// Refund on bid cancellation
	void	SetContLineUp( FLWSUser* pUser, std::vector<DWORD> vecLineUpMember );	// Participant composition
	void	SecretRoomContOpen();							// Actually open the Secret Room per continent
	void	SetSecretRoomWorld( int nContNum );				// Assign each guild to one of the 16 Secret Rooms.
	void	SetTeleportSecretRoomCont( FLWSUser* pUser );		// Teleport to that Secret Room...
	void	SetTeleportNormalRoom( FLWSUser* pUser, int nIndex );		// Teleport to the normal monster position...
	void	SetTeleportBossRoom( FLWSUser* pUser, int nIndex );		// For the final boss, the teleport position is different.
	void	CreateMonster();			// Create monsters in stages, in the count specified (script).
	void	RemoveAllSecretRoomObj( DWORD dwWorldId );		// Remove all monsters when a guild is defeated or a winning guild emerges in the Secret Room
	void	SetSecretRoomContKill( DWORD dwWorldId, DWORD dwMonsterId, BOOL bKill = TRUE );	// Handling on monster kill (also handles the winning guild and boss stage.)
	BOOL	IsSecretRoomMonster( DWORD dwMonsterId, int nWarState );	// On monster kill, is that monster a Secret Room monster?
	void	UpdateInfoToMember( FLWSUser* pUser, BYTE nType, int nIndex = NULL_ID );	// Notify the client of the kill count.
	void	UpdateInfoToAllMember( BYTE nType, int nIndex = NULL_ID );		// Send the above info to all composed clients (that continent only)
	void	ProcessInGuildMaster();	// Check whether the guild master is in that Secret Room
	void	SetContFailGuild( DWORD dwGuildId );			// Treat as defeat when the guild master dies or logs out
	void	SetContCloseWait();								// The Secret Room ended, waiting time...
	void	SetContClose();									// Final end of the Secret Room

	int		m_nFailedGuild;	 //Number of defeated guilds (if equal to the number of applied guilds, ends with no winning guild)
#endif // __WORLDSERVER

};

/////////////////////////////////////////////////////////////////////

#endif // !defined(AFX_SECRETROOM_H__E848C037_E4D5_44ED_BC88_2CDBE643B64F__INCLUDED_)
