#include "StdAfx.h"
#include "../Common/FLTable.h"
#include "FLGoldIconSet.h"


FLGoldIconSet &	FLGoldIconSet::GetInstance()
{
	static FLGoldIconSet inst;
	return inst;
}

void FLGoldIconSet::Load()
{
	const TCHAR szFileName[] = _T( "DropItem/propDropPenyaIconSet.csv" );

	FLTable kTable;
	if( kTable.Load( szFileName, { { "gold", FLColumn::STRING }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFileName );
		return;
	}

	for( const FLRow& kRow : kTable )
	{
		const int line	= static_cast< int >( kRow.Index() );

		//1. preread
		std::string strGoldRange	= kRow.String( "gold" );
		std::transform( strGoldRange.begin(), strGoldRange.end(), strGoldRange.begin(), toupper );

#undef max
		const int nGoldMax		= ( strGoldRange == "MAX" ) ? std::numeric_limits< int >::max() : atoi( strGoldRange.c_str() );
		const DWORD dwItemID 	= static_cast< DWORD >( kRow.Symbol( "item" ) );

		//		if( line == 1 )					// Skip title

		//2. insert
		if( nGoldMax == 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID GOLD RANGE(%d) line(%d) ]"), nGoldMax, line );
			break;
		}

		m_vecIconSet.push_back( FLIconSet( nGoldMax, dwItemID ) );
	}

	//Validation
	int nOldGoldMax				= 0;
	for( IconSetVec::const_iterator it = m_vecIconSet.begin(); it != m_vecIconSet.end(); ++it )
	{
		const FLIconSet & data	= *it;
		if( nOldGoldMax >= data.nGoldMax )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ BAD ORDER : OLD(%d) CURR(%d) ]" ), nOldGoldMax, data.nGoldMax );
			break;
		}

		nOldGoldMax				= data.nGoldMax;
	}


}

DWORD FLGoldIconSet::GetIconItemID( const int nGold )
{
	IconSetVec::const_iterator it = m_vecIconSet.begin();
	for( ; it != m_vecIconSet.end(); ++it )
	{
		const FLIconSet kIconSet	= *it;
		if( nGold <= kIconSet.nGoldMax )
			return kIconSet.dwItemID;
	}

	return m_vecIconSet[ m_vecIconSet.size() - 1 ].dwItemID;
}

//-----------------------------------------------------------------------------------------------------//

FLGoldIconSet::FLIconSet::FLIconSet( const int goldMax, const DWORD itemID ) : nGoldMax( goldMax ), dwItemID( itemID )
{

}
