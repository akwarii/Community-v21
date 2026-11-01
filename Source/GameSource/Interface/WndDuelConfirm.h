#ifndef __WNDDUELCONFIRM__H
#define __WNDDUELCONFIRM__H

class CWndDuelConfirm : public CWndNeuz 
{ 
public: 
	char	m_szSrc[ MAX_NAME ];	// Duel requester name
	OBJID	m_idSrc;
	
	BOOL	m_bDuelParty;			// TRUE for a party duel

	CWndDuelConfirm(); 
	~CWndDuelConfirm(); 

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
}; 

//sun: 8,  // 8th: allow PVP regardless of the duel zone   Neuz, World
class CWndDuelResult : public CWndNeuz 
{ 
public: 
	char	m_szSrc[ MAX_NAME ];	// Duel requester name
	OBJID	m_idSrc;
	
	BOOL	m_bDuelWin;			//  TRUE when the duel was won

	CWndDuelResult(); 
	~CWndDuelResult(); 

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
}; 

#endif
