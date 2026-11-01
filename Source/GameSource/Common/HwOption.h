#ifndef __HWOPTION_H__
#define	__HWOPTION_H__

class COption
{
private:
	bool	m_bStartFullScreen;

public:
	enum
	{
		MAX_CAHTFILTER = 6,
	};
	TCHAR	m_szFileName[MAX_PATH];
//	int		m_nSoundEffect;
	int		m_nResWidth;
	int		m_nResHeight;
//	float	m_fMusicVolume;
	int		m_nTextureQuality;		// Texture quality high 0, medium 1, low 2
	int		m_nViewArea;			// View range far 0, medium 1, near 2
	int		m_nObjectDetail;		// Object detail level high 0, medium 1, low 2
	int     m_nObjectDistant;       // Object distance high 0, medium 1, low 2
	int     m_nShadow; // Shadow
	int		m_nToggleScreen;		// Alt+Enter enabled/disabled.  Users don't know about this.
	BOOL    m_bOperator;
	DWORD   m_dwChatFilter[MAX_CAHTFILTER];
	DWORD   m_dwChatFilterEtc;
	int		m_nBloom;				// Soft glow effect.
	int		m_nMonName;		// Monster name On / Off
	int		m_nPlayerName;		    // Own name On / Off
	int		m_nOtherPlayerName;		// Other players' names On / Off
	int		m_nToolTipTexture;		// Change tooltip interface
	int		m_nToolTipText;
#ifdef __SFX_OPT
	int		m_nSfxLevel;	
#endif
	BOOL	m_nWeatherEffect;
//#ifdef __YADDSOUND
	BOOL    m_bVoice;
	float	m_fEffectVolume;
	float	m_fBGMVolume;
//#endif //__YADDSOUND

	// Window options
	int     m_nWindowAlpha; // 0 ~ 255
	int     m_nWindowEffect; // 0 (normal), 1 (translucent), 2 (square)

	// Slang word filter
	int     m_nSlangWord; // 0 (replace), 1 (hide)

	// Chat commands
	int     m_nChatCommand; // 0 (Korean full sentence), 1 (Korean abbreviation), 2 (English full sentence), 3 (English abbreviation)
	
	// Beginner help (shown in the chat window)
	int     m_nInstantHelp; // 
	
	// Interface mode
	int		m_nInterface;	// 0: old version, 1: new version (rotate camera with right click..)
	BOOL	m_bRollEffect;	// Rolling effect while flying.
	
	BOOL	m_bSay;			// Whisper accept / reject
	BOOL	m_bTrade;		// Trade accept / reject
	BOOL	m_bParty;		// Party accept / reject
	BOOL	m_bShout;		// Shout display ON / OFF
	BOOL	m_bMessengerJoin; // Messenger notification display On / Off
	BOOL	m_bMessenger;	// Messenger accept / reject
	BOOL	m_bBattleBGM;	// Battle music ON / OFF
	BOOL	m_bGameGradeRendering;

	int		m_nSer;		// Previously connected server
	int		m_nMSer;	// Previously connected multi server
	
	BOOL    m_bSaveAccount;
	TCHAR   m_szAccount[ 64 ];
	BOOL    m_bNotice;
	BOOL    m_bTip;
	time_t  m_tNoticeTime;
	
	int		m_nGuide1;	
	int		m_nGuide2;	
	int		m_nGuide3;	

	int		m_nTutorialLv;	//sun: 12, Tutorial improvement
	BOOL	m_bViewMask;	//sun: 12, Options window improvement
#ifdef PAT_LOOTOPTION
	int		m_nLootType;
#endif
	BOOL    m_bIsShowReSkillMessage;

	TCHAR	m_IPAddress[32];

#ifdef __YENV
	BOOL	m_bExitChange;
	BOOL	m_bSpecBump;
#endif //__YENV

	BOOL	m_bDamageRender;

	BOOL	m_bVisibleBuffTimeRender;
	
	int		m_MouseSpeed;
	BOOL	m_bSFXRenderOff;	
	BOOL	m_bCameraLock;
	BOOL	m_bAutoAttack;
	int*	m_pGuide;
	
	//sun: Brightness, gamma, contrast adjustment Neuz
	int     m_nOverBright;
	float	m_fGamma;
	float   m_fContrast;
	
	int m_BuffStatusMode;	// sun 8th: buff window related change

	BOOL	m_bZoomLimit;	//sun: 11, Added zoom option  // Whether zoom is limited

	COption();
	~COption();
	
	void Init();
	int Load( LPCTSTR szFileName );
	int Save( LPCTSTR szFileName );
#ifdef _DEBUG
	int LoadToolTip( LPCTSTR szFileName );
#endif // _DEBUG
	
//sun: Added Wide and high resolution
	void CheckResolution();

	//gmpbigsun( 20120621 ): on startup, show the client after nprotect starts
	BOOL m_bFullScreenOldData;

	void	SetStartFullScreenMode( const bool bFull )	{	m_bStartFullScreen = bFull;	}
	bool	IsStartFullScreenMode() const				{	return m_bStartFullScreen;	}
};

extern COption		g_Option;

#endif
