
#include "StdAfx.h"

#include "FLEventArenaSpecLoader.h"
#include "FLEventArenaSpecStruct.h"
#include "FLToml.h"


FLEventArenaSpecLoader::FLEventArenaSpecLoader()
{
}

FLEventArenaSpecLoader::~FLEventArenaSpecLoader()
{
}

bool	FLEventArenaSpecLoader::Load( const TCHAR* pszConfigFile, FLEventArenaSpec* pSpec, FLEventArenaTeamManager* pTeamManager )
{
	if( pszConfigFile == NULL || pSpec == NULL || pTeamManager == NULL )
	{
		return false;
	}

	FLToml kToml;
	if( kToml.Load( pszConfigFile ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), pszConfigFile );
		return false;
	}

	pSpec->Clear();

	bool bLoadResult = true;

	for( const FLTomlTable& kMember : kToml.Tables( "team_member" ) )
	{
		TCHAR szTeamName[128] = "";
		T_EVENT_ARENA_TEAM_MEMBER_SPEC tMember = { 0 };

		FLStrcpy( szTeamName, _countof( szTeamName ), kMember.String( "team" ).c_str() );
		tMember.byPartyNumber = static_cast< BYTE >( kMember.Int( "party" ) );
		FLStrcpy( tMember.szCharName, _countof( tMember.szCharName ), kMember.String( "character" ).c_str() );


		if( pTeamManager->AddTeamMember( szTeamName, &tMember ) == false )
		{
			bLoadResult = false;
			break;
		}
	}
	if( bLoadResult && pTeamManager->Check() == false )
	{
		bLoadResult = false;
	}

	if( bLoadResult )
	{
		for( const FLTomlTable& kTonement : kToml.Tables( "tournament" ) )
		{
			T_EVENT_ARENA_TONEMENT_SPEC tTonement = { 0 };

			FLStrcpy( tTonement.szName, _countof( tTonement.szName ), kTonement.String( "name" ).c_str() );
			tTonement.nNeedWinCount = kTonement.Int( "wins" );
			FLStrcpy( tTonement.szDesc, _countof( tTonement.szDesc ), kTonement.String( "description" ).c_str() );


			if( pSpec->AddTonement( &tTonement ) == false )
			{
				bLoadResult = false;
				break;
			}
		}
	}

	if( bLoadResult )
	{
		for( const FLTomlTable& kReward : kToml.Tables( "reward" ) )
		{
			T_EVENT_ARENA_GIVE_ITEM_SPEC tGiveItem = { 0 };

			tGiveItem.dwItemIndex = kReward.Symbol( "item", 0, "II_" );
			tGiveItem.byCount = static_cast< BYTE >( kReward.Int( "count" ) );


			if( pSpec->AddGiveItem( &tGiveItem ) == false )
			{
				bLoadResult = false;
				break;
			}
		}
	}

	if( bLoadResult )
	{
		const FLTomlTable kTime = kToml.Table( "time" );
		T_EVENT_ARENA_TIME_CONFIG_SPEC tTimeConfig = { 0 };

		tTimeConfig.dwBattleTime = kTime.UInt( "battle" );
		tTimeConfig.dwCallWaitTime = kTime.UInt( "call_wait" );
		tTimeConfig.dwBattleStandbyTime = kTime.UInt( "battle_standby" );
		tTimeConfig.dwWinnerDisplayTime = kTime.UInt( "winner_display" );


		if( pSpec->SetTimeConfig( &tTimeConfig ) == false )
		{
			bLoadResult = false;
		}
	}

	if( bLoadResult )
	{
		for( const FLTomlTable& kPos : kToml.Tables( "start_position" ) )
		{
			T_EVENT_ARENA_START_POSITION_SPEC tStartPos = { 0 };

			tStartPos.nStartKind = kPos.Symbol( "kind", 0, "EVENT_ARENA_" );
			tStartPos.nTeam = kPos.Symbol( "team", 0, "EVENT_ARENA_" );

			tStartPos.tPosition.dwWorldID = kPos.Symbol( "world", 0, "WI_" );
			tStartPos.tPosition.tPos.x = kPos.Float( "x" );
			tStartPos.tPosition.tPos.y = kPos.Float( "y" );
			tStartPos.tPosition.tPos.z = kPos.Float( "z" );
			tStartPos.dwRadius = kPos.UInt( "radius", NULL_ID );		// not set = NULL_ID, as the "=" of the old list read


			if( pSpec->AddStartPos( &tStartPos ) == false )
			{
				bLoadResult = false;
				break;
			}
		}
	}

	if( bLoadResult )
	{
		const FLTomlTable kSummon = kToml.Table( "summon" );
		pSpec->SetDeathNPCID( kSummon.Symbol( "death_npc", 0, "MI_" ) );
		pSpec->SetWallCtrlID( kSummon.Symbol( "wall_ctrl", 0, "CI_" ) );
		pSpec->SetTransformMoverID( kSummon.Symbol( "transform_mover", 0, "MI_" ) );
	}

	kToml.ReportUnused();
	if( kToml.Ok() == false )
	{
		bLoadResult = false;
	}

	if( bLoadResult == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "EventArena %s File Load Failed." ), pszConfigFile );
	}

	return bLoadResult;
}
