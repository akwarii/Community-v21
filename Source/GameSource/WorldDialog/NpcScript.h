#ifndef __NPCSCRIPT_H__
#define __NPCSCRIPT_H__

#include "FunctionsInfo.h"

#include "FLCStyleScript.h"

BOOL						InitDLL( const char* szFile );
BOOL						MakeKeyIndex();
int							GetKeyIndex( const char * szKey );
bool						CompileScript( FLCStyleReader & script );

bool						FindNPCFunction( const string & func );
bool						CallNPCFunction( /*CNpcScript & kNPCScript,*/ const string & func );

class CNpcScript;
CNpcScript &				GetNPCScriptInstance();




class CNpcScript
{
public:
	NPCDIALOG_INFO*			m_pInfo;

public:
	void					SetLang(int nLanguage);
	void					DoExec( const char* szName, const char* szKey );
	BOOL					Find( const char* szName, const char* szKey );

	int						CallIncomeFunc( const char * szFunc, const vector< int > & args );

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////
	int						GetSrcId();
	int						GetDstId();
	int						NpcId();

	void					Say( DWORD  szMsg );							// Output to dialog window    Dialog // WorldDialog.txt line number  ->  IDC_ character.script
	void					Speak(int nId,DWORD szStr);							// Speech bubble..  line number
	int						Random( int n );									// random function
	void					Replace( int nWorld, float x, float y, float z );	// npc movement

	int						GetPlayerLvl();
	int						GetPlayerJob();
	int						GetQuestState(int nQuest);
	int						IsSetQuest(int nQuest);
	void					CreateItem( DWORD dwID, int nCount);
	void					RemoveGold( int nGold );
	int						GetPlayerGold();
	int						IsGuildQuest( int nQuest );
	int						GetGuildQuestState( int nQuest );
	int						IsWormonServer();
	int						MonHuntStart(int nQuest, int nState, int nState2, int n );
	int						MonHuntStartParty(int nQuest, int nState, int nState2, int n );
	void					RemoveItem(DWORD dwID, int nCount );
	void					InitStat();
	int 					GetItemNum( DWORD dwID );
	void					RemoveAllItem( DWORD dwID );
	void					ChangeJob(int nJob );
	void					AddKey( DWORD szWord );					// Tab buttons shown in the dialog window ( ex. Introduction, Farewell, etc. )
	void					RemoveKey(DWORD szKey );
	int						IsParty();
	int						IsPartyMaster();
	int						GetPartyNum();
	int						IsPartyGuild();
	int						IsGuild();
	int						IsGuildMaster();
	void					CreateGuild();
	void					PlaySound( DWORD szSound );
	void					SayQuest( int nQuest, int nDialog );
	void					PrintSystemMessage( int nID );
	void					AddCondKey( DWORD szWord, DWORD szkey );		//????????????
	int						GetEmptyInventoryNum( DWORD dwItemId );
	void					LaunchQuest();									// Whether to show quest marker??
	void					Exit();										//??????????????????????
	int						GetPlayerExpPercent();
	void					SetLevel( int nSetLevel );
	void					AddGPPoint( int nAddGPPoint );

};

#endif
