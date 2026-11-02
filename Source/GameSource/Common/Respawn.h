#ifndef __RESPAWNER_H__
#define __RESPAWNER_H__

#define RESPAWNTYPE_REGION   0
#define RESPAWNTYPE_SCRIPT   1
#define RESPAWNTYPE_BACKEND  2

#include "CommonCtrl.h"

#ifdef __RES0807
#define	MAX_RESPOINT_PER_REGION		100
class CWorld;
#endif	// __RES0807
class CRespawnInfo
{
public:
	DWORD			m_dwType;
	DWORD			m_dwIndex;
	volatile long	m_cb;
	volatile long	m_nActiveAttackNum;
	CRect			m_rect;
	D3DXVECTOR3		m_vPos; // Only meaningful for flying 
	u_short			m_uTime;
	short			m_cbTime;

	u_short			m_cbRespawn;
	BOOL			m_bHalf;
	BOOL			m_bRemove;
	int m_nItemMin; // Item min count  
	int m_nItemMax; // Item max count  
	int m_nDayMin;
	int m_nDayMax;
	int m_nHourMin;
	int m_nHourMax;
	float	m_fY; // Y coordinate to spawn at
	CCtrlElem m_CtrlElem;

#ifdef __S1108_BACK_END_SYSTEM
	long m_nMaxcb;
	long m_nMaxAttackNum;
	int	 m_nGMIndex;
#endif // __S1108_BACK_END_SYSTEM

	DWORD	m_dwAiState;
	float	m_fAngle;	
	DWORD	m_dwPatrolIndex;
	BYTE    m_bPatrolCycle: 1;			// Full loop? Or end->start->end direction
#ifdef __RES0807
	POINT	m_aResPoint[MAX_RESPOINT_PER_REGION];
#endif	// __RES0807

	DWORD m_dwAI;	//added by gmpbigsun( 20101012 ) : per-area AI
	
public:
//	Constructions
	CRespawnInfo();
	CRespawnInfo( const CRespawnInfo & ri );
	virtual	~CRespawnInfo();
//	Operations
	CRespawnInfo&	operator=( const CRespawnInfo & ri );
	void			Clear( void )	{	m_cb	= 0;	}
	u_long			Get( void )		{	return m_cb;	}
	void			Increment( BOOL bActiveAttack );	
	void			GetPos( D3DXVECTOR3 & v, BOOL bRespawn=TRUE );
#ifdef __RES0807
	BOOL	GenResPoint( CWorld* pWorld );
#endif	// __RES0807
};

typedef std::vector<CRespawnInfo>	VRI;
class CRespawner
{
public:
	VRI	m_vRespawnInfo[3];
	//	Constructions
	CRespawner();
#ifdef __LAYER_1021
	CRespawner( const CRespawner & respawner );
#endif	// __LAYER_1021
	virtual	~CRespawner();

	//	Operations
private:
	BOOL	DoRemove( int nRespawnNo, int nType ); // Perform actual Remove 
public:
	int		Add( CRespawnInfo & ri, int nType = RESPAWNTYPE_REGION );
	CRespawnInfo*	GetRespawnInfo( int nRespawnNo, int nType );
	BOOL	Remove( int nRespawnNo, int nType );
#ifdef __LAYER_1021
	u_long	Spawn( CWorld* pWorld, int nLayer );
#else	// __LAYER_1021
	u_long	Spawn( CWorld* pWorld );
#endif	// __LAYER_1021
	void	Increment( int nRespawnNo, int nType, BOOL bActiveAttack );
};
////////////////////////////////////////////////////////////////////////////////

#ifdef __LAYER_1021
typedef	std::map<int, CRespawner*>	MRP;
class CLayerdRespawner
{
public:
	CLayerdRespawner();
	virtual	~CLayerdRespawner();
	int		Add( CRespawnInfo & ri, int nType = RESPAWNTYPE_REGION );
	BOOL	Remove( int nRespawn, int nType );
	CRespawnInfo*	GetRespawnInfo( int nRespawn, int nType, int nLayer );
	u_long Spawn( CWorld* pWorld );
	void	Increment( int nRespawn, int nType, BOOL bActiveAttack, int nLayer );
	void	Expand( int nLayer );
	void	Release( int nLayer );
	CRespawner*	Proto( void )	{	return &m_proto;	}
private:
	void	Clear();
private:
	CRespawner	m_proto;
	MRP	m_mapRespawners;
};
#endif	// __LAYER_1021

#endif	// __RESPAWNER_H__