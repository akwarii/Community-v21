#ifndef __GUILD_H__
#define	__GUILD_H__

#include <memory/FLMemPooler.h>
#include <map>
#include <string>
#include <network/FLAr.h>
#include "script.h"
#if defined(__DBSERVER)// || defined(__CORESERVER)
#include "..\DatabaseServer\project.h"
#include "..\Network\Objects\obj.h"
#endif

#include "../CommonDefine/FlyffCommonDefine.h"

#include "guildquest.h"

////////////////////////////////////////////////////////////////////////////////
// Guild-related constants
////////////////////////////////////////////////////////////////////////////////

//const int MAX_G_NAME			= 48;

const int MAX_GM_ALIAS			= 48;
const int MAX_GM_LEVEL			= 5;
const int MAX_GM_SIZE			= 128;
const int MAX_SQL_G_NAME		= 16;

const int MAX_BYTE_NOTICE		= 128;		// Max length of guild notice buffer
const int MAX_GUILD_LEVEL		= 50;		// Guild max level\t
const int MAX_BYTE_VOTETITLE	= 26;		// Max length of vote title buffer
const int MAX_BYTE_VOTEQUESTION	= 171;		// Max length of vote content buffer
const int MAX_BYTE_VOTESELECT   = 21;		// Max length of vote option buffer
const int MAX_VOTE_ENTRY		= 20;		// Max number of votes a guild can have

const int	MAX_VOTE_SELECT		= 4;

#define GM_MASTER 1
#define GM_KINGPIN 5
#define GM_CAPTAIN 10
#define GM_SUPPORTER 20
#define GM_ROOKIE 80

const DWORD PF_MEMBERLEVEL		= 0x00000001;
const DWORD PF_LEVEL			= 0x00000002;
const DWORD PF_INVITATION		= 0x00000004;
const DWORD PF_PENYA			= 0x00000008;
const DWORD PF_ITEM				= 0x00000010;

const DWORD PF_GUILDHOUSE_FURNITURE		= 0x00000020;
const DWORD PF_GUILDHOUSE_UPKEEP		= 0x00000040;


typedef struct _SGuildMsgHeader
{
	enum
	{
		GUILD_BANK		= 0x0001,
		PENYA			= 0x0001,
		ITEM			= 0x0002,
	};

	union
	{
		DWORD		HeadA;			//
		struct 
		{
			WORD	HeadASub;		//\tGuild ID
			WORD	HeadAMain;		//\tTotal number of types to be updated
		};
	};

	union
	{
		DWORD		HeadB;			//\tUpdate type
		struct 
		{
			WORD	HeadBSub;		//\tSplit and use as appropriate.
			WORD	HeadBMain;
		};
	};

}GUILD_MSG_HEADER, *LPGUILD_MSG_HEADER;

////////////////////////////////////////////////////////////////////////////////
//Vote related
////////////////////////////////////////////////////////////////////////////////

struct VOTE_INSERTED_INFO
{
	u_long  idGuild;									// Guild ID
	u_long	idVote;										// Vote ID
	char    szTitle[MAX_BYTE_VOTETITLE];				// Title
	char	szQuestion[MAX_BYTE_VOTEQUESTION];			// Vote question content
	char	szSelections[MAX_VOTE_SELECT][MAX_BYTE_VOTESELECT];		// Option text
};

extern CAr&  operator<<(CAr& ar, VOTE_INSERTED_INFO& info);
extern CAr&  operator>>(CAr& ar, VOTE_INSERTED_INFO& info);


// Guild vote option
struct GUILD_VOTE_SELECT
{
	char szString[MAX_BYTE_VOTESELECT];		// Option text
	BYTE cbCount;							// Option count
};

// Guild vote
class CGuildVote
{
public:
	CGuildVote();
	virtual ~CGuildVote();
	void	Serialize( CAr & ar );
	bool	IsCompleted() const { return m_bCompleted; }
	void	SetComplete() { m_bCompleted = true; }
	void    Init( const VOTE_INSERTED_INFO& info, bool bCompleted, BYTE* cbCounts );
	void	Cast( BYTE cbSelect );

	u_long  GetID() const { return m_idVote; }
	LPCTSTR	GetTitle() const { return m_szTitle; }
	LPCTSTR	GetQuestion() const { return m_szQuestion; }
	GUILD_VOTE_SELECT& GetVoteSelect(int i) { return m_selects[i]; }

private:
	u_long	m_idVote;								// ID
	bool	m_bCompleted;							// Completion state: true, in progress: false
	char    m_szTitle[MAX_BYTE_VOTETITLE];			// Title
	char	m_szQuestion[MAX_BYTE_VOTEQUESTION];	// Vote question content
	GUILD_VOTE_SELECT	m_selects[MAX_VOTE_SELECT];				// Option
};

////////////////////////////////////////////////////////////////////////////////
//CONTRIBUTION_CHANGED_INFO related
////////////////////////////////////////////////////////////////////////////////
struct CONTRIBUTION_CHANGED_INFO
{
	u_long idGuild;					// ID of the guild whose contribution info changed
	u_long idPlayer;				// Contributing player
	DWORD dwPxpCount, dwPenya;		// Number of pxp contributions by the player, penya
	DWORD dwGuildPxpCount, dwGuildPenya;	// Guild pxp contribution count and penya changed by the contribution
	WORD nGuildLevel;						// Guild level
};

extern CAr&  operator<<(CAr& ar, CONTRIBUTION_CHANGED_INFO& info);
extern CAr&  operator>>(CAr& ar, CONTRIBUTION_CHANGED_INFO& info);

////////////////////////////////////////////////////////////////////////////////
//CGuildTable related
////////////////////////////////////////////////////////////////////////////////

struct GUILD_TABLE_ENTRY
{
	DWORD	dwPxpCount;		// Required contribution
	DWORD	dwPenya;		// Required penya
	WORD	nMaxMember;		// Max members
};

class CGuildTable
{
public:
	virtual ~CGuildTable();

	BOOL	Load(LPCTSTR szFileName);
	DWORD	GetPxpCount(int nLevel) const;
	DWORD	GetPenya(int nLevel) const;
	WORD	GetMaxMemeber(int nLevel) const;
	void	Serialize( CAr & ar );
	BOOL	ReadBlock( CScript & script );
	int		GetMaxLevel() const { return m_nCount; } 

	static CGuildTable& GetInstance();
	
private:
	CGuildTable();
	GUILD_TABLE_ENTRY	m_table[MAX_GUILD_LEVEL];
	int					m_nCount;					// Actual number of data entries in m_table
};

////////////////////////////////////////////////////////////////////////////////
//CGuildMember related
////////////////////////////////////////////////////////////////////////////////

class CGuildMember
{
public:
	u_long	m_idPlayer;						// Player ID
	int		m_nPay;							// Salary
	int		m_nGiveGold;					// Penya donated to the guild
	DWORD	m_dwGivePxpCount;				// Number of PXP contributions donated to the guild (skill experience)
	short	m_nWin;							// What did we win?
	short	m_nLose;						// What did we lose?
	char	m_szAlias[MAX_GM_ALIAS];	
	BYTE	m_nMemberLv;					// My rank
	u_long  m_idSelectedVote;				// Selected vote ID
	int		m_nSurrender;	// Surrender count
	int		m_nClass;						// Grade A, B, C

public:
//	Constructions
	CGuildMember();
	virtual ~CGuildMember();
//	Operations
	void	Serialize( CAr & ar );

	CGuildMember &	operator = ( CGuildMember & source );
	
#ifdef __CLIENT
	CMover *GetMover( void ) { return prj.GetUserByID( m_idPlayer ); }
#endif // client
public:
	MEMPOOLER_DECLARE( CGuildMember );
};

////////////////////////////////////////////////////////////////////////////////
//CGuild related
////////////////////////////////////////////////////////////////////////////////

// Contribution check result
enum CONTRIBUTION_RESULT						
{
	CONTRIBUTION_OK,							// Can contribute
	CONTRIBUTION_FAIL_MAXLEVEL,					// Cannot contribute - max level
	CONTRIBUTION_FAIL_GUILD_OVERFLOW_PXP,		// Cannot contribute - guild PXP overflow
	CONTRIBUTION_FAIL_GUILD_OVERFLOW_PENYA,		// Cannot contribute - guild Penya overflow
	CONTRIBUTION_FAIL_INVALID_CONDITION,		// Cannot contribute -
	CONTRIBUTION_FAIL_OVERFLOW_PXP,				// Cannot contribute - contributed PXP overflow
	CONTRIBUTION_FAIL_OVERFLOW_PENYA			// Cannot contribute - contributed Penya overflow
};

#define	GF_WARTIME		(DWORD)0x00000001

typedef	struct	_GUILD_MEMBER_INFO
{
	u_long	idPlayer;
	BYTE	nMultiNo;
	_GUILD_MEMBER_INFO() 
	{	idPlayer	= 0;
		nMultiNo	= 100;
	}
}
GUILD_MEMBER_INFO, *PGUILD_MEMBER_INFO;

class	CGuildWar;

class CGuild
{
public:
	u_long	m_idGuild;							// Guild ID
	char	m_szGuild[MAX_G_NAME];				// Guild Name
	std::map<u_long, CGuildMember*>	m_mapPMember;	// Members
	u_long	m_idMaster;							// Guild master ID
	int		m_nLevel;							// Guild Level
	DWORD	m_adwPower[MAX_GM_LEVEL];			// Authority setting values
	DWORD	m_adwPenya[MAX_GM_LEVEL];			// Penya setting values
	BOOL	m_bActive;							// Active? Suspended? Is this a check?
	DWORD   m_dwLogo;							// Logo image number
	DWORD   m_dwContributionPxp;				// Contributed PXP
	char	m_szNotice[MAX_BYTE_NOTICE];		// Notice
	DWORD	m_dwFlag;							// Guild remarks
	BOOL	m_bSendPay;							// Check whether the guild salary was paid
	
#if !defined( __CORESERVER)
	CItemContainer<FLItemElem>	m_GuildBank;	// Guild bank
#endif
	DWORD						m_nGoldGuild;	// Guild bank penya / contributed penya

	std::list <CGuildVote*>			m_votes;		// Vote data
	u_long	m_idEnemyGuild;						// Hostile guild at war
	int		m_nWinPoint;
	int		m_nWin;
	int		m_nLose;
	int		m_nSurrender;
	int		m_nDead;

#ifdef __CORESERVER
	BOOL	m_bLog;
#endif	// __CORESERVER

public:
//	Constructions
	CGuild();
	virtual ~CGuild();
	void	Clear( void );
//	Operations
//	If an error occurs, return nonzero.
	u_long	GetGuildId( void )		{ return m_idGuild; };
	BOOL	AddMember( CGuildMember* pMember );
	BOOL	RemoveMember( u_long idPlayer );
	BOOL	IsMember( u_long idPlayer )		{	return( GetMember( idPlayer ) != NULL );	}
	BOOL	IsMaster( u_long idPlayer )	{	return( m_idMaster == idPlayer );	}
	void	Serialize( CAr & ar, BOOL bDesc );
	BOOL	SetLogo( DWORD dwLogo );
	void	SetNotice( const char* szNotice );

	void	MeritResultMsg( CONTRIBUTION_RESULT cbResult );
	void	SetContribution( CONTRIBUTION_CHANGED_INFO & info );
	BOOL	AddContribution( DWORD dwPxp, DWORD dwPenya, u_long idPlayer );
	CONTRIBUTION_RESULT CanContribute( DWORD dwPxp, DWORD dwPenya, u_long idPlayer );
	void	DecrementMemberContribution( u_long idPlayer, DWORD dwPenya, DWORD dwPxpCount );

	void	AddVote( const VOTE_INSERTED_INFO& info, bool bCompleted = false, BYTE* cbCounts = NULL );
	CGuildVote* FindVote( u_long idVote );
	bool	ModifyVote( u_long idVote, BYTE cbOperation, BYTE cbExtra );
		
	//\tCheck whether penya can be taken from the guild bank
	BOOL	IsGetPenya( u_long idPlayer )	{	return m_adwPower[GetMember(idPlayer)->m_nMemberLv] & PF_PENYA; }
	//\tCheck whether items can be taken from the guild bank
	BOOL	IsGetItem( u_long idPlayer )	{	return m_adwPower[GetMember(idPlayer)->m_nMemberLv] & PF_ITEM; }
	
	// Permission check
	BOOL	IsCmdCap( int nMemberLv, DWORD dwPower )	{	return( ( m_adwPower[nMemberLv] & dwPower )? TRUE: FALSE );	}

	BOOL	IsAuthority( DWORD dwPlayerId, int nAuthority )	{ return GetMember(dwPlayerId) ? ( m_adwPower[GetMember(dwPlayerId)->m_nMemberLv] & nAuthority ) : FALSE; }

	//	Attributes
	int		GetSize( void )	{	return m_mapPMember.size();	}
	CGuildMember*	GetMember( u_long idPlayer );
	u_long	m_idWar;
	CGuildWar* GetWar( void );
	int		GetMaxMemberSize( void );

	int		GetMemberLvSize( int nMemberLv );
	int		GetMaxMemberLvSize( int nMemberLv );

	CGuild &	operator = ( CGuild & source );

	GUILDQUEST	m_aQuest[MAX_GUILD_QUEST];
	BYTE	m_nQuestSize;
	PGUILDQUEST		m_pQuest;
	PGUILDQUEST		FindQuest( int nQuestId );
	PGUILDQUEST		GetQuest( int nQuestId )	{	return FindQuest( nQuestId );	}
	BOOL	RemoveQuest( int nQuestId );
	void	SetQuest( int nQuestId, int nState );
#ifdef __WORLDSERVER
	void	ReplaceLodestar( const CRect & rect );
	void	Replace( DWORD dwWorldId, D3DXVECTOR3 & vPos, BOOL bMasterAround = FALSE );
#endif	// __WORLDSERVER

#ifndef __CORESERVER
	FLItemElem*	GetItem( DWORD dwItemId, SERIALNUMBER iSerialNumber );
	int	RemoveItem( DWORD dwId, int nItemNum );
#endif	// __CORESERVER

	static	int	sm_anMaxMemberSize[MAX_GUILD_LEVEL];
	static	int	sm_anMaxMemberLvSize[MAX_GM_LEVEL];
public:
	MEMPOOLER_DECLARE( CGuild );
};

////////////////////////////////////////////////////////////////////////////////
//CGuildMng related
////////////////////////////////////////////////////////////////////////////////

class CPlayer;

class CGuildMng
{
public:
	u_long	m_id;								// load
	std::map<u_long, CGuild*>	m_mapPGuild;		// Get a guild using the Guild ID
	std::map<std::string, CGuild*>	m_mapPGuild2;		// Get a guild using the Guild Name
#if !defined(__WORLDSERVER) && !defined(__CLIENT)
	CMclCritSec	m_AddRemoveLock;
#endif

public:
//	Constructions
	CGuildMng();
	virtual ~CGuildMng();
	void	Clear( void );
	u_long	AddGuild( CGuild* pGuild );
	BOOL	RemoveGuild( u_long idGuild );
	CGuild*		GetGuild( u_long idGuild );
	CGuild*		GetGuild( const char* szGuild );
	void	Serialize( CAr & ar, BOOL bDesc );
	BOOL	SetName( CGuild* pGuild, const char* szName );
public:
#ifdef __WORLDSERVER
	BOOL	m_bSendPay;
	void	Process( void );
#endif // __WORLDSERVER
#ifdef __CORESERVER	
	void	AddConnection( CPlayer* pPlayer );
	void	RemoveConnection( CPlayer* pPlayer );
#endif	// __CORESERVER
//	Attributes
	int		GetSize( void )	{	return m_mapPGuild.size();	}
};



enum {	GUILD_PENYA_MINE_UPDATE, GUILD_ITEM_MINE_UPDATE, GUILD_PENYA_ALL_UPDATE, GUILD_ITEM_ALL_UPDATE };
enum { GUILD_PUT_ITEM, GUILD_GET_ITEM, GUILD_PUT_PENYA, GUILD_GET_PENYA, GUILD_CLOAK, GUILD_QUERY_REMOVE_GUILD_BANK };


#define MAX_RANK_LIST	20

#ifdef __DBSERVER
extern	APP_INFO	g_appInfo;
#endif

////////////////////////////////////////////////////////////////////////////////
//	CGuildRank 
////////////////////////////////////////////////////////////////////////////////
class CGuildRank
{
public:
	/*
	 *	R1 : Strongest guild
	 *	R2 : Most wins
	 *	R3 : Most losses
	 *	R4 : Most surrender losses
	 *	R5 : Highest cohesion
	 *	R6 : Most funds
	 *	R7 : Highest average level
	 *	R8 : Most playtime
	 */
	enum RANKING
	{
		R1, R2, R3, R4, R5, R6, R7, R8, RANK_END
	};

	// Rank info struct
	typedef struct _SGuildRanking
	{
		int			m_dwLogo;
		char		m_szGuild[MAX_G_NAME];
		char		m_szName[MAX_PLAYER];
		int			m_nWin;
		int			m_nLose;
		int			m_nSurrender;
		float		m_AvgLevel;
		int			m_nWinPoint;
	}GUILD_RANKING, *LPGUILD_RANKING;
	
	GUILD_RANKING	m_Ranking[RANK_END][MAX_RANK_LIST];
	int				m_Total[RANK_END];
	DWORD			m_Version;

#if !defined(__WORLDSERVER) && !defined(__CLIENT)
	CMclCritSec		m_Lock;
#endif
	CTime			m_UpdateTime;


	GUILD_RANKING*	operator[](int i)		{	return m_Ranking[i]; }

public:
	CGuildRank()									{	m_Version = 0; m_UpdateTime = CTime::GetCurrentTime();}
	~CGuildRank()									{	;}

	static CGuildRank* Instance();
#ifdef __DBSERVER
	/*	
	 *	TRANS server is the only case where Rank functions can be called.
	 */
	BOOL GetRanking(CQuery* pQuery, LPTSTR p_strQuery, size_t cchQuery)
	{
		m_Lock.Enter();

		m_UpdateTime = CTime::GetCurrentTime();

		m_Version++;
		ZeroMemory(m_Ranking, sizeof(GUILD_RANKING)*MAX_RANK_LIST*RANK_END);
		ZeroMemory(m_Total, sizeof(int)*RANK_END);

		pQuery->Clear();

		for ( int i=R1; i<RANK_END; ++i )
		{
			FLSPrintf(p_strQuery, cchQuery, "dbo.RANKING_STR 'R%d','%02d'", i+1, g_appInfo.dwSys );
			if( FALSE == pQuery->Exec( p_strQuery ) )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "(%s) failed" ), p_strQuery );
				m_Lock.Leave();
				return FALSE;
			}

			int& j = m_Total[i];
			for ( ; pQuery->Fetch() == TRUE ; ++j )
			{
				m_Ranking[i][j].m_dwLogo		= pQuery->GetInt("m_dwLogo");
				
				pQuery->GetStr( "m_szGuild"		, m_Ranking[i][j].m_szGuild, _countof( m_Ranking[i][j].m_szGuild ) );
				pQuery->GetStr( "m_szName"		, m_Ranking[i][j].m_szName, _countof( m_Ranking[i][j].m_szName ) );

				m_Ranking[i][j].m_nWin			= pQuery->GetInt("m_nWin");
				m_Ranking[i][j].m_nLose			= pQuery->GetInt("m_nLose");
				m_Ranking[i][j].m_nSurrender	= pQuery->GetInt("m_nSurrender");			
				m_Ranking[i][j].m_AvgLevel		= pQuery->GetFloat("m_AvgLevel");				
				m_Ranking[i][j].m_nWinPoint		= pQuery->GetInt("m_nWinPoint");
			}
			
			pQuery->Clear();
		}

		m_Lock.Leave();

		return TRUE;
	}

	
	BOOL RankingDBUpdate(CQuery* pQuery, LPTSTR p_strQuery, size_t cchQuery)
	{
		m_Lock.Enter();

		pQuery->Clear();

		FLSPrintf(p_strQuery, cchQuery, "MAKE_RANKING_STR '%d'", g_appInfo.dwSys );
		if( FALSE == pQuery->Exec( p_strQuery ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "(%s) failed" ), p_strQuery );
			m_Lock.Leave();
			return FALSE;
		}

		m_Lock.Leave();

		return TRUE;
	}
#endif//__DBSERVER

	void Serialize( CAr & ar )
	{
#if !defined(__WORLDSERVER) && !defined(__CLIENT)
		m_Lock.Enter();
#endif

		if( ar.IsStoring() )
		{
			ar << m_Version;
			ar.Write( m_Total, sizeof(int)*RANK_END );
			for ( int i=R1; i<RANK_END; i++ )
			{
				if ( m_Total[i] )
				{
					ar.Write( m_Ranking[i], sizeof(GUILD_RANKING)*m_Total[i] );
				}
			}
		}
		else
		{
			ar >> m_Version;
			ar.Read( m_Total, sizeof(int)*RANK_END );
			for ( int i=R1; i<RANK_END; i++ )
			{
				if ( m_Total[i] )
				{
					ar.Read( m_Ranking[i], sizeof(GUILD_RANKING)*m_Total[i] );
				}
			}
		}

#if !defined(__WORLDSERVER) && !defined(__CLIENT)
		m_Lock.Leave();
#endif	// __WORLDSERVER
	}
};

#endif	// __GUILD_H__