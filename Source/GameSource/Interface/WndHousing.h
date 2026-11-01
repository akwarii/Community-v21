
#pragma once

//sun: 13, Housing system
#include "Housing.h"

struct HOUSING_ITEM
{
	CString		m_strName;
	CString		m_strDesc;
	time_t		m_dwTime;
	BOOL		m_bDeploy;
	int			m_nType;
	int			m_nIndex;
	DWORD		dwItemId;		// Item ID

	int			m_nSlotIndex;		//Furniture vector index managed by the server
	D3DXVECTOR3 m_vPos;
	float		m_fAngle;
	int			m_nTeleIndex;

	HOUSING_ITEM() {Init();};
	~HOUSING_ITEM() {};

	void Init() {m_strName.Empty(); m_strDesc.Empty(); m_dwTime = m_bDeploy = m_nType = m_nIndex = dwItemId = 0;};
};


class CWndHousing : public CWndNeuz 
{
private:
	// Information given by the server
	std::vector<HOUSINGINFO>		m_vecItem;
	// Information used in the actual window
	std::vector<HOUSING_ITEM>	m_mapItem;
	// Sort type
	int						m_nSortType;
	BOOL					m_bIsGreater;
	int						m_nSelected;
public: 
	CWndHousing(); 
	virtual ~CWndHousing(); 
	
	virtual void SerializeRegInfo( CAr& ar, DWORD& dwVersion );
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );
	
	void RefreshItemList( );
	void Sort();
	
	
}; 



class CWndGHouseShowOneUnit : public CWndNeuz			
{
	// Outputs target info during install / reinstall ...
public:
	CWndGHouseShowOneUnit( );
	virtual ~CWndGHouseShowOneUnit( );

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 

	void SetItem( const HOUSING_ITEM& kItem )	{ m_kItem = kItem; }

protected:
	HOUSING_ITEM m_kItem;
};


static const int GH_MAX_VIEW_CAPACITY = 7;	//Maximum number allowed to be shown in the list

class CWndGuildHousing : public CWndNeuz
{
public:
	enum GH_SECTION		// Category ( only items with that attribute are shown in the list. )
	{
		GS_ALL, 
		GS_FURNITURE,
		GS_TELEPORTER,
	};
		
	CWndGuildHousing( );
	virtual ~CWndGuildHousing( );

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point );
	virtual	BOOL Process();

	void RefreshItemList( );
	void Sort();
	BOOL SetSelectedByObjID( OBJID objID );
	void SetSection( GH_SECTION eSection )		{ m_eSection = eSection; }
	BOOL IsSection( GH_SECTION eSection )		{ return ( eSection == m_eSection ); }
	BOOL InitBySection( GH_SECTION eSection );
	int  GetWndItemIndexByObjID( OBJID objID );

protected:
	void UpdateIRButton( );			//IR: Install/Recall
	void UpdateSortTextColor( int oldType, int newType );
	void SetEnableInstallBtns( BOOL bEnable );
	void CheckChannel( );	// Checks whether the channel allows install / removal etc. & outputs the result
	void FixScrollBar( const int nSelected );
	void AutoAddingComboItems( );

protected:
	std::vector<HOUSING_ITEM>	m_cWndItems;

	CWndButton	m_wndButton[ GH_MAX_VIEW_CAPACITY ];	

	int			m_nSortType;
	BOOL		m_bIsGreater;
	int			m_nSelectedSort;

	CTexture  m_texUp;
	CTexture  m_texDown;
	
	int			m_nSelected;
	
	GH_SECTION	m_eSection;
	BOOL		m_bDeploying;

	BOOL		m_bOnFocusEffect;

	CWndGHouseShowOneUnit* m_pGHShowOne;
	DWORD m_dwComboCurrIK3;
};


struct GHBidData	//Guild house bid data
{
	GHBidData( ) { Init(); }
	void Init() { _id = 0, _name.Empty(), _cGuildList.clear(), _nBidMinPenya = 0; }

	DWORD _id;
	CString _name;

	std::vector< DWORD > _cGuildList;	//List of guilds that bid
	int _nBidMinPenya;				//Minimum bid amount
};

typedef std::vector<GHBidData>				GHBidDataContainer;
typedef GHBidDataContainer::iterator	GHBidDataIter;

class CWndGuildHouseBid : public CWndNeuz			
{
	//Guild house bid
public:
	CWndGuildHouseBid( );
	virtual ~CWndGuildHouseBid( );

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 

	void SetEnableWindow_Apply( BOOL bEnable, BOOL bWait = FALSE );
	void ResetInputMoneyWindows( );				//Reset the input box to "0"
	void RequestCurrHouseInfo( );				//Request details of the house currently being viewed

	void RefreshWnd_HouseList( );	//Refresh main info and reset the other windows
	void RefreshWnd_HouseInfo( );	//Refresh info other than the main info
	void UpdateData_HouseList( DWORD houseID, const TCHAR* szName );
	void UpdateData_HouseInfo( DWORD houseID, const int nMinPenya, __int64 nTnederPenya, std::vector< DWORD >& guildIDs );

	GHBidData* FindData( DWORD houseID );

	void MakeMoneyStyle( CString& str );

protected:
	GHBidDataContainer _cBidDatas;
	__int64 m_n64TenderPenya;	//My guild's bid amount
	BOOL m_bMaster;

	BOOL m_bWaitResult;
	DWORD m_dwWaitTime;
};

class CWndGHNoticeEdit : public CWndNeuz
{
	//Edit the guild house signboard notice
public:
	CWndGHNoticeEdit();
	virtual ~CWndGHNoticeEdit();

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 

	void SetEditString( const int nMAX, const char* szComment );
	const char* GetEditString( );
};


//---------------------------------------------------------------------------------------------
// Medium-size window: guild house signboard notice
//---------------------------------------------------------------------------------------------
class CWndGuildHouseNotice : public CWndNeuz
{

public:

								CWndGuildHouseNotice();
	virtual						~CWndGuildHouseNotice();

	virtual BOOL 				Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 

	virtual BOOL 				OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void 				OnDraw( C2DRender* p2DRender ); 
	virtual	void 				OnInitialUpdate( void ); 

	void						SetData( const T_PACKET_GUILDHOUSE_INFO& kData );


protected:

	CWndGHNoticeEdit*			m_pEditComment;
	T_PACKET_GUILDHOUSE_INFO	m_kData;
};


