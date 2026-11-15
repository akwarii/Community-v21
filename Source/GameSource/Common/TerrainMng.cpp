#include "StdAfx.h"
#include "FLTable.h"



CTerrainMng::CTerrainMng()
{
	ZeroMemory( m_aTerrain, sizeof( m_aTerrain ) );//* MAX_TERRAIN );
	m_nWaterFrame = 0;
	m_pd3dDevice = NULL;
	m_nSize = 0;
	for(int i=0; i<MAX_WATER; i++)
		m_fWaterFrame[i] = 0.0f;
}

CTerrainMng::~CTerrainMng()
{
	for ( int i = 0 ; i < m_nWaterFrame ; i++ )
	{
		SAFE_DELETE_ARRAY( m_pWaterIndexList[i].pList );
	}
	SAFE_DELETE_ARRAY( m_pWaterIndexList );
}
HRESULT CTerrainMng::InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice )
{
	m_pd3dDevice = pd3dDevice;
	return S_OK;
}
HRESULT CTerrainMng::RestoreDeviceObjects()
{
	return S_OK;
}
HRESULT CTerrainMng::InvalidateDeviceObjects()
{
	return S_OK;
}
HRESULT CTerrainMng::DeleteDeviceObjects()
{
	for( int i = 0; i < MAX_TERRAIN; i++ )
	{
		if( m_aTerrain[ i ].m_pTexture )
			SAFE_RELEASE( m_aTerrain[ i ].m_pTexture );
	}
	return S_OK;
}
BOOL CTerrainMng::LoadTexture( DWORD dwId )
{
	if( (int)( dwId ) >= m_nSize )
		return FALSE;
	LPTERRAIN lpTerrain = GetTerrain( dwId );
	if( lpTerrain && lpTerrain->m_pTexture == NULL )
	{
		CString strPath;
		if( g_Option.m_nTextureQuality == 0 )
			strPath = MakePath( DIR_WORLDTEX, lpTerrain->m_szTextureFileName );
		else
		if( g_Option.m_nTextureQuality == 1 )
			strPath = MakePath( DIR_WORLDTEXMID, lpTerrain->m_szTextureFileName );
		else
			strPath = MakePath( DIR_WORLDTEXLOW, lpTerrain->m_szTextureFileName );
		D3DXIMAGE_INFO srcInfo;
		HRESULT hr = LoadTextureFromRes( m_pd3dDevice, strPath,
			D3DX_DEFAULT, D3DX_DEFAULT, 4, 0, D3DFMT_UNKNOWN,
			D3DPOOL_MANAGED, D3DX_FILTER_TRIANGLE|D3DX_FILTER_MIRROR,
			D3DX_FILTER_TRIANGLE|D3DX_FILTER_MIRROR, 0, &srcInfo, NULL, &lpTerrain->m_pTexture );

		if( FAILED( hr ) )
		{
			return FALSE;
		}
	}
	return TRUE;
}
BOOL CTerrainMng::LoadScript( LPCTSTR lpszFileName )
{
	// Model/Terrains.csv: one row per terrain; the rows of a water list (water column) are its animation frames, in order
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "group", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "id", FLColumn::INT, FLColumn::UNIQUE },
		{ "texture", FLColumn::STRING }, { "block", FLColumn::INT }, { "sound", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "water", FLColumn::STRING, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	m_nSize = 0;
	std::vector< std::string > vecWaterNames;
	std::vector< std::vector< int > > vecWaterLists;
	for( const FLRow& kRow : kTable )
	{
		const int nId = kRow.Int( "id" );
		if( nId < 0 || nId >= MAX_TERRAIN )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: id %d is out of 0..%d ]" ), lpszFileName, static_cast< int >( kRow.Index() ) + 1, nId, MAX_TERRAIN - 1 );
			continue;
		}
		LPTERRAIN lpTerrain = &m_aTerrain[ nId ];
		lpTerrain->m_dwId = nId;
		FLStrcpy( lpTerrain->m_szTextureFileName, _countof( lpTerrain->m_szTextureFileName ), kRow.String( "texture" ).c_str() );
		lpTerrain->m_bBlock = kRow.Int( "block" );
		FLStrcpy( lpTerrain->m_szSoundFileName, _countof( lpTerrain->m_szSoundFileName ), kRow.String( "sound" ).c_str() );
		if( nId > m_nSize )
			m_nSize = nId;

		const std::string strWater = kRow.String( "water" );
		if( strWater.empty() == false )
		{
			if( vecWaterNames.empty() || vecWaterNames.back() != strWater )
			{
				vecWaterNames.push_back( strWater );
				vecWaterLists.push_back( std::vector< int >() );
			}
			vecWaterLists.back().push_back( nId );
		}
	}

	if( vecWaterLists.empty() == false )
	{
		m_nWaterFrame = static_cast< int >( vecWaterLists.size() );
		m_pWaterIndexList = new WaterTexList[ m_nWaterFrame ];
		for( int w = 0; w < m_nWaterFrame; ++w )
		{
			m_pWaterIndexList[ w ].ListCnt = static_cast< int >( vecWaterLists[ w ].size() );
			m_pWaterIndexList[ w ].fWaterFrame = 0.15f;
			m_pWaterIndexList[ w ].pList = new int[ vecWaterLists[ w ].size() ];
			for( size_t k = 0; k < vecWaterLists[ w ].size(); ++k )
				m_pWaterIndexList[ w ].pList[ k ] = vecWaterLists[ w ][ k ];
		}
	}
	m_nSize++;
	return TRUE;
}
