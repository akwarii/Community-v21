// Continent.cpp: implementation of the CContinent class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "Continent.h"
#include "defineText.h"
#include "defineMapComboBoxData.h"
#include "WndMapEx.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//sun: 12, Secret Room

CContinent::CContinent()
{
	Init();
}

CContinent::~CContinent()
{

}

CContinent* CContinent::GetInstance( void )
{
	static CContinent sContinent;
	return &sContinent;	
}

void CContinent::Init()
{
	m_MapCont.clear();
	std::vector<CPoint> vecMap;

	// Assume that the continent involved in taxes and the Secret Room exists only in Madrigal (main world) and will remain so.
	const char* szWorldName = "WdMadrigal";				
	CString strDir = MakePath( DIR_WORLD, szWorldName );
	CString strFullFileName = strDir + CString( "\\" ) + CString(szWorldName) + CString(".wld.cnt");

	CScript script;
	if( script.Load( strFullFileName ) == FALSE )
		return;

	int id = 0;
	BOOL bTown = FALSE;

	do{
		script.GetToken( );

		if( script.Token == _T( "Continent" ) )
		{
			script.GetToken();
			if( script.Token == _T( "BEGIN" ) )
			{
				vecMap.clear( );
			}
			else if( script.Token == _T( "END" ) )
			{
				if( !vecMap.empty() )
					vecMap.push_back( vecMap[ 0 ] );

				std::pair< std::map< BYTE, std::vector<CPoint> >::iterator, BOOL > rst;

				// gmpbigsun(100409): If bTown is TRUE, this area is a town; currently it is used for Client map info,
				// but it can be used on the Server as well and the cost is very small, so it was opened up.
				rst = ( bTown ? m_MapContTown.insert( make_pair( id, vecMap ) ) : m_MapCont.insert( make_pair( id, vecMap ) ) ) ;
	
				FLASSERT( rst.second );

				bTown = FALSE;		//reset town
			}
		}
		else
		if( script.Token == _T( "C_id" ) )
		{
			id = script.GetNumber( );
		}
		else
		if( script.Token == _T( "VERTEX" ) )
		{
			float x = script.GetFloat();
			float y = script.GetFloat();
			UNREFERENCED_PARAMETER( y );

			float z = script.GetFloat();
			vecMap.push_back( CPoint( (int)( x ), (int)( z ) ) );
		}	
		else
		if( script.Token == _T( "TOWN" ) )
		{
			bTown = script.GetNumber( );
		}
		else 
		if( script.Token == _T( "C_useRealData" ) )
		{
			BOOL bReal = script.GetNumber( );
			if( !bReal && !bTown )	//Not needed if the value is neither for an actual continent area nor a town.
			{
				//Used only as client-only visual change data. The client automatically loads only the relevant continent when loading a world.
				do{
					script.GetToken( );
				}while( script.Token != "END" );		//Skip one continent
			}
		} 

	}while( script.tok != FINISHED );
}

BOOL CContinent::Point_In_Poly( std::vector<CPoint> vecMap, CPoint test_point )
{
	int counter = 0;
	int i;
	double xinters;
	CPoint p1,p2;
	
	p1 = vecMap.at( 0 );
	for( i=1;i<=(int)( vecMap.size() );i++ )
	{
		p2 = vecMap.at( i % vecMap.size() );
		
		if (test_point.y > min_cont(p1.y,p2.y))
		{
			if (test_point.y <= max_cont(p1.y,p2.y))
			{
				if (test_point.x <= max_cont(p1.x,p2.x))
				{
					if (p1.y != p2.y)
					{
						xinters = (test_point.y-p1.y)*(p2.x-p1.x)/(p2.y-p1.y)+p1.x;
						
						if (p1.x == p2.x || test_point.x <= xinters)
							counter++;
					}
				}
			}
		}
		p1 = p2;
	}
	
	if (counter % 2 == 0)
		return FALSE;
	else
		return TRUE;
}

#ifndef __DBSERVER
BYTE CContinent::GetContinent( CMover* pMover )
{
	if( !CContinent::IsValidObj( pMover ) )
		return CONT_NODATA;

	switch( pMover->GetWorld()->m_dwWorldID )
	{
		case WI_WORLD_MADRIGAL:	return GetContinent( pMover->GetPos() );
		case WI_WORLD_ARENA:	return CONT_DARKON12;	// Arena is included in Dakon districts 1 and 2
		case WI_WORLD_GUILDWAR : return CONT_FLARIS;	// The guild battlefield is Flaris
	}

	return CONT_NODATA;
}

BYTE CContinent::GetArea( CMover* pMover )
{
	if( !CContinent::IsValidObj( pMover ) )
		return CONT_NODATA;


	return GetArea( GetContinent(pMover) );	
}

BOOL CContinent::IsValidObj( CMover* pMover )
{
	return ( ::IsValidObj( pMover ) && pMover->GetWorld() );
}

#endif // !__DBSERVER

BYTE CContinent::GetContinent( const D3DXVECTOR3& vPos )
{
	CPoint  cpoint;
	std::vector<CPoint>	vecPoint;

	cpoint.x    = (long)( vPos.x );
	cpoint.y    = (long)( vPos.z );

	for( std::map< BYTE, std::vector<CPoint> >::iterator iter = m_MapCont.begin(); iter != m_MapCont.end(); ++iter )
	{
		vecPoint  = iter->second;	
		if( Point_In_Poly( vecPoint, cpoint ) )
			return iter->first;
	}

	return CONT_NODATA;
}

BYTE CContinent::GetTown( const D3DXVECTOR3& vPos )
{
	CPoint  cpoint;
	std::vector<CPoint>	vecPoint;

	cpoint.x    = (long)( vPos.x );
	cpoint.y    = (long)( vPos.z );

	for( std::map< BYTE, std::vector<CPoint> >::iterator iter = m_MapContTown.begin(); iter != m_MapContTown.end(); ++iter )
	{
		vecPoint  = iter->second;	
		if( Point_In_Poly( vecPoint, cpoint ) )
			return iter->first;
	}

	return CONT_NODATA;
}

#ifdef __CLIENT
DWORD CContinent::GetMapComboID_byWorldID( const DWORD worldID, const D3DXVECTOR3& kPos )
{
	//This function provides the propmapcombobox ID needed when the Navigator decides whether to open the current area
	//That is, for worlds other than Madrigal, it converts that world's MCD_

	BYTE byArea = CWndMapEx::GetMapArea( kPos, FALSE, FALSE );

	//gmpbigsun( 20110318 ) : decided to make the area numbers of "ContinentDef.h" and "defineMapComboBoxData.h" match
	//So a separate link is not needed, but the code below was written in advance so it is just left as is.
	switch( byArea )
	{
		case DUNGEON_OMINOUS01 :		return MCD_OMINOUS01;
		case DUNGEON_OMINOUS02 :		return MCD_OMINOUS02;
		case DUNGEON_DREADFULCAVE :		return MCD_DREADFULCAVE;
		case DUNGEON_BEHEMOTH :			return MCD_BEHAMAH;
		case CASHAREA_ASRIA:			return MCD_ASRIA;
		case CASHAREA_CORALICELAND:		return MCD_CORALICELAND;
		case CASHAREA_RARTESIA:			return MCD_RARTESIA;

		case DUNGEON_RUSTIA_1:			return MCD_RUSTIA_1;
		case DUNGEON_RUSTIA_2:			return MCD_RUSTIA_2;
		case DUNGEON_MASDUNGEON:		return MCD_MASDUNGEON;

		default: break;
	}

	return byArea;
}
#endif //__CLIENT

BYTE CContinent::GetArea( BYTE nCont )
{
	if( nCont == CONT_NODATA )
		return CONT_NODATA;
	else if( nCont <= CONT_EAST )
		return CONT_EAST;
	else if( nCont >= CONT_WEST )
		return CONT_WEST;

	return CONT_NODATA;
}

CString CContinent::GetContinentName( BYTE nCont )
{
	CString strTemp;
	
	switch( nCont )
	{
		case CONT_FLARIS :
			strTemp = prj.GetText( TID_GAME_CONT_FLARIS );
			break;
		case CONT_SAINTMORNING :
			strTemp = prj.GetText( TID_GAME_CONT_SAINTMORNING );
			break;
		case CONT_DARKON12 :
			strTemp = prj.GetText( TID_GAME_CONT_DARKON12 );
			break;
		case CONT_DARKON3 :
			strTemp = prj.GetText( TID_GAME_CONT_DARKON3 );
			break;
		case CONT_RICIS :
			strTemp = prj.GetText( TID_GAME_CONT_RICIS );
			break;
		
		case CONT_EAST :
			strTemp = prj.GetText( TID_GAME_CONT_EAST );
			break;
		case CONT_WEST :
			strTemp = prj.GetText( TID_GAME_CONT_WEST );
			break;

		case CONT_ALL :
			strTemp = prj.GetText( TID_GAME_CONT_ALL );
			break;
	}

	return strTemp;
}

#ifdef __WORLDSERVER
D3DXVECTOR3 CContinent::GetRevivalPos( BYTE nContinent )
{
	D3DXVECTOR3 vPos;
	
	switch( nContinent )
	{
		case CONT_NODATA :			vPos = D3DXVECTOR3( 6968, 0, 3328 );	break;
		case CONT_FLARIS :			vPos = D3DXVECTOR3( 6968, 0, 3328 );	break;
		case CONT_SAINTMORNING :	vPos = D3DXVECTOR3( 8470, 0, 3635 );	break;
		case CONT_DARKON12 :		vPos = D3DXVECTOR3( 3808, 0, 4455 );	break;
		case CONT_DARKON3 :			vPos = D3DXVECTOR3( 3808, 0, 4455 );	break;
		case CONT_RICIS :			vPos = D3DXVECTOR3( 8470, 0, 3635 );	break;
		case CONT_EAST :			vPos = D3DXVECTOR3( 6959, 0, 3217 );	break;
		case CONT_WEST :			vPos = D3DXVECTOR3( 3824, 0, 4456 );	break;
		
		default :					vPos = D3DXVECTOR3( 6968, 0, 3328 );	break;
	}
	
	return vPos;
}
#endif // __WORLDSERVER


#ifdef __CLIENT
int	CContinent::GetMapNo( CMover* pMover )
{
	if( IsValidObj( pMover ) && pMover->GetWorld()->GetID() == WI_WORLD_MADRIGAL )
		return GetMapNo( pMover->GetPos() );
	return 100;
}

int	CContinent::GetMapNo( const D3DXVECTOR3& vPos )
{
	BYTE nCont = GetContinent( vPos );
	switch( nCont )
	{
		case CONT_FLARIS :			return 5;
		case CONT_SAINTMORNING :	return 4;
		case CONT_DARKON12 :		return 1;
		case CONT_DARKON3 :			return 2;
		case CONT_RICIS :			return 3;
		case CONT_HARMONIN :		return 6;
		case CONT_ESTIA :			return 7;
		default:					return 100;
	}
}
#endif // __CLIENT


int CContinent::GetContinentIndex( const char* continentName )
{
	if( strcmp( "Flaris", continentName ) == 0 )
	{
		return CONT_FLARIS;
	}else 
	if( strcmp( "Saint", continentName ) == 0 )
	{
		return CONT_SAINTMORNING;
	}else
	if( strcmp( "Ricis", continentName ) == 0 )
	{
		return CONT_RICIS;
	}else
	if( strcmp( "Darkon12", continentName ) == 0 )
	{
		return CONT_DARKON12;
	}
	else
	if( strcmp( "Darkon3", continentName ) == 0 )
	{
		return CONT_DARKON3;
	}
	else
	if( strcmp( "Harmonin", continentName ) == 0 )
	{
		return CONT_HARMONIN;
	}

	return CONT_NODATA;
}
