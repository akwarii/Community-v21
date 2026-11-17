#include "StdAfx.h"
#include "../Common/FLTable.h"

#include "FLDropPenalty_ByLevelDist.h"


//---------------------------------------------------------------------------------------------------------//

FLDropPenalty_ByLevelDist::FLDropPenalty_ByLevelDist()
{

}

FLDropPenalty_ByLevelDist::~FLDropPenalty_ByLevelDist()
{

}

FLDropPenalty_ByLevelDist & FLDropPenalty_ByLevelDist::GetInstance()
{
	static FLDropPenalty_ByLevelDist inst;
	return inst;
}

void FLDropPenalty_ByLevelDist::Load()
{
	//After items are loaded; also called again by /ReloadConstant: the rows replace the previous ones (kept when the file does not load)
	const TCHAR szFileName[] = _T( "DropItem/LevelPenalty.csv" );

	FLTable kTable;
	if( kTable.Load( szFileName, { { "level_difference", FLColumn::STRING }, { "item_factor", FLColumn::FLOAT }, { "gold_factor", FLColumn::FLOAT } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFileName );
		return;
	}

	FLPenaltyRateVec vecPenaltyRate;
	for( const FLRow& kRow : kTable )
	{
		const int line	= static_cast< int >( kRow.Index() );

		//1. preread
		std::string strLevel	= kRow.String( "level_difference" );
		std::transform( strLevel.begin(), strLevel.end(), strLevel.begin(), toupper );

		const int nLevelMax		= ( strLevel == "MAX" ) ? MAX_3RD_LEGEND_LEVEL : atoi( strLevel.c_str() );

		const float fItemRate	= kRow.Float( "item_factor" );
		const float fGoldRate	= kRow.Float( "gold_factor" );


		//2. insert
		if( nLevelMax == 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID LEVEL(%d) line(%d) ]"), nLevelMax, line );
			break;
		}

		vecPenaltyRate.push_back( FLPenaltyRate_Data( nLevelMax, fItemRate, fGoldRate ) );
	}

	//Validation
	int nOldLevel				= 0;
	for( FLPenaltyRateVec::const_iterator it = vecPenaltyRate.begin(); it != vecPenaltyRate.end(); ++it )
	{
		const FLPenaltyRate_Data & data	= *it;
		if( nOldLevel >= data.nLevelDist )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ BAD ORDER : OLD(%d) CURR(%d) ]" ), nOldLevel, data.nLevelDist );
			break;
		}

		nOldLevel				= data.nLevelDist;
	}

	m_vecPenaltyRate.swap( vecPenaltyRate );
}



float FLDropPenalty_ByLevelDist::GetDeclineProb_Item( const int nAttackerLevel, const int nDroperLevel )
{
	const int nLevelDist		= nAttackerLevel - nDroperLevel;

	for( FLPenaltyRateVec::const_iterator it = m_vecPenaltyRate.begin(); it != m_vecPenaltyRate.end(); ++it )
	{
		const FLPenaltyRate_Data & data = *it;
		if( nLevelDist <= data.nLevelDist )
			return data.fItemRate;
	}

	return 1.0f;
}

float FLDropPenalty_ByLevelDist::GetDeclineProb_Gold( const int nAttackerLevel, const int nDroperLevel )
{
	const int nLevelDist		= nAttackerLevel - nDroperLevel;

	for( FLPenaltyRateVec::const_iterator it = m_vecPenaltyRate.begin(); it != m_vecPenaltyRate.end(); ++it )
	{
		const FLPenaltyRate_Data & data = *it;
		if( nLevelDist <= data.nLevelDist )		// the first row whose maximum difference is not exceeded (was reversed: the gold factor of the first row, 1, always applied)
			return data.fGoldRate;
	}

	return 1.0f;
}
