#include "StdAfx.h"
#include "NpcScript.h"

////////////////////////////////////////////////////////////////////////////////
//
//

// TODO
extern LPCTSTR GetDialogText( DWORD dwText );	// NpcScript.cpp

//int CNpcScript::GetVal()
//

int CNpcScript::GetSrcId()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetSrcId( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::GetDstId()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetDstId( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::NpcId()
{
	return GetDstId();
}


void CNpcScript::Say( DWORD szMsg )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszMsg = GetDialogText( szMsg );
			if( lpszMsg == NULL )
			{
				return;
			}

			pTable->Say( m_pInfo, lpszMsg );
		}
	}
}


void CNpcScript::Speak(int nId,DWORD szStr)
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszMsg = GetDialogText( szStr );
			if( lpszMsg == NULL )
			{
				return;
			}

			pTable->Speak( m_pInfo, nId, lpszMsg );
		}
	}
}

int CNpcScript::Random( int n )
{
	if( n > 0 )
	{
		return rand() % n;
	}

	return 0;
}

void CNpcScript::Replace( int nWorld, float x, float y, float z )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->Replace( m_pInfo, nWorld, x, y, z );
		}
	}
}


int CNpcScript::GetPlayerLvl()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetPlayerLvl( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::GetPlayerJob()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetPlayerJob( m_pInfo );
		}
	}

	return 0;
}


int CNpcScript::GetQuestState(int nQuest)
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetQuestState( m_pInfo, nQuest );
		}
	}

	return 0;
}

int CNpcScript::IsSetQuest(int nQuest)
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsSetQuest( m_pInfo, nQuest );
		}
	}

	return 0;
}

void CNpcScript::CreateItem( DWORD dwID, int nCount)
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->CreateItem( m_pInfo, dwID, nCount );
		}
	}
}

void CNpcScript::RemoveGold( int nGold )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->RemoveGold( m_pInfo, nGold );
		}
	}
}

int CNpcScript::GetPlayerGold()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetPlayerGold( m_pInfo );
		}
	}

	return 0;
}


int CNpcScript::IsGuildQuest( int nQuest )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsGuildQuest( m_pInfo, nQuest );
		}
	}

	return 0;
}

int CNpcScript::GetGuildQuestState( int nQuest )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetGuildQuestState( m_pInfo, nQuest );
		}
	}

	return 0;
}

int CNpcScript::IsWormonServer()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsWormonServer( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::MonHuntStart(int nQuest, int nState, int nState2, int n )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->MonHuntStart( m_pInfo, nQuest, nState, nState2, n );
		}
	}

	return 0;
}

int CNpcScript::MonHuntStartParty(int nQuest, int nState, int nState2, int n )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->MonHuntStartParty( m_pInfo, nQuest, nState, nState2, n );
		}
	}

	return 0;
}

// DropQuestItem( II_SYS_SYS_QUE_HEROTALE01, 1000 );	,
//void CNpcScript::DropQuestItem( DWORD dwID, DWORD dwProb )

// ExpQuestEffect(NPCDIALOG_INFO* pInfo, DWORD dwID, BOOL bNPC )
//void CNpcScript::ExpQuestEffect( DWORD dwID, BOOL bNPC )

void CNpcScript::RemoveItem(DWORD dwID, int nCount )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->RemoveItem( m_pInfo, dwID, nCount );
		}
	}
}

//int CNpcScript::GetLocalEventState( int nEvent )
//

void CNpcScript::InitStat()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->InitStat( m_pInfo );
		}
	}
}

//void CNpcScript::InitStr()

//void CNpcScript::InitSta()

//void CNpcScript::InitDex()
//
//void CNpcScript::InitInt()

// GetItemNum(II_SYS_SYS_QUE_BOMBTIMER) >= 5
int  CNpcScript::GetItemNum( DWORD dwID )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetItemNum( m_pInfo, dwID );
		}
	}

	return 0;
}

void CNpcScript::RemoveAllItem( DWORD dwID )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->RemoveAllItem( m_pInfo, dwID );
		}
	}
}
void CNpcScript::ChangeJob(int nJob )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->ChangeJob( m_pInfo, nJob );
		}
	}
}
//int CNpcScript::GetPlayerSex()
//
//void CNpcScript::EquipItem( DWORD dwID )

//int CNpcScript::IsPlayerSkillPoint()
//

// /SetScriptTimer( 15 );
//void CNpcScript::SetScriptTimer(int /*nTimer*/)
//// do nothing


void CNpcScript::AddKey( DWORD szWord )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszWord = GetDialogText( szWord );
			if( lpszWord == NULL )
			{
				return;
			}

			pTable->AddKey( m_pInfo, lpszWord, "", 0 );
		}
	}
}

//void CNpcScript::AddKey( DWORD szWord, DWORD szKey )
//
//
//void CNpcScript::AddKey( DWORD szWord , DWORD szKey, int nParam )
//

//void CNpcScript::AddAnswer( DWORD szWord, DWORD szKey, int n )
//
//
//void CNpcScript::AddAnswer( DWORD szWord )
//

void CNpcScript::RemoveKey(DWORD szKey )  // RemoveKey( "Decanes" );
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszKey = GetDialogText( szKey );
			if( lpszKey == NULL )
			{
				return;
			}

			pTable->RemoveKey( m_pInfo, lpszKey );
		}
	}
}
//
//void CNpcScript::RemoveAllKey()

//void CNpcScript::SetMark()
//	// do nothing
//
//void CNpcScript::GoMark()
//	// do nothing

int CNpcScript::IsParty()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsParty( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::IsPartyMaster()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsPartyMaster( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::GetPartyNum()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetPartyNum( m_pInfo );
		}
	}

	return 0;
}

//int CNpcScript::GetPartyLevel()
//

int CNpcScript::IsPartyGuild() // IsPartyGuild() == 2
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsPartyGuild( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::IsGuild()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsGuild( m_pInfo );
		}
	}

	return 0;
}

int CNpcScript::IsGuildMaster()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->IsGuildMaster( m_pInfo );
		}
	}

	return 0;
}

void CNpcScript::CreateGuild()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->CreateGuild( m_pInfo );
		}
	}
}

//void CNpcScript::DestroyGuild()

void CNpcScript::PlaySound( DWORD szSound ) // PlaySound( "vocNpc-open1.wav" );
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszSound = GetDialogText( szSound );
			if( lpszSound == NULL )
			{
				return;
			}

			pTable->PlaySound( m_pInfo, lpszSound );
		}
	}
}

//int CNpcScript::GetLang()
//

//

//int CNpcScript::GetQuestId() // if( GetQuestId() == 500 )
//

//void CNpcScript::BeginQuest( int nQuest )

//void CNpcScript::EndQuest( int nQuest )

//void CNpcScript::AddQuestKey( int nQuest, DWORD szKey )
//

void CNpcScript::SayQuest( int nQuest, int nDialog )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->SayQuest( m_pInfo, nQuest, nDialog );
		}
	}
}

void CNpcScript::PrintSystemMessage( int nID )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->PrintSystemMessage( m_pInfo, nID );
		}
	}
}

//int CNpcScript::GetDay()
//

//int CNpcScript::GetMin()
//
//int CNpcScript::GetHour()
//

void CNpcScript::AddCondKey( DWORD szWord, DWORD szKey )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			LPCTSTR lpszWord = GetDialogText( szWord );
			LPCTSTR lpszKey = GetDialogText( szKey );
			if( lpszWord == NULL || lpszKey == NULL )
			{
				return;
			}

			pTable->AddCondKey( m_pInfo, lpszWord, lpszKey, 0 );	// dwParam - always 0
		}
	}
}

int CNpcScript::GetEmptyInventoryNum( DWORD dwItemId )	// if( GetEmptyInventoryNum() < 1 )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetEmptyInventoryNum( m_pInfo, dwItemId );
		}
	}

	return 0;
}

void CNpcScript::LaunchQuest() // LaunchQuest();
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->LaunchQuest( m_pInfo );
		}
	}
}

//int CNpcScript::GetParam1()
//	// do nothing
//
//int CNpcScript::GetParam2()
//	// do nothing
//
//int CNpcScript::GetParam3()
//	// do nothing
//
//int CNpcScript::GetParam4()
//	// do nothing

//void CNpcScript::Trace( DWORD szMsg )
//

void CNpcScript::Exit()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->Exit( m_pInfo );
		}
	}
}

int CNpcScript::GetPlayerExpPercent()
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			return pTable->GetPlayerExpPercent( m_pInfo );
		}
	}

	return 0;
}

void CNpcScript::SetLevel( int nSetLevel )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->SetLevel( m_pInfo , nSetLevel );
		}
	}
}

void CNpcScript::AddGPPoint( int nAddGPPoint )
{
	if( m_pInfo != NULL )
	{
		Functions* pTable = m_pInfo->GetFunctions();
		if( pTable != NULL )
		{
			pTable->AddGPPoint( m_pInfo , nAddGPPoint );
		}
	}
}
