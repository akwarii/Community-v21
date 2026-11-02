#include "StdAfx.h"
#include "LinkMap.h"
#include <World.h>
#include "User.h"


// Landscape length = 512 meters
// 512 meters * 30 landscapes = 15360 meters ( one landscape = 512 meters )
// Map: 15360 meters * 15360 meters

// For collision detection, FOR_LINKMAP loops 2 * 2 even if the range is given as 0.
// I want to use the octree for terrain collision detection and the existing link map for other objects. ( after fixing it so it does not loop 2*2)

static float g_table[MAX_LINKLEVEL] = { 32.0f, 64.0f, 128.0f, 256.0f, 512.0f, 512.0f, 512.0f };    
static float fDynamicGrid[MAX_LINKLEVEL] = { 512.0f, 512.0f, 512.0f, 512.0f, 512.0f, 512.0f, 512.0f };	// Table to force insertion at level 0
static float fStaticGrid[MAX_LINKLEVEL]  = { 4.0f, 8.0f, 16.0f, 32.0f, 64.0f, 128.0f, 256.0f };


CLinkMap::CLinkMap()
:
m_nLandWidth( 0 ), m_nLandHeight( 0 )
#ifdef __LAYER_1015
,m_bInvalid( FALSE )
#endif	// __LAYER_1015
, m_iMPU( 0 )
{
}

void CLinkMap::Init( int nLandWidth, int nLandHeight, int nView, int nMPU )
{
	if( nLandWidth <= 0 || nLandHeight <= 0 || nMPU <= 0)
	{
		FLERROR_LOG( PROGRAM_NAME, _T("[ INVALID SIZE : Width(%d) Height(%d) MPU(%d)  ]"), nLandWidth, nLandHeight, nMPU );
		return;
	}


	m_nLandWidth = nLandWidth;
	m_nLandHeight = nLandHeight;

	////gmpbigsun:  now static grid is min 1 to max 4
	m_iMPU = nMPU;


	//




	//
	//	// m_arrVisibilityRangeNum[i] = { 2, 1, 0, 0, 0, 0 };

	const size_t uWidthMeter	= m_nLandWidth * m_iMPU * MAP_SIZE;
	const size_t uHeightMeter	= m_nLandHeight * m_iMPU * MAP_SIZE;
	const int nWidthTileCount	= uWidthMeter / DEFAULT_TILE_SIZE + ( ( uWidthMeter % DEFAULT_TILE_SIZE ) != 0 ? 1 : 0 );
	const int nHeightTileCount	= uHeightMeter / DEFAULT_TILE_SIZE + ( ( uHeightMeter % DEFAULT_TILE_SIZE ) != 0 ? 1 : 0 );

	const size_t uViewRangeCount		= DEFAULT_VIEW_RANGE_COUNT * nView + ( ( DEFAULT_VIEW_RANGE_COUNT * nView % 2 ) == 0 ? 1 : 0 );
	m_kMapGrid.Create( nWidthTileCount, nHeightTileCount, DEFAULT_TILE_SIZE, uViewRangeCount );
}

//void CLinkMap::Release()
//

// Returns a pointer to the obj pointer located at vPos, dwLinkType, nLinkLevel
//CObj** CLinkMap::GetObjPtr( const D3DXVECTOR3 & vPos, DWORD dwLinkType, int nLinkLevel )
//	
//
//BOOL CLinkMap::InsertObjLink( CObj* pObj )
//	
//
//
//
//BOOL CLinkMap::RemoveObjLink2( CObj* pObj )
//
//
//			
//
//BOOL CLinkMap::RemoveObjLink( CObj* pObj )
//
//
//
//
//	FLERROR_LOG( PROGRAM_NAME, _T( "ROL//POS OVERFLOW//%d, %d, %f, %f, %f, %f, %f, %f" ), 
//
//CObj* CLinkMap::GetObjInLinkMap( const D3DXVECTOR3 & vPos, DWORD dwLinkType, int nLinkLevel )
//
//BOOL CLinkMap::SetObjInLinkMap( const D3DXVECTOR3 & vPos, DWORD dwLinkType, int nLinkLevel, CObj* pObj )

//void CLinkMap::AddItToView( CCtrl* pCtrl )
//
//
//	CObj** apObj;
////	CObj* pObj;
//
//	FLWSUser *pUser, *pUsertmp;
//	CCtrl* pCtrltmp;
//	
//	// is player
//
//
////			player link
//						//	pUsertmp->AddAddObj( (CCtrl*)pUser );
//						//	pUser->AddAddObj( (CCtrl*)pUsertmp );
//
////			dynamic link
//							//pUser->AddAddObj( pCtrltmp );
//
////			airship link
//							//pUser->AddAddObj( pCtrltmp );
//	else	// is not player
////		for( i = 0; i < MAX_LINKLEVEL; i++ )
////		{
//		
//
//
//
//							//pUsertmp->AddAddObj( pCtrl );
////		}
//
//void CLinkMap::ModifyView( CCtrl* pCtrl )
//	
//
//	CObj** apObj;
////	CObj* pObj;
//	FLWSUser *pUser, *pUsertmp;
//	CCtrl* pCtrltmp;
//
//
//	// is player
//		
////			player link
//
//
//
//	
//			
//								//pUser->AddAddObj( (CCtrl*)pUsertmp );
//								//pUsertmp->AddAddObj( (CCtrl*)pUser );
//					else	// old pos
//
//							//	pUser->AddRemoveObj( pUsertmp->GetId() );
//							//	pUsertmp->AddRemoveObj( pUser->GetId() );
//
////			dynamic link
//			
//								//pUser->AddAddObj( pCtrltmp );
//					else	// old pos
//
//							//	pUser->AddRemoveObj( pCtrltmp->GetId() );
////			airship link
//			
//								//pUser->AddAddObj( pCtrltmp );
//					else	// old pos
//
//							//	pUser->AddRemoveObj( pCtrltmp->GetId() );
//	// is not player
//
//
//	
//
//								//pUsertmp->AddAddObj( pCtrl );
//					else	// old pos
//
//							//	pUsertmp->AddRemoveObj( pCtrl->GetId() );
//
//int CLinkMap::IsOverlapped( int c, int p, int r, int w )
//{	/*	c	- old center,	p	- index,	r	- range,	w	- width		*/
//	
//	// find row
//
//
//
//void CLinkMap::SetMaxLinkLevel( DWORD dwLinkType, int nLevel )
//
//// Calculate the link level.
//DWORD CLinkMap::CalcLinkLevel( CObj* pObj, float fObjWidth )
//
//
//
//		//FLASSERT( 0 );
//	
//
//
//
