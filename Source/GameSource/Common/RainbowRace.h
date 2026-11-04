#pragma once

#include "MiniGameBase.h"

enum {	RMG_GAWIBAWIBO = 0, RMG_DICEPLAY, RMG_ARITHMATIC, RMG_STOPWATCH,
		RMG_TYPING, RMG_PAIRGAME, RMG_LADDER,
		RMG_MAX };

#ifdef __WORLDSERVER
#include "FLRainbowRaceData.h"
#endif // __WORLDSERVER

//////////////////////////////////////////////////////////////////
// CRainbowRace //////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
class CRainbowRace
{
public:
	CRainbowRace();
	~CRainbowRace();
	void	DestroyGame();

	void	Serialize( CAr & ar );
	BOOL	IsCompletedGame( int nGameNum );	// nGameNum(RMG_...) Was the game cleared?
	BOOL	IsAllCompleted() { return ( m_wGameState == (0x7fff >> (15 - RMG_MAX)) ); } // Have all mini-games been cleared?

	WORD	m_wGameState;		// Completion status of that mini-game (each bit)
	WORD	m_wNowGame;			// Mini-game currently in progress (corresponding bit)
#ifdef __CLIENT
	static CRainbowRace* GetInstance();
	int		GetGameKey();
	WORD	GetGameKeyToNowGame( int nGameKey ) {	return (0x0001 << nGameKey); }
	void	SendMinigamePacket( int nGameKey = RMG_MAX, int nState = MP_NONE, int nParam1 = 0, int nParam2 = 0 );
	void	SendMinigameExtPacket( std::vector<std::string> &vecszData, int nGameKey = RMG_MAX, int nState = MP_NONE, int nParam1 = 0, int nParam2 = 0 );

	DWORD	m_dwRemainTime;
	BOOL	m_bRRFinishMsg;
	BOOL	m_bCheckEnd;
#endif // __CLIENT
#ifdef __WORLDSERVER
	void	SetNowGameComplete( FLWSUser* pUser );	// Mark this game as completed and set up the next game.
	void	SetNextMiniGame();	// Set up next game...
	void	OnMiniGamePacket( FLWSUser* pUser, __MINIGAME_PACKET* pMiniGamePacket );

	void	SetFinish()	{ m_bFinished = TRUE; m_wGameState = 0x0000; }		// Set finish
	BOOL	IsFinished() { return m_bFinished; }	// Has already finished..
private:
	int		GetCompletedGameNum();		// Number of mini-games completed so far
	void	SetMiniGame( int nGameNum );
	CMiniGameBase*	m_pMiniGame;		// Pointer to the mini-game currently in progress

	BOOL	m_bFinished;		// Finished the Rainbow Race..
#endif // __WORLDSERVER
};


//////////////////////////////////////////////////////////////////
// CRainbowRaceMng ///////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
#ifdef __WORLDSERVER
typedef std::map<DWORD, CRainbowRace*> MAPRR;

class FLTomlTable;

class CRainbowRaceMng
{
public:
	enum {	RR_CLOSED = 0, RR_APPLICATION, RR_OPEN, RR_WAIT, RR_READY, RR_PROGRESS };

	CRainbowRaceMng(void);
	~CRainbowRaceMng(void);

	BOOL Init();
	void Clear();

	static CRainbowRaceMng* GetInstance();

	int		GetMiniGameSize()			{ return m_vecMiniGame.size(); }	// Mini-game count
	void	SetState( int nState )	{ m_nState = nState; }				// Change State
	int		GetState()				{ return m_nState; }				// Current State

	void	Process();
	void	SetNextTime( DWORD dwTick )		{ m_dwNextTime = dwTick; }			// Set next stage time
	CMiniGameBase* GetMiniGame( int nGameNum ) { return m_vecMiniGame[nGameNum]; }

	CRainbowRace*	GetRainbowRacerPtr( DWORD dwPlayerId );	// Get the pointer holding that player's race info.
	BOOL			IsEntry( DWORD dwPlayerId );	// Is that player an active participant? (to block Blinkwing, skills, items...)
	BOOL			IsApplicant( DWORD dwPlayerId ) { return GetRainbowRacerPtr( dwPlayerId ) ? TRUE : FALSE; }		// Is it a user who applied?
	int				GetApplicantNum() { return m_mapRainbowRace.size(); }	// Number of participants
	void			SetApplicationUser( FLWSUser* pUser );		// When the player has applied..
	void			SetApplication( DWORD dwPlayerId );		// Register application
	BOOL			SetDropOut( DWORD dwPlayerId );			// Eliminated
	DWORD			GetNextTime()				{ return m_dwNextTime; }			// Time to move to the next stage
	void			OnMiniGamePacket( FLWSUser* pUser, __MINIGAME_PACKET* pMiniGamePacket );	// Handling after receiving a mini-game packet
	void			SetRanking( FLWSUser* pUser );	// Register the character that finished the race in the ranking
	void			SetPrevRanking( std::vector<DWORD> & vecPrevRanking );	// Register past ranking
	std::vector<DWORD>	GetPrevRanking();

private:
	struct MINIGMAME_PRIZE_LIST
	{
		DWORD dwPlayerId;	int nCompletedNum;	DWORD dwCompletedTick;
		MINIGMAME_PRIZE_LIST( DWORD dwPI, int nCN, DWORD dwCT )
		: dwPlayerId( dwPI ), nCompletedNum( nCN ), dwCompletedTick( dwCT )	{}
	};
	std::vector<MINIGMAME_PRIZE_LIST>	m_vecMiniGamePrizeList;
	void	SetMiniGamePrize( DWORD dwTick );	// Pay out the reserved mini-game completion prizes
public:
	void	SetMiniGamePrizeList( DWORD dwPlayerId, int nCompletedNum, DWORD dwCompletedTick )// Reserve mini-game completion prize payout
	{ m_vecMiniGamePrizeList.push_back( MINIGMAME_PRIZE_LIST( dwPlayerId, nCompletedNum, dwCompletedTick ) ); }


private:
	BOOL	IsApplicationTime();		// Is it the Rainbow Race application time?
	BOOL	IsOpenTime();				// Is it the Rainbow Race open time?
	void	BeginRainbowRace();			// Notify clients of the Rainbow Race start (offline players are eliminated)
	bool	SetNPC();					// Spawn the progress NPC.
	void	RemoveNPC();				// Remove the progress NPC when the race is complete.
	void	SetPrize();					// Deliver the prize by mail.

	MAPRR					m_mapRainbowRace;	// State list for each player
	std::vector<CMiniGameBase*>	m_vecMiniGame;		// Mini-game list
	CLuaBase				m_Lua;

	int			m_nState;					// Current state
	DWORD		m_dwNextTime;				// Time to move to the next state
	std::vector<OBJID> m_vecNPCId;				// Id of the progress NPC
	std::vector<DWORD> m_vecdwRankingId;			// PlayerId by rank
	std::vector<DWORD> m_vecPrevRanking;			// Past rankings up to 5th place



public:
	bool	Load();

	bool	IsActivate() const;

	bool	SetCurrentDay( const int _Day );

	int		DayStringToDefine( std::string & _strDay ) const;

private:
	bool	LoadScript_Time( const FLTomlTable & kToml );				// Minigame/RainbowRace.toml [[schedule]]
	bool	LoadScript_NPC( const FLTomlTable & kToml );				// [[npc]]
	bool	LoadScript_Prize( const FLTomlTable & kToml );				// [[prize]]
	bool	LoadScript_MiniGamePrize( const FLTomlTable & kToml );		// [[minigame_prize]]

	bool	InsertApplicationData( const int _Day, const nsRainbowRaceData::T_RACE_APPLICATION_DATA & _ApplicationData );
	bool	InsertNPCData( const nsRainbowRaceData::T_RACE_NPC_DATA & _NPCData );
	bool	InsertPrizeData( const int _Day, const nsRainbowRaceData::T_RACE_PRIZE_DATA & _PrizeData );
	bool	InsertMiniGamePrizeData( const int _Day, const nsRainbowRaceData::T_RACE_MINIGAME_PRIZE_DATA & _MiniGamePrizeData );

	void	InitializeApplicationData();
	void	InitializePrizeData();
	void	InitializeMiniGamePrizeData();

	bool	CheckLoadScript() const;

	void	SetActivate( const bool _Activation );

	int		CalcCurrentDay() const;
	int		GetCurrentDay() const;

	int		GetApplicationPenya( const int _Day ) const;

	DWORD	GetWaitingTick( const int _Day ) const;
	DWORD	GetReadyTick( const int _Day ) const;
	DWORD	GetProgressTick( const int _Day ) const;

	const nsRainbowRaceData::T_RACE_APPLICATION_DATA*		GetApplicationData( const int _Day ) const;
	const nsRainbowRaceData::T_RACE_MINIGAME_PRIZE_DATA*	GetMiniGamePrizeData( const int _Day, const DWORD _CompleteCount ) const;

public:
	enum Day		{	DAY_NONE = 0, SUN, MON, TUE, WED, THU, FRI, SAT, DAY_MAX	};

private:
	enum ReadState	{	None, MyLanguage, Common	};

	int						m_Day;

	bool					m_Activation;

	nsRainbowRaceData::ApplicationDataMap		m_ApplicationData;
	nsRainbowRaceData::NPCDataVec				m_NPCData;
	nsRainbowRaceData::PrizeDataMap				m_PrizeData;
	nsRainbowRaceData::MiniGamePrizeDataMap		m_MiniGamePrizeData;
};

#endif // __WORLDSERVER
