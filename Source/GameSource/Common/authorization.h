#ifndef __AUTHORIZATION_H
#define __AUTHORIZATION_H

// AUTHORAZATION definitions. The closer to ADMINISTRATOR, the more super the account.

#define AUTH_OBSERVER      'D' // Observer account ; for broadcasting, monitoring, surveillance
#define AUTH_GENERAL       'F' // Regular user
#define AUTH_LOGCHATTING   'G' // Regular user whose chat log will be kept
#define AUTH_JOURNALIST    'H' // Reporter authority for covering the game
#define AUTH_HELPER        'J' // Semi-operator authority ; game master to help users
#define AUTH_GAMEMASTER    'L' // Game master ; account that can run the whole game GM_LEVEL_1
#define AUTH_GAMEMASTER2   'M' // Game master ; account that can run the whole game GM_LEVEL_2
#define AUTH_GAMEMASTER3   'N' // Game master ; account that can run the whole game GM_LEVEL_3
#define AUTH_OPERATOR      'O' // Dummy account ; currently set to the same function as AUTH_ADMINISTRATOR GM_LEVEL_4
#define AUTH_ADMINISTRATOR 'P' // Administrator account ; can use all functions. GM_LEVEL_4


// Mode (invincible, invisible, etc.) uses CMover::m_dwMode. It would be nice if the defines had a prefix. -xuzhu-
// 1, 2, 4, 8, 10, 20, 40...
#define MATCHLESS_MODE			(DWORD)0x00000001	// Invincible state
#define TRANSPARENT_MODE		(DWORD)0x00000002	// Invisible state
#define ONEKILL_MODE			(DWORD)0x00000004	// One-hit kill state
#define DONMOVE_MODE			(DWORD)0x00000008	// State of being unable to move
#define SAYTALK_MODE			(DWORD)0x00000010	// State of being unable to whisper
#define MATCHLESS2_MODE			(DWORD)0x00000020	// Invincible state 2 (takes damage but does not die.)
#define NO_ATTACK_MODE			(DWORD)0x00000040	// State of being unable to attack
#define ITEM_MODE				(DWORD)0x00000080	// Mode where items cannot be dropped or picked up
#define COMMUNITY_MODE			(DWORD)0x00000100	// Cannot do guild, party, friend, player trading, or private shop
#define TALK_MODE				(DWORD)0x00000200	// State of being unable to talk normally
#define SHOUTTALK_MODE			(DWORD)0x00000400	// State of being unable to shout
#define RECOVERCHAO_MODE		(DWORD)0x00000800	// Chaotic (PK) overcome mode
#define	FREEPK_MODE				(DWORD)0x00001000	// PK possible without pressing the CTRL key
#define	PVPCONFIRM_MODE			(DWORD)0x00002000	// PVP refused state
#define	QUERYSETPLAYERNAME_MODE	(DWORD)0x00004000	// Character name change enabled mode
#define	MODE_MAILBOX			(DWORD)0x00008000	// Unread letter

#define	EVENT_OLDBOY_MODE		(DWORD)0x00010000
#define	EQUIP_DENIAL_MODE		(DWORD)0x00020000	// Inspect refusal mode

#define MODE_EXPUP_STOP			(DWORD)0x00040000		// EXP gain prohibited mode.

#define GCWAR_NOT_CLICK_MODE	(DWORD)0x00080000		// Others cannot click on oneself... (picking pass)
#define GCWAR_RENDER_SKIP_MODE	(DWORD)0x00100000		// Skip rendering

#define	QUIZ_RENDER_SKIP_MODE		(DWORD)0x00200000	// Skip rendering in the quiz event area

#define OLD_KEYBOARD_MODE		(DWORD)0x00400000		// Previous keyboard mode	( KEYBOARD_SET )

#define	MODE_OPTION_DONT_RENDER_COSTUME1	(DWORD)0x00800000	// Whether to render costume 1

#define	MODE_OPTION_DONT_RENDER_MASK		(DWORD)0x01000000	// Whether to render mask

#define	MODE_OPTION_DONT_RENDER_COSTUME2	(DWORD)0x02000000	// Whether to render costume 2
#define	MODE_OPTION_DONT_RENDER_COSTUME3	(DWORD)0x04000000	// Whether to render costume 3
#define	MODE_OPTION_DONT_RENDER_COSTUME4	(DWORD)0x08000000	// Whether to render costume 4
#define	MODE_OPTION_DONT_RENDER_COSTUME5	(DWORD)0x0F000000	// Whether to render costume 5


#define FRESH_MODE			(DWORD)0x10000000	// Is this a character connecting for the first time
#define NOTFRESH_MODE		(DWORD)0x20000000	// Needed for changing face
#define NOTFRESH_MODE2		(DWORD)0x40000000	// Needed for changing face 2

#define	MODE_OUTOF_PARTYQUESTRGN	(DWORD)0x80000000	// Out of the party quest

#define DONTALK_MODE		(DWORD)0x00000610	// Sum of the unable-to-talk states TALK_MODE, SAYTALK_MODE, SHOUTTALK_MODE
#define OBSERVE_MODE		(DWORD)0x000000c0	// Sum of COMMUNITY_MODE, ITEM_MODE, ATACK_MODE, SHOUTTALK_MODE, SAYTALK_MODE
#define	ALL_MODE			(DWORD)0x000005d0


// PK, PVP, casting use CMover::m_dwStateMode.
#define STATE_PK_MODE			(DWORD)0x00000001	// PK state
#define STATE_PVP_MODE			(DWORD)0x00000002	// PVP state
#define STATE_BASEMOTION_MODE	(DWORD)0x00000004	// Casting state

#define STATE_BASEMOTION		(DWORD)0x0000000c	// STATE_BASEMOTION_MODE + STATE_BASEMOTION_END_MODE

#define STATEMODE_BASEMOTION_ON			(BYTE)0x00
#define STATEMODE_BASEMOTION_OFF		(BYTE)0x01
#define STATEMODE_BASEMOTION_CANCEL		(BYTE)0x02


#endif
