// SecretRoom.cpp: implementation of the CSecretRoom class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "SecretRoom.h"
#include "FLTable.h"
#include "FLToml.h"

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
extern	CGuildMng	g_GuildMng;
#include "worldmng.h"
extern	CWorldMng	g_WorldMng;
#include "Tax.h"		//sun: 12, tax
#endif // __WORLDSERVER


//sun: 12, Secret Room
//////////////////////////////////////////////////////////////////////
// Overall Secret Room management
//////////////////////////////////////////////////////////////////////
CSecretRoomMng::CSecretRoomMng()
{
	m_mapSecretRoomContinent.insert(std::make_pair( CONT_EAST, new CSecretRoomContinent(CONT_EAST) ) );
	m_mapSecretRoomContinent.insert(std::make_pair( CONT_WEST, new CSecretRoomContinent(CONT_WEST) ) );

	m_nState = SRMNG_CLOSE;
	m_dwRemainTime = 0;

#ifdef __CLIENT
	m_pSRCont = NULL;
#endif // __CLIENT
#ifdef __WORLDSERVER
	m_dwLineUpTime = m_dwEntranceTime = m_dwWarWaitTime = m_dwWarTime = m_dwCloseWaitTime = 0;
#endif // __WORLDSERVER
}

CSecretRoomMng::~CSecretRoomMng()
{
	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		if( it->second )
			SAFE_DELETE( it->second );
	}
}

CSecretRoomMng* CSecretRoomMng::GetInstance( void )
{
	static CSecretRoomMng sSecretRoomMng;
	return &sSecretRoomMng;
}

BYTE CSecretRoomMng::GetContinent( CMover* pMover )
{
	return CContinent::GetInstance()->GetArea( pMover );
}

BOOL CSecretRoomMng::IsInTheSecretRoom( CMover* pMover )
{
	CWorld* pWorld = pMover->GetWorld();
	if( pWorld && pWorld->GetID() >= WI_DUNGEON_SECRET_1 && pWorld->GetID() <= WI_DUNGEON_SECRET_L )
		return TRUE;

	return FALSE;
}

#ifdef __WORLDSERVER
// The secret room settings (SecretRoom/SecretRoom.toml) and monsters (SecretRoom/Monsters.csv: NORMAL, MIDBOSS, BOSS rows, in spawn order).
// A file that does not load or a bad value is logged and asserts, as the old script did.
BOOL CSecretRoomMng::LoadScript()
{
	const char szFile[]			= "SecretRoom/SecretRoom.toml";
	const char szMonsterFile[]	= "SecretRoom/Monsters.csv";

	m_mapMonsterNum.insert( make_pair( MONSTER_NORMAL, 0 ) );
	m_mapMonsterNum.insert( make_pair( MONSTER_MIDBOSS, 0 ) );
	m_mapMonsterNum.insert( make_pair( MONSTER_BOSS, 0 ) );

	FLToml kToml;
	bool bOk = kToml.Load( szFile );
	if( bOk )
	{
		const char* const aszNeed[] = { "min_guild_level", "min_member_level", "min_penya", "min_guilds", "max_guilds", "min_members", "max_members",
			"cancel_return_rate", "dropout_return_rate", "monsters_per_second", "line_up_minutes", "entrance_seconds", "war_wait_minutes", "war_minutes",
			"close_wait_seconds", "open" };
		for( const char* szKey : aszNeed )
			kToml.Need( szKey );

		m_nMinGuildLevel		= kToml.Int( "min_guild_level" );
		m_nMinGuildMemberLevel	= kToml.Int( "min_member_level" );
		m_nMinPenya				= kToml.Int( "min_penya" );
		m_nMinGuildNum			= kToml.Int( "min_guilds" );
		m_nMaxGuildNum			= kToml.Int( "max_guilds" );
		m_nMinGuildMemberNum	= kToml.Int( "min_members" );
		m_nMaxGuildMemberNum	= kToml.Int( "max_members" );
		m_nCancelReturnRate		= kToml.Int( "cancel_return_rate" );
		m_nDropoutReturnRate	= kToml.Int( "dropout_return_rate" );
		m_nMonsterGenNum		= kToml.Int( "monsters_per_second" );

		m_dwLineUpTime		= static_cast<DWORD>( kToml.Int( "line_up_minutes" ) ) * 60 * 1000;
		m_dwEntranceTime	= static_cast<DWORD>( kToml.Int( "entrance_seconds" ) ) * 1000;
		m_dwWarWaitTime		= static_cast<DWORD>( kToml.Int( "war_wait_minutes" ) ) * 60 * 1000;
		m_dwWarTime			= static_cast<DWORD>( kToml.Int( "war_minutes" ) ) * 60 * 1000;
		m_dwCloseWaitTime	= static_cast<DWORD>( kToml.Int( "close_wait_seconds" ) ) * 1000;

		if( kToml.Has( "open" ) )
			bOk = m_kOpenTime.Read( kToml.Table( "open" ), szFile ) && bOk;

		kToml.ReportUnused();
		bOk = kToml.Ok() && bOk;
	}

	FLTable kMonsters;
	if( kMonsters.Load( szMonsterFile, { { "type", FLColumn::STRING }, { "monster", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "count", FLColumn::INT },
		{ "aggressive", FLColumn::BOOL }, { "x1", FLColumn::INT }, { "z1", FLColumn::INT }, { "x2", FLColumn::INT }, { "z2", FLColumn::INT }, { "y", FLColumn::INT } } ) )
	{
		for( const FLRow& kRow : kMonsters )
		{
			__SECRETROOM_MONSTER srMonster;
			srMonster.dwId	= static_cast<DWORD>( kRow.Symbol( "monster", static_cast<int>( NULL_ID ) ) );
			srMonster.nNum	= kRow.Int( "count" );
			srMonster.bRed	= kRow.Bool( "aggressive" ) ? TRUE : FALSE;
			srMonster.x1	= kRow.Int( "x1" );
			srMonster.z1	= kRow.Int( "z1" );
			srMonster.x2	= kRow.Int( "x2" );
			srMonster.z2	= kRow.Int( "z2" );
			srMonster.y		= kRow.Int( "y" );

			const std::string strType = kRow.String( "type" );
			int nType = 0;
			if( strType == "NORMAL" )			{ nType = MONSTER_NORMAL;	m_vecNormalMonster.push_back( srMonster ); }
			else if( strType == "MIDBOSS" )		{ nType = MONSTER_MIDBOSS;	m_vecMidBossMonster.push_back( srMonster ); }
			else if( strType == "BOSS" )		{ nType = MONSTER_BOSS;		m_vecBossMonster.push_back( srMonster ); }
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "[ %s row %d type: unknown type (%s), expected NORMAL, MIDBOSS or BOSS ]" ), szMonsterFile, static_cast<int>( kRow.Index() ) + 1, strType.c_str() );
				bOk = false;
				continue;
			}
			m_mapMonsterNum.find( nType )->second += srMonster.nNum;
		}
	}
	else
		bOk = false;

	if( bOk == false )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD THE SECRET ROOM. FILE_NAME:(%s, %s) ]" ), szFile, szMonsterFile );
		FLASSERT(0);
	}
	return bOk ? TRUE : FALSE;
}

int CSecretRoomMng::GetSecondsToOpen( time_t tNow ) const
{
	return FLWeeklySchedule::SecondsUntil( std::vector<FLWeeklyTime>( 1, m_kOpenTime ), tNow );
}

void CSecretRoomMng::Process()
{
	DWORD dwTick = GetTickCount();

	switch( m_nState )		// Handling when moving from the current State to the next State; m_nState is the current State
	{
		case SRMNG_CLOSE:
			{
				if( CheckOpenTime() )
					SecretRoomOpen();
			}
			break;

		case SRMNG_OPEN :
			{
				m_nState = SRMNG_LINEUP;
				m_dwRemainTime = dwTick + m_dwLineUpTime;

				std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
				for( ; it!=m_mapSecretRoomContinent.end(); it++ )
				{
					CSecretRoomContinent* pSRCont = it->second;
					if( pSRCont && pSRCont->m_nState == SRCONT_OPEN )
					{
						for( DWORD i=0; i<pSRCont->m_vecSecretRoomTender.size(); i++ )
						{
							CGuild* pGuild  = g_GuildMng.GetGuild( pSRCont->m_vecSecretRoomTender[i].dwGuildId );
							if( pGuild )
							{
								// Auto-register the guild master if not registered
								/*
								BOOL bLineUpMaster = FALSE;
								for( int j=0; j<pSRCont->m_vecSecretRoomTender[i].vecLineUpMember.size(); j++ )
								{
									if( pSRCont->m_vecSecretRoomTender[i].vecLineUpMember[j] == pGuild->m_idMaster )
									{
										bLineUpMaster = TRUE;
										break;
									}
								}
								if( !bLineUpMaster )
								{
									pSRCont->m_vecSecretRoomTender[i].vecLineUpMember.push_back( pGuild->m_idMaster );
									// Update in DB
									g_dpDBClient.SendSecretRoomInsertLineUpToDB( pSRCont->m_nContinent, pSRCont->m_vecSecretRoomTender[i] );
								}
								*/
								FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
								if( IsValidObj( pUserTemp ) )
									SendNowState( pUserTemp, m_nState, m_dwRemainTime - GetTickCount() );
							}
						}
					}
				}
			}
			break;

		case SRMNG_LINEUP :
			{
				if( m_dwRemainTime < dwTick )
				{
					m_nState = SRMNG_ENTRANCE;
					m_dwRemainTime = dwTick + m_dwEntranceTime;

					std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
					for( int nContCount=0; it!=m_mapSecretRoomContinent.end(); it++, nContCount++ )
					{
						if( it->second )
						{
							it->second->SetSecretRoomWorld( nContCount );
						}
					}
					SendNowStateAllMember();
				}
			}
			break;

		case SRMNG_ENTRANCE :
			{
				if( m_dwRemainTime < dwTick )
				{
					m_nState = SRMNG_WARWAIT;
					m_dwRemainTime = dwTick + m_dwWarWaitTime;
					SendNowStateAllMember();
				}
			}
			break;

		case SRMNG_WARWAIT :
			{
				if( m_dwRemainTime < dwTick )
				{
					m_nState = SRMNG_WAR;
					m_dwRemainTime = 0;
					SendNowStateAllMember();
				}
			}
			break;

		case SRMNG_WAR :
			{
				int nCloseConut = 0;
				std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
				for( ; it != m_mapSecretRoomContinent.end(); it++ )
				{
					if( it->second && it->second->m_nState == SRCONT_CLOSE )
					{
						nCloseConut++;
					}
					else
						it->second->Process( dwTick );
				}

				if( (DWORD)( nCloseConut ) >= m_mapSecretRoomContinent.size() )
				{
					m_nState = SRMNG_CLOSE;
					m_dwRemainTime = 0;
					SendNowStateAllMember();
					g_DPCoreClient.SendCaption( prj.GetText( TID_GAME_SECRETROOM_ALLCLOSE ) );
					g_dpDBClient.SendSecretRoomClosed();
				}
			}
			break;
	}
}

// Is it a guild that can bid?
BOOL CSecretRoomMng::IsPossibleGuild( FLWSUser* pUser )
{
	CGuild* pGuild = pUser->GetGuild();
	if( pGuild && pGuild->m_nLevel >= m_nMinGuildLevel )
		return TRUE;

	return FALSE;
}

// Is it the guild master?
BOOL CSecretRoomMng::IsGuildMaster( FLWSUser* pUser )
{
	CGuild* pGuild = pUser->GetGuild();
	if( pGuild && pGuild->IsMaster( pUser->m_idPlayer ) )
		return TRUE;

	return FALSE;
}

// Is it a guild that bid on another continent?
BOOL CSecretRoomMng::IsOtherTenderGuild( FLWSUser* pUser )
{
	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		if( it->first != GetContinent( (CMover*)pUser ) )
			if( it->second && it->second->GetTenderGuild( pUser->m_idGuild ) != NULL_ID )
				return TRUE;
	}

	return FALSE;
}

// Send the current Secret Room progress state to that user.
void CSecretRoomMng::SendNowState( FLWSUser* pUser, int nState, DWORD dwRemainTime )
{
	pUser->AddSecretRoomMngState( nState, dwRemainTime );
}

// Send the current Secret Room progress state to all users who applied.
void CSecretRoomMng::SendNowStateAllMember( BYTE nCont, int nState, DWORD dwRemainTime )
{
	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		if( nCont != CONT_NODATA && it->first != nCont )
			continue;

		CSecretRoomContinent* pSRCont = it->second;
		if( pSRCont )
		{
			for( DWORD i=0; i<pSRCont->m_vecSecretRoomTender.size(); i++ )
			{
				for( DWORD j=0; j<pSRCont->m_vecSecretRoomTender[i].vecLineUpMember.size(); j++ )
				{
					if( nState && pSRCont->m_vecSecretRoomTender[i].nWarState == MONSTER_FAILED )
						continue;

					FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pSRCont->m_vecSecretRoomTender[i].vecLineUpMember[j] );
					if( IsValidObj( pUserTemp ) )
					{
						if( nState )
							SendNowState( pUserTemp, nState, dwRemainTime );
						else
							SendNowState( pUserTemp, m_nState, m_dwRemainTime - GetTickCount() );
					}
				}
			}
		}
	}
}

// When an eligible user logs in, send the current progress state.
void CSecretRoomMng::GetAllInfo( FLWSUser* pUser )
{
	if( m_nState == SRMNG_CLOSE )
	{
		SendNowState( pUser, m_nState, 0 );
		return;
	}

	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		CSecretRoomContinent* pSRCont = it->second;
		if( pSRCont )
		{
			int nIndex = pSRCont->GetTenderGuild( pUser->m_idGuild );
			if( m_nState == SRMNG_LINEUP )
			{
				if( nIndex != NULL_ID && IsGuildMaster( pUser ) )
					SendNowState( pUser, m_nState, m_dwRemainTime - GetTickCount() );
			}
			else if( pSRCont->IsLineUpMember( pUser ) )
			{
				if( m_nState != SRMNG_WAR )
					SendNowState( pUser, m_nState, m_dwRemainTime - GetTickCount() );
				else if( pSRCont->m_vecSecretRoomTender[nIndex].nWarState == MONSTER_FAILED )
					SendNowState( pUser, SRCONT_CLOSE, 0 );
				else
				{
					SendNowState( pUser, pSRCont->m_nState, pSRCont->m_dwRemainTime - GetTickCount() );
					pSRCont->UpdateInfoToMember( pUser, SECRETROOM_GUILDLIST );
					return;
				}
			}
		}
	}
}

// Is it open time?
BOOL CSecretRoomMng::CheckOpenTime()
{
	return m_kOpenTime.IsNowSecond( time( NULL ) ) ? TRUE : FALSE;
}

// Open the Secret Room of every continent.
void CSecretRoomMng::SecretRoomOpen()
{
	if( !g_eLocal.GetState( EVE_SECRETROOM ) )
		return;

	if( m_nState != SRMNG_CLOSE )
		return;

	BOOL bOpen = FALSE;

	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		CSecretRoomContinent* pSRCont = it->second;
		if( !pSRCont || pSRCont->m_vecSecretRoomTender.size() < (DWORD)( m_nMinGuildNum ) )
			continue;

		CString strTemp;
		strTemp.Format( prj.GetText( TID_GAME_SECRETROOM_CONTOPEN ), (LPCTSTR)( CContinent::GetInstance()->GetContinentName( it->first ) ) );
		g_DPCoreClient.SendCaption( strTemp );

		bOpen = TRUE;
		pSRCont->SecretRoomContOpen();
	}

	if( !bOpen )
	{
		g_DPCoreClient.SendCaption( prj.GetText( TID_GAME_SECRETROOM_NOTOPEN ) );
		return;
	}

	m_nState = SRMNG_OPEN;
}

void CSecretRoomMng::SetTenderOpenWnd( FLWSUser* pUser )
{
	if( m_nState != SRMNG_CLOSE )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDER );
		return;
	}

	if( !IsGuildMaster( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISNOTGUILDMASTER );
		return;
	}

	if( !IsPossibleGuild( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_LOWGUILDLEVEL );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	int nTenderPenya = 0;
	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont )
	{
		int nIndex = pSRCont->GetTenderGuild( pUser->m_idGuild );
		if( nIndex != NULL_ID )
			nTenderPenya = pSRCont->m_vecSecretRoomTender[nIndex].nPenya;
	}

	pUser->AddSecretRoomTenderOpenWnd( nTenderPenya );
}

// Bid application
void CSecretRoomMng::SetTender( FLWSUser* pUser, int nPenya )
{
	if( m_nState != SRMNG_CLOSE )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDER );
		return;
	}

	if( !IsGuildMaster( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISNOTGUILDMASTER );
		return;
	}

	if( !IsPossibleGuild( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_LOWGUILDLEVEL );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;

	if( pSRCont )
		pSRCont->SetContTender( pUser, nPenya );
}

// Bid cancellation
void CSecretRoomMng::SetTenderCancelReturn( FLWSUser* pUser )
{
	if( m_nState != SRMNG_CLOSE )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDERCANCEL );
		return;
	}

	if( !IsGuildMaster( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISNOTGUILDMASTER );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont )
		pSRCont->SetContTenderCancelReturn( pUser );
}

// Send info when the participant composition window is opened.
void CSecretRoomMng::SetLineUpOpenWnd( FLWSUser* pUser )
{
	if( m_nState != SRMNG_LINEUP )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOLINEUP );
		return;
	}

	if ( !IsGuildMaster( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISNOTGUILDMASTER );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont && pSRCont->m_nState == SRCONT_OPEN )
	{
		int nIndex = pSRCont->GetTenderGuild( pUser->m_idGuild );
		if( nIndex != NULL_ID )
			pUser->AddSecretRoomLineUpOpenWnd( pSRCont->m_vecSecretRoomTender[nIndex].vecLineUpMember );
		else
			pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDERGUILD, "\"%s\"", (LPCTSTR)( CContinent::GetInstance()->GetContinentName( nCont ) ) );
	}
	else
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTOPENCONT, "\"%s\"", (LPCTSTR)( CContinent::GetInstance()->GetContinentName( nCont ) ) );
}

// Participant composition application
void CSecretRoomMng::SetLineUp( FLWSUser* pUser, std::vector<DWORD> vecLineUpMemeber )
{
	if( m_nState != SRMNG_LINEUP )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOLINEUP );
		return;
	}

	if ( !IsGuildMaster( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISNOTGUILDMASTER );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont && pSRCont->m_nState == SRCONT_OPEN )
		pSRCont->SetContLineUp( pUser, vecLineUpMemeber );
	else
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTOPENCONT, "\"%s\"", (LPCTSTR)( CContinent::GetInstance()->GetContinentName( nCont ) ) );

}

// Bid status info
void CSecretRoomMng::GetTenderView( FLWSUser* pUser )
{
	if( m_nState != SRMNG_CLOSE )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDERVIEW );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont )
	{
		int nTenderPenya = 0;
		int nRanking = 0;
		int nIndex = pSRCont->GetTenderGuild( pUser->m_idGuild );
		if( nIndex != NULL_ID )
		{
			nTenderPenya = pSRCont->m_vecSecretRoomTender[nIndex].nPenya;
			nRanking = nIndex + 1;
		}

		const time_t t = static_cast<time_t>( GetSecondsToOpen( time( NULL ) ) );

		pUser->AddSecretRoomTenderView( nTenderPenya, nRanking, t, pSRCont->m_vecSecretRoomTender );
	}
}

// Teleport to the Secret Room of that continent.
void CSecretRoomMng::SetTeleportSecretRoom( FLWSUser* pUser )
{
	if( m_nState != SRMNG_ENTRANCE && m_nState != SRMNG_WARWAIT && m_nState != SRMNG_WAR )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOENTRANCE );
		return;
	}

	BYTE nCont = GetContinent( (CMover*)pUser );
	if( nCont == CONT_NODATA )
		return;

	CSecretRoomContinent* pSRCont = m_mapSecretRoomContinent.find(nCont)->second;
	if( pSRCont && pSRCont->m_nState != SRCONT_CLOSE )
		pSRCont->SetTeleportSecretRoomCont( pUser );
	else
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTOPENCONT, "\"%s\"", (LPCTSTR)( CContinent::GetInstance()->GetContinentName( nCont ) ) );
}

void CSecretRoomMng::SetSecretRoomKill( DWORD dwWorldId, DWORD dwMonsterId )
{
	if( m_nState != SRMNG_WAR )
		return;

	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		CSecretRoomContinent* pSRCont = it->second;
		if( pSRCont )
			pSRCont->SetSecretRoomContKill( dwWorldId, dwMonsterId );
	}
}

void CSecretRoomMng::SetFailGuild( FLWSUser* pUser )
{
	if( m_nState != SRMNG_WAR )
		return;

	if( !IsValidObj( pUser ) )
		return;

	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		CSecretRoomContinent* pSRCont = it->second;
		if( pSRCont && pSRCont->m_nState == SRCONT_WAR )
			pSRCont->SetContFailGuild( pUser->m_idGuild );
	}
}

D3DXVECTOR3 CSecretRoomMng::GetRevivalPos( FLWSUser* pUser )
{
	if( !IsValidObj( pUser ) )
		return CContinent::GetInstance()->GetRevivalPos( CONT_NODATA );

	std::map<BYTE, CSecretRoomContinent*>::iterator it = m_mapSecretRoomContinent.begin();
	for( ; it!=m_mapSecretRoomContinent.end(); it++ )
	{
		CSecretRoomContinent* pSRCont = it->second;
		if( pSRCont && pSRCont->IsLineUpMember( pUser ) )
			return CContinent::GetInstance()->GetRevivalPos( pSRCont->m_nContinent );
	}

	return CContinent::GetInstance()->GetRevivalPos( CONT_NODATA );
}
#endif // __WORLDSERVER


//////////////////////////////////////////////////////////////////////
// Secret Room management per continent
//////////////////////////////////////////////////////////////////////

CSecretRoomContinent::CSecretRoomContinent( BYTE nCont )
{
	m_nState = SRCONT_CLOSE;
	m_dwRemainTime = 0;
	m_nContinent = nCont;
#ifdef __WORLDSERVER
	m_nFailedGuild = 0;
#endif // __WORLDSERVER
}

CSecretRoomContinent::~CSecretRoomContinent()
{

}

int CSecretRoomContinent::GetTenderGuild( DWORD dwGuildId )
{
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].dwGuildId == dwGuildId )
			return i;
	}

	return NULL_ID;
}

#ifdef __WORLDSERVER
void CSecretRoomContinent::Process( DWORD dwTick )
{
	switch( m_nState )
	{
		case SRCONT_CLOSE :
			break;

		case SRCONT_OPEN :
			{
				UpdateInfoToAllMember( SECRETROOM_GUILDLIST );
				m_nState = SRCONT_WAR;
				m_dwRemainTime = dwTick + CSecretRoomMng::GetInstance()->m_dwWarTime;
				CSecretRoomMng::GetInstance()->SendNowStateAllMember( m_nContinent, m_nState, m_dwRemainTime - dwTick );

				// Eliminate guilds whose guild master has not entered.
				/*
				for( int i=0; i<m_vecSecretRoomTender.size(); i++ )
				{
					CGuild* pGuild = g_GuildMng.GetGuild( m_vecSecretRoomTender[i].dwGuildId );
					if( pGuild )
					{
						FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
						if( IsValidObj( pUserTemp ) && pUserTemp->GetWorld() &&
							pUserTemp->GetWorld()->GetID() == m_vecSecretRoomTender[i].dwWorldId )
							continue;

						SetContFailGuild( pGuild->GetGuildId() );
					}
				}
				*/
			}
			break;

		case SRCONT_WAR :
			{
				if( m_dwRemainTime < dwTick || (DWORD)( m_nFailedGuild ) >= m_vecSecretRoomTender.size() )
				{
					CString strTemp;
					strTemp.Format( prj.GetText( TID_GAME_SECRETROOM_NOWINNER ), (LPCTSTR)( CContinent::GetInstance()->GetContinentName( m_nContinent ) ) );
					g_DPCoreClient.SendCaption( strTemp );
					SetContCloseWait();
				}
				else
				{
					ProcessInGuildMaster();		// Check whether the guild master is in that Secret Room and eliminate if not!!!
					CreateMonster();
				}
			}
			break;

		case SRCONT_CLOSEWAIT :
			{
				if( m_dwRemainTime < dwTick )
					SetContClose();
			}
			break;
	}
}

BOOL CSecretRoomContinent::IsLineUpMember( FLWSUser* pUser )
{
	int nIndex = GetTenderGuild( pUser->m_idGuild );
	if( nIndex == NULL_ID )
		return FALSE;

	for( DWORD i=0; i<m_vecSecretRoomTender[nIndex].vecLineUpMember.size(); i++ )
	{
		if( m_vecSecretRoomTender[nIndex].vecLineUpMember[i] == pUser->m_idPlayer )
			return TRUE;
	}

	return FALSE;
}

void CSecretRoomContinent::SetContTender( FLWSUser* pUser, int nPenya )
{
	if( CSecretRoomMng::GetInstance()->IsOtherTenderGuild( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISOTHERCONT );
		return;
	}

	if( nPenya < CSecretRoomMng::GetInstance()->m_nMinPenya )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_TRYMOREPENYA );
		return;
	}

	// Prepare to log
	LogItemInfo aLogItem;
	FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "h" );
	FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), pUser->GetName() );
	FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "SECRETROOM" );
	aLogItem.WorldId = pUser->GetWorld()->GetID();
	FLSPrintf( aLogItem.kLogItem.szItemName, _countof( aLogItem.kLogItem.szItemName ), "%d", ITEM_INDEX( 12, II_GOLD_SEED1 ) );
	aLogItem.Gold = pUser->GetGold();

	int nIndex = GetTenderGuild( pUser->m_idGuild );
	// Guild bidding for the first time

	if( nIndex == NULL_ID )
	{
		if( pUser->CheckUserGold( nPenya, false ) == false )
		{
			pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENOUGHPENYA );
			return;
		}

		pUser->AddGold( -nPenya );
		__SECRETROOM_TENDER srTender;
		srTender.dwGuildId = pUser->m_idGuild;
		srTender.nPenya = nPenya;

		m_vecSecretRoomTender.push_back( srTender );
		// Insert into DB
		g_dpDBClient.SendSecretRoomInsertToDB( m_nContinent, srTender );
		pUser->AddDefinedText( TID_GAME_SECRETROOM_TENDERCOMPLETE );
		// Log
		aLogItem.Gold2 = pUser->GetGold();
		aLogItem.Gold_1 = -nPenya;
	}
	else	// Guild that has already bid
	{
		if( m_vecSecretRoomTender[nIndex].nPenya < nPenya )
		{
			// If the held Penya is insufficient
			if( pUser->CheckUserGold( nPenya - m_vecSecretRoomTender[nIndex].nPenya, false ) == false )
			{
				pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENOUGHPENYA );
				return;
			}
			else
			{
				pUser->AddGold( m_vecSecretRoomTender[nIndex].nPenya - nPenya );
				m_vecSecretRoomTender[nIndex].nPenya = nPenya;
				// Update in DB
				g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, m_vecSecretRoomTender[nIndex], 'T' );
				pUser->AddDefinedText( TID_GAME_SECRETROOM_TENDERCOMPLETE );
				// Log
				FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "SECRETROOM_ADD" );
				aLogItem.Gold2 = pUser->GetGold();
				aLogItem.Gold_1 = m_vecSecretRoomTender[nIndex].nPenya - nPenya;
			}
		}
		else
		{
			pUser->AddDefinedText( TID_GAME_SECRETROOM_TRYMOREPENYA );
			return;
		}
	}

	g_DPSrvr.OnLogItem( aLogItem );

	SortTenderGuild();
}
/*
struct TenderCompare :	public binary_function< __SECRETROOM_TENDER, __SECRETROOM_TENDER, bool>
{
	bool operator() ( const __SECRETROOM_TENDER & lhs, const __SECRETROOM_TENDER & rhs )	const
	{
		return ( lhs.nPenya > rhs.nPenya );
	}
};*/

void CSecretRoomContinent::SortTenderGuild()
{
	// Sort by bid amount

	if( m_vecSecretRoomTender.size() < 2 )
		return;
	for( DWORD i=0; i<m_vecSecretRoomTender.size()-1; i++ )
	{
		for( DWORD j=0; j<m_vecSecretRoomTender.size()-i-1; j++ )
		{
			if( m_vecSecretRoomTender[j].nPenya < m_vecSecretRoomTender[j+1].nPenya )
			{
				__SECRETROOM_TENDER temp = m_vecSecretRoomTender[j];
				m_vecSecretRoomTender[j] = m_vecSecretRoomTender[j+1];
				m_vecSecretRoomTender[j+1] = temp;
			}
		}
	}
}

void CSecretRoomContinent::SetContTenderCancelReturn( FLWSUser* pUser )
{
	int nIndex = GetTenderGuild( pUser->m_idGuild );
	if( nIndex == NULL_ID )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOTENDERGUILD, "\"%s\"", (LPCTSTR)( CContinent::GetInstance()->GetContinentName( m_nContinent ) ) );
		return;
	}

	int nPenya = m_vecSecretRoomTender[nIndex].nPenya;
	nPenya	= (int)( nPenya - ( nPenya * static_cast<float>(CSecretRoomMng::GetInstance()->m_nCancelReturnRate/100.0f) ) );

	if( pUser->CheckUserGold( nPenya, true ) == false )
	{
		pUser->AddDefinedText( TID_GAME_LACKSPACE );
		return;
	}

	// Prepare to log
	LogItemInfo aLogItem;
	FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "h" );
	FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), pUser->GetName() );
	FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "SECRETROOM_CANCEL" );
	aLogItem.WorldId = pUser->GetWorld()->GetID();
	FLSPrintf( aLogItem.kLogItem.szItemName, _countof( aLogItem.kLogItem.szItemName ), "%d", ITEM_INDEX( 12, II_GOLD_SEED1 ) );
	aLogItem.Gold = pUser->GetGold();

	// Update in DB - 'C'
	g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, m_vecSecretRoomTender[nIndex], 'C' );
	m_vecSecretRoomTender.erase( remove( m_vecSecretRoomTender.begin(), m_vecSecretRoomTender.end(), pUser->m_idGuild ) );
	pUser->AddGold( nPenya );
	pUser->AddDefinedText( TID_GAME_SECRETROOM_CANCELRETURN, "%d", nPenya );

	//Log
	aLogItem.Gold2 = pUser->GetGold();
	aLogItem.Gold_1 = nPenya;
	g_DPSrvr.OnLogItem( aLogItem );
}

void CSecretRoomContinent::SetContLineUp( FLWSUser* pUser, std::vector<DWORD> vecLineUpMember )
{
	int nIndex = GetTenderGuild( pUser->m_idGuild );
	if( nIndex == NULL_ID )
		return;

	if( ( (int)( vecLineUpMember.size() ) < CSecretRoomMng::GetInstance()->m_nMinGuildMemberNum)
		|| ( (int)( vecLineUpMember.size() ) > CSecretRoomMng::GetInstance()->m_nMaxGuildMemberNum) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_LINEUPMINMAX );
		return;
	}

	BOOL bMaster = FALSE;
	for( DWORD i=0; i<vecLineUpMember.size(); i++ )
	{
		FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( vecLineUpMember[i] );
		if( !IsValidObj( pUserTemp ) || pUserTemp->m_nLevel < CSecretRoomMng::GetInstance()->m_nMinGuildMemberLevel )
		{
			pUser->AddDefinedText( TID_GAME_SECRETROOM_LOWMEMBERLEVEL, "%d", CSecretRoomMng::GetInstance()->m_nMinGuildMemberLevel );
			return;
		}

		if( CSecretRoomMng::GetInstance()->IsGuildMaster( pUserTemp ) )
			bMaster = TRUE;
	}

	if( !bMaster )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOGUILDMASTER );
		return;
	}

	m_vecSecretRoomTender[nIndex].vecLineUpMember = vecLineUpMember;
	pUser->AddDefinedText( TID_GAME_SECRETROOM_LINEUPCOMPLETE );
	// Save participant list to DB - delete the previously saved list and Insert anew.
	g_dpDBClient.SendSecretRoomInsertLineUpToDB( m_nContinent, m_vecSecretRoomTender[nIndex] );
}

void CSecretRoomContinent::SecretRoomContOpen()
{
	m_nState = SRCONT_OPEN;

	std::vector<__SECRETROOM_TENDER>::iterator it = m_vecSecretRoomTender.begin();
	for( int nCount=1; it!=m_vecSecretRoomTender.end(); nCount++ )
	{
		// Handle guilds pushed out of the ranking
		if( nCount > CSecretRoomMng::GetInstance()->m_nMaxGuildNum )
		{
			CGuild* pGuild = g_GuildMng.GetGuild( (*it).dwGuildId );
			if( pGuild )
			{
				// Send by mail
				int nPenya = (*it).nPenya;
				nPenya	= (int)( nPenya - ( nPenya * static_cast<float>(CSecretRoomMng::GetInstance()->m_nDropoutReturnRate/100.0f) ) );
				FLItemElem itemElem;
				char szTitle[256] = {0,};
				char szSub[1024] = {0,};
				FLSPrintf( szTitle, _countof( szTitle ), prj.GetText( TID_GAME_SECRETROOM_RETURNPENYA_POST_TITLE ) );
				FLSPrintf( szSub, _countof( szSub ), prj.GetText( TID_GAME_SECRETROOM_RETURNPENYA_POST_SUBSTANCE ) );
				g_dpDBClient.SendQueryPostMail( pGuild->m_idMaster, 0, itemElem, nPenya, szTitle, szSub );

				// If the guild master is currently online, output a system message
				FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
				if( IsValidObj( pUserTemp ) )
					pUserTemp->AddDefinedText( TID_GAME_SECRETROOM_TENDERFAILED );
			}
			// Update in DB - 'F'
			g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, (*it), 'F' );
			it	= m_vecSecretRoomTender.erase( it );
		}
		else // If ranked, prepare the list of monsters to spawn in each Secret Room.
		{
			(*it).nWarState = MONSTER_NORMAL;
			(*it).vecMonster.assign( CSecretRoomMng::GetInstance()->m_vecNormalMonster.begin(), CSecretRoomMng::GetInstance()->m_vecNormalMonster.end() );
			it++;
		}
	}
}

void CSecretRoomContinent::SetSecretRoomWorld( int nContCount )
{
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		DWORD dwWorldId = WI_DUNGEON_SECRET_1 + i + (CSecretRoomMng::GetInstance()->m_nMaxGuildNum*nContCount);
		if( dwWorldId <= WI_DUNGEON_SECRET_L )
		{
			m_vecSecretRoomTender[i].dwWorldId = dwWorldId;

			CGuild* pGuild = g_GuildMng.GetGuild( m_vecSecretRoomTender[i].dwGuildId );
			if( pGuild )
			{
				FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
				if( IsValidObj( pUserTemp ) )
					CSecretRoomMng::GetInstance()->SendNowState( pUserTemp, SRCONT_CLOSE, 0 );
			}
		}
	}
}

void CSecretRoomContinent::SetTeleportSecretRoomCont( FLWSUser* pUser )
{
	int nIndex = GetTenderGuild( pUser->m_idGuild );
	if( nIndex == NULL_ID )
		return;

	if( !IsLineUpMember( pUser ) )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOLINEUPMEMBER );
		return;
	}

	// Defeated guild
	if( m_vecSecretRoomTender[nIndex].nWarState == MONSTER_FAILED )
	{
		pUser->AddDefinedText( TID_GAME_SECRETROOM_ISLOSTGUILD );
		return;
	}

	// When it is a boss mob
	if( m_vecSecretRoomTender[nIndex].nWarState == MONSTER_BOSS )
		SetTeleportBossRoom( pUser, nIndex );
	else
		SetTeleportNormalRoom( pUser, nIndex );

	// Remove buffs
	pUser->RemoveCommonBuffs();

	// Leave party
	if( pUser->GetPartyId() > 0 )
		g_DPCoreClient.SendGCRemoveParty( pUser->GetPartyId(), pUser->m_idPlayer );
}

// If that guild is not fighting the boss monster, move to the Secret Room entrance
// Placed randomly within a certain range of the given coordinates.
void CSecretRoomContinent::SetTeleportNormalRoom( FLWSUser* pUser, int nIndex )
{
	int nRandx = xRandom(4) - 2;
	int nRandz = xRandom(4) - 2;

	pUser->SetAngle( 180.0f );
	pUser->REPLACE( g_uIdofMulti, m_vecSecretRoomTender[nIndex].dwWorldId, D3DXVECTOR3( (float)( 295 + nRandx ), (float)( 102 ), (float)( 530 + nRandz ) ), REPLACE_NORMAL, nDefaultLayer );
}

// If that guild is fighting the boss monster, move to the boss room
// Placed randomly within a certain range of the given coordinates.
void CSecretRoomContinent::SetTeleportBossRoom( FLWSUser* pUser, int nIndex )
{
	int nRandx = xRandom(4) - 2;
	int nRandz = xRandom(4) - 2;

	pUser->SetAngle( 180.0f );
	pUser->REPLACE( g_uIdofMulti, m_vecSecretRoomTender[nIndex].dwWorldId, D3DXVECTOR3( (float)( 600 + nRandx ), (float)( 102 ), (float)( 310 + nRandz ) ), REPLACE_NORMAL, nDefaultLayer );
}

// Spawn monsters according to state (nCount spawn sequentially per second)
// Spawn at a random position within the area set in the script
void CSecretRoomContinent::CreateMonster()
{
	int nCount = CSecretRoomMng::GetInstance()->m_nMonsterGenNum;

	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].nWarState == MONSTER_FAILED )
			continue;

		if( m_vecSecretRoomTender[i].vecMonster.empty() )
			continue;

		std::vector<__SECRETROOM_MONSTER>::iterator it = m_vecSecretRoomTender[i].vecMonster.begin();
		if( (*it).nNum < nCount )
				nCount = (*it).nNum;

		CWorld* pWorld = g_WorldMng.GetWorld( m_vecSecretRoomTender[i].dwWorldId );
		if( !pWorld )
			continue;

		MoverProp* pMoverProp = prj.GetMoverPropEx( (*it).dwId );
		if( pMoverProp && pMoverProp->dwID != 0 )
		{
			for( int j=0; j<nCount; j++ )
			{
				CObj* pObj	= CreateObj( D3DDEVICE, OT_MOVER, pMoverProp->dwID );
				if( NULL == pObj )
					return;
				D3DXVECTOR3 vPos;
				vPos.x = (float)( (*it).x1 < (*it).x2 ? xRandom( (*it).x1, (*it).x2 ) : xRandom( (*it).x2, (*it).x1 ) );
				vPos.y = (float)( (*it).y );
				vPos.z = (float)( (*it).z1 < (*it).z2 ? xRandom( (*it).z1, (*it).z2 ) : xRandom( (*it).z2, (*it).z1 ) );

				pObj->SetPos( vPos );
				pObj->InitMotion( MTI_STAND );
				pObj->UpdateLocalMatrix();

				((CMover*)pObj)->m_bActiveAttack =(*it).bRed;
				if( pWorld->ADDOBJ( pObj, TRUE, nDefaultLayer ) == FALSE )
				{
					SAFE_DELETE( pObj );
				}
			}
		}
		(*it).nNum -= nCount;
		if( (*it).nNum <= 0 )
			m_vecSecretRoomTender[i].vecMonster.erase(it);
	}
}

// Remove all monsters in the world
void CSecretRoomContinent::RemoveAllSecretRoomObj( DWORD dwWorldId )
{
	CWorld* pWorld = g_WorldMng.GetWorld( dwWorldId );
	if( !pWorld )
		return;

	CObj* pObj;
	for( DWORD i=0; i<pWorld->m_dwObjNum; i++ )
	{
		pObj	= pWorld->m_apObject[i];
		if( pObj && pObj->GetType() == OT_MOVER && !((CMover*)pObj)->IsPlayer() && !pObj->IsDelete() )
			pObj->Delete();
	}
}

// Handling when a monster dies in the Secret Room
// When all monsters of the current state are killed, advance to the next state.
// If the boss monster is killed, that guild wins and the Secret Room of that continent ends.
void CSecretRoomContinent::SetSecretRoomContKill( DWORD dwWorldId, DWORD dwMonsterId, BOOL bKill )
{
	if( m_nState != SRCONT_WAR )
		return;

	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].dwWorldId != dwWorldId )
			continue;

		if( bKill )	// When a monster actually dies, check whether it is a Secret Room configured monster and increase the kill count
		{
			if( !IsSecretRoomMonster( dwMonsterId, m_vecSecretRoomTender[i].nWarState ) )
				return;

			m_vecSecretRoomTender[i].nKillCount++;
			UpdateInfoToAllMember( SECRETROOM_KILLCOUNT, i );
		}

		// If all monsters of the current monster state were killed...
		if( m_vecSecretRoomTender[i].nKillCount >= CSecretRoomMng::GetInstance()->m_mapMonsterNum.find(m_vecSecretRoomTender[i].nWarState)->second )
		{
			m_vecSecretRoomTender[i].nKillCount = 0;
			switch( m_vecSecretRoomTender[i].nWarState )
			{
				case MONSTER_NORMAL :
					{
						m_vecSecretRoomTender[i].nWarState = MONSTER_MIDBOSS;
						m_vecSecretRoomTender[i].vecMonster.assign( CSecretRoomMng::GetInstance()->m_vecMidBossMonster.begin(), CSecretRoomMng::GetInstance()->m_vecMidBossMonster.end() );
						UpdateInfoToAllMember( SECRETROOM_WARSTATE, i );
						SetSecretRoomContKill( dwWorldId, NULL_ID, FALSE );
					}
					break;

				case MONSTER_MIDBOSS :
					{
						m_vecSecretRoomTender[i].nWarState = MONSTER_BOSS;
						m_vecSecretRoomTender[i].vecMonster.assign( CSecretRoomMng::GetInstance()->m_vecBossMonster.begin(), CSecretRoomMng::GetInstance()->m_vecBossMonster.end() );
						UpdateInfoToAllMember( SECRETROOM_WARSTATE, i );
						// Teleport all members to the boss room
						for( DWORD j=0; j<m_vecSecretRoomTender[i].vecLineUpMember.size(); j++ )
						{
							FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( m_vecSecretRoomTender[i].vecLineUpMember[j] );
							if( IsValidObj( pUserTemp ) && CSecretRoomMng::GetInstance()->IsInTheSecretRoom( pUserTemp ) )
								SetTeleportBossRoom( pUserTemp, i );
						}
						SetSecretRoomContKill( dwWorldId, NULL_ID, FALSE );
					}
					break;

				case MONSTER_BOSS :
					{
						//End handling
						m_vecSecretRoomTender[i].nWarState = MONSTER_WIN;
						UpdateInfoToAllMember( SECRETROOM_WARSTATE, i );
						CGuild* pGuild = g_GuildMng.GetGuild( m_vecSecretRoomTender[i].dwGuildId );
						CString strTemp;
						if( pGuild )
							strTemp.Format( prj.GetText( TID_GAME_SECRETROOM_WINNER ),
								(LPCTSTR)( CContinent::GetInstance()->GetContinentName( m_nContinent ) ), pGuild->m_szGuild );

						g_DPCoreClient.SendCaption( strTemp );
						SetContCloseWait();
					}
					break;
			}
		}
	}
}

// The Secret Room ends and waits to go to town.
void CSecretRoomContinent::SetContCloseWait()
{
	m_nState = SRCONT_CLOSEWAIT;
	m_dwRemainTime = CSecretRoomMng::GetInstance()->m_dwCloseWaitTime + GetTickCount();
	m_nFailedGuild = 0;
	CSecretRoomMng::GetInstance()->SendNowStateAllMember( m_nContinent, m_nState, m_dwRemainTime - GetTickCount() );
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		// All monsters on the map are removed here.
			RemoveAllSecretRoomObj( m_vecSecretRoomTender[i].dwWorldId );

		if( m_vecSecretRoomTender[i].nWarState == MONSTER_WIN )
		{
	//sun: 12, tax
			CTax::GetInstance()->SetNextSecretRoomGuild( m_nContinent, m_vecSecretRoomTender[i].dwGuildId );
			CTax::GetInstance()->SendSetTaxRateOpenWnd( m_nContinent, m_vecSecretRoomTender[i].dwGuildId );

			// Update in DB - 'W' : winning guild
			g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, m_vecSecretRoomTender[i], 'W' );
		}
		else
			// Update in DB - 'L' : all the rest are saved as defeated guilds
			g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, m_vecSecretRoomTender[i], 'L' );
	}
}

// The Secret Room fully ends and all players are moved to town.
void CSecretRoomContinent::SetContClose()
{
	m_nState = SRCONT_CLOSE;
	m_dwRemainTime = 0;
	CSecretRoomMng::GetInstance()->SendNowStateAllMember( m_nContinent, m_nState );
	// Here, of all players, every user with nWarState != MONSTER_FAILED is sent outside.
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].nWarState == MONSTER_FAILED )
			continue;

		for( DWORD j=0; j<m_vecSecretRoomTender[i].vecLineUpMember.size(); j++ )
		{
			FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( m_vecSecretRoomTender[i].vecLineUpMember[j] );
			if( IsValidObj( pUserTemp ) && CSecretRoomMng::GetInstance()->IsInTheSecretRoom( pUserTemp ) )
				pUserTemp->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, CContinent::GetInstance()->GetRevivalPos( m_nContinent ), REPLACE_NORMAL, nDefaultLayer );
		}
	}

	m_vecSecretRoomTender.clear();
}

// Send the current continent's Secret Room state to the player.
void CSecretRoomContinent::UpdateInfoToMember( FLWSUser* pUser, BYTE nType, int nIndex )
{
	if( IsValidObj( pUser ) )
		pUser->AddSecretRoomContInfo( m_nContinent, nType, m_vecSecretRoomTender, nIndex );
}

// Send the current continent's Secret Room state to all participating players.
void CSecretRoomContinent::UpdateInfoToAllMember( BYTE nType, int nIndex )
{
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].nWarState == MONSTER_FAILED )
			continue;

		for( DWORD j=0; j<m_vecSecretRoomTender[i].vecLineUpMember.size(); j++ )
		{
			FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( m_vecSecretRoomTender[i].vecLineUpMember[j] );
			UpdateInfoToMember( pUserTemp, nType, nIndex );
		}
	}
}

// Check whether the guild master is inside that Secret Room
void CSecretRoomContinent::ProcessInGuildMaster()
{
	for( DWORD i=0; i<m_vecSecretRoomTender.size(); i++ )
	{
		if( m_vecSecretRoomTender[i].nWarState == MONSTER_FAILED )
			continue;

		CGuild* pGuild = g_GuildMng.GetGuild( m_vecSecretRoomTender[i].dwGuildId );
		if( pGuild )
		{
			FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( pGuild->m_idMaster );
			if( IsValidObj( pUserTemp ) && pUserTemp->GetWorld() &&
				pUserTemp->GetWorld()->GetID() == m_vecSecretRoomTender[i].dwWorldId )
				continue;
		}

		SetContFailGuild( m_vecSecretRoomTender[i].dwGuildId );
	}
}

// After treating that guild as defeated because a defeat factor occurred, such as the guild master dying or logging out,
// move them to town. All monsters in that Secret Room are also removed.
void CSecretRoomContinent::SetContFailGuild( DWORD dwGuildId )
{
	int nIndex = GetTenderGuild( dwGuildId );
	if( nIndex == NULL_ID )
		return;

	// Update in DB - 'L'
	g_dpDBClient.SendSecretRoomUpdateToDB( m_nContinent, m_vecSecretRoomTender[nIndex], 'L' );

	m_vecSecretRoomTender[nIndex].nWarState = MONSTER_FAILED;
	m_nFailedGuild++;
	UpdateInfoToAllMember( SECRETROOM_WARSTATE, nIndex );
	for( DWORD i=0; i<m_vecSecretRoomTender[nIndex].vecLineUpMember.size(); i++ )
	{
		FLWSUser* pUserTemp = (FLWSUser*)prj.GetUserByID( m_vecSecretRoomTender[nIndex].vecLineUpMember[i] );
		if( IsValidObj( pUserTemp ) )
		{
			if( CSecretRoomMng::GetInstance()->IsInTheSecretRoom( pUserTemp ) )
				pUserTemp->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, CContinent::GetInstance()->GetRevivalPos( m_nContinent ), REPLACE_NORMAL, nDefaultLayer );
			UpdateInfoToMember( pUserTemp, SECRETROOM_WARSTATE, nIndex );
			CSecretRoomMng::GetInstance()->SendNowState( pUserTemp, SRCONT_CLOSE, 0 );
		}
	}

	// Remove all Secret Room monsters
	RemoveAllSecretRoomObj( m_vecSecretRoomTender[nIndex].dwWorldId );
}

// When a monster is killed, determine whether it is a Secret Room monster.
BOOL CSecretRoomContinent::IsSecretRoomMonster( DWORD dwMonsterId, int nWarState )
{
	if( dwMonsterId == NULL_ID )
		return FALSE;

	std::vector<__SECRETROOM_MONSTER>::iterator it, itEnd;
	switch( nWarState )
	{
		case MONSTER_NORMAL :
			it = CSecretRoomMng::GetInstance()->m_vecNormalMonster.begin();
			itEnd = CSecretRoomMng::GetInstance()->m_vecNormalMonster.end();
			break;
		case MONSTER_MIDBOSS :
			it = CSecretRoomMng::GetInstance()->m_vecMidBossMonster.begin();
			itEnd = CSecretRoomMng::GetInstance()->m_vecMidBossMonster.end();
			break;
		case MONSTER_BOSS :
			it = CSecretRoomMng::GetInstance()->m_vecBossMonster.begin();
			itEnd = CSecretRoomMng::GetInstance()->m_vecBossMonster.end();
			break;
	}

	for( ; it!=itEnd; it++ )
	{
		if( (*it).dwId == dwMonsterId )
			return TRUE;
	}

	return FALSE;
}
#endif // __WORLDSERVER

//////////////////////////////////////////////////////////////////////////////
