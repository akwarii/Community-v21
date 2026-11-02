#include "StdAfx.h"
//      
// #define absC(x) (((x)<0) ? -(x):(x))
// #define signC(x) ((x)>0 ? 1: ((x)==0?0:(-1)))
// #define maxC(x,y) (((x)>(y))?(x):(y))
// #define SUM_RAIN(nCloud) ((15 + ((nCloud - 70) / 2)) * 10)
// 
// 
// CSnow::CSnow(CWeather* pWeather,CObj* pObj) //: CObj(0,OI_SFX,SI_SNOW,0)
// CSnow::~CSnow()
// void CSnow::Process()
// 	//vPos.x = vPos2.x;
// 	//vPos.z = vPos2.z;
// //		CCtrl* pRain;
// 		/*
// 		*/
// 		// If the number of raindrops is greater than the total number of raindrops, destroy it.
// #ifndef __WORLDSERVER
// #else
// #endif
// //			if(m_pWeather->m_nCloud >= 70)
// //				m_nFallSpeed = ((m_pWeather->m_nCloud - 50) / 2)+(rand() % 5);
// //			m_nDirSpeed = m_pWeather->m_nWindSpeed / 10;
// 			//if(m_pWeather->m_nWind < 4)
// //				m_nDirSpeed *= -1;
// 	//if(vPos.x >= MAP_SIZE * 3)	ptz.x = MAP_SIZE * 3 - 1;
// 
// 	/*
// 
// 			// Show the snow melting only if the landing spot is not water.
// 		// If the number of raindrops is greater than the total number of raindrops, destroy it.
// 
// 	*/
// //Obj::Process( fElapsedTime );
// void CSnow::Render( LPDIRECT3DDEVICE9 pd3dDevice )
// 
// 
// 			//m_matWorld = m_matTrans;
// 
// 
// 
// 
// ///////////////////////////////////////////////////////////////////
// 
// 
// CRain::CRain(CWeather* pWeather,CObj* pObj) //: CCtrl(0,OI_SFX,SI_RAIN,0)
// //	SetZ(0);
// CRain::~CRain()
// 
// void CRain::Process()
// 	//vPos.x = vPos2.x;
// 	//vPos.z = vPos2.z;
// //		CCtrl* pRain;
// 		/*
// 		*/
// 		// If the number of raindrops is greater than the total number of raindrops, destroy it.
// #ifndef __WORLDSERVER
// #else
// #endif
// //			if(m_pWeather->m_nCloud >= 70)
// //				m_nFallSpeed = ((m_pWeather->m_nCloud - 50) / 2)+(rand() % 5);
// //			m_nDirSpeed = m_pWeather->m_nWindSpeed / 10;
// 			//if(m_pWeather->m_nWind < 4)
// //				m_nDirSpeed *= -1;
// 	//if(vPos.x >= MAP_SIZE * 3)	ptz.x = MAP_SIZE * 3 - 1;
// void CRain::Render( LPDIRECT3DDEVICE9 pd3dDevice )
// 
// 
// 
// 
// 
// 
// ///////////////////////////////////////////////////////////////////
// 
// CFireRain::CFireRain(CObj *pObj)// : CCtrl(0,OI_SFX,SI_FIRERAIN_SMALL,0)
// 	//SetZ(0);
// 
// CFireRain::~CFireRain()
// 
// void CFireRain::Process()
// 	/*
// 
// 	*/
// void CFireRain::Render( LPDIRECT3DDEVICE9 pd3dDevice )
// 	/*
// 	*/
// ///////////////////////////////////////////////////////////////////
// 
// CWeather::CWeather(CDate* pDate)
// //	m_bFireRain       = FALSE;
// CWeather::CWeather()
// //	m_pDate = &prj.m_date;
// //	m_bFireRain       = FALSE;
// CWeather::~CWeather()
// void CWeather::ControlWeather()//
// 	// Set the season, base temperature, and base humidity.
// 
// //	if(m_nWeatherCnt > (PROCESSTIMER * 2))
// 
// 		// Adjust temperature and humidity according to time.
// 		/*
// 		// Increase/decrease clouds; clouds increase only when there is wind and humidity is high.
// 		*/
// 		// Start or stop the wind, or change the wind direction.
// 		/*
// 		*/
// 			// Generate clouds.
// 		// Adjust humidity and temperature by the amount of clouds and whether it rains or snows.
// 
// //		PlayEffect( SND_THUNDER );
// 
// 
// void CWeather::Process( CWorld* pWorld )
// 	//if(m_nCloud >= 70)
// 		
// 		// snow
// void CWeather::Render( LPDIRECT3DDEVICE9 pd3dDevice )
// //	if(m_nThunderLight)
// 	//	pMemDC->PaintAlphaRect(pMemDC->m_clipRect,MKRGB15(31,31,31),m_nThunderLight);
// BOOL CWeather::IsThunder()
