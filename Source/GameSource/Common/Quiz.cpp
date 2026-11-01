// Quiz.cpp: implementation of the CQuiz class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Quiz.h"

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "worldmng.h"
extern CWorldMng g_WorldMng;
#endif // __WORLDSERVER
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CQuiz::CQuiz()
#if defined(__DBSERVER) || defined(__WORLDSERVER)
:m_bAuto( FALSE ), m_bRun( FALSE ), m_nQuizSize( 0 )
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)
#ifdef __WORLDSERVER
, m_nState( 0 ), m_bSelectLog( FALSE ), m_nQuizCount( 0 )
#endif // __WORLDSERVER
{
/*
#if defined(__CLIENT) || defined(__WORLDSERVER)
	m_pVObj = NULL;
	m_pHObj = NULL;
#endif // defined(__CLIENT) || defined(__WORLDSERVER)
*/
}

CQuiz::~CQuiz()
{
#if defined(__DBSERVER) || defined(__WORLDSERVER)
	Clear();
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)
/*
#if defined(__CLIENT) || defined(__WORLDSERVER)
	SAFE_DELETE( m_pVObj );
	SAFE_DELETE( m_pHObj );
#endif // defined(__CLIENT) || defined(__WORLDSERVER)
*/
}

CQuiz* CQuiz::GetInstance()
{
	static CQuiz sQuiz;
	return & sQuiz;
}

#if defined(__DBSERVER) || defined(__WORLDSERVER)
void CQuiz::Clear()
{
	m_vecQuizList.clear();
}

void CQuiz::LoadScript()
{
	if( IsRun() )
		return;
	
	CLuaBase Lua;

	const TCHAR szFileName[]	= _T( "QuizEvent.lua" );

	TCHAR szFullPath[ MAX_PATH ]	= { 0, };
	g_pScriptFileManager->GetScriptFileFullPath( szFullPath, _countof( szFullPath ), szFileName );

	if( Lua.RunScript( szFullPath ) != 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ FAILED LOAD SCRIPT. FILE_NAME:(%s) ]" ), szFullPath );
		return;
	}
	m_bAuto						= static_cast<BOOL>( Lua.GetGlobalBool( "AutoMode" ) );
	m_nType						= static_cast<int>( Lua.GetGlobalNumber( "QuizType" ) );
	m_dwEntranceTime			= static_cast<DWORD>( Lua.GetGlobalNumber( "EntranceTime" ) );
#ifdef __WORLDSERVER
	m_nChannel					= static_cast<int>( Lua.GetGlobalNumber( "QuizChannel" ) );
	if( !m_nChannel )
		m_nChannel = g_uIdofMulti;

	Lua.GetGloabal( "tNPC" );
	Lua.PushNil();
	while( Lua.TableLoop( -2 ) )
	{
		m_sNPC.dwNPCId			= static_cast<DWORD>( CScript::GetDefineNum( Lua.GetFieldToString( -1, "strNPCId" ) ) );
		m_sNPC.strCharKey		= Lua.GetFieldToString( -1, "strCharKey" );
		m_sNPC.vPos.x			= static_cast<float>( Lua.GetFieldToNumber( -1, "xPos" ) );
		m_sNPC.vPos.y			= static_cast<float>( Lua.GetFieldToNumber( -1, "yPos" ) );
		m_sNPC.vPos.z			= static_cast<float>( Lua.GetFieldToNumber( -1, "zPos" ) );
		Lua.Pop( 1 );
	}
	Lua.Pop( 0 );

	m_dwWaitTime				= static_cast<DWORD>( Lua.GetGlobalNumber( "WaitTime" ) );
	m_dwQuestionTime			= static_cast<DWORD>( Lua.GetGlobalNumber( "QuestionTime" ) );
	m_dwAnswerTime				= static_cast<DWORD>( Lua.GetGlobalNumber( "AnswerTime" ) );
	m_dwWatchingZoneOpenTime	= static_cast<DWORD>( Lua.GetGlobalNumber( "WatchingZoneOpenTime" ) );
	m_dwCloseWaitTime			= static_cast<DWORD>( Lua.GetGlobalNumber( "CloseWaitTime" ) );
	m_dwPrizeItemId				= static_cast<DWORD>( CScript::GetDefineNum( Lua.GetGlobalString( "PrizeItemId" ) ) );
	m_nPrizeItemNum				= static_cast<int>( Lua.GetGlobalNumber( "PrizeItemNum" ) );
#endif // __WORLDSERVER
}
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)

#ifdef __WORLDSERVER
void CQuiz::OpenQuizEvent()
{
	if( m_nState != QE_CLOSE )
		return;

	if( IsAutoMode() )
	{
		if( static_cast< u_long >( m_nChannel ) == g_uIdofMulti )
			m_bRun = TRUE;
	}
	else
		m_bRun = TRUE;

	if( m_bRun )
	{
		InitQuizData( GetType() );
		SetNPC();
		SetNextTime( GetTickCount() + m_dwEntranceTime );
		SetState( QE_OPEN );
		g_dpDBClient.SendQuizEventState( QE_OPEN, g_uIdofMulti );
	}
}

void CQuiz::MakeQuizList( QUIZLIST & QL )
{
	if( IsRun() )
		m_vecQuizList.push_back( QL );
}

void CQuiz::SetNPC()
{
	CWorld* pWorld	= g_WorldMng.GetWorld( WI_WORLD_MADRIGAL );
	if( pWorld )
	{
		CMover* pMover	= (CMover*)CreateObj( D3DDEVICE, OT_MOVER, m_sNPC.dwNPCId );
		if( !pMover )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "pMover is NULL - %d, %s" ), m_sNPC.dwNPCId, m_sNPC.strCharKey.c_str() );
			return;
		}
		FLStrcpy( pMover->m_szCharacterKey, _countof( pMover->m_szCharacterKey ), m_sNPC.strCharKey.c_str() );
		pMover->InitNPCProperty();
		pMover->InitCharacter( pMover->GetCharacter() );
		pMover->SetPos( m_sNPC.vPos );
		pMover->InitMotion( MTI_STAND );
		pMover->UpdateLocalMatrix();
		pMover->AddItToGlobalId();
		m_sNPC.idNpc = pMover->GetId();
		
		if( pWorld->ADDOBJ( pMover, FALSE, nDefaultLayer ) == FALSE )
		{
			SAFE_DELETE( pMover );
		}
	}
}

void CQuiz::RemoveNPC()
{
	CMover* pMover = prj.GetMover( m_sNPC.idNpc );
	if( IsValidObj( pMover ) )
	{
		g_xWSUserManager->AddCreateSfxObj( pMover, XI_INDEX( 229, XI_SKILL_MER_ONE_SPECIALHIT02 ) );
		pMover->Delete();
	}
}

void CQuiz::NoticeMessage()
{
	if( GetState() == QE_OPEN )
	{
		DWORD dwRemainTime = GetNextTime() - GetTickCount();
		if( static_cast<int>( dwRemainTime ) <= 0 )
			return;
		g_DPCoreClient.SendQuizSystemMessage( TID_GAME_QUIZ_PRE_NOTICE1, FALSE, g_uIdofMulti, ( dwRemainTime / MIN( 1 ) + 1 ) );
		g_DPCoreClient.SendQuizSystemMessage( TID_GAME_QUIZ_PRE_NOTICE2 );
	}

	else if( GetState() == QE_WATCHINGZONE_OPEN )
	{
		DWORD dwRemainTime = GetNextTime() - GetTickCount();
		if( static_cast<int>( dwRemainTime ) <= 0 )
			return;
		g_DPCoreClient.SendQuizSystemMessage( TID_GAME_QUIZ_CUR_NOTICE1, FALSE, g_uIdofMulti, ( dwRemainTime / MIN( 1 ) + 1 ) );
		g_DPCoreClient.SendQuizSystemMessage( TID_GAME_QUIZ_CUR_NOTICE2 );
	}
}

int CQuiz::EntranceQuizEvent( FLWSUser* pUser )
{
	if( !IsValidObj( pUser ) )
		return 0;

	if( pUser->IsFly() )
		return 0;
	
	if( m_nState == QE_CLOSE )
		return TID_GAME_QUIZ_NOT_OPEN;
	
	pUser->AddQuizEventState( GetType(), GetState() );
	if( pUser->HasActivatedSystemPet() )
		pUser->PetRelease();
	if( pUser->HasActivatedEatPet() )
		pUser->InactivateEatPet();
	if( pUser->HasPet() )
		pUser->RemovePet();
	
	else if( m_nState == QE_OPEN || m_nState == QE_WATCHINGZONE_OPEN )
	{
		// Enter quiz zone
		if( !TeleportToQuizEvent( pUser, ZONE_QUIZ ) )
			g_dpDBClient.SendQuizEventEntrance( pUser->m_idPlayer, g_uIdofMulti );
		return 0;
	}
	else
	{
		// Enter waiting zone
		if( !TeleportToQuizEvent( pUser, ZONE_WATCHING ) )
			g_dpDBClient.SendQuizEventEntrance( pUser->m_idPlayer, g_uIdofMulti );
		return 0;
	}
	return TID_GAME_QUIZ_DO_NOT_TELEPORT;
}

int CQuiz::TeleportToQuizEvent( FLWSUser* pUser, int nZone )
{
	if( !IsValidObj( pUser ) )
		return TID_GAME_QUIZ_DO_NOT_TELEPORT;

	if( ZONE_1 <= nZone && nZone <= ZONE_4 )
	{
		if( GetState() == QE_DROP_OUT || GetZoneType( (CMover*)pUser ) == ZONE_WATCHING )
			return TID_GAME_QUIZ_DO_NOT_TELEPORT;
	}

	if( nZone == ZONE_QUIZ )
	{
		if( GetState() != QE_OPEN && GetState() != QE_WATCHINGZONE_OPEN )
			return TID_GAME_QUIZ_DO_NOT_TELEPORT;
	}
	
	if( nZone == ZONE_EXIT )
	{
		GoOut( pUser );
		return 0;
	}

	D3DXVECTOR3 vPos = GetTeleportPos( nZone );
	if( vPos == D3DXVECTOR3( 0, 0, 0 ) )
		return TID_GAME_QUIZ_DO_NOT_TELEPORT;
	
	int nRandx = xRandom(4) - 2;
	int nRandz = xRandom(4) - 2;
	vPos += D3DXVECTOR3( (float)( nRandx ), (float)( 0 ), (float)( nRandz ) );

	pUser->REPLACE( g_uIdofMulti, WI_WORLD_QUIZ, vPos, REPLACE_NORMAL, nDefaultLayer );
	return 0;
}

D3DXVECTOR3 CQuiz::GetTeleportPos( int nZone )
{
	switch( nZone )
	{
	case ZONE_QUIZ:
		{
			int nRand = 0;
			if( GetType() == TYPE_OX )
				nRand = xRandom(2);
			else
				nRand = xRandom(4);
			return m_sQuizData.aExamplePos[nRand];
		}
		
	case ZONE_1:
		return m_sQuizData.aExamplePos[0];
		
	case ZONE_2:
		return m_sQuizData.aExamplePos[1];
		
	case ZONE_3:
		return m_sQuizData.aExamplePos[2];
		
	case ZONE_4:
		return m_sQuizData.aExamplePos[3];
		
	case ZONE_WATCHING:
		return m_sQuizData.vWatchingZonePos;
		
	default:
		return D3DXVECTOR3( 0, 0, 0 );
	}
}

void CQuiz::Process()
{
	DWORD dwTick = GetTickCount();
	std::vector<QUIZLIST>::iterator it = m_vecQuizList.begin();
	
	switch( m_nState )
	{
	case QE_CLOSE:
		// Quiz event ended. Move all users out
		if( dwTick > GetNextTime() )
			CloseQuizEvent();

		break;

	case QE_OPEN:
		{
			if( dwTick > GetNextTime() )
			{
				if( !m_vecQuizList.size() )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "Quiz List Load Failed!" ) );
					CloseQuizEvent();
					return;
				}
				if( (int)( m_vecQuizList.size() ) < m_nQuizSize )
					break;
				BOOL bAble = FALSE;
				int nUser = 0;
				CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
				if( pWorld )
				{
					for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
					{
						if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
						{
							static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_WAIT_QUESTION ) );
							bAble = TRUE;
							++nUser;
						}
					}
				}
				if( !bAble )
				{
					CloseQuizEvent();
					return;
				}

				if( nUser <= LIMIT_USER_COUNT )
					m_bSelectLog = TRUE;

				SetNextTime( dwTick + m_dwWaitTime );
				SetState( QE_QUESTION );
				g_dpDBClient.SendQuizEventState( QE_QUESTION, g_uIdofMulti );
			}
		}
		
		break;

	case QE_QUESTION:
		// Pose question
		if( dwTick > GetNextTime() )
		{
			// UI
			CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
			if( pWorld )
			{
				for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
				{
					if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
					{
						static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_QUESTION ), QE_QUESTION );
						static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizQuestion( GetType(), it->strQuestion, m_dwQuestionTime / SEC(1) );
					}
				}
			}

			SetNextTime( dwTick + m_dwQuestionTime );
			SetState( QE_CORRECT_ANSWER );
			g_dpDBClient.SendQuizEventState( QE_CORRECT_ANSWER, g_uIdofMulti );
			++m_nQuizCount;
		}
		
		break;
		
	case QE_CORRECT_ANSWER:
		// Reveal answer
		if( dwTick > GetNextTime() )
		{
/*			// Users cannot move - object
			DWORD dwId	= NULL;
			
			if( GetType() == TYPE_OX )
				dwId = 1116;
			else
				dwId = 1115;
			
			m_pVObj = CreateObj( D3DDEVICE, OT_OBJ, dwId );
			if( !m_pVObj )
				return;
			
			m_pVObj->SetPos( m_sQuizData.vQuizZonePos );
			m_pVObj->UpdateLocalMatrix();
			CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
			if( pWorld )
				pWorld->ADDOBJ( m_pVObj, TRUE, nDefaultLayer );
			
			if( GetType() == TYPE_4C )
			{
				m_pHObj = CreateObj( D3DDEVICE, OT_OBJ, dwId );
				if( !m_pHObj )
					return;
				
				m_pHObj->SetPos( m_sQuizData.vQuizZonePos );
				m_pHObj->SetAngle( 90 );
				m_pHObj->UpdateLocalMatrix();
				CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
				if( pWorld )
					pWorld->ADDOBJ( m_pHObj, TRUE, nDefaultLayer );
			}*/

			// Question solving end message
			CString str_Message;
			str_Message.Format( prj.GetText( TID_GAME_QUIZ_END_SOLVE_QUESTION ), m_nQuizCount );

			// Correct answer message
			CString strMessage;
			if( GetType() == TYPE_OX )
			{
				if( it->nCorrect == 1 )
					strMessage.Format( prj.GetText( TID_GAME_QUIZ_CORRECT_ANSWER_OX ), 'O' );
				else
					strMessage.Format( prj.GetText( TID_GAME_QUIZ_CORRECT_ANSWER_OX ), 'X' );
			}
			else if( GetType() == TYPE_4C )
				strMessage.Format( prj.GetText( TID_GAME_QUIZ_CORRECT_ANSWER_4C ), it->nCorrect );

			D3DXVECTOR3 vPos = m_sQuizData.aExamplePos[(*it).nCorrect - 1];
			g_xWSUserManager->AddWorldCreateSfxObj( XI_INDEX( 1917, XI_QUIZCORRECTANSWER ), vPos.x, vPos.y, vPos.z, FALSE, WI_WORLD_QUIZ );
			
			CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
			if( pWorld )
			{
				for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
				{
					if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
					{
						static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( str_Message, QE_CORRECT_ANSWER );
						static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( strMessage );
					}
				}
			}

			SetNextTime( dwTick + m_dwWaitTime );
			SetState( QE_DROP_OUT );
			g_dpDBClient.SendQuizEventState( QE_DROP_OUT, g_uIdofMulti );
		}
		
		break;
		
	case QE_DROP_OUT:
		if( dwTick > GetNextTime() )
		{
			// Move eliminated players to the waiting zone
			DropOutWrongUser( (*it).nQuizId, (*it).nCorrect );
			m_vecQuizList.erase( it );
		}
		
		break;
		
	case QE_CLOSE_WAIT:
		{
			// Open waiting zone if more questions remain than required
			if( m_vecQuizList.size() > REMAIN_QUIZ )
			{
				CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
				if( pWorld )
				{
					for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
					{
						if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
						{
							static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_WATCHINGZONE_OPEN ), QE_WATCHINGZONE_OPEN );
							static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_TELEPORT_QUIZZONE ) );
						}
					}
				}
				
				SetNextTime( dwTick + m_dwWatchingZoneOpenTime );
				SetState( QE_WATCHINGZONE_OPEN );
				m_bSelectLog = FALSE;
				m_nQuizCount = 0;
				g_dpDBClient.SendQuizEventState( QE_WATCHINGZONE_OPEN, g_uIdofMulti );
			}
			// End quiz event if fewer questions remain than required
			else
			{
				g_DPCoreClient.SendQuizSystemMessage( TID_GAME_QUIZ_CLOSING, TRUE, g_uIdofMulti );
				SetNextTime( dwTick + m_dwCloseWaitTime );
				SetState( QE_CLOSE );
				g_dpDBClient.SendQuizEventState( QE_CLOSE_WAIT, g_uIdofMulti );
			}
		}
		
		break;

	case QE_WATCHINGZONE_OPEN:
		// Open waiting zone
		if( dwTick > GetNextTime() )
		{
			BOOL bAble = FALSE;
			int nUser = 0;
			CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
			if( pWorld )
			{
				for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
				{
					if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
					{
						static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_WAIT_QUESTION ) );
						//if( static_cast<FLWSUser*>( pWorld->m_apObject[i] )->IsAuthHigher( AUTH_GAMEMASTER ) == FALSE )
						if( GetZoneType( static_cast<CMover*>( pWorld->m_apObject[i] ) ) == ZONE_QUIZ )
						{
							bAble = TRUE;
							++nUser;
						}
					}
				}
			}
			if( bAble )
			{
				SetNextTime( dwTick + m_dwWaitTime );
				SetState( QE_QUESTION );
				if( nUser <= LIMIT_USER_COUNT )
					m_bSelectLog = TRUE;
			}
			else
			{
				CloseQuizEvent();
				return;
			}
		}

		break;
	}
}

void CQuiz::DropOutWrongUser( int nQuizId, int nCorrect, int /*nItemId*/, int /*nItemNum*/ )
{
	int nCorrectUser = 0;
	CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
	if( pWorld )
	{
		for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
		{
			if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
			{
				if( m_bSelectLog )
				{
					int nSelect = GetUserSelectExample( static_cast<FLWSUser*>( pWorld->m_apObject[i] ) );
					if( nSelect )
						g_dpDBClient.SendQuizEventSelect( static_cast<FLWSUser*>( pWorld->m_apObject[i] )->m_idPlayer, g_uIdofMulti, nQuizId, nSelect, nCorrect );
				}
				static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( prj.GetText( TID_GAME_QUIZ_DROP_OUT ), QE_DROP_OUT );
				if( PtInCorrectZoneRect( static_cast<FLWSUser*>( pWorld->m_apObject[i] ), nCorrect ) )
				{
					++nCorrectUser;
					// 091014 - mirchang : on hold due to possible system load
					//if( nItemId > 0 )	// If there is an Item Id, give that item to correct answerers
					//	g_dpDBClient.SendPostPrizeItem( static_cast<FLWSUser*>( pWorld->m_apObject[i] )->m_idPlayer, nItemId, nItemNum );
				}
			}
		}
		if( nCorrectUser <= LIMIT_USER_COUNT )
			m_bSelectLog = TRUE;
	}
	// If there are 2 or more correct answerers and questions remain, go to the question solving stage
	if( nCorrectUser > 1 && m_vecQuizList.size() > 1 )
	{
		SetNextTime( GetTickCount() + m_dwWaitTime );
		SetState( QE_QUESTION );
		g_dpDBClient.SendQuizEventState( QE_QUESTION, g_uIdofMulti );
	}
	// Decide whether to continue after paying the winner's prize
	else
	{
		CString strMessage;
		strMessage.Format( prj.GetText( TID_GAME_QUIZ_WINNERCOUNT ), nCorrectUser );
		if( pWorld )
		{
			for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
			{
				if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
				{
					static_cast<FLWSUser*>( pWorld->m_apObject[i] )->AddQuizEventMessage( strMessage, QE_CLOSE_WAIT );
					// Give the item specified in the script
					if( PtInCorrectZoneRect( static_cast<FLWSUser*>( pWorld->m_apObject[i] ), nCorrect ) )
						g_dpDBClient.SendPostPrizeItem( static_cast<FLWSUser*>( pWorld->m_apObject[i] )->m_idPlayer, m_dwPrizeItemId, m_nPrizeItemNum );
				}
			}
			g_dpDBClient.SendQuizEventState( QE_WINNER, g_uIdofMulti, nCorrectUser, m_nQuizCount );
		}
		SetState( QE_CLOSE_WAIT );
	}
/*	// Users can move - object
	pWorld->DeleteObj( m_pVObj );
	m_pVObj = NULL;
	if( GetType() == TYPE_4C )
	{
		pWorld->DeleteObj( m_pHObj );
		m_pHObj = NULL;
	}*/
}

BOOL CQuiz::PtInCorrectZoneRect( FLWSUser* pUser, int nCorrect )
{
//	if( pUser->IsAuthHigher( AUTH_GAMEMASTER ) )
//		return FALSE;

	D3DXVECTOR3 vPos = pUser->GetPos();
	POINT pt = { (int)vPos.x, (int)vPos.z };
	if( m_sQuizData.aExampleRect[nCorrect-1].PtInRect( pt ) )
		return TRUE;
	else
	{
		// Move wrong answerers in the quiz zone to the waiting zone
		if( GetZoneType( pUser ) == ZONE_QUIZ )
			TeleportToQuizEvent( pUser, ZONE_WATCHING );
	}

	return FALSE;
}

int CQuiz::GetUserSelectExample( FLWSUser* pUser )
{
	D3DXVECTOR3 vPos = pUser->GetPos();
	POINT pt = { (int)vPos.x, (int)vPos.z };
	if( m_sQuizData.aExampleRect[0].PtInRect( pt ) )
		return 1;
	else if( m_sQuizData.aExampleRect[1].PtInRect( pt ) )
		return 2;
	else if( m_sQuizData.aExampleRect[2].PtInRect( pt ) )
		return 3;
	else if( m_sQuizData.aExampleRect[3].PtInRect( pt ) )
		return 4;

	return 0;
}

BOOL CQuiz::IsInQuizEventPlayer( CWorld* pWorld, int nLayer, int nIndex )
{
	if( pWorld->m_apObject[nIndex] && pWorld->m_apObject[nIndex]->GetType() == OT_MOVER && 
		static_cast<CMover*>( pWorld->m_apObject[nIndex] )->IsPlayer()  && pWorld->m_apObject[nIndex]->GetLayer() == nLayer)
		return TRUE;
	
	return FALSE;
}

void CQuiz::GoOut( FLWSUser* pUser )
{
//	if( !pUser->IsAuthHigher( AUTH_GAMEMASTER ) )
		pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6971.984f, 99.8f, 3336.884f ), REPLACE_NORMAL, nDefaultLayer );
}

void CQuiz::CloseQuizEvent()
{
	SetRun( FALSE );
	SetNextTime( 0 );
	SetState( QE_CLOSE );
	m_bSelectLog = FALSE;
	m_nQuizCount = 0;
	Clear();
	RemoveNPC();
	g_dpDBClient.SendQuizEventState( QE_CLOSE, g_uIdofMulti, 0, m_nQuizCount );
	CWorld* pWorld = g_WorldMng.GetWorld( WI_WORLD_QUIZ );
	if( pWorld )
	{
		for( DWORD i = 0; i < pWorld->m_dwObjNum; ++i )
		{
			if( IsInQuizEventPlayer( pWorld, nDefaultLayer, i ) )
				GoOut( static_cast<FLWSUser*>( pWorld->m_apObject[i] ) );
		}
	}
}
#endif // __WORLDSERVER

#if defined(__CLIENT) || defined(__WORLDSERVER)
void CQuiz::InitQuizData( int nType )
{
	memset( &m_sQuizData, 0, sizeof( m_sQuizData ) );
	
	if( nType == TYPE_OX )
	{
		m_sQuizData.vQuizZonePos = D3DXVECTOR3( 800.0f, 100.0f, 752.0f );				// Quiz zone coordinates
		m_sQuizData.vWatchingZonePos = D3DXVECTOR3( 798.747f, 100.0f, 705.266f );		// Waiting zone coordinates
		m_sQuizData.aExamplePos[0] = D3DXVECTOR3( 783.500f, 100.0f, 752.0f );			// O coordinates
		m_sQuizData.aExamplePos[1] = D3DXVECTOR3( 816.500f, 100.0f, 752.0f );			// X coordinates
		m_sQuizData.aExampleRect[0] = CRect( 768, 736, 799, 768 );						// O area
		m_sQuizData.aExampleRect[1] = CRect( 801, 736, 832, 768 );						// X area
		m_sQuizData.QuizEventRect = CRect( 768, 736, 832, 768 );						// Quiz zone area
	}
	
	else if( nType == TYPE_4C )
	{
		m_sQuizData.vQuizZonePos = D3DXVECTOR3( 1760.026f, 100.0f, 1856.028f );
		m_sQuizData.vWatchingZonePos = D3DXVECTOR3( 1759.507f, 100.0f, 1790.158f );
		m_sQuizData.aExamplePos[0] = D3DXVECTOR3( 1744.0f, 100.0f, 1872.0f );
		m_sQuizData.aExamplePos[1] = D3DXVECTOR3( 1766.0f, 100.0f, 1872.0f );
		m_sQuizData.aExamplePos[2] = D3DXVECTOR3( 1744.0f, 100.0f, 1840.0f );
		m_sQuizData.aExamplePos[3] = D3DXVECTOR3( 1766.0f, 100.0f, 1840.0f );
		m_sQuizData.aExampleRect[0] = CRect( 1728, 1857, 1759, 1888 );
		m_sQuizData.aExampleRect[1] = CRect( 1761, 1857, 1792, 1888 );
		m_sQuizData.aExampleRect[2] = CRect( 1728, 1824, 1759, 1855 );
		m_sQuizData.aExampleRect[3] = CRect( 1761, 1824, 1792, 1855 );
		m_sQuizData.QuizEventRect = CRect( 1728, 1824, 1792, 1888 );
	}
}

int CQuiz::GetZoneType( CMover* pMover )
{
	D3DXVECTOR3 vPos = pMover->GetPos();
	POINT pt = { (int)vPos.x, (int)vPos.z };
	if( m_sQuizData.QuizEventRect.PtInRect( pt ) )
		return ZONE_QUIZ;

	return ZONE_WATCHING;
}
#endif // defined(__CLIENT) || defined(__WORLDSERVER)
