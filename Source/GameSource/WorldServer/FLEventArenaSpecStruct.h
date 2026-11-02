
#ifndef	__FLEVENTARENASPECSTRUCT_H__
#define	__FLEVENTARENASPECSTRUCT_H__


#include <defineEventArena.h>
#include "../CommonDefine/Spec/FLSpecStruct.h"
#include "../CommonDefine/Packet/FLPacketEventArena.h"


struct	T_EVENT_ARENA_TEAM_MEMBER_SPEC
{
	BYTE	byPartyNumber;			// Party number
	TCHAR	szCharName[MAX_NAME];	// Character name
};

struct	T_EVENT_ARENA_TONEMENT_SPEC
{
	TCHAR	szName[MAX_EVENT_ARENA_TONEMENT_NAME];	// Tournament name
	int		nNeedWinCount;							// Required wins
	TCHAR	szDesc[MAX_EVENT_ARENA_TONEMENT_DESC];	// Description
};

struct	T_EVENT_ARENA_GIVE_ITEM_SPEC
{
	DWORD	dwItemIndex;			// Item index
	BYTE	byCount;				// Number to give
};


struct	T_EVENT_ARENA_TIME_CONFIG_SPEC
{
	DWORD	dwBattleTime;			// Battle time (in seconds)
	DWORD	dwCallWaitTime;			// Summon wait time (in seconds)
	DWORD	dwBattleStandbyTime;	// Battle wait time (in seconds)
	DWORD	dwWinnerDisplayTime;	// Winner display time (in seconds)
};

struct	T_EVENT_ARENA_START_POSITION_SPEC
{
	int					nStartKind;	// Start position type
	int					nTeam;		// Team type

	T_WORLD_POSITION	tPosition;	// Position

	DWORD				dwRadius;	// Radius
};




#endif
