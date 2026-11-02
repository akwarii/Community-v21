// Project.cpp: implementation of the CProject class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"

#include <limits>

#include "lang.h"

#include "Ship.h"
#ifdef __WORLDSERVER
#include "worldmng.h"
extern	CWorldMng	g_WorldMng;
#endif	// __WORLDSERVER

#include "guild.h"


#ifdef __WORLDSERVER
#include "guildquest.h"
#endif	// __WORLDSERVER

#undef max

#define SYNTAX_ERROR		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d syntax error %s" ), szFileName, script.GetLineNum(), nVal, script.token );
#define UNIDENTIFY_ERROR	FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d undefined define error %s" ), szFileName, script.GetLineNum(), nVal, script.token );
#define CUSTOM_ERROR(A)		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d %s %s" ), szFileName, script.GetLineNum(), nVal, A, script.token );		

enum AICMD {
	AICMD_NONE = 0,
	AICMD_SCAN, 
	AICMD_ATTACK, 		// Attack command.
	AICMD_ATK_HPCOND,	// hp comparison
	AICMD_ATK_LVCOND,	// lv comparison
	AICMD_RECOVERY,		// Recovery
	AICMD_RANGEATTACK,	// Ranged attack.
	AICMD_KEEP_RANGEATTACK,	// Distance-keeping ranged attack.
	AICMD_SUMMON,		// Summon
	AICMD_EVADE,		// Flee
	AICMD_HELPER,		// Call for help
	AICMD_BERSERK,		// Frenzy state
	AICMD_RANDOMTARGET,	// Attack a random opponent
	AICMD_LOOT,			// Looting mob.
};

// #SCAN block within AI{}.
BOOL CProject::LoadPropMoverEx_AI_SCAN( LPCTSTR szFileName, CScript &script, int nVal )
{
	AICMD nCommand = AICMD_NONE;

	script.GetToken();	// {
	if( script.token[0] != '{' )	// Is the { missing after #SCAN.
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d SCAN sector block { is missing." ), szFileName, script.GetLineNum(), nVal );
		return FALSE;
	}

	MoverProp* pProp = GetMoverProp( nVal );
	
	while(1)
	{
		script.GetToken();		// Read one token.
		if( script.token[0] == '}' )	// End of SCAN block.
			break;

		if( script.tokenType == IDENTIFIER )		// Token is an identifier.
		{
			if( nCommand == AICMD_SCAN )		// The scan command appeared.
			{
				if( _strcmpi( script.token, "job" ) == 0 )		// Scan job 
					pProp->m_nScanJob = script.GetNumber();
				else 
				if( _strcmpi( script.token, "range" ) == 0 )		// Scan range 
					pProp->m_nAttackFirstRange = static_cast< short >( script.GetNumber() );
				else 
				if( _strcmpi( script.token, "quest" ) == 0 )	// Scan players who have the quest 
					pProp->m_dwScanQuestId = script.GetNumber();
				else 
				if( _strcmpi( script.token, "item" ) == 0 )	// Scan players who have the item 
					pProp->m_dwScanItemIdx = script.GetNumber();
				else
				if( _strcmpi( script.token, "chao" ) == 0 )	// Scan players who have the item 
					pProp->m_nScanChao = script.GetNumber();
				else
				{
					// If the string after scan is nothing valid, there is a problem 
					SYNTAX_ERROR;
					return FALSE;
				}
			}
			if( _strcmpi( script.Token, "scan" ) == 0 )	// Command.
			{
				if( nCommand )	// A command was already set but another appeared.
				{
					SYNTAX_ERROR;
					return FALSE;
				}
				nCommand =	AICMD_SCAN;	// scan command
				//pProp->m_nAttackFirstRange = 3;
			}
		}
	}

	return TRUE;
}

// #BATTLE block within AI{}.
BOOL CProject::LoadPropMoverEx_AI_BATTLE( LPCTSTR szFileName, CScript &script, int nVal )
{
	AICMD nCommand = AICMD_NONE;

	script.GetToken();	// {
	if( script.token[0] != '{' )	// Is the { missing after #BATTLE.
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d BATTLE sector block { is missing." ), szFileName, script.GetLineNum(), nVal );
		return FALSE;
	}

	MoverProp* pProp = GetMoverProp( nVal );
	
	while(1)
	{
		script.GetToken();		// Read one token.
		if( script.token[0] == '}' )	// End of BATTLE block.
			break;

		if( script.tokenType == IDENTIFIER )		// Token is an identifier.
		{
			//---- Attack
			if( _strcmpi( script.token, "Attack" ) == 0 )	// Normal attack command.
			{
				nCommand =	AICMD_ATTACK;	//	Start of command "Attack".
				pProp->m_bMeleeAttack = 1;	// Also means there is a melee attack AI.
			} else
			//--- cunning
			if( _strcmpi( script.token, "cunning" ) == 0 )	// Level comparison on attack command
			{
				if( nCommand == 0 )		// Some command must come before the cunning command.
				{
					SYNTAX_ERROR;
					return FALSE;
				} else
				if( nCommand == AICMD_ATTACK )		// Attack <xxx> cunning was given in this form.
				{
					script.GetToken();
					if( _strcmpi( script.token, "low" ) == 0 )		// Attack if target level is lower
						pProp->m_nLvCond = 1;
					else if( _strcmpi( script.token, "Sam" ) == 0 )	// If target level is the same.
						pProp->m_nLvCond = 2;
					else if( _strcmpi( script.token, "Hi" ) == 0 )	// If target level is higher.
						pProp->m_nLvCond = 3;
					else
					{
						SYNTAX_ERROR;
						return FALSE;
					}
				}
			} else
			//--- Recovery
			if( _strcmpi( script.token, "Recovery" ) == 0 )	// Recovery command.
			{
				nCommand = AICMD_RECOVERY;		// Start of command "Recovery".
				pProp->m_bRecvCond = 1;			//For now default to 1 (heal in combat)
				pProp->m_nRecvCondMe = 0;
				pProp->m_nRecvCondHow = 100;
				pProp->m_nRecvCondMP = 0;
			} else
			//--- Target designation. u=others m=self only, a=others/self
			if( _strcmpi( script.token, "u" ) == 0 || 
				_strcmpi( script.token, "m" ) == 0 || 
				_strcmpi( script.token, "a" ) == 0 )	// Set target
			{
				if( nCommand == 0 )		// Some command must come before the u,m,a commands.
				{
					SYNTAX_ERROR;
					return FALSE;
				} else
				if( nCommand == AICMD_RECOVERY )		// recovery xx xx xx (u,m,a) was given in this form.
				{
//					script.GetToken();
					if( _strcmpi( script.token, "u" ) == 0 )		// Target is others.
						pProp->m_bRecvCondWho = 1;
					else if( _strcmpi( script.token, "m" ) == 0 )	// Target is self
						pProp->m_bRecvCondWho = 2;
					else if( _strcmpi( script.token, "a" ) == 0 )	// Target is others and self
						pProp->m_bRecvCondWho = 3;

					pProp->m_bRecvCond = 2;			// An option is attached, so heal in both combat and non-combat.
				}
			} else
			if( _strcmpi( script.token, "RangeAttack" ) == 0 )	// Ranged attack
			{
				nCommand = AICMD_RANGEATTACK;
			} else
			if( _strcmpi( script.token, "KeepRangeAttack" ) == 0 )	// Distance-keeping ranged attack
			{
				nCommand = AICMD_KEEP_RANGEATTACK;
			} else
			if( _strcmpi( script.token, "Summon" ) == 0 )		// Summon command
			{
				nCommand = AICMD_SUMMON;
			} else
			if( _strcmpi( script.token, "Evade" ) == 0 )			// Flee
			{
				nCommand = AICMD_EVADE;
			} else
			if( _strcmpi( script.token, "Helper" ) == 0 )		// Call for help.
			{
				nCommand = AICMD_HELPER;
				pProp->m_tmUnitHelp		= std::numeric_limits< DWORD >::max();			// How often (in seconds) to call helpers. If 0, only once at first.
				pProp->m_nHelpRangeMul	= 2;			// Default is within 2x sight radius.
				pProp->m_bHelpWho		= 1;
				//pProp->m_nCallHelperMax	= 1;			// By default, call any monster in sight.
			} else
			// Used in helper..
			if( _strcmpi( script.token, "all" ) == 0 ||
				_strcmpi( script.token, "sam" ) == 0 )
			{
				if( nCommand == 0 ) // all/sam Some command must come before the command.
				{
					SYNTAX_ERROR;
					return FALSE;
				} else
				if( nCommand == AICMD_HELPER )
				{
					if( _strcmpi( script.token, "all" ) == 0 )			// Anyone.
						pProp->m_bHelpWho = 1;	
					else if( _strcmpi( script.token, "sam" ) == 0 )		// Same species only
						pProp->m_bHelpWho = 2;
				}
			} else
			if( _strcmpi( script.token, "Berserk" ) == 0 )		// Frenzy.
			{
				nCommand = AICMD_BERSERK;
			} else
			if( _strcmpi( script.token, "Randomtarget" ) == 0 )	
			{
			} else
//			if( _strcmpi( script.token, "Loot" ) == 0 )		// Looting. Picking up items.
//			{
//				nCommand = AICMD_LOOT;
//				pProp->m_nLoot = 1;
//			} else
			{
				SYNTAX_ERROR;	// A strange command came in.
				return FALSE;
			}
		} else
		/////////// Token is a number.
		if( script.tokenType == NUMBER )
		{
			if( nCommand == 0 )		// A number appeared without any command.
			{
				SYNTAX_ERROR;
				return FALSE;
			} else
			if( nCommand == AICMD_ATTACK )		// The attack command appeared.
			{
				int nNum = atoi( script.token );		// Convert parameter value to a number.
				// nNum is opponent HP %;
				pProp->m_nHPCond = nNum;				// For an aggressive mob, attack if target HP is below nNum%.
			} else
			if( nCommand == AICMD_RECOVERY )	// Recovery command
			{
				int nNum = atoi( script.token );
				if( pProp->m_nRecvCondMe == 0 )		// First parameter (my HP at what % or below?)
				{
					pProp->m_nRecvCondMe = nNum;
				} else
				if( pProp->m_nRecvCondHow == 100 )	// Second parameter (what % to heal)
				{
					pProp->m_nRecvCondHow = nNum;
				} else
				if( pProp->m_nRecvCondMP == 0 )		// What % of mana to consume.
				{
					pProp->m_nRecvCondMP = nNum;
				}
			} else
			if( nCommand == AICMD_RANGEATTACK || nCommand == AICMD_KEEP_RANGEATTACK )	// Ranged attack command
			{
				int nJob = MAX_JOB;
				int nRange	= atoi( script.token );			

				if( nCommand == AICMD_KEEP_RANGEATTACK )
				{
					nRange |= 0x80;		// KEEP_RANGE turns on the top 1 bit.
					if( nJob >= MAX_JOB )		// All jobs.
					{
						memset( pProp->m_bRangeAttack, nRange, sizeof(pProp->m_bRangeAttack) );		// Set the same value for all jobs.
					} else
					{
						if( nJob >0 || nJob < MAX_JOB )
							pProp->m_bRangeAttack[ nJob ] = (BYTE)nRange;		// Store the ranged attack length of that job.
						else
							SYNTAX_ERROR;
					}
				} else
				{
					if( nJob >= MAX_JOB )		// All jobs.
					{
						memset( pProp->m_bRangeAttack, nRange, sizeof(pProp->m_bRangeAttack) );		// Set the same value for all jobs.
					} else
					{
						if( nJob >0 || nJob < MAX_JOB )
							pProp->m_bRangeAttack[ nJob ] = (BYTE)nRange;		// Store the ranged attack length of that job.
						else
							SYNTAX_ERROR;
					}
				}
			} else
			if( nCommand == AICMD_SUMMON )		// The summon command appeared.
			{
				pProp->m_nSummProb = atoi( script.token );	// Success chance when summoning
				pProp->m_nSummNum  = script.GetNumber();		// How many to summon at once.
				if( pProp->m_nSummNum > MAX_SUMMON )
				{
					CUSTOM_ERROR( "Too many summonable" );
					pProp->m_nSummNum = MAX_SUMMON;		//sun: 12, monster summon rule change
				}

				script.GetToken();					// Monster ID
				if( script.tokenType != NUMBER )
					UNIDENTIFY_ERROR;
				pProp->m_nSummID = atoi( script.token );
				if( GetMoverProp( pProp->m_nSummID ) == NULL )
					CUSTOM_ERROR( "Specified monster ID is not in the property" );
			} else
			if( nCommand == AICMD_EVADE )	// The flee command appeared.
			{
				pProp->m_nRunawayHP = static_cast< short >( atoi( script.token ) );		// Flee at what % remaining?
			} else
			if( nCommand == AICMD_HELPER )	// The helper command appeared.
			{
				int nNum = atoi( script.token );
				if( pProp->m_tmUnitHelp == std::numeric_limits< DWORD >::max() )		// If the parameter has not been specified yet..
					pProp->m_tmUnitHelp = (DWORD)nNum;		// How often (in seconds) to try calling helpers.
				else if( pProp->m_nHelpRangeMul == 2 )		// If the parameter has not been specified yet..
					pProp->m_nHelpRangeMul = nNum;			// Sight multiplier
			} else
			if( nCommand == AICMD_BERSERK )	// The berserker command appeared.
			{
				pProp->m_nBerserkHP = atoi( script.token );		// % needed to become berserk. 0 means no berserk.
				pProp->m_fBerserkDmgMul = script.GetFloat();	// Damage multiplier when berserk.
				if( pProp->m_fBerserkDmgMul <= 0 || pProp->m_fBerserkDmgMul >= 20.0f )
				{
					CString str;
					str.Format( "The damage multiplier range of the Berserk command seems wrong? %f", pProp->m_fBerserkDmgMul );
					CUSTOM_ERROR( (LPCTSTR)str );
				}
			}
		}
		
	}
	
	return TRUE;
}

// #MOVE block within AI{}.
BOOL CProject::LoadPropMoverEx_AI_MOVE( LPCTSTR szFileName, CScript &script, int nVal )
{
	AICMD nCommand = AICMD_NONE;
	
	script.GetToken();	// {
	if( script.token[0] != '{' )	// Is the { missing after #MOVE.
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d MOVE sector block { missing." ), szFileName, script.GetLineNum(), nVal );
		return FALSE;
	}
	
	MoverProp* pProp = GetMoverProp( nVal );
	
	while(1)
	{
		script.GetToken();		// Read one token.
		if( script.token[0] == '}' )	// End of MOVE block.
			break;

		if( script.tokenType == IDENTIFIER )		// Token is an identifier.
		{
			if( _strcmpi( script.token, "Loot" ) == 0 )		// Looting. Picking up items.
			{
				nCommand = AICMD_LOOT;
//				pProp->m_nLoot = 1;		// Kang: temporarily disabled
				pProp->m_nLoot	= 0;
			} else
			if( _strcmpi( script.token, "d" ) == 0 )		// Loot command option
			{
//				pProp->m_nLoot = 2;		// 2 is the d option.
				pProp->m_nLoot	= 0;	// Kang: temporarily disabled
			} else
			{
				SYNTAX_ERROR;	// A strange command came in.
				return FALSE;
			}
		} else
		/////////// Token is a number.
		if( script.tokenType == NUMBER )
		{
			if( nCommand == 0 )		// A number appeared without any command.
			{
				SYNTAX_ERROR;
				return FALSE;
			}
			else if( nCommand == AICMD_LOOT )
			{
				if( script.tokenType != NUMBER )
					UNIDENTIFY_ERROR;
				pProp->m_nLootProb = atoi( script.token );
			}
		}
	}
	
	return TRUE;
}


// AI {} block handling in propMoverEx.script.
BOOL CProject::LoadPropMoverEx_AI( LPCTSTR szFileName, CScript &script, int nVal )
{
	script.GetToken();		// {

	if( script.token[0] != '{' )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d { missing after AI." ), szFileName, script.GetLineNum(), nVal );
		return FALSE;
	}

	while(1)
	{
		script.GetToken();

		if( script.token[0] == '}' )		// Read until the block ends.
			break;

		// Start of sector block.
		if( script.token[0] == '#' )		// A #???? block must appear.  They are read all at once with #SCAN.
		{
//			script.GetToken();	// SCAN/BATTLE/MOVING
			if( _strcmpi( script.Token, "#SCAN" ) == 0 )	// 
			{
				if( LoadPropMoverEx_AI_SCAN( szFileName, script, nVal ) == FALSE )
					return FALSE;
			} else
			if( _strcmpi( script.Token, "#BATTLE" ) == 0 )	
			{
				if( LoadPropMoverEx_AI_BATTLE( szFileName, script, nVal ) == FALSE )
					return FALSE;
			} else
			if( _strcmpi( script.Token, "#MOVE" ) == 0 )	
			{
				if( LoadPropMoverEx_AI_MOVE( szFileName, script, nVal ) == FALSE )
					return FALSE;
			} else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d sector block name is strange (%s)" ), szFileName, script.GetLineNum(), nVal, script.Token );
				return FALSE;
			}
		} else
		{
			// No sector block.
			FLERROR_LOG( PROGRAM_NAME, _T( "%s(%d) : MoverID=%d sector block (<) missing." ), szFileName, script.GetLineNum(), nVal );
			return FALSE;
		}
	}

	return TRUE;
}

