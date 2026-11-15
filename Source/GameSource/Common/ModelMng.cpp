#include "StdAfx.h"
#include "ModelMng.h"
#include "FLTable.h"
#include "SeasonEffect.h"


TCHAR*	MODELELEM::GetMotion( int i )
{
	if( i < 0 || i >= m_nMax )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "out of range %d" ), i );
		i = 0;
	}

	if( m_apszMotion )
		return &m_apszMotion[ i * 32 ];
	return NULL;
}

TCHAR*	MODELELEM::getName()
{
	if( m_variableSeasonFile == true ) {
		const int season	= g_pSeasonEffect->getSeason();
		std::string fileName( m_szName );
		if( nsSeasonFile::changeVariableSeasonFile( season, m_dwIndex, fileName ) == true ) {
			FLStrcpy( m_szName, _countof( m_szName ), fileName.c_str() );
			m_fScale	= 1.0f;
		}

		m_variableSeasonFile	= false;
	}

	return m_szName;
}

void	MODELELEM::setName( const TCHAR* fileName )
{
	FLStrcpy( m_szName, _countof( m_szName ), fileName );

	m_variableSeasonFile	= m_dwType == OT_OBJ ? nsSeasonFile::isVariableSeasonFile( m_dwIndex ) : false;
}


static TCHAR g_szRoot[ MAX_OBJTYPE ][32] = {
	"obj",
	"ani",
	"ctrl",
	"sfx",
	"item",
	"mvr",
	"region",
	"obj",		// ship
	"path"
};

CModelMng::CModelMng()
{
}
CModelMng::~CModelMng()
{
	for( int i = 0; i < MAX_OBJTYPE ; i++ )
	{
		CIndexArray< tagMODELELEM >* apModelElem = &m_aaModelElem[ i ];
		for( int j = 0; j < apModelElem->GetSize(); j++ )
		{
			LPMODELELEM pModelElem = (LPMODELELEM) apModelElem->GetAt( j );
			if( pModelElem )
				SAFE_DELETE_ARRAY( pModelElem->m_apszMotion );
		}
	}

	Free();
}
void CModelMng::Free()
{
}
LPMODELELEM CModelMng::GetModelElem( DWORD dwType, DWORD dwIndex )
{
	LPMODELELEM pElem = m_aaModelElem[ dwType ].GetAt( dwIndex );
	if( pElem == NULL )
	{
		if( dwType == OT_ITEM )	// If it is an item, use the money model
			return m_aaModelElem[ OT_ITEM ].GetAt( ITEM_INDEX( 500, II_ARM_M_VAG_HELMET02 ) );	// Replace with the normal armor appearance
		else
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "out of range: type=%d, size=%d, index=%d" ), (int)dwType, m_aaModelElem[ dwType ].GetSize(), (int)dwIndex );
		}
	}

	return pElem;
}
void CModelMng::MakeBoneName( TCHAR* pszModelName, size_t cchModelName, DWORD dwType, DWORD dwIndex )
{
	LPMODELELEM lpModelElem = GetModelElem( dwType, dwIndex );
	FLStrcpy( pszModelName, cchModelName, g_szRoot[dwType]);
	FLStrcat( pszModelName, cchModelName, "_" );
	FLStrcat( pszModelName, cchModelName, lpModelElem->getName() );
	FLStrcat( pszModelName, cchModelName, _T(".chr") );
}
void CModelMng::MakeModelName( TCHAR* pszModelName, size_t cchModelName, DWORD dwType, DWORD dwIndex )
{
	LPMODELELEM lpModelElem = GetModelElem( dwType, dwIndex );
	if( lpModelElem == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "dwType=%d dwIndex=%d" ), dwType, dwIndex );
	}
	if( lpModelElem->m_dwModelType == MODELTYPE_BILLBOARD )
	{
		FLStrcpy( pszModelName, cchModelName, lpModelElem->getName() );
		return;
	}
	if( dwType == OT_SFX )
	{
		if( _tcschr( lpModelElem->getName(), _T( '_' ) ) == NULL )
		{
			FLStrcpy( pszModelName, cchModelName, g_szRoot[ dwType ] );
			FLStrcat( pszModelName, cchModelName, "_" );
			FLStrcat( pszModelName, cchModelName, lpModelElem->getName() );
		}
		else
			FLStrcpy( pszModelName, cchModelName, lpModelElem->getName() );
	}
	else
	{
		FLStrcpy( pszModelName, cchModelName, g_szRoot[ dwType ] );
		FLStrcat( pszModelName, cchModelName, "_" );
		FLStrcat( pszModelName, cchModelName, lpModelElem->getName() );
	}
	if( lpModelElem->m_dwModelType != MODELTYPE_SFX )
		FLStrcat( pszModelName, cchModelName, _T( ".o3d" ) );
}
void CModelMng::MakePartsName( TCHAR* pszPartsName, size_t cchPartsName, LPCTSTR lpszRootName, DWORD dwIndex, int nSex )
{
	LPMODELELEM lpModelElem = GetModelElem( OT_ITEM, dwIndex );
	FLStrcpy( pszPartsName, cchPartsName, lpszRootName );
	FLStrcat( pszPartsName, cchPartsName, _T( "_" ) );
	if( nSex == SEX_SEXLESS || nSex == -1 )
		FLStrcat( pszPartsName, cchPartsName, lpModelElem->m_szPart );
	else
	{
		TCHAR* pszPart2 = strchr( lpModelElem->m_szPart, '/' );
		if( pszPart2 == NULL )
			FLStrcat( pszPartsName, cchPartsName, lpModelElem->m_szPart );
		else
		{
			TCHAR szPartName[ 128 ];
			if( nSex == SEX_MALE )
			{
				FLStrcpy( szPartName, _countof( szPartName ), lpModelElem->m_szPart );
				szPartName[ (int)pszPart2 - (int)lpModelElem->m_szPart ] = 0;
				FLStrcat( pszPartsName, cchPartsName, szPartName );
			}
			else
			{
				FLStrcat( pszPartsName, cchPartsName, pszPart2 + 1 );
			}
		}
	}
	FLStrcat( pszPartsName, cchPartsName, _T( ".o3d" ) );
}
void CModelMng::MakeMotionName( TCHAR* pszMotionName, size_t cchMotionName, DWORD dwType, DWORD dwIndex, DWORD dwMotion )
{
	LPMODELELEM lpModelElem = GetModelElem( dwType, dwIndex );
	if( lpModelElem == NULL )
		FLERROR_LOG( PROGRAM_NAME, _T( "GetModelElem dwType:%d dwIndex:%d, dwMotion:%d" ), dwType, dwIndex, dwMotion );

	// If exceeded, force-set to MTI_STAND (idle state)
	if( (int)( dwMotion ) >= lpModelElem->m_nMax || dwMotion == NULL_ID )
	{
		dwMotion = MTI_STAND;
	}

	FLStrcpy( pszMotionName, cchMotionName, g_szRoot[ dwType ] );
	FLStrcat( pszMotionName, cchMotionName, "_" );

	LPCTSTR lpszMotion = lpModelElem->GetMotion( dwMotion );
	if( _tcschr( lpszMotion, '_' ) == NULL )
	{
		FLStrcat( pszMotionName, cchMotionName, lpModelElem->getName() );
		FLStrcat( pszMotionName, cchMotionName, "_" );
	}

	// If blank, force-set to MTI_STAND (idle state)
	if( lpszMotion[0] == 0 )
	{
		dwMotion = MTI_STAND;
		lpszMotion = lpModelElem->GetMotion( dwMotion );
	}

	FLStrcat( pszMotionName, cchMotionName, lpszMotion );
	FLStrcat( pszMotionName, cchMotionName, ".ani" );
}
BOOL CModelMng::LoadMotion( CModel* pModel, DWORD dwType, DWORD dwIndex, DWORD dwMotion )
{
	if( dwType != OT_MOVER )
		return FALSE;
	TCHAR szMotionName[ MAX_PATH ];
	MakeMotionName( szMotionName, _countof( szMotionName ), dwType, dwIndex, dwMotion );

	((CModelObject*)pModel)->LoadMotion( szMotionName );		// Read bone animation
	return TRUE;
}
CModel* CModelMng::LoadModel( LPDIRECT3DDEVICE9 pd3dDevice, int nType, int nIndex, BOOL bParts )
{
	LPMODELELEM lpModelElem = GetModelElem( nType, nIndex );
	if( lpModelElem == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "No info in Models.csv for objtype=%d index=%d bpart=%d." ), nType, nIndex, bParts );
		return NULL;
	}

	TCHAR szFileName[ MAX_PATH ];
	MakeModelName( szFileName, _countof( szFileName ), nType, nIndex );
	return LoadModel( pd3dDevice, szFileName, lpModelElem, nType, bParts );
}
CModel* CModelMng::LoadModel( LPDIRECT3DDEVICE9 pd3dDevice, TCHAR* lpszFileName, LPMODELELEM lpModelElem, int nType, BOOL bParts )
{
	//safety
	if( NULL == lpModelElem )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "lpModelElem is NULL" ) );
		return NULL;
	}

	HRESULT hr;
	CModel* pModel = NULL;
	int nModelType = lpModelElem->m_dwModelType;

	MapStrToPtrItor mapItor;

	switch( nModelType )
	{
		case MODELTYPE_SFX:
		#ifndef __WORLDSERVER		// In the new version, sfx is not newed in the world.
			pModel = new CSfxModel;
			pModel->SetModelType( nModelType );
			((CSfxModel*)pModel)->SetSfx( lpszFileName );
			pModel->m_pModelElem = lpModelElem;
			pModel->m_pModelElem->m_bUsed = TRUE;
		#endif // not World
			break;

		case MODELTYPE_MESH:
			mapItor = m_mapFileToMesh.find( lpszFileName );
			if( mapItor != m_mapFileToMesh.end() )
			{
				pModel = (CModel*)mapItor->second;
				if( pModel )
				{
					if( pModel->m_pModelElem )
						pModel->m_pModelElem->m_bUsed = TRUE;
					else
					{
						FLASSERT( 0 && "m_pModelElem is NULL" );
						FLERROR_LOG( PROGRAM_NAME, _T( "pModel->m_pModelElem is NULL" ) );
					}
				}

				return pModel;
			}
			pModel = new CModelObject;
			pModel->SetModelType( nModelType );
			pModel->m_pModelElem = lpModelElem;
			hr = pModel->InitDeviceObjects( pd3dDevice );
			hr = pModel->LoadModel( lpszFileName );
			if( hr == SUCCESS )
			{
				hr = pModel->RestoreDeviceObjects();
			#ifdef _DEBUG
				if( ((CModelObject*)pModel)->GetObject3D()->m_nHavePhysique )
					FLERROR_LOG( PROGRAM_NAME, _T( "%s is a dynamic object but is set as a static object." ), lpszFileName );
			#endif
				bool bResult = m_mapFileToMesh.insert( MapStrToPtrType( lpszFileName, pModel ) ).second;
				if( bResult == true )
				{
					pModel->m_pModelElem->m_bUsed = TRUE;
				}
				else
				{
					SAFE_DELETE( pModel );
				}
			}
			else
			{
				SAFE_DELETE( pModel )
			}
			break;
		case MODELTYPE_ANIMATED_MESH:
			pModel = new CModelObject;
			pModel->SetModelType( nModelType );
			pModel->InitDeviceObjects( pd3dDevice );
			pModel->m_pModelElem = lpModelElem;
			pModel->m_pModelElem->m_bUsed = TRUE;
			TCHAR szFileName[MAX_PATH]= { 0 };
			FLStrncpy( szFileName, _countof( szFileName ), lpszFileName, _tcslen( lpszFileName ) - 4 );	// Strip .o3d and copy only the file name part
			FLStrcat( szFileName, _countof( szFileName ), _T(".chr") );
			switch( nType )
			{
			case OT_ITEM:	// For items, load the external bone (.chr) if there is one (e.g. wings)
				{
					CResFile resFp;
					BOOL bResult = resFp.Open( MakePath( DIR_MODEL, szFileName ), "rb" );
					if( bResult == TRUE )
						((CModelObject*)pModel)->LoadBone( szFileName );
					break;
				}
			case OT_MOVER:	// For movers, load the external bone (.chr)
				{
					((CModelObject*)pModel)->LoadBone( szFileName );
					break;
				}
			}

			if( bParts == FALSE )
			{
				if( ((CModelObject*)pModel)->LoadModel( lpszFileName ) == SUCCESS )  // Read skin
				{
					((CModelObject*)pModel)->RestoreDeviceObjects();
				}
			}
			break;
	}
	return pModel;
}
HRESULT CModelMng::InitDeviceObjects( LPDIRECT3DDEVICE9 /*pd3dDevice*/ )
{
	HRESULT hr = S_OK;
	return hr;
}
HRESULT CModelMng::RestoreDeviceObjects( LPDIRECT3DDEVICE9 /*pd3dDevice*/ )
{
	HRESULT hr = S_OK;
	MapStrToPtrItor itor;
	for( itor = m_mapFileToMesh.begin(); itor != m_mapFileToMesh.end(); itor++ )
		((CModel*)(*itor).second)->RestoreDeviceObjects();
	return hr;
}
HRESULT CModelMng::InvalidateDeviceObjects()
{
	HRESULT hr = S_OK;
	MapStrToPtrItor itor;
	for( itor = m_mapFileToMesh.begin(); itor != m_mapFileToMesh.end(); itor++ )
		((CModel*)(*itor).second)->InvalidateDeviceObjects();
	return hr;
}
HRESULT CModelMng::DeleteDeviceObjects()
{
	HRESULT hr = S_OK;
	MapStrToPtrItor itor;
	for( itor = m_mapFileToMesh.begin(); itor != m_mapFileToMesh.end(); itor++ )
	{
		((CModel*)(*itor).second)->DeleteDeviceObjects();
		CModel* pModel = ( CModel* )(*itor).second;
		SAFE_DELETE( pModel );
	}
	m_mapFileToMesh.clear();
	return hr;
}
BOOL CModelMng::LoadScript( LPCTSTR lpszFileName, LPCTSTR lpszMotionFileName )
{
	// Model/ModelMotions.csv: the motions of a model (type, index), read first
	FLTable kMotions;
	if( kMotions.Load( lpszMotionFileName, { { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "OT_" }, { "index", FLColumn::SYMBOL },
		{ "motion", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "id", FLColumn::SYMBOL } } ) == false )
		return FALSE;
	std::map< std::pair< int, int >, std::vector< std::pair< int, std::string > > > mapMotions;
	for( const FLRow& kRow : kMotions )
		mapMotions[ std::make_pair( kRow.Symbol( "type" ), kRow.Symbol( "index" ) ) ].push_back( std::make_pair( kRow.Symbol( "id" ), kRow.String( "motion" ) ) );

	// Model/Models.csv: one row per model
	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "OT_" }, { "group", FLColumn::STRING, FLColumn::NOT_REQUIRED },
		{ "name", FLColumn::STRING, FLColumn::KEEP_SPACES }, { "index", FLColumn::SYMBOL }, { "model_type", FLColumn::SYMBOL, FLColumn::REQUIRED, "MODELTYPE_" },
		{ "part", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "fly", FLColumn::INT }, { "distant", FLColumn::SYMBOL }, { "pick", FLColumn::INT },
		{ "scale", FLColumn::FLOAT }, { "trans", FLColumn::INT }, { "shadow", FLColumn::INT }, { "texture_ex", FLColumn::SYMBOL },
		{ "render_flag", FLColumn::INT } } ) == false )
		return FALSE;

	MODELELEM modelElem;
	for( const FLRow& kRow : kTable )
	{
		const int iType = kRow.Symbol( "type" );
		const int iObject = kRow.Symbol( "index" );
		if( iType < 0 || iType >= MAX_OBJTYPE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: type %d is out of range ]" ), lpszFileName, static_cast< int >( kRow.Index() ) + 1, iType );
			continue;
		}
		if( iObject == 0 )
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: index 0 (%s) ]" ), lpszFileName, static_cast< int >( kRow.Index() ) + 1, kRow.String( "name" ).c_str() );
		CIndexArray< tagMODELELEM >* apModelElem = &m_aaModelElem[ iType ];

		ZeroMemory( &modelElem, sizeof( modelElem ) );
		modelElem.m_dwType		= iType;
		modelElem.m_dwIndex		= iObject;
		modelElem.setName( kRow.String( "name" ).c_str() );
		modelElem.m_dwModelType	= kRow.Symbol( "model_type" );
		FLStrcpy( modelElem.m_szPart, _countof( modelElem.m_szPart ), kRow.String( "part" ).c_str() );
		modelElem.m_bFly		= kRow.Int( "fly" );
		modelElem.m_dwDistant	= kRow.Symbol( "distant" );
		modelElem.m_bPick		= kRow.Int( "pick" );
		modelElem.m_fScale		= kRow.Float( "scale" );
		modelElem.m_bTrans		= kRow.Int( "trans" );
		modelElem.m_bShadow		= kRow.Int( "shadow" );
		modelElem.m_bReserved	= 0;
		modelElem.m_nTextureEx	= kRow.Symbol( "texture_ex" );
		modelElem.m_bRenderFlag	= kRow.Int( "render_flag" );

		std::map< std::pair< int, int >, std::vector< std::pair< int, std::string > > >::const_iterator itMotions = mapMotions.find( std::make_pair( iType, iObject ) );
		if( itMotions != mapMotions.end() )
		{
			int nMax = 0;
			for( size_t k = 0; k < itMotions->second.size(); ++k )
				nMax = max( nMax, itMotions->second[ k ].first );
			nMax++;
			modelElem.m_apszMotion = new TCHAR[ nMax * 32 ];
			modelElem.m_nMax = nMax;
			ZeroMemory( modelElem.m_apszMotion, sizeof( TCHAR ) * nMax * 32 );
			for( size_t k = 0; k < itMotions->second.size(); ++k )
			{
				if( itMotions->second[ k ].second.empty() )
					continue;	// an empty motion list: the slot stays empty
				TCHAR* lpszMotion = modelElem.GetMotion( itMotions->second[ k ].first );
				if( lpszMotion[ 0 ] )
					FLERROR_LOG( PROGRAM_NAME, _T( "[ %s: %s duplicate motion id %d ]" ), lpszMotionFileName, modelElem.getName(), itMotions->second[ k ].first );
				FLStrcpy( lpszMotion, 32, itMotions->second[ k ].second.c_str() );
			}
		}
		if( apModelElem->GetAt( iObject ) )
			FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d: duplicate type %d index %d (%s) ]" ), lpszFileName, static_cast< int >( kRow.Index() ) + 1, iType, iObject, kRow.String( "name" ).c_str() );

#ifdef __WORLDSERVER
		if( iType != OT_SFX )	// sfx is skipped on the server
			apModelElem->SetAt( iObject, &modelElem );
		else
			SAFE_DELETE_ARRAY( modelElem.m_apszMotion );
#else
		apModelElem->SetAt( iObject, &modelElem );
#endif
	}
	for( int t = 0; t < MAX_OBJTYPE; ++t )
		m_aaModelElem[ t ].Optimize();

	return TRUE;
}
