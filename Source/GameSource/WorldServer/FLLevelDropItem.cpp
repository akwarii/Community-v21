#include "StdAfx.h"
#include "../Common/FLTable.h"

#include "FLLevelDropItem.h"

#include <Project.h>


//--------------------------------------------------------------------------------------------------------------//

FLLevelDropSet_Mng::FLLevelDropSet_Mng() : m_dwIndex( 0 ), m_nLevelMin( 0 ), m_nLevelMax( 0 ), m_kStartDate( INVALID_DATETIME ), m_kEndDate( INVALID_DATETIME )
{

}

FLLevelDropSet_Mng::~FLLevelDropSet_Mng()
{

}

BOOL FLLevelDropSet_Mng::CheckEvent( CMover & kMonster )
{
	if( ( kMonster.GetLevel() < m_nLevelMin ) || ( m_nLevelMax < kMonster.GetLevel() ) )
		return FALSE;

	const FLTm kCurrDate	= DATE_TIMER().GetCurrentTime();
	if( ( kCurrDate	< m_kStartDate ) || ( m_kEndDate < kCurrDate ) )
		return FALSE;

	return TRUE;
}

void FLLevelDropSet_Mng::DropItem( CMover & kMonster, FLWSUser & kAttacker )
{
	for( DropSetVec::iterator it = m_vecDropSet.begin(); it != m_vecDropSet.end(); ++it )
	{
		FLDropSet & kDropSet	= *it;
		kDropSet.DropItem( kMonster, kAttacker );
	}
}



//------------------------------------------------------------------------------------------------------------//

FLLevelDropItem_Mng::FLLevelDropItem_Mng()
{

}

FLLevelDropItem_Mng::~FLLevelDropItem_Mng()
{

}

FLLevelDropItem_Mng & FLLevelDropItem_Mng::GetInstance()
{
	static FLLevelDropItem_Mng inst;
	return inst;
}

void FLLevelDropItem_Mng::Load()
{
	load_DropLevelSpec();
	load_WeekFlagsSpec();
}


void FLLevelDropItem_Mng::load_DropLevelSpec()
{
	//After items are loaded
	const TCHAR szFileName[] = _T( "DropItem/ByMonsterLevel.csv" );

	FLTable kTable;
	if( kTable.Load( szFileName, { { "event", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "level_min", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "level_max", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "start_date", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "end_date", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "kind", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "kind_prob_10k", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "item", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "prob_10k", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "count_min", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "count_max", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "quest", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFileName );
		return;
	}


	if( kTable.Size() == 0 )
		FLERROR_LOG( PROGRAM_NAME, _T( "%s has no rows" ), szFileName );


	DWORD dwEventID		= 0;
	int	nLastDropSet_Index	= -1;


	for( const FLRow& kRow : kTable )
	{
		const int line	= static_cast< int >( kRow.Index() );

		//1. preload
		const DWORD dwCurrEventID	= static_cast< DWORD >( kRow.Int( "event" ) );				// the old `-` and an empty cell are 0

		const DWORD dwLevelMin	= static_cast< DWORD >( kRow.Int( "level_min" ) );
		const DWORD dwLevelMax	= static_cast< DWORD >( kRow.Int( "level_max" ) );

		std::string strStartDate = kRow.String( "start_date" );
		strStartDate.append( _T( ":00" ) );
		const FLTm kStartDate	= FLStringToFLTm( strStartDate.c_str(), FLTm::E_FORMAT::YYYYMMDD_HHMMSS );

		std::string strEndDate	= kRow.String( "end_date" );
		strEndDate.append( _T( ":00" ) );
		const FLTm kEndDate		= FLStringToFLTm( strEndDate.c_str(), FLTm::E_FORMAT::YYYYMMDD_HHMMSS );


		std::string strMainProbName = kRow.String( "kind" );
		const FLDropSet::E_DROP_SET_KIND eSetKind = FLDropSet::StringToKindEnum( strMainProbName );

		const DWORD dwMainProb	= static_cast< DWORD >( kRow.Int( "kind_prob_10k" ) );

		std::string strItemID = kRow.String( "item" );
		const DWORD dwItemID	= static_cast< DWORD >( kRow.Symbol( "item" ) );	// a define name; NONE (or a name that is no define) reads as 0 like the atoi of the old token

		const DWORD dwProb		= static_cast< DWORD >( kRow.Int( "prob_10k" ) );
		const int nItemCountMin	= kRow.Int( "count_min" );
		const int nItemCountMax	= kRow.Int( "count_max" );
		const int nQuestID		= kRow.Symbol( "quest" );


		//2. insert
		if( dwCurrEventID != NULL_ID && dwCurrEventID != 0 )
		{
			if( kStartDate == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : startTime eventID(%u) ]" ), dwCurrEventID );

			if( kEndDate == INVALID_DATETIME )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID DATA : endTime eventID(%u) ]" ), dwCurrEventID );

			FLLevelDropSet_Mng kDropSetMng;
			kDropSetMng.m_dwIndex		= dwCurrEventID;
			kDropSetMng.m_nLevelMin		= dwLevelMin;
			kDropSetMng.m_nLevelMax		= dwLevelMax;
			kDropSetMng.m_kStartDate	= kStartDate;
			kDropSetMng.m_kEndDate		= kEndDate;

			dwEventID				= dwCurrEventID;

			const bool bInsert		= m_mapDropSetMng.insert( DropSetMngMap::value_type( dwCurrEventID, kDropSetMng ) ).second;
			if( bInsert == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ DUPLICATE EventID(%u) line(%d) ]" ), dwCurrEventID, line );
			}
			continue;
		}

		if( dwMainProb != 0 )
		{
			DropSetMngMap::iterator it	= m_mapDropSetMng.find( dwEventID );
			if( it == m_mapDropSetMng.end() )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ NOT EXIST EventID(%u) line(%d) ]" ), dwEventID, line );
				break;
			}

			FLLevelDropSet_Mng & kDropSetMng	= it->second;
			kDropSetMng.m_vecDropSet.push_back( FLDropSet() );
			nLastDropSet_Index			= kDropSetMng.m_vecDropSet.size() - 1;

			FLDropSet & kDropSet		= kDropSetMng.m_vecDropSet.at( nLastDropSet_Index );
			kDropSet.m_strMainProbName	= strMainProbName;
			kDropSet.m_dwMainProb		= dwMainProb;
			kDropSet.m_eSetKind			= eSetKind;

			if( eSetKind == FLDropSet::KIND_NONE )
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID eKind(%s) line(%d) ]" ), strMainProbName.c_str(), line );
			continue;
		}

		if( strItemID == "NONE" || ( dwItemID != NULL_ID && dwItemID != 0 )  )
		{
			PT_ITEM_SPEC pItemSpec	= g_xSpecManager->GetSpecItem( dwItemID );
			if( pItemSpec == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ INVALID QUEST ID (%d) line(%d) ]" ), nQuestID, line );
				continue;
			}

			DropSetMngMap::iterator it	= m_mapDropSetMng.find( dwEventID );
			if( it == m_mapDropSetMng.end() )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ NOT EXIST EventID(%u) line(%d) ]" ), dwEventID, line );
				break;
			}

			FLLevelDropSet_Mng & kDropSetMng	= it->second;
			FLDropSet & kDropSet		= kDropSetMng.m_vecDropSet.at( nLastDropSet_Index );
			if( strItemID != "NONE" && kDropSet.Check_Item( dwItemID, nQuestID ) == FALSE )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ FAIL - CHECK ITEM : strItemID(%s) line(%d) ]" ), strItemID.c_str(), line );
			}

			if( nItemCountMax <= 0 )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ FAIL - ITEM COUNT 0 : line(%d) ]" ), line );
			}

			if( nItemCountMin > nItemCountMax )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ FAIL - ITEM COUNT MIN(%d) MAX(%d) 0 : line(%d) ]" ), nItemCountMin, nItemCountMax, line );
			}


			FLDropItem_Data kDropItem;
			kDropItem.m_dwProb			= dwProb;
			kDropItem.m_dwItemID		= dwItemID;
			kDropItem.m_nItemCountMin	= max( nItemCountMin, 0 );
			kDropItem.m_nItemCountMax	= max( nItemCountMax, 0 );
			kDropItem.m_nQuestID		= nQuestID;

			kDropSet.m_vecDropItem.push_back( kDropItem );
			continue;
		}
	}

	//Validation
	for( DropSetMngMap::const_iterator it = m_mapDropSetMng.begin(); it != m_mapDropSetMng.end(); ++it )
	{
		const FLLevelDropSet_Mng & kDropSetMng	= it->second;
		for( FLLevelDropSet_Mng::DropSetVec::const_iterator itSet = kDropSetMng.m_vecDropSet.begin(); itSet != kDropSetMng.m_vecDropSet.end(); ++itSet )
		{
			const FLDropSet & kDropSet	= *itSet;
			if( kDropSet.Check_Prob() == FALSE )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ ERROR - INVALID LEVEL DROP PROB LEVEL ID(%d) ]" ), kDropSetMng.m_dwIndex );
			}
		}
	}


	FLINFO_LOG( PROGRAM_NAME, _T( "[ LOADED (%s) count(%u) ]" ), szFileName, m_mapDropSetMng.size() );
}

void FLLevelDropItem_Mng::DropItem( CMover & kMonster, FLWSUser & kAttacker )
{
	if( kMonster.GetProp() == NULL )
		return;


	const int nDayOfWeek		= CTime::GetCurrentTime().GetDayOfWeek() - 1 ;		//GetDayOfWeek is 1~7 Sun~Sat

	for( DropSetMngMap::iterator it	= m_mapDropSetMng.begin(); it != m_mapDropSetMng.end(); ++it )
	{
		const DWORD dwEvent				= it->first;
		FLLevelDropSet_Mng & kDropSetMng= it->second;

		const WeekFlagsMap::const_iterator itFlags = m_mapWeekFlags.find( dwEvent );
		if( itFlags != m_mapWeekFlags.end() )
		{
			if( 0 <= nDayOfWeek && nDayOfWeek < WEEK_MAX )
			{
				const FLWeekFlags & flags = itFlags->second;
				if( flags.arr[ nDayOfWeek ] == false )
					continue;
			}
		}

		if( kDropSetMng.CheckEvent( kMonster ) == FALSE )
			continue;

		kDropSetMng.DropItem( kMonster, kAttacker );
	}
}



void FLLevelDropItem_Mng::load_WeekFlagsSpec()
{
	//After items are loaded
	const TCHAR szFileName[] = _T( "DropItem/EventLanguageExclusions.csv" );

	FLTable kTable;
	if( kTable.Load( szFileName, { { "event", FLColumn::INT }, { "lang", FLColumn::SYMBOL, FLColumn::REQUIRED, "LANG_" }, { "sun", FLColumn::INT }, { "mon", FLColumn::INT }, { "tue", FLColumn::INT }, { "wed", FLColumn::INT }, { "thu", FLColumn::INT }, { "fri", FLColumn::INT }, { "sat", FLColumn::INT } } ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFileName );
		return;
	}

	if( kTable.Size() == 0 )
		FLERROR_LOG( PROGRAM_NAME, _T( "%s has no rows" ), szFileName );

	CTime t = CTime::GetCurrentTime();
	for( const FLRow& kRow : kTable )
	{
		//1. preload
		const DWORD dwEventID	= static_cast< DWORD >( kRow.Int( "event" ) );

		const int nLang			= kRow.Symbol( "lang" );

		static const char* s_aszDay[ WEEK_MAX ]	= { "sun", "mon", "tue", "wed", "thu", "fri", "sat" };
		FLWeekFlags flags;
		for( int i = 0; i < WEEK_MAX; ++i )
		{
			flags.arr[ i ]		= static_cast< bool >( kRow.Int( s_aszDay[ i ] ) != 0 );
		}

		if( g_xFlyffConfig->GetMainLanguage() != nLang )
			continue;

		if( m_mapWeekFlags.insert( make_pair( dwEventID, flags ) ).second == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T("[ DUPLICATE ID lang(%d) id(%u) ]"), nLang, dwEventID );
		}
	}


	FLINFO_LOG( PROGRAM_NAME, _T( "[ LOADED (%s) count(%u) ]" ), szFileName, m_mapWeekFlags.size() );
}
