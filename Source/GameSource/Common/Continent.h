// Continent.h: interface for the CContinent class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CONTINENT_H__90911CD3_CA89_45BF_8632_B274DDDFE707__INCLUDED_)
#define AFX_CONTINENT_H__90911CD3_CA89_45BF_8632_B274DDDFE707__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define min_cont(x,y) (x < y ? x : y)
#define max_cont(x,y) (x > y ? x : y)
/*
#define CONT_NODATA			(BYTE)0x00
#define CONT_FLARIS			(BYTE)0x01
#define CONT_SAINTMORNING	(BYTE)0x02
#define CONT_RICIS			(BYTE)0x04
#define CONT_DARKON12		(BYTE)0x10
#define CONT_DARKON3		(BYTE)0x20

#define CONT_EAST			(BYTE)0x0f
#define CONT_WEST			(BYTE)0xf0

#define CONT_ALL			(BYTE)0xff
*/

#include "ContinentDef.h"

//sun: 12, Secret Room

class CContinent  
{
public:
	CContinent();
	virtual ~CContinent();

	static CContinent*	GetInstance( void );
#ifndef __DBSERVER	
	BYTE GetContinent( CMover* pMover );	// Continent where the current character is located
	BYTE GetArea( CMover* pMover );			// Region of the continent where the current character is located (east, west...)
	static BOOL	IsValidObj( CMover* pMover );
#endif // !__DBSERVER
	CString GetContinentName( BYTE nCont ); 
#ifdef __WORLDSERVER
	D3DXVECTOR3 GetRevivalPos( BYTE nContinent );
#endif // __WORLDSERVER

#ifdef __CLIENT
	int	GetMapNo( CMover* pMover );
	int	GetMapNo( const D3DXVECTOR3& vPos );		//gmpbigsun : const 
#endif // __CLIENT

	int GetContinentIndex( const char* continentName );

#ifdef __IMPROVE_MAP_SYSTEM
public:
	BYTE GetContinent( const D3DXVECTOR3& vPos );

private:
#else // __IMPROVE_MAP_SYSTEM
private:
	BYTE GetContinent( const D3DXVECTOR3& vPos );
#endif // __IMPROVE_MAP_SYSTEM
	BYTE GetArea( BYTE nCont );

private:
	void Init();
	BOOL Point_In_Poly( std::vector<CPoint> vecMap, CPoint test_point );
	std::map< BYTE, std::vector<CPoint> > m_MapCont;
	std::map< BYTE, std::vector<CPoint> > m_MapContTown;
public:
	BYTE GetTown( const D3DXVECTOR3& vPos );		//get town id from world pos!

#ifdef __CLIENT
	DWORD GetMapComboID_byWorldID( const DWORD worldID, const D3DXVECTOR3& kPos );	//World ID link function based on propMapcomboBox~.inc
#endif
};

#endif // !defined(AFX_CONTINENT_H__90911CD3_CA89_45BF_8632_B274DDDFE707__INCLUDED_)
