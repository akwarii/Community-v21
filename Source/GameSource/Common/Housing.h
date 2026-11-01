#pragma once

//sun: 13, Housing system

#include "Object3D.h"

/////////////////////////////////////////////////////////////////////
//// CHousing ///////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
struct HOUSINGINFO
{
	DWORD		dwItemId;		// Item ID
	time_t		tKeepTime;		// Period (duration)
	BOOL		bSetup;			// Whether installed
	D3DXVECTOR3	vPos;			// Install position
	float		fAngle;			// Install angle
#ifdef __WORLDSERVER
	OBJID		objId;			// Control ID of the installed furniture (needed for removal)
#endif // __WORLDSERVER
	HOUSINGINFO() : dwItemId(NULL_ID), tKeepTime(0), vPos(0.0f,0.0f,0.0f), bSetup(FALSE), fAngle(0.0f)
#ifdef __WORLDSERVER
	, objId( NULL_ID )
#endif // __WORLDSERVER
	{} // Initialize
#ifdef __DBSERVER
	HOUSINGINFO( DWORD dwII ) : dwItemId(dwII), tKeepTime(0), vPos(0.0f,0.0f,0.0f), bSetup(FALSE), fAngle(0.0f)
	{
		PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( dwItemId );   
		if( pItemProp )
		{
			CTime time	= CTime::GetCurrentTime() + CTimeSpan( 0, 0, pItemProp->dwAbilityMin, 0 );
			tKeepTime	= (time_t)( time.GetTime() );
		}
	}
#endif // __DBSERVER
	void Serialize( CAr & ar )
	{
		if( ar.IsStoring() )
			ar << dwItemId << static_cast<time_t>(tKeepTime - time_null()) << bSetup << vPos << fAngle;
		else
		{
			ar >> dwItemId >> tKeepTime;
			tKeepTime += time_null();
			ar >> bSetup >> vPos >> fAngle;
		}
	}
};

class CHousing
{
public:
	CHousing( DWORD dwPlayerId );
	~CHousing(void);

#ifdef __CLIENT
	std::vector<DWORD>	m_vecVisitable;
	static CHousing* GetInstance();
	void	GetHousingList( std::vector<HOUSINGINFO> & vHousingList );	// Copy the furniture list info and pass it on.
	void	GetVisitAllow( std::vector<DWORD> & vVisitAllow );		// Pass the list of allowed visitors
#endif // __CLIENT
		
	void Serialize( CAr & ar );
	void SetFurnitureList( HOUSINGINFO& housingInfo, BOOL bAdd );
	void SetupFurniture( HOUSINGINFO housingInfo );
	void SetVisitAllow( DWORD dwTargetId, BOOL bAllow );

#ifdef __WORLDSERVER
	BOOL IsListUpAble( FLWSUser* pUser, DWORD dwItemId );	// Can a furniture list entry be added?
	BOOL IsSetupAble( FLWSUser* pUser, HOUSINGINFO housingInfo );		// Can furniture be installed?
	BOOL IsAllowVisit( DWORD dwPlayerId );	// Is this a visitor I allowed?
	BOOL AddFurnitureControl( int nIndex );		// Create the furniture control.
	void RemoveFurnitureControl( int nIndex );	// Remove the furniture control.
	void AddAllFurnitureControl();				// Create all installed furniture controls.
	void SetBuff( DWORD dwItemId, BOOL bSet );	// Set buffs when installing or removing furniture..
	std::vector<DWORD> GetAllPaperingInfo();			// Wallpaper and flooring info..
	
	void Setting( BOOL bSetting ) { m_bSetting = bSetting; }
	BOOL m_bSetting;			// Is something being set right now? (due to timing issues with TransServer..)
#endif // __WORLDSERVER

#ifdef __DBSERVER
	void ProcessExpiredFurniture( time_t time, BOOL bGMRevmoe = FALSE );
#endif // __DBSERVER

private:
	BOOL	RemoveFurnitureList( DWORD dwItemId );
	int		GetIndexFromList( DWORD dwItemId );

	DWORD	m_dwMasterId;
	std::vector<HOUSINGINFO> m_vecHousingInfo;		// Furniture list
	std::vector<DWORD>		m_vecIdVisitAllow;		// List of visitors I allowed
};

#ifndef __CLIENT	// __WORLDSERVER, __DBSERVER
/////////////////////////////////////////////////////////////////////
//// CHousingMng ////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
typedef std::map<DWORD, CHousing*> MAP_HP;
typedef std::map< DWORD, std::vector<DWORD> > MAP_VSTABLE;
class CHousingMng
{
public:
	CHousingMng(void);
	~CHousingMng(void);
	void	Clear();
	static CHousingMng* GetInstance();
#ifdef __WORLDSERVER
	void ReqLoadHousingInfo( DWORD dwPlayerId );
	BOOL ReqSetFurnitureList( FLWSUser* pUser, DWORD dwItemId );	// Request Trans to add to the furniture list
	BOOL ReqSetupFurniture( FLWSUser* pUser, HOUSINGINFO housingInfo );	// Request Trans to install and remove furniture
	BOOL ReqSetAllowVisit( FLWSUser* pUser, DWORD dwPlayerId, BOOL bAllow ); // Request Trans to add to the allow list
	void ReqGMFunrnitureListAll( FLWSUser* pUser );	// GM: delete the entire furniture list..

	void CreateRoomLayer( DWORD dwPlayerId );	// On connect, create the room layer and create installed furniture controls.
	BOOL DestroyHousing( DWORD dwPlayerId );	// Remove housing info on logout

private:
	MAP_VSTABLE	m_mapVisitable;		// Visit allow list
public:
	void SetAddVisitable( DWORD dwPlayerId, DWORD dwTargetId );		// Add to visit allow list
	void SetRemoveVisitable( DWORD dwPlayerId, DWORD dwTargetId );	// Remove from visit allow list
	void OnReqVisitableList( FLWSUser* pUser );	// The client requested the visit allow list.
	void SetVisitRoom( FLWSUser* pUser, DWORD dwPlayerId ); // Visit...
	void GoOut( FLWSUser* pUser );		// Leave the room.
#endif // __WORLDSERVER
	
	CHousing*	CreateHousing( DWORD dwPlayerId );	// Create housing info on connect (Trans does so on first connect)
	CHousing*	GetHousing( DWORD dwPlayerId );	// Get the housing info of that ID
	
	void		SetFurnitureList( DWORD dwPlayerId, HOUSINGINFO& housingInfo, BOOL bAdd );	// Add and remove furniture list entries
	void		SetupFurniture( DWORD dwPlayerId, HOUSINGINFO housingInfo );	// Install and remove furniture
	void		SetVisitAllow( DWORD dwPlayerId, DWORD dwTargetId, BOOL bAllow );	// Add to allow list

#ifdef __DBSERVER
	void		ProcessRemoveExpiredFurniture();	// Check expiry time
#endif // __DBSERVER

private:
	MAP_HP		m_mapHousing;
};

#endif // n__CLIENT

#ifdef __CLIENT

#define RED_MODE		1
#define NORMAL_MODE		2

class CDeployManager
{

private:
	HOUSINGINFO			m_ItemInfo;

	LPDIRECT3DTEXTURE9	m_pOriginWall;				// Wall default texture
	LPDIRECT3DTEXTURE9	m_pOriginTile;				// Floor default texture
	std::vector<LPDIRECT3DTEXTURE9>	m_vecOriginal;		// Target object texture set
	LPDIRECT3DTEXTURE9	m_pRed;
	BOOL				m_bIsColl;
	BOOL				m_bIsMyRoom;				// Is the room being visited my room?
	int					m_nBlendFactor;
	int					m_nNumTex;
	
public:
	CObj*				m_pTargetObj;
	CObj*				m_pWallObj;
	float				m_fAngle;

	CDeployManager(void);
	~CDeployManager(void);

	static	CDeployManager* GetInstance();
	BOOL	LoadToDeploy(int nItemId, HOUSINGINFO housingInfo);
	BOOL	ChangeObjMode(int nType);
	HOUSINGINFO*	EndDeploy();
	BOOL	IsReady();
	BOOL	IsCollide();
	void	Init();
	void	Process();
	BOOL	CheckCollision();
	BOOL	ChangeWallTex(TCHAR* pTexName = NULL);
	BOOL	ChangeTileTex(TCHAR* pTexName = NULL);
	BOOL	IsMyRoom();
	BOOL	SetMyRoom(BOOL bFlag);
};

#endif // __CLIENT


#ifdef __CLIENT

struct HOUSING_ITEM;

class CGuildDeployManager 
{
	// Guild house furniture editor
public:
	CGuildDeployManager( );
	virtual ~CGuildDeployManager( );

	static CGuildDeployManager* GetInstance( );

	BOOL	LoadToDeploy(int nItemId, const HOUSING_ITEM& housingInfo);
	BOOL	ChangeObjMode(int nType);
	HOUSING_ITEM*	EndDeploy();

	BOOL	IsReady();
	void	Init();
	void	Process();
	BOOL	CheckCollision();
	BOOL	ChangeWallTex(TCHAR* pTexName = NULL); 
	BOOL	ChangeTileTex(TCHAR* pTexName = NULL);
	BOOL	IsManagementPower( )						{ return m_bIsManagement; }	// Do I have furniture control permission?
	void	SetManagementPower( BOOL bMng )				{ m_bIsManagement = bMng; }
	BOOL	IsCollide()									{ return m_bIsColl; }

	BOOL	MsgProc( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam );

	std::string GetNameHouseObj( );
	std::string GetNameHouseWallTex( );
	std::string GetNameHouseTileTex( );
	
protected:
	HOUSING_ITEM* m_pItem;

	LPDIRECT3DTEXTURE9	m_pOriginWall;				// Wall default texture
	LPDIRECT3DTEXTURE9	m_pOriginTile;				// Floor default texture
	std::vector<LPDIRECT3DTEXTURE9>	m_vecOriginal;		// Target object texture set
	LPDIRECT3DTEXTURE9	m_pRed;
	BOOL				m_bIsColl;
	BOOL				m_bIsManagement;				// Do I have furniture setting permission?
	int					m_nBlendFactor;
	int					m_nNumTex;

	CObj*				m_pTargetObj;
	CObj*				m_pWallObj;
	float				m_fAngle;

	CModelObject*		m_pClonedModel;

};

inline CGuildDeployManager* GuildDeploy( ) { return CGuildDeployManager::GetInstance( ); }

#endif //__CLIENT
