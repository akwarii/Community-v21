#ifndef __LINKMAP_H__20041210
#define __LINKMAP_H__20041210


#include "FLMapGrid.h"

class CObj;

//struct LINKMAP_INFO
//	CObj**		apObj[MAX_LINKLEVEL];

class CLinkMap
{
public:
	CLinkMap();

private:
	//LINKMAP_INFO	m_infos[MAX_LINKTYPE];	
	int			m_nLandWidth, m_nLandHeight;
#ifdef __LAYER_1015
private:
	BOOL	m_bInvalid;
#endif	// __LAYER_1015

	int			m_iMPU;		//MPU of the world

public:
	void		Init( int nLandWidth, int nLandHeight, int nView, int nMPU );





#ifdef __LAYER_1015
	void	Invalidate( BOOL bInvalid )	{ m_bInvalid = bInvalid; }
	BOOL	IsInvalid()		{	return m_bInvalid;	}
#endif	// __LAYER_1015

//private:

public:
	FLMapGrid				m_kMapGrid;
};
//
//inline int CLinkMap::GetMaxLinkLevel( DWORD dwLinkType )
//	//FLASSERT( 0 < m_infos[dwLinkType].nMaxLevel );
//
//inline int	CLinkMap::GetLinkWidth( DWORD dwLinkType, int dwLinkLevel ) 
//
//inline CObj** CLinkMap::GetObj( DWORD dwLinkType, DWORD dwLinkLevel ) 

#endif  //__LINKMAP_H__20041210 