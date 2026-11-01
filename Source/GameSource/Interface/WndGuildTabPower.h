
//Author : gmpbigsun
//Date : 2009_11_16
// Tab winodw ( of guild window )

#pragma once 

class CWndGuildTabPower : public CWndNeuz 
{ 
	// Tab window added to the guild window ( permission settings for the guild house )
public: 
	CWndGuildTabPower(); 
	virtual ~CWndGuildTabPower(); 

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult );

	void UpdateData();
	void SetData( DWORD dwPower[] );
	void EnableButton(BOOL bEnable);

protected:
	DWORD m_adwPower[ MAX_GM_LEVEL ];
	BOOL m_bChanedCheckBox;

}; 
