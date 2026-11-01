//sun: 10, __EVE_MINIGAME

#ifndef __WNDMINIGAME__H
#define __WNDMINIGAME__H

class CWndKawiBawiBoGameWin;

class CWndKawiBawiBoGame : public CWndNeuz 
{
	enum MyPosition {KAWI, BAWI, BO};
public:
	int m_nWinningCount;			//Win streak count
	int m_nWinningMaxCount;			//Win streak maximum
	int m_nMyChoice;				//Card I selected (rock, paper, scissors)
	int m_nComChoice;				//Card the Com selected
	int m_nCount;
	int m_nDelay;					//Delay value for rotating the Com state
	int m_nResult;					//State where the result came from the server
	int m_nPrevResult;
	int m_nStatus;					//Current state (used to apply the Delay)
	int m_nItemCount;
	int m_nNextItemCount;
	BOOL m_bCheckCoupon;			//Check whether a rock-paper-scissors coupon is required
	
	DWORD m_dwRItemId;
	DWORD m_dwRNextItemId;

	CString m_strChoice[3];			//Rock, paper, scissors Text
	
	CWndStatic*	m_pStWinningCount;	//Win streak display
	CWndStatic*	m_pStMyChoice;		//Display the card I selected
	CWndStatic*	m_pStComChoice;		//Display the card the Com selected
	
	CWndKawiBawiBoGameWin* m_pWndGameWin;
public: 
	CWndKawiBawiBoGame(); 
	virtual ~CWndKawiBawiBoGame();
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL Process ();

	void ReceiveResult(int nResult, int nItemCount, int nNextItemCount, DWORD dwItemId, DWORD dwNextItemId);
	void CreateWinningWnd();
	void RefreshInfo();
	void DisableAllBtn();
	void EnableAllBtn();
}; 

class CWndKawiBawiBoGameWin : public CWndNeuz 
{
public:
	CWndKawiBawiBoGame* m_pWndGame;

	int m_nItemCount;
	int m_nNextItemCount;
	DWORD m_dwItemID;
	DWORD m_dwNextItemID;
	
public: 
	CWndKawiBawiBoGameWin(); 
	virtual ~CWndKawiBawiBoGameWin(); 
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point );
	virtual void OnMouseWndSurface( CPoint point );

	void SetInfo(int nItemCount, int nNextItemCount, DWORD dwItemId, DWORD dwNextItemId, int nWinningCount, int nWinningMaxCount);
}; 

class CWndKawiBawiBoGameConfirm : public CWndNeuz 
{	
public:
	CWndButton m_wndButton1;
	CWndButton m_wndButton2;
protected:
	CString m_strText;
	CWndText m_wndText;
	
public:
	CWndKawiBawiBoGameConfirm();
	~CWndKawiBawiBoGameConfirm();
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD dwWndId = 0 );
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
}; 

class CWndFindWordGame : public CWndNeuz 
{
public:
	int m_nPublic;				//Position of the character given as a hint
	OBJID m_firstwordID;		//First character given as a hint
	OBJID m_itemID[5];			//Object ID of each character
	FLItemElem* m_pItemElem[5];	//Save item info.
	int m_pStaticID[5];			//5 WndIDs -> Picture (to use ondropicon)
	int m_nSelectCtrl;			//Remember the selected Wnd.
	CWndText* m_pText;
	BOOL m_bGetFirst;			//Received the character given as a hint.
	BOOL m_bStart;
	int m_nQuestionID;			// Question number
	
	CWndInventory* m_pWndInventory;
public: 
	CWndFindWordGame();
	virtual ~CWndFindWordGame(); 
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point );
	virtual BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point );
	virtual void OnLButtonDblClk( UINT nFlags, CPoint point );
	virtual BOOL Process ();

	int HitTest( CPoint point );
	void SetFirstWord(int nPublic, char nChar);
	void SetWord(FLItemElem* pItemElem);
	void SetDescription(CHAR* szChar);
	void ReceiveResult(int nResult, DWORD dwItemId, int nItemCount);
}; 

class CWndDiceGameTender;
class CWndDiceGameMessage;

class CWndDiceGame : public CWndNeuz 
{
	enum DiceNum {DICE_ONE, DICE_TWO, DICE_THREE, DICE_FOUR, DICE_FIVE, DICE_SIX};
public:
	int m_nPenya[6];		//Amount bid on each number
	int m_nSelectCtrl;		//Selected number
	int m_nDiceChoiceNum;	//Result value of the selected dice
	int m_nDiceNum;			//Dice number
	int m_pBtnID[6];		//ID of the Ctrl where Penya goes up
	int m_nCount;
	int m_nDelay;			//Delay value for rotating the Com state
	int m_nStatus;			//Current state (used to apply the Delay)
	int m_nMaxPenya;		//Maximum bid amount
	int m_nMinPenya;		//Minimum bid amount
	int m_nMultiple;		//Prize payout multiplier
	int m_nPrizePenya;		//Prize payout amount
	int m_pStaticID[6];
	int m_pStaticRID[6];
	int m_pStaticNum[6];
	int m_nAlpha;

	BOOL m_bSendStart;		//Request the result from the server
	BOOL m_bReciveResult;	//Check whether the result was received from the server
	BOOL m_bEnd;			//Point at which the dice game ended
	BOOL m_bFlsh;

	CString m_strPathDice[6];
	CString m_strPathDiceNum[6];
	
	CWndText* m_pCost[6];	//Ctrl to raise Penya
	CWndText* m_pRCost[6];	//Penya result Ctrl
	CWndText* m_pText;
	
	CWndDiceGameTender* m_pWndDiceTender;
	CWndDiceGameMessage* m_pWndMessageBox;
	
public: 
	CWndDiceGame(); 
	virtual ~CWndDiceGame(); 
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL Process ();
	
	void RefreshInfo();
	void SetMinMaxPenya(int nMinPenya, int nMaxPenya, int nMultiple);	//Apply the minimum/maximum bid amount and prize payout multiplier
	void CheckPenyaUsuable(int nPenya, int nSelect);	//Check whether the bid amount is a valid amount
	void SetTenderPenya(int nSelect, int nPenya);		//Apply it if it is a valid amount.
	void ReceiveResult(int nDiceNum, int nPenya);		//Receive the dice result value from the server
	void SetDescription(CHAR* szChar);
	void RefreshCtrl();
	void ResetPenya();
}; 

class CWndDiceGameTender : public CWndNeuz 
{
public:
	CWndDiceGame* m_pDiceGame;
	int m_nTenderPenya;
	int m_nSelect;
	int m_nMaxPenya;
	int m_nMinPenya;
	
public: 
	CWndDiceGameTender(); 
	virtual ~CWndDiceGameTender(); 
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point );

	void SetMinMaxPenya(int nMinPenya, int nMaxPenya);
	void SetSelectNum(int nSelect);
};

class CWndDiceGameMessage : public CWndNeuz
{
public:
	CWndButton m_wndButton;
protected:
	CString m_strText;
	CWndText m_wndText;
	
public:
	CWndDiceGameMessage();
	~CWndDiceGameMessage();
	
	virtual void OnDestroy();
	virtual BOOL Initialize( LPCTSTR lpszMessage, CWndBase* pWndParent, DWORD nType = MB_OK );
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
};

class CWndPuzzleGame : public CWndNeuz 
{
public:
	DWORD m_itemID[9];			//Object ID of each character
	OBJID m_objItemID[9];
	FLItemElem* m_pItemElem[9];	//Save item info.
	int m_pStaticID[9];			//5 WndIDs -> Picture (to use ondropicon)
	int m_nSelectCtrl;			//Remember the selected Wnd.
	CWndText* m_pText;
	BOOL m_bStart;

	CWndInventory* m_pWndInventory;
public: 
	CWndPuzzleGame(); 
	virtual ~CWndPuzzleGame(); 
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point );
	virtual void OnLButtonDblClk( UINT nFlags, CPoint point );
	virtual BOOL Process ();
	
	int HitTest( CPoint point );
	void SetPuzzle(std::vector<DWORD> vPuzzle);
	void SetPicture(FLItemElem* pItemElem);
	void ReceiveResult();
	void SetDescription(CHAR* szChar);
}; 

#endif //__WNDMINIGAME__H
