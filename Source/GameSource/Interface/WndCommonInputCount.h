
#pragma once 

//---------------------------------------------------------------------------------------------
// General-purpose quantity input message box
// Description :	Built on the APP_TRADE_GOLD applet. This is to avoid wasting Resources and
//			to shorten work time on making a new one. Please understand...
//---------------------------------------------------------------------------------------------
class CWndCommonInputCount	:	public CWndNeuz
{

private:


	CWndEdit*									m_pWndEditCount;

	BYTE										m_bySlot;		// For storing the slot number taken out of the bank
	int											m_nCount;		// Entered quantity										

	SHORTCUT									m_stShortcut;

public:


												CWndCommonInputCount( void );
	virtual										~CWndCommonInputCount( void );

	virtual BOOL 								Initialize(CWndBase* pWndParent = NULL, DWORD dwWndId = 0);

	virtual	void 								OnInitialUpdate( void );
	virtual BOOL								OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 

	void										SetInputCountInfo( const SHORTCUT* const pShortcut, const BYTE bySlot = 0 );


private:


	bool										IsValidShortCutInfo( void );

	BOOL										ProcessPrivateBank( void );
	bool										ProcessChildNotifyFromPrivateBank( void );										

	BOOL										ProcessGuildBank( void );
	bool										ProcessChildNotifyFromGuildBank( void );										

	BOOL										ProcessMobileBag( void );
	bool										ProcessChildNotifyFromMobileBag( void );										


};