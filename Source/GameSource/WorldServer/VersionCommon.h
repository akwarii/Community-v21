#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__

#define	__VER	21

#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif
#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif


#define		D3DDEVICE	NULL

#define		__SERVER					// define to avoid building client-only code
#define		__X15

#define		__S1108_BACK_END_SYSTEM		// Back-end system Trans, World, Neuz
#define		__RES0807					// Respawn improvement
#define		__CPU_UTILDOWN_060502		// CPU usage reduction work
#define		__SLIDE_060502				// Fix for sinking into the ground


#define		__VENDOR_1106				// Characters allowed in private shops

#define		__SCHEDULED_EVENT_GIFT				// Give item on level-up to a specific level TODO defined only in worldserver
#define		__SCHEDULED_EVENT_CHEEREXP			// Lua event - cheer experience setting TODO defined only in worldserver
#define		__SCHEDULED_EVENT_SPAWN			// Item and monster spawn event
#define		__SCHEDULED_EVENT_KEEPCONNECT		// Cumulative login item reward event


#define		__EVENT_MONSTER				// Event monster (WorldServer) TODO defined only in worldserver


#define		__LAYER_1015				// Dynamic object layer
#define		__LAYER_1021				// __LAYER_1015 respawn


#define		__PERIN_BUY_BUG				// Code for checking the Penya repeated-purchase bug
#define		__GLOBAL_COUNT_0705			// Changed so timers do not call timeGetTime() directly
#define		__EVENT_0117				// Lunar New Year event TODO defined only in worldserver



// 16th
#if __VER >= 16
	#define		__GUILD_HOUSE_MIDDLE		// Guild house medium
	#define		__MOVER_STATE_EFFECT		// Apply effects according to mover state value changes
	#define		__ENCHANT_BARUNA16			// New refining ( Baruna )
	#define		__HYPERLINK_ITEM16			// Item link..
	#define		__AGGRO16					// Add aggro
	#define		__ADDWEAPON_CROSSBOW16		// 16th additional weapon crossbow
#endif

// 20th
#if __VER >= 20

#define METEONYKER_SUBSUMMON		// Can summon server monsters of meteonyker monsters
#define	PARTY_WARP			// Party-wide warp is possible when set with party_warp = true in Dungeon/PartyDungeons.toml
#define SCRIPT_ENTER_INSTANCEDUNGEON	// Enter dungeon from script
#define	DAILY_QUEST			// Daily quest related
#define	INVENTORY_GENERAL54		// Inventory 42->54
#define	INVENTORY_ITEM_ALIGN		// Inventory item sorting
#define CARD_UPGRADE_SYSTEM			// Card upgrade system
#define KEYBOARD_SET
//#define PAT_LOOTOPTION			// Add pet option
//#define	NEW_GUILD_WINLOG		// New guild war winner
//#define	SKILL_BUFF21			// Skill buff increase 14->21
//#define BARUNA_ULTIMATE_UPDATE		// Add Baruna Ultimate
#define		PASSWORD_RESET_2ND
#endif

#if __VER >= 21
#define PAT_LOOTOPTION			// Add pet option
#define	SKILL_BUFF21
#define COSTUME_UPGRADE_ENHANCEMENT_GEM
#define COSTUME_UPGRADE_MIX
#define	ENCHANT_ABSOLUTE
#define ENCHANT_ABSOLUTE_MIX
#define BATTERY_PREMIUM
// 21.2 Version
#define GUILD_WINNER_BUFF		// 21st guild war buff test
#define BARUNA_UPGRADE_ENHANCEMENT_GEM
#define BARUNA_UPGRADE_SUIT_PIERCING
#define BARUNA_UPGRADE_SMELT_SAFETY
#define INVENTORY_PET_COSTUME42

#endif

#if	  defined(__INTERNALSERVER)	// Internal office test server

	#define		__GUILDVOTE					// Guild vote

	#define		__IAOBJ0622					// Send opponent target coordinates	// World, Neuz
	#define		__SKILL0517

	#define		__Y_HAIR_BUG_FIX


	#define		__PERF_0226

#elif defined(__MAINSERVER)	// External live server

	// Common definitions for overseas and domestic
	#define		__ON_ERROR
	#define		__IDC

#endif	// end - defines per server type

// Temporary - do not put anything here
#define		__REMOVE_SCIRPT_060712

#endif
