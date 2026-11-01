
#ifndef	__FLPACKETEVENTARENA_H__
#define	__FLPACKETEVENTARENA_H__


#include "FLPacket.h"


enum
{
	EVENT_ARENA_STATE_CONFIG,		// Setup phase
	EVENT_ARENA_STATE_CALL_WAIT,	// Waiting for player summon
	EVENT_ARENA_STATE_CALL,			// Player summon
	EVENT_ARENA_STATE_CALLED,		// Player summon finished
	EVENT_ARENA_STATE_JOIN,			// Player entrance
	EVENT_ARENA_STATE_JOINED,		// Player entrance finished
	EVENT_ARENA_STATE_COUNTDOWN,	// Countdown
	EVENT_ARENA_STATE_PLAYING,		// In battle
	EVENT_ARENA_STATE_RESULT,		// Battle result
	EVENT_ARENA_STATE_END,			// End
};


enum
{
	MAX_EVENT_ARENA_WIN_COUNT		= 7,
	MAX_EVENT_ARENA_TEAM_NAME		= 64,
	MAX_EVENT_ARENA_TONEMENT_NAME	= 128,
	MAX_EVENT_ARENA_TONEMENT_DESC	= 128,
	MAX_EVENT_ARENA_GAME_RESULT_CODE	= 16,
	MAX_EVENT_ARENA_GAME_RESULT_REASON	= 16,
};


enum
{
	EVENT_ARENA_TEAM_MEMBER_STATE_LOGOUT,		// Logged-out state
	EVENT_ARENA_TEAM_MEMBER_STATE_LOGIN,		// Logged-in state (spectator area)
	EVENT_ARENA_TEAM_MEMBER_STATE_BATTLE_WAIT,	// Waiting for battle
	EVENT_ARENA_TEAM_MEMBER_STATE_BATTLE,		// Participating in battle
};

enum
{
	EVENT_ARENA_GAME_STATE_NONE,	// 
	EVENT_ARENA_GAME_STATE_CALL,	// Players being summoned
	EVENT_ARENA_GAME_STATE_JOIN,	// Players entering
	EVENT_ARENA_GAME_STATE_PLAYING,	// In a match
};

#pragma pack( 1 )

struct	T_EVENT_ARENA_TEAM_INFO
{
	T_EVENT_ARENA_TEAM_INFO() : dwID( 0 )	{ szName[ 0 ] = '\0'; }

	DWORD	dwID;
	TCHAR	szName[MAX_EVENT_ARENA_TEAM_NAME];
};


struct	T_EVENT_ARENA_TEAM_MEMBER_INFO
{
	OBJID	dwObjID;				// Character object ID
	BYTE	byPartyNumber;			// Party number
	TCHAR	szCharName[MAX_NAME];	// Character name

	int		nState;					// State

	int		nCurrentHP;				// Current HP
	int		nMaxHP;					// Max HP
};

// Game info
struct	T_EVENT_ARENA_GAME_INFO
{
	int		nState;				// Game state

	DWORD	dwTonementID;		// Tournament ID
	DWORD	dwRedTeamID;		// Red team ID
	DWORD	dwBlueTeamID;		// Blue team ID

	BYTE	byRedWinFlag[MAX_EVENT_ARENA_WIN_COUNT];	// Red team victory flag
	BYTE	byBlueWinFlag[MAX_EVENT_ARENA_WIN_COUNT];	// Blue team victory flag

	DWORD	dwRemainBattleTime;	// Remaining battle time (1000 is 1 second)
};


struct	T_EVENT_ARENA_TONEMENT
{
	//T_EVENT_ARENA_TONEMENT() : dwID( 0 ), nNeedWinCount( 0 ) {		szName[ 0 ] = '\0';		szDesc[ 0 ] = '\0'; }

	DWORD	dwID;									// Tournament ID
	TCHAR	szName[MAX_EVENT_ARENA_TONEMENT_NAME];	// Tournament name
	int		nNeedWinCount;							// Required wins
	TCHAR	szDesc[MAX_EVENT_ARENA_TONEMENT_DESC];	// Description
};

struct	T_BATTLE_RESULT_LOG
{
	int			nBattleNumber;								// Round number
	int			nWinTeam;									// Winning team index (Red, Blue team)
	TCHAR		szWinTeamName[MAX_EVENT_ARENA_TEAM_NAME];	// Winning team index
	ULONGLONG	u64BattleTime;								// Battle time
	int			nRedSurvivalMembers;						// Red team survivor count
	int			nBlueSurvivalMembers;						// Blue team survivor count
};

struct	T_GAME_RESULT_INFO
{
	T_EVENT_ARENA_TONEMENT	tTonement;				// Tournament info
	T_EVENT_ARENA_TEAM_INFO	tRedTeam;				// Red team info
	T_EVENT_ARENA_TEAM_INFO	tBlueTeam;				// Blue team info

	TCHAR					szCode[MAX_EVENT_ARENA_GAME_RESULT_CODE];			// Log code (match end (GameEnd), match stop (GameStop))
	TCHAR					szStopReason[MAX_EVENT_ARENA_GAME_RESULT_REASON];	// Additional explanation for match stop (command stop (ChatCommand, UICommand), operator logout (Logout))

	SYSTEMTIME				tGameStart;				// Game start time
	SYSTEMTIME				tGameEnd;				// Game end time (log occurrence time)

	int						nWinTeam;				// Winning team
	TCHAR					szWinTeam[MAX_EVENT_ARENA_TEAM_NAME];				// Winning team name

	int						nRedWinCount;			// Red team wins
	int						nBlueWinCount;			// Blue team wins
};

#pragma pack()


class	FLEventArenaTeamStream
{
public:

	FLEventArenaTeamStream();

	T_EVENT_ARENA_TEAM_INFO							tTeamInfo;		// Team info
	std::vector< T_EVENT_ARENA_TEAM_MEMBER_INFO >	vecMembers;		// Member list

	bool	Serialize( CAr& kAr )	const;
	bool	Deserialize( CAr& kAr );

};

class	FLEventArenaBattleResultInfo
{
public:

	FLEventArenaBattleResultInfo();

	T_EVENT_ARENA_TONEMENT	tTonement;				// Tournament info
	T_EVENT_ARENA_TEAM_INFO	tRedTeam;				// Red team info
	T_EVENT_ARENA_TEAM_INFO	tBlueTeam;				// Blue team info

	SYSTEMTIME				tBattleStart;			// Battle start time
	SYSTEMTIME				tBattleEnd;				// Battle end time (log occurrence time)

	ULONGLONG				u64BattleTime;			// Battle time

	int						nWinTeam;				// Winning team
	tstring					strWinTeam;				// Winning team name

	int						nRedWinCount;			// Red team wins
	int						nBlueWinCount;			// Blue team wins

	std::vector< tstring >	vecRedSurvivalMembers;	// Red team survivor list
	std::vector< tstring >	vecBlueSurvivalMembers;	// Blue team survivor list

	bool	Serialize( CAr& kAr )	const;
	bool	Deserialize( CAr& kAr );

};


//////////////////////////////////////////////////////////////////////////
// Server -> Client
//////////////////////////////////////////////////////////////////////////

// =========================== Participating players ============================ //

// SNAPSHOTTYPE_EVENT_ARENA_TEAM_INFO_NOTI			// Team info notification
class	FLSnapshotEventArenaTeamInfoNoti : public FLPacket
{
public:

	FLSnapshotEventArenaTeamInfoNoti();

	FLEventArenaTeamStream	kTeamInfo;	// Team info

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_TEAM_MEMBER_UPDATE_NOTI	// Team member info update (changed members only)
class	FLSnapshotEventArenaTeamMemberUpdateNoti : public FLPacket
{
public:

	FLSnapshotEventArenaTeamMemberUpdateNoti();

	std::vector< T_EVENT_ARENA_TEAM_MEMBER_INFO >	vecChangedMembers;		// Data of the changed members

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_CALL_PLAYER_NOTI		// Waiting-for-player-summon notification
class	FLSnapshotEventArenaCallPlayerNoti : public FLPacket
{
public:

	FLSnapshotEventArenaCallPlayerNoti();

	DWORD	dwWaitTimeout;		// Wait time (in seconds)

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// =========================== Common ============================ //

// SNAPSHOTTYPE_EVENT_ARENA_GAME_JOIN_TEAM_INFO_NOTI	// Red and blue team info participating in the game
class	FLSnapshotEventArenaGameJoinTeamInfoNoti : public FLPacket
{
public:

	FLSnapshotEventArenaGameJoinTeamInfoNoti();

	std::vector< tstring >	vecRedTeamMembers;
	std::vector< tstring >	vecBlueTeamMembers;

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// SNAPSHOTTYPE_EVENT_ARENA_BATTLE_RESULT_NOTI		// Battle result notification
class	FLSnapshotEventArenaBattleResultNoti : public FLPacket
{
public:

	FLSnapshotEventArenaBattleResultNoti();

	int		nBattleWinTeam;							// Winning team

	TCHAR	szRedName[MAX_EVENT_ARENA_TEAM_NAME];	// Red team name
	int		nRedWinCount;							// Red team wins

	TCHAR	szBlueName[MAX_EVENT_ARENA_TEAM_NAME];	// Blue team name
	int		nBlueWinCount;							// Blue team wins

	DWORD	dwWinnerDisplayTime;					// Winner display time (in seconds)

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// SNAPSHOTTYPE_EVENT_ARENA_GAME_RESULT_NOTI			// Game result (final victory) notification
class	FLSnapshotEventArenaGameResultNoti : public FLPacket
{
public:

	FLSnapshotEventArenaGameResultNoti();

	int		nGameWinTeam;							// Final winning team

	TCHAR	szRedName[MAX_EVENT_ARENA_TEAM_NAME];	// Red team name
	int		nRedWinCount;							// Red team wins

	TCHAR	szBlueName[MAX_EVENT_ARENA_TEAM_NAME];	// Blue team name
	int		nBlueWinCount;							// Blue team wins

	DWORD	dwWinnerDisplayTime;					// Winner display time (in seconds)

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


//SNAPSHOTTYPE_EVENT_ARENA_GAME_SCOREBOARD_NOTI		// Game scoreboard notification
class	FLSnapshotEventArenaGameScoreboardNoti : public FLPacket
{
public:

	FLSnapshotEventArenaGameScoreboardNoti();

	TCHAR	szTonementName[MAX_EVENT_ARENA_TONEMENT_NAME];	// Tournament name
	TCHAR	szTonementDesc[MAX_EVENT_ARENA_TONEMENT_DESC];	// Description

	BYTE	byGameState;									// State

	TCHAR	szRedTeamName[MAX_EVENT_ARENA_TEAM_NAME];		// Red team name
	int		nRedWinCount;									// Red team wins
	int		nRedSurvivalMembers;							// Red team survivor count

	TCHAR	szBlueTeamName[MAX_EVENT_ARENA_TEAM_NAME];		// Blue team name
	int		nBlueWinCount;									// Blue team wins
	int		nBlueSurvivalMembers;							// Blue team survivor count

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_BATTLE_RESULT_LOG_NOTI	// Battle result log notification
class	FLSnapshotEventArenaBattleResultLogNoti : public FLPacket
{
public:

	FLSnapshotEventArenaBattleResultLogNoti();

	std::vector< T_BATTLE_RESULT_LOG >	vecBattleResultLog;

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


//////////////////////////////////////////////////////////////////////////
// Client -> Server
//////////////////////////////////////////////////////////////////////////

// =========================== Participating players ============================ //

// PACKETTYPE_EVENT_ARENA_MOVE_BATTLE_WAIT_NOTI	// Request to move to the player waiting area via NPC
class	FLPacketEventArenaMoveBattleWaitNoti : public FLPacket
{
public:

	FLPacketEventArenaMoveBattleWaitNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};



// =========================== Administrator ============================ //

//////////////////////////////////////////////////////////////////////////
// Server -> Client
//////////////////////////////////////////////////////////////////////////

// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_WINDOW_OPEN_NOTI	// Management window open notification
class	FLSnapshotEventArenaManageWindowNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageWindowNoti();

	// Configured data
	T_EVENT_ARENA_GAME_INFO					tGameInfo;		// Game setting info

	// Spec
	std::vector< T_EVENT_ARENA_TONEMENT >	vecTonements;	// Tournament list
	std::vector< T_EVENT_ARENA_TEAM_INFO >	vecTeams;		// Team list

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_WINDOW_CLOSE_NOTI			// Management window close notification
class	FLSnapshotEventArenaManageWindowCloseNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageWindowCloseNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_GAME_INFO_SYNC_NOTI		// Game info sync request
class	FLSnapshotEventArenaManageGameInfoSyncNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageGameInfoSyncNoti();

	T_EVENT_ARENA_GAME_INFO	tGameInfo;		// Game setting info

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_WAIT_CALL_PLAYERS_NOTI		// Waiting-for-player-summon notification
class	FLSnapshotEventArenaManageWaitCallPlayersNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageWaitCallPlayersNoti();

	DWORD	dwWaitTimeout;	// Wait time (in seconds)

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_RED_BLUE_TEAM_INFO_NOTI	// Red and blue team info notification (sent periodically)
class	FLSnapshotEventArenaManageRedBlueTeamInfoNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageRedBlueTeamInfoNoti();

	FLEventArenaTeamStream	kRedTeamInfo;
	FLEventArenaTeamStream	kBlueTeamInfo;

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_RED_BLUE_TEAM_INFO_CLOSE_NOTI	// Red and blue team info window close notification
class	FLSnapshotEventArenaManageRedBlueTeamInfoCloseNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageRedBlueTeamInfoCloseNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// SNAPSHOTTYPE_EVENT_ARENA_MANAGE_WAIT_JOIN_PLAYERS_NOTI		// Waiting-for-player-entrance notification
class	FLSnapshotEventArenaManageWaitJoinPlayersNoti : public FLPacket
{
public:

	FLSnapshotEventArenaManageWaitJoinPlayersNoti();

	DWORD	dwWaitTimeout;	// Wait time (in seconds)

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


//////////////////////////////////////////////////////////////////////////
// Client -> Server
//////////////////////////////////////////////////////////////////////////

// PACKETTYPE_EVENT_ARENA_MANAGE_SET_TONEMENT_NOTI		// Tournament setting notice
class	FLPacketEventArenaManageSetTonementNoti : public FLPacket
{
public:

	FLPacketEventArenaManageSetTonementNoti();

	DWORD	dwTonementID;		// Tournament ID

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_SET_RED_TEAM_NOTI		// Red team setting notice
class	FLPacketEventArenaManageSetRedTeamNoti : public FLPacket
{
public:

	FLPacketEventArenaManageSetRedTeamNoti();

	DWORD	dwRedTeamID;		// Red team ID

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_SET_BLUE_TEAM_NOTI		// Blue team setting notice
class	FLPacketEventArenaManageSetBlueTeamNoti : public FLPacket
{
public:

	FLPacketEventArenaManageSetBlueTeamNoti();

	DWORD	dwBlueTeamID;		// Blue team ID

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_CALL_PLAYERS_NOTI		// Player summon notice
class	FLPacketEventArenaManageCallPlayersNoti : public FLPacket
{
public:

	FLPacketEventArenaManageCallPlayersNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_JOIN_PLAYERS_NOTI		// Player entrance notice
class	FLPacketEventArenaManageJoinPlayersNoti : public FLPacket
{
public:

	FLPacketEventArenaManageJoinPlayersNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_BATTLE_START_NOTI		// Battle start notice
class	FLPacketEventArenaManageBattleStartNoti : public FLPacket
{
public:

	FLPacketEventArenaManageBattleStartNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// PACKETTYPE_EVENT_ARENA_MANAGE_GAME_END_NOTI			// Game end notice
class	FLPacketEventArenaManageGameEndNoti : public FLPacket
{
public:

	FLPacketEventArenaManageGameEndNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// PACKETTYPE_EVENT_ARENA_MANAGE_GAME_STOP_NOTI			// Game stop notice
class	FLPacketEventArenaManageGameStopNoti : public FLPacket
{
public:

	FLPacketEventArenaManageGameStopNoti();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};




#endif