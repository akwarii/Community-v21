// MiniGame.h: interface for the CMiniGame class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MINIGAME_H__79AC4FCB_D41A_4407_ACF3_0FDF796F2ED1__INCLUDED_)
#define AFX_MINIGAME_H__79AC4FCB_D41A_4407_ACF3_0FDF796F2ED1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//sun: 10, __EVE_MINIGAME

class FLWSUser;
class CMiniGame  
{
public:
	enum { KAWIBAWIBO_WIN, KAWIBAWIBO_LOST, KAWIBAWIBO_DRAW, KAWIBAWIBO_FAILED, KAWIBAWIBO_GETITEM	};
	enum { KAWI, BAWI, BO };
	enum { ALPHABET_NOTENOUGH_MONEY = 998, ALPHABET_FAILED = 999, };
	enum { FIVESYSTEM_BETOK = 996, FIVESYSTEM_FAILED = 997, FIVESYSTEM_OVERMAX = 998, FIVESYSTEM_NOTENOUGH = 999 };

	struct __ITEMGAME
	{
		DWORD	dwItemId;	// ID
		int		nItemCount;	// Count
		DWORD	dwPer;		// Percent
		__ITEMGAME()
		{
			dwItemId = 0;
			nItemCount = 0;
			dwPer = 0;
		};
	};
	
	struct __ALPHABET
	{
		int		nPublic;	// Revealed letter positions
		CString strWord;	// Presented word
		CString	strQuestion;	// Question
		std::vector<__ITEMGAME>	vecItem;	// Reward item
		__ALPHABET():nPublic(1),strWord(_T("")), strQuestion(_T("")) {}
	};
	
	struct __KAWIBAWIBORESULT
	{
		int		nMy;
		int		nYou;
		int		nResult;
	};

	struct __KAWIBAWIBO
	{
		DWORD	dwDraw;		// Draw probability
		DWORD	dwLost;		// Loss probability
		DWORD	dwWin;		// Win probability
		DWORD	dwItemId;	// ID
		int		nItemCount;	// Item count
		__KAWIBAWIBO()
		{
			dwDraw = 0;		
			dwLost = 0;	
			dwWin = 0;	
			dwItemId = 0;
			nItemCount = 0;
		};
	};

	struct __FIVESYSTEM		// (Five Bet) Probability by top bid rank
	{
		DWORD	dwMin;		// Min probability
		DWORD	dwMax;		// Max probability
		__FIVESYSTEM()
		{
			dwMin = 0;
			dwMax = 0;
		};
	};



public:
	CMiniGame();
	virtual ~CMiniGame();

	BOOL Load_Alphabet();	// Alphabet word guessing
	BOOL Load_KawiBawiBo();	// Rock, paper, scissors
	BOOL Load_FiveSystem();	// Five Bet
	BOOL Load_Reassemble(); // Puzzle
	char GetCharacter( DWORD ItemId ); // Returns a single alphabet letter matching the item ID
	int	GetKawibawiboYou( int nMy, int nResult );
#ifdef __WORLDSERVER
	int Result_Kawibawibo( FLWSUser* pUser );
	BOOL ResultItem_Kawibawibo( FLWSUser* pUser );
	__KAWIBAWIBO FindKawibawibo( int nWinCount );
	
	BOOL Result_Reassemble( FLWSUser* pUser, OBJID* objItemId, int nCount );
	BOOL ResultItem_Reassemble( FLWSUser* pUser );
	__ITEMGAME GetReassembleRandomItem();
	void OpenWnd_Reassemble( FLWSUser* pUser );
	
	void OpenWnd_Alphabet( FLWSUser* pUser );
	int Result_Alphabet( FLWSUser* pUser, OBJID* objItemId, int nCount, int nQuestionID );
	BOOL ResultItem_Alphabet( FLWSUser* pUser, int nNum );
	__ITEMGAME GetAlphabetRandomItem( int nNum );
	char GetPublicCharacter( int nQuestionNum, int nPublicAlphabet );
		
	void OpenWnd_FiveSystem( FLWSUser* pUser );
	void DestroyWnd_FiveSystem( FLWSUser* pUser );
	int Bet_FiveSystem( FLWSUser* pUser, int nBetNum, int nBetPenya );
	int Result_FiveSystem( FLWSUser* pUser );
	BOOL ResultPenya_FiveSystem( FLWSUser* pUser, int nResult );
#endif // __WORLDSERVER
	
	int m_nBetMinPenya;				// Five Bet - minimum bid amount
	int m_nBetMaxPenya;				// Five Bet - maximum bid amount
	int m_nMultiple;				// Five Bet - prize payout multiplier
	
	int m_nPayPenya;				// Penya spent on alphabet
	
	int nKawiBawiBo_MaxWin;			// Rock-paper-scissors max win streak index

	std::vector<__ALPHABET>		m_vecAlphabet;	
	std::map<int, __KAWIBAWIBO>  m_mapKawiBawiBo;
	std::map<int, __FIVESYSTEM>	m_mapFiveSystem;
	std::vector<__ITEMGAME>		m_vecReassembleItem;
	std::vector<DWORD>	m_vecReassembleCard;
	std::vector<__KAWIBAWIBORESULT> m_vecKawibawiboResult;
};

#endif // !defined(AFX_MINIGAME_H__79AC4FCB_D41A_4407_ACF3_0FDF796F2ED1__INCLUDED_)
