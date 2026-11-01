#ifndef __WNDGUILD_TAB_MEMBER__H
#define __WNDGUILD_TAB_MEMBER__H

struct MEMBERLIST
{
	DWORD	idPlayer;	// Player ID.
	int nMemberLv;		// Title
	int nJob;			// Job 
	int nSex;			// Prize
	int	nLevel;			// Character level
	BOOL bIsOnLine;     // Online, offline
	int		nGiveGold;					// Penya donated to the guild
	DWORD	dwGivePxpCount;				// Number of PXP donations to the guild ( skill experience )
	short	nWin;							// What did we win?
	short	nLose;						// What did we lose?
	char szName[ MAX_NAME ];	// Name.
	char szAlias[ MAX_GM_ALIAS ];	// Nickname
	int nClass;				// Rank
};

#define MAX_MEMBER	128

class CWndGuildTabMember : public CWndNeuz 
{ 
//	CWndListCtrl *m_pListCtrl;
	int		m_nCurrentList;			// Start index of the member list to be drawn.
	int		m_nSelect;

	int		m_nMxOld, m_nMyOld;			// Previous coordinates.
	CWndMenu	m_wndMenu;			// Popup menu.
	CWndScrollBar m_wndScrollBar;

//sun: 12, sort by column in the member tab of the guild window
	BOOL m_bSortbyMemberLevel;
	BOOL m_bSortbyLevel;
	BOOL m_bSortbyJob;
	BOOL m_bSortbyName;
	BOOL m_bSortbyAlias;

public: 
	void UpdateData();
	int		m_nMax;
	MEMBERLIST	m_aList[ MAX_MEMBER ];

	CWndGuildTabMember(); 
	~CWndGuildTabMember(); 

	CRect	m_rectParent;			// Top-left corner coordinates of the guild window.
	
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual	void OnRButtonUp( UINT nFlags, CPoint point );
	virtual void OnRButtonDown( UINT nFlags, CPoint point );
	virtual void OnMouseMove(UINT nFlags, CPoint point );
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );
	virtual void OnMouseWndSurface( CPoint point );

//sun: 12, sort by column in the member tab of the guild window
	void SortbyMemberLevel();
	void SortbyJob();
	void SortbyLevel();
	void SortbyName();
	void SortbyAlias();

}; 

#endif