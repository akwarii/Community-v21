#pragma once


class CFLWndTeleporter_General : public CFLWndTeleporterMng
{
public:
	CFLWndTeleporter_General(CTexture* pTexMap,DWORD dwItemObjID);
	~CFLWndTeleporter_General();

	virtual BOOL OnChildNotify	( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual	void OnInitialUpdate( );
	virtual void OnRButtonDown  ( UINT nFlags, CPoint point );
	virtual void OnLButtonDown  ( UINT nFlags, CPoint point );
	virtual	BOOL Process		( void );
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnMouseWndSurface( CPoint point );

	void SendPacket();
	FLPacketTeleportMapToPointReq GetPacket(){return m_kTeleporter;}
	void RenderTeleportationPosition( C2DRender* p2DRender, 
									  BYTE BySelMapLocationID, 
									  CPoint pointMouse,
									  CRect rectRevisedMapPosition,
									  float fRevisedMapSizeRatio);

private:
	
	void InitializeTeleportInformation();								//Teleport map info

private:
	CTexture*		m_pTexTeleport_General;
	FLPacketTeleportMapToPointReq m_kTeleporter;

	std::vector< TeleportationIconInfo* > m_vecTeleportationPositionRect;
	TeleportationIconInfo*				m_pTeleportIconInfo;	//Info needed for the tooltip when displayed

	DWORD			m_dwItemObjID;	
	CRect			m_rectIconPT;	// Icon coordinates
	BYTE			m_byItemType;	// Normal type or user-registered type 
	int				m_nTelID;		// Teleport index 	
};
