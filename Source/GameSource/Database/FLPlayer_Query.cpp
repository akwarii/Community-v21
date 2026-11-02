#include "StdAfx.h"

#include "FLPlayer_Query.h"

#include "DbManager.h"
#include "FLDataBase.h"

#include "FLExpLog_Query.h"

#include "../DatabaseServer/DPCoreSrvr.h"
#include "../CommonDefine/Packet/FLPacket_Certify.h"


extern	CDPCoreSrvr g_dpCoreSrvr;

FLQuery_SavePlayer::FLQuery_SavePlayer( const DPID dpid, const DPID dpidCache, const DPID dpidUser, LPBYTE lpBuf, u_long uBufSize
									   , CMover * pMover ) 
 : FLQueryCommand_HasOverlappedPlus( dpid, dpidCache, dpidUser, lpBuf, uBufSize )/*, &m_kMover( pMover )*/ 
{ 
	m_kMover.Copy( pMover, TRUE );
}



bool FLQuery_SavePlayer::Execute( CQuery & query )
{
	const bool ret = execQuery( query );
	if( m_kMover.m_bLogout )
	{
		g_DbManager.m_AccountCacheMgr.ChangeMultiServer( m_kMover.m_szAccount, 0 );
	}

	return ret;
}


bool FLQuery_SavePlayer::execQuery( CQuery & query )
{
// 	///////// actMover
// 
// 	///////// Skill
// 
// 	///////// JobLv
// 
// 	///////// Quest
// 
// 	///////// Inventory
// 	//  	ItemContainerStruct	icsBank[3];
// 	//  	for( int k = 0 ; k < 3 ; ++k )
// 	//  		SaveBank( &m_kMover, &m_kMover.m_Bank[k], &icsBank[k] );
// 
// 	///////// Equipment
// 
// 	///////// CardCube	
// 
// 	///////// TaskBar
// 
// 	///////// SM commercial items
// 

	LOG_DB().PostQueryCommand( m_kMover.m_szAccount[ 0 ], new FLExpLog_Query( m_kMover, m_kMover.m_dwPeriodicTick == 0 ? 'O': 'P' ) );

	// BEGIN110520
	const BYTE byProgramDataSlot = GET_PLAYER_SLOT( m_kMover.m_nDBDataSlot );
	if( byProgramDataSlot < 0 || byProgramDataSlot >= MAX_CHARACTER_SLOT )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "SavePlayer(%s) - Slot Invalid:[%d]" ), m_kMover.m_szName, byProgramDataSlot );
		return true;
	}
	// END110520

	//////////////////////////////////////////////////////////////////////////
	// BEGIN110119

	CDbManager::T_CHARACTER_STR_INFO tCharacter( m_kMover, "C1" );

// 	// 1
// 
// 	// 11
// 
// 	// 21
// 
// 	// 31
// 
// 	// 41
// //	tCharacter.nRemainLP		=	0;
// 
// 	// 51
// 
// 	// 61
// 
// 	// 71
// 
// 
// 
// 	// 81
// 
// 	// 91
// 
// 	// 101
// 
// 	// 111


	/************************************************************************/
	if( m_kMover.CheckPlayerOriginStat() == false )
	{
		CDbManager::WriteFileLogCharacter( _T( "MODIFY_STAT" ), _T( "[ SAVE - INVALID DB STAT DATA. ]" ), &tCharacter );
	}
	/************************************************************************/


	if( CDbManager::DBQryCharacter( &query, &tCharacter ) == false )
	{
		return false;
	}

	if( query.Fetch() )
	{
		int nError = query.GetInt( "fError" );
		if( nError != 1 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "SavePlayer(%s) - fError:%d" ), m_kMover.m_szName, nError );
			return false;
		}
	}

//-------------------------------------------------------------------no character needed---------------------------------------------------//

	TCHAR szQuery[ MAX_QUERY_SIZE ] = { 0 };
	CDbManager::SaveHonor( &query, m_kMover.m_idPlayer, m_kMover.m_aHonorTitle, szQuery, _countof( szQuery ) );

#ifdef __SKILL_0205
	CDbManager::SaveSkill( &query, m_kMover.m_idPlayer, m_kMover.m_aJobSkill, m_kMover.m_abUpdateSkill, szQuery, _countof( szQuery ) );
#else	// __SKILL_0205
	CDbManager::SaveSkill( &query, m_kMover.m_idPlayer, m_kMover.m_aJobSkill, szQuery );
#endif	// __SKILL_0205

	CDbManager::SaveInventory( &m_kMover, &query );

	for( int nCharacterSlot = 0; nCharacterSlot < MAX_CHARACTER_SLOT; ++nCharacterSlot )
	{
		u_long uPlayerId = m_kMover.m_idPlayerBank[ nCharacterSlot ];
		if( uPlayerId != NULL_PLAYER_ID )
		{
			// BEGIN110520
			const int nDBDataSlot = nCharacterSlot + ( GET_PLAYER_PAGE( m_kMover.m_nDBDataSlot ) * MAX_CHARACTER_SLOT );

			CDbManager::SaveCharacterBank( &m_kMover, &query, uPlayerId , nDBDataSlot );
			// END110520
		}
	}

	for( int nPocket = 0; nPocket < MAX_CHARACTER_POCKET; ++nPocket )
	{
		CDbManager::SaveCharacterPocket( &m_kMover, &query, nPocket );
	}

	// Save another character's bank
	for( int i = 0; i < MAX_CHARACTER_SLOT; ++i )
	{
		if( m_kMover.m_idPlayerBank[i] != 0 && i != byProgramDataSlot )
		{
			ADDBANK_QUERYINFO info( "U1" );
			info.idPlayer		= m_kMover.m_idPlayerBank[i];
			info.dwGoldBank		= m_kMover.m_dwGoldBank[i];

			CDbManager::DBQryAddBankSave( szQuery, _countof( szQuery ), info );
			{
				query.BindParameterVarChar( SQL_PARAM_INPUT,  4290,		"$" );
				query.BindParameterVarChar( SQL_PARAM_INPUT,  215,		"$" );
				query.BindParameterVarChar( SQL_PARAM_INPUT,  215,		"$" );
				query.BindParameterInt( SQL_PARAM_INPUT,  		&info.dwGoldBank );
				query.BindParameterVarChar( SQL_PARAM_INPUT,  2000,		"$" );
				query.BindParameterVarChar( SQL_PARAM_INPUT,  7800,		"$" );
				query.BindParameterVarChar( SQL_PARAM_INPUT,  2689,		"$" );
			}

			if( FALSE == query.Exec( szQuery ) )
			{
				return false;
			}
		}
	}

	for( int nPocket = 0; nPocket < MAX_CHARACTER_POCKET; ++nPocket )
	{
		PocketParam	p;
		p.idPlayer			= m_kMover.m_idPlayer;
		p.bExpired			= m_kMover.m_Pocket.IsExpired( nPocket );
		p.tExpirationDate	= m_kMover.m_Pocket.GetExpirationDate( nPocket );


		CDbManager::MakeQueryPocket( szQuery, _countof( szQuery ), p );
		{
			query.BindParameterInt( SQL_PARAM_INPUT, &nPocket );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 4290,	"$" );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 215,	"$" );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 215,	"$" );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 2000,	"$" );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 7800,	"$" );
			query.BindParameterVarChar( SQL_PARAM_INPUT, 2689,	"$" );
			query.BindParameterInt( SQL_PARAM_INPUT, &p.bExpired );
			query.BindParameterInt( SQL_PARAM_INPUT, &p.tExpirationDate );
		}

		if( !query.Exec( szQuery ) )
		{
			return false;
		}
	}

	return true;
}

//------------------------------------------------------------------------------------------------------------------------------------------------//

bool FLQuery_LoadPlayer::Execute( CQuery & query )
{
	//u_long	idPlayer;
	DWORD	/*dwAuthKey,*/ dwBillingClass		= 0;
	char	szBankPass[5]	= { 0, };
	char	szPartyName[36]	= { 0, };
	char	szTimeGuild[15]	= { 0, };
	TAG_ENTRY tags[MAX_TAGS];

	CAr arRead( m_kDBOverlappedPlus.lpBuf, m_kDBOverlappedPlus.uBufSize );
	FLPacketAtoDB_ChannelJoinAck fromA;
	fromA.Deserialize( arRead );

	FLStrcpy( m_kDBOverlappedPlus.AccountInfo.szAccount, _countof( m_kDBOverlappedPlus.AccountInfo.szAccount ), fromA.m_kAccount.szAccount );
	FLStrcpy( m_kDBOverlappedPlus.AccountInfo.szPassword, _countof( m_kDBOverlappedPlus.AccountInfo.szPassword ), fromA.m_kAccount.szPassword );

	m_kDBOverlappedPlus.dpid		= fromA.m_kDpids.dpid;
	m_kDBOverlappedPlus.dpidCache 	= fromA.m_kDpids.dpidCache;
	m_kDBOverlappedPlus.dpidUser	= fromA.m_kDpids.dpidUser;

	//arRead >> dwAuthKey;	// o
	//arRead >> _nSlot >> idPlayer;

	//arRead >> m_kDBOverlappedPlus.dpid >> m_kDBOverlappedPlus.dpidCache >> m_kDBOverlappedPlus.dpidUser;

	//arRead >> dwPCBangClass;
	//fromA.m_kAtoDB.kDBtoA.kWtoDB.

	FLTRACE_LOG( PROGRAM_NAME, _T( "DATABASESERVER.EXE\t// JOIN_0\t// %d" ), m_kDBOverlappedPlus.dpid );

	//////////////////////////////////////////////////////////////////////////
	// BEGIN110119

	CMover Mover;
	Mover.m_idPlayer	= fromA.m_kAccount.uPlayerID;
	FLStrcpy( Mover.m_szAccount, _countof( Mover.m_szAccount ), m_kDBOverlappedPlus.AccountInfo.szAccount );

	CDbManager::T_CHARACTER_STR_INFO tCharacter( Mover, "S8" );

	if( CDbManager::DBQryCharacter( &query, &tCharacter ) == false )
	{
		return false;
	}

	// END110119
	//////////////////////////////////////////////////////////////////////////

	if( !query.Fetch() )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ Fetch Failed. Account(%s), PlayerID(%07d) ]" ), fromA.m_kAccount.szAccount, fromA.m_kAccount.uPlayerID );
		return false;
	}

	query.GetStr( "m_szName", m_kDBOverlappedPlus.AccountInfo.szPlayer, _countof( m_kDBOverlappedPlus.AccountInfo.szPlayer ) );

	// BEGIN110520
	const BYTE byDBDataSlot			= static_cast<BYTE>( query.GetInt( "playerslot" ) );
	const BYTE byProgramDataSlot	= GET_PLAYER_SLOT( byDBDataSlot );
	// END110520

	// Store the query result in temporary variables
	CMover	mover;

	// BEGIN110520
	mover.m_nDBDataSlot				= byDBDataSlot;		// Store the character's own slot number
	// END110520

	mover.m_dwPCBangClass			= fromA.m_dwPCBangClass;

	mover.m_dwIndex					= static_cast<DWORD>( query.GetInt( "m_dwIndex" ) );
	mover.InitProp();
	mover.m_idPlayer				= static_cast<u_long>( query.GetInt( "m_idPlayer" ) );

	BOOL bRefresh					= FALSE;
	if( query.GetInt( "m_idCompany" ) > 0 )
	{
		bRefresh					= TRUE;
	}

	/*GetInventory( &mover, query, m_kDBOverlappedPlus );
	GetEquipment( &mover, query, m_kDBOverlappedPlus );
	GetTaskBar( &mover, query, m_kDBOverlappedPlus );
	GetCardCube( &mover, query, m_kDBOverlappedPlus );
	GetBaseCharacter( &mover, query, m_kDBOverlappedPlus );
	GetJobLv( &mover, query, m_kDBOverlappedPlus );
	GetQuest( &mover, query, m_kDBOverlappedPlus );
	GetSMMode( &mover, query, m_kDBOverlappedPlus );
	GetSKillInfluence( &mover, query, m_kDBOverlappedPlus );*/
	// mirchang_100416 VERIFYSTRING use return value
	CDbManager::GetBaseCharacter( &mover, &query, &m_kDBOverlappedPlus );
	if( CDbManager::GetInventory( &mover, &query, &m_kDBOverlappedPlus ) == FALSE
		|| CDbManager::GetEquipment( &mover, &query, &m_kDBOverlappedPlus ) == FALSE
		|| CDbManager::GetTaskBar( &mover, &query, &m_kDBOverlappedPlus ) == FALSE
		|| CDbManager::GetQuest( &mover, &query, &m_kDBOverlappedPlus ) == FALSE
		|| CDbManager::GetSMMode( &mover, &query, &m_kDBOverlappedPlus ) == FALSE
		|| CDbManager::GetSKillInfluence( &mover, &query, &m_kDBOverlappedPlus ) == FALSE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ Get Data Failed. Account(%s), PlayerID(%07d) ]" ), fromA.m_kAccount.szAccount, fromA.m_kAccount.uPlayerID );
		return false;
	}
	// mirchang_100416

	mover.m_RTMessenger.SetState( static_cast<DWORD>( query.GetInt( "m_nMessengerState" ) ) );

	mover.m_dwReturnWorldID		= query.GetInt( "m_dwReturnWorldID" );
	mover.m_vReturnPos.x		= query.GetFloat( "m_vReturnPos_x" );
	mover.m_vReturnPos.y		= query.GetFloat( "m_vReturnPos_y" );
	mover.m_vReturnPos.z		= query.GetFloat( "m_vReturnPos_z" );

	DWORD dwPlayTime			= query.GetInt( "TotalPlayTime" );
	DWORD dwFlyTime				= 0;	//
	int nMaximumLevel			= query.GetInt( "m_nMaximumLevel" );
	query.GetStr( "m_tGuildMember", szTimeGuild, _countof( szTimeGuild ) );

	char cAuth					= query.GetChar( "m_chLoginAuthority" );
	if( cAuth == 'F' )
	{
		cAuth					= query.GetChar( "m_chAuthority" );
	}
	mover.m_dwAuthorization		= static_cast<DWORD>( cAuth );

	if( mover.m_dwAuthorization < AUTH_OBSERVER 
#ifndef __INTERNALSERVER
		|| !fromA.m_permitedIP
#endif // __INTERNALSERVER
		)
	{
		mover.m_dwAuthorization = AUTH_GENERAL;
	}

#ifdef __INTERNALSERVER
	mover.m_dwAuthorization		= AUTH_ADMINISTRATOR;
#endif // __INTERNALSERVER

	mover.m_dwMode				&= ~( EVENT_OLDBOY_MODE );
	if( query.GetInt( "last_connect" ) == 0 )
	{
		mover.m_dwMode			|= EVENT_OLDBOY_MODE;
	}
	mover.m_idGuild				= static_cast<u_long>( query.GetInt( "m_idGuild" ) );
	mover.m_idWar				= static_cast<u_long>( query.GetInt( "m_idWar" ) );

	mover.m_nEventFlag			= query.GetInt64( "dwEventFlag" );
	mover.m_dwEventTime			= static_cast<DWORD>( query.GetInt( "dwEventTime" ) );
	mover.m_dwEventElapsed		= static_cast<DWORD>( query.GetInt( "dwEventElapsed" ) );

	DWORD dwPetId				= static_cast<DWORD>( query.GetInt( "m_dwPetId" ) );
	mover.SetPetId( dwPetId );

	mover.m_nExpLog				= query.GetInt( "m_nExpLog" );
	mover.m_nAngelExpLog		= query.GetInt( "m_nAngelExpLog" );

	mover.m_nCoupon				= query.GetInt( "m_nCoupon" );

#ifdef __LAYER_1015
	mover.SetLayer( query.GetInt( "m_nLayer" ) );
#endif	// __LAYER_1015

	mover.SetCampusPoint( query.GetInt( "m_nCampusPoint" ) );
	mover.SetCampusId( query.GetInt( "idCampus" ) );
	// stat dice?
	mover.m_nRestPoint			= query.GetInt( "m_nRestPoint" );
	mover.m_tLogOut				= query.GetInt( "m_LogOutTime" );


	/************************************************************************/
	if( mover.CheckPlayerOriginStat() == false )
	{
		CDbManager::T_CHARACTER_STR_INFO CharacterStrInfo( mover, "S8" );
		FLStrcpy( CharacterStrInfo.szAccount, _countof( CharacterStrInfo.szAccount ), fromA.m_kAccount.szAccount );
		CDbManager::WriteFileLogCharacter( _T( "MODIFY_STAT" ), _T( "[ LOAD - INVALID DB STAT DATA. ]" ), &CharacterStrInfo );
	}
	/************************************************************************/

	if( !query.MoreResults() )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ Get MoreResults Failed. Account(%s), PlayerID(%07d) ]" ), fromA.m_kAccount.szAccount, fromA.m_kAccount.uPlayerID );
		return false;
	}

	u_long arrPlayerId[ MAX_CHARACTER_SLOT ] = { 0, };

	// BEGIN110520
	int arrDBDataSlot[ MAX_CHARACTER_SLOT ] = { -1, };
	const BYTE bySelectPage = GET_PLAYER_PAGE( byDBDataSlot );
	// END110520

	while( query.Fetch() )
	{
		const int nDBDataSlot		= query.GetInt( "playerslot" );

		// BEGIN110520
		if( bySelectPage != GET_PLAYER_PAGE( nDBDataSlot ) )
		{
			continue;
		}

		const int nProgramDataSlot	= GET_PLAYER_SLOT( nDBDataSlot );
		// END110520

		u_long uPlayerid			= static_cast<u_long>( query.GetInt( "m_idPlayer" ) );

		if( nProgramDataSlot < 0 || nProgramDataSlot >= MAX_CHARACTER_SLOT )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "Player Solt is Invalid. Account:[%s], DBDataSlot:[%d], ProgramDataSlot:[%d]" )
				, m_kDBOverlappedPlus.AccountInfo.szAccount, nDBDataSlot, nProgramDataSlot );
			return false;
		}
		if( byDBDataSlot == nDBDataSlot )
		{
			query.GetStr( "m_BankPw", szBankPass, _countof( szBankPass ) );
		}
		// mirchang_100416 VERIFYSTRING use return value
		if( CDbManager::GetBank( &mover, &query, &m_kDBOverlappedPlus, nProgramDataSlot ) == FALSE )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. GetBank failed. PlayerId:[%07d]" ), mover.m_idPlayer );
			return false;
		}
		// mirchang_100416

		arrPlayerId[ nProgramDataSlot ]		= uPlayerid;

		// BEGIN110520
		arrDBDataSlot[ nProgramDataSlot ]	= nDBDataSlot;
		// END110520
	}

	if( query.MoreResults() )
	{
		while( query.Fetch() )
		{
			// mirchang_100416 VERIFYSTRING use return value
			if( CDbManager::GetPocket( &mover, &query, &m_kDBOverlappedPlus ) == FALSE )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. GetPocket failed. PlayerId:[%07d]" ), mover.m_idPlayer );
				return false;
			}
			// mirchang_100416
		}
	}

	CDbManager::GetMyPartyName( &query, &m_kDBOverlappedPlus, mover.m_idPlayer, szPartyName, _countof( szPartyName ) );
	int nTags = CDbManager::SelectTag( &query, &m_kDBOverlappedPlus, mover.m_idPlayer, tags );
	CDbManager::LoadMessenger( &mover, &query );

	CDbManager::GetHonor( &mover, &query, &m_kDBOverlappedPlus );

	if( !CDbManager::GetSkill( &mover, &query, &m_kDBOverlappedPlus ) )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. GetSkill failed. PlayerId:[%07d]" ), mover.m_idPlayer );
		return false;
	}

	//////////////////////////////////////////////////////////////////////////
	// LoadInventory
	if( CDbManager::LoadInventory( &mover, &query ) == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. LoadInventory failed. PlayerId:[%07d]" ), mover.m_idPlayer );
		return false;
	}

	CDbManager::RefreshTaskBar( &mover );
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Load Bank
	for( int nPlayerSlot = 0; nPlayerSlot < MAX_CHARACTER_SLOT; ++nPlayerSlot )
	{
		u_long uPlayerId = arrPlayerId[ nPlayerSlot ];
		if( uPlayerId != NULL_PLAYER_ID )
		{
			if( CDbManager::LoadCharacterBank( &mover, &query, uPlayerId, arrDBDataSlot[ nPlayerSlot ] ) == false )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. LoadCharacterBank failed. PlayerId:[%07d], DBDataSlot:[%d]" )
					, uPlayerId, arrDBDataSlot[ nPlayerSlot ] );
				return false;
			}
		}
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Load Pocket
	for( int nPocket = 0; nPocket < MAX_CHARACTER_POCKET; ++nPocket )
	{
		if( CDbManager::LoadCharacterPocket( &mover, &query, nPocket ) == false )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "CDbManager::Join. LoadCharacterPocket failed. PlayerId:[%07d], nPocket:[%d]" )
				, mover.m_idPlayer, nPocket );
			return false;
		}
	}
	//////////////////////////////////////////////////////////////////////////

//----------------------------------------------------------------------------------------------------------------------------//
	//AddToAccountCacheMgr, szAccount, &mover 
	if( g_DbManager.GetMover_FromAccountCacheMgrA( mover, bRefresh, m_kDBOverlappedPlus.AccountInfo.szAccount, byProgramDataSlot, dwPlayTime ) == true )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ GetMover_FromAccountCacheMgrA - Can Join Failed. Account(%s), PlayerID(%07d) ]" ), fromA.m_kAccount.szAccount, fromA.m_kAccount.uPlayerID );
		return true;
	}

//----------------------------------------------------------------------------------------------------------------------------//


	// Give, delete
	BOOL bResult	= FALSE;
	bResult
		= CDbManager::SendItemtoCharacter( &mover, &query, &query, NULL, &m_kDBOverlappedPlus );
	bResult
		= CDbManager::RemoveItemtoCharacter( &mover, &query, &query, NULL, &m_kDBOverlappedPlus )
		|| bResult;

	bResult	= mover.RemoveItemIK3()
		|| bResult;
	/*
	- Problem -
	Since give/delete was performed on temporary variables,
	if that user fails to enter the world server, data
	can be lost. So this needs to be handled.
	- Solution -
	1. If there is a change due to give/delete, copy to the cache again.
	2. Store the results of the give and delete queries in separate data
	and process them in memory.
	- Currently 1, to be changed to 2 later
	*/
	if( bResult )
	{
		g_DbManager.GetMover_FromAccountCacheMgrB( mover, m_kDBOverlappedPlus.AccountInfo.szAccount, byProgramDataSlot );
	}

	LOG_DB().PostQueryCommand( mover.m_szAccount[ 0 ], new FLExpLog_Query( mover, 'I' ) );


	CDbManager::SendJoin( &mover, &m_kDBOverlappedPlus, fromA.m_kAccount.dwAuthKey, dwBillingClass, szPartyName, szBankPass, dwPlayTime, dwFlyTime, nMaximumLevel, nTags, tags, szTimeGuild, fromA.m_tmBirthDate );

	g_dpCoreSrvr.SendMemberTime( mover.m_idPlayer, szTimeGuild );

	//////////////////////////////////////////////////////////////////////////
	// TODO Send teleport map registration point data
	CDbManager::SelectTeleportMapPointList( &query, fromA.m_kAccount.uPlayerID, &m_kDBOverlappedPlus );
	//////////////////////////////////////////////////////////////////////////

	return true;
}
