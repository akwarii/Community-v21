#pragma  once

class CFLWndChangeName;

class CFLWndTeleporter_Use : public CFLWndTeleporterMng
{
public:
	CFLWndTeleporter_Use(CTexture* pTexMap, DWORD dwItemObjID, std::vector< T_TELEPORTMAP_POINT > vecUserPoint);
	~CFLWndTeleporter_Use();

	virtual BOOL OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw			( C2DRender* p2DRender,BYTE BySelMapLocationID,CPoint pointMouse  ); 
	virtual	void PaintFrame		( C2DRender* p2DRender );
	virtual	void OnInitialUpdate( );
	virtual BOOL OnDropIcon		( LPSHORTCUT pShortcut, CPoint point );
	virtual void OnRButtonDown  ( UINT nFlags, CPoint point );
	virtual void OnLButtonDown  ( UINT nFlags, CPoint point );
	virtual	BOOL Process		( void );
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnMouseWndSurface( CPoint point );

	void SetAddUserPoint(T_TELEPORTMAP_POINT tUsePoint);
	void SetDelUserPoint(T_TELEPORTMAP_POINT tUsePoint);
	void SetDelAllUserPoint();
	void SetChangeUserPointName(T_TELEPORTMAP_POINT tUsePoint);
	void OpenChangeName();
	T_TELEPORTMAP_POINT GetetAddUserPoint();
	void SendPacket_AddPoint();
	void RenderAddUserPoint( C2DRender* p2DRender, 
  							BYTE BySelMapLocationID,
							CPoint pointMouse,
							CRect rectRevisedMapPosition,
							float fRevisedMapSizeRatio );

	void Req_ChangePointName(CString strChangeName);

private:
	void InitializeAddPointInformation();
	void SendPacket();// Request teleport move 
	void Req_DelPoint();
	void Req_DelAllPoint();

private:
	DWORD					m_dwItemObjID;
	CTexture*				m_pTexTeleport_User;
	CWndMenu				m_menuUsePosition;				//Popup menu 
	int						m_nTelID;						// Teleport index 	
	int						m_nChangeId;
	CRect					m_rectIconPT;					// Icon coordinates
	T_TELEPORTMAP_POINT		m_tUserPoint;
	BOOL					m_bIsChangeName;
	CString					m_strChangeName;
	FLPacketTeleportMapToPointReq		m_kTeleporter;		//Teleport request 
	FLPacketTeleportMapAddMyPointReq	m_kAddMyPoint;		//User position registration request
	FLPacketTeleportMapDelPointReq		m_kDelPoint;		//Delete request
	FLPacketTeleportMapDelAllPointReq	m_kDelAllPoint;		//Delete all request
	FLPacketTeleportMapChgPointNameReq	m_kChangePointName;	//Rename request

	TeleportationIconInfo*				m_pTeleportIconInfo;	//Info needed for the tooltip when displayed

	std::vector< TeleportationIconInfo* >	m_vecTeleportationPositionRect_User;
	std::vector< T_TELEPORTMAP_POINT >		m_vecUserPoints;
	CFLWndChangeName*						m_pWndChangeName;
};

class CFLWndChangeName : public CWndNeuz
{
public:
    CFLWndChangeName();
	~CFLWndChangeName();

	virtual	void OnInitialUpdate( );
	virtual BOOL Initialize		( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult ); 
	CString		GetChageName(){return m_strChangeName;}

private:
	CString		m_strChangeName;
	CWndEdit* m_pWndEditChangeName;
	
};