#include "StdAfx.h"
#include "FLToml.h"
#include "accessory.h"

CAccessoryProperty::CAccessoryProperty()
{
	memset( m_adwProbability, 0, sizeof(m_adwProbability) );
}

CAccessoryProperty::~CAccessoryProperty()
{
	for( std::map<DWORD, std::vector<SINGLE_DST>*>::iterator i = m_mapAccessory.begin(); i != m_mapAccessory.end(); ++i )
	{
		std::vector<SINGLE_DST>* pVector	= i->second;
		SAFE_DELETE_ARRAY( pVector );
	}
	m_mapAccessory.clear();
}

CAccessoryProperty*	CAccessoryProperty::GetInstance( void )
{
	static	CAccessoryProperty	sAccessoryProperty;
	return &sAccessoryProperty;
}

BOOL CAccessoryProperty::IsAccessory( DWORD dwItemId )
{
	std::map<DWORD, std::vector<SINGLE_DST>*>::iterator i	= m_mapAccessory.find( dwItemId );
	return( i != m_mapAccessory.end() );
}

std::vector<SINGLE_DST>* CAccessoryProperty::GetDst( DWORD dwItemId, int nAbilityOption )
{
	std::map<DWORD, std::vector<SINGLE_DST>*>::iterator i	= m_mapAccessory.find( dwItemId );
	if( i != m_mapAccessory.end() )
	{
		{
			return &( i->second[nAbilityOption] );
		}
	}

	return NULL;
}

BOOL CAccessoryProperty::LoadScript( LPCTSTR szFile )
{
	FLToml kToml;
	if( kToml.Load( szFile ) == false )
		return FALSE;

	bool bValid = true;
	for( const FLTomlTable& kAccessory : kToml.Tables( "accessory" ) )
	{
		kAccessory.Need( "item" );
		const DWORD dwItemId = static_cast< DWORD >( kAccessory.Symbol( "item", 0, "II_" ) );
		std::vector<SINGLE_DST>* pVector = new std::vector<SINGLE_DST>[_MAX_ENCHANT_LEVEL_ACCESSORY+1];

		// an effect: the bonus dst with one value per refine level, from the level `from` upward
		for( const FLTomlTable& kEffect : kAccessory.Tables( "effects" ) )
		{
			kEffect.Need( "dst" );
			kEffect.Need( "adj" );
			SINGLE_DST dst;
			dst.nDst = kEffect.Symbol( "dst", 0, "DST_" );
			const int nFrom = kEffect.Int( "from" );
			const std::vector<int> anAdj = kEffect.Ints( "adj" );
			if( nFrom < 0 || nFrom + static_cast< int >( anAdj.size() ) - 1 > _MAX_ENCHANT_LEVEL_ACCESSORY )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ accessory (%s): from %d with %d values is outside the levels 0..%d ]" ), kAccessory.String( "item" ).c_str(), nFrom, static_cast< int >( anAdj.size() ), _MAX_ENCHANT_LEVEL_ACCESSORY );
				bValid = false;
				continue;
			}
			for( size_t i = 0; i < anAdj.size(); ++i )
			{
				dst.nAdj = anAdj[i];
				pVector[nFrom + i].push_back( dst );
			}
		}
		bool b = m_mapAccessory.insert( std::map<DWORD, std::vector<SINGLE_DST>*>::value_type( dwItemId, pVector ) ).second;
		if( b == false )
		{
			SAFE_DELETE_ARRAY( pVector );
		}
	}
	kToml.ReportUnused();
	return bValid && kToml.Ok();
}
