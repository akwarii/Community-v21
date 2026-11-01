#ifndef __VERSION_COMMON_H__
#define __VERSION_COMMON_H__
#pragma once

#if !defined( _DEBUG )
#define	__MAINSERVER
#endif
#define	__VER 21


#if !defined( __MAINSERVER )
#define __INTERNALSERVER
#endif


#define __S1108_BACK_END_SYSTEM
#define __VENDOR_1106

#define __SFX_OPT		
#define __CPU_UTILDOWN_060502

// 16th
#if __VER >= 16
#define		__IMPROVE_MAP_SYSTEM			// Improved map system
#define		__GUILD_HOUSE_MIDDLE			// Guild house medium
#define		__BS_ADDOBJATTR_INVISIBLE		// Added attribute for CObj Invisible   --> planned for 16th 
#define		__BS_EFFECT_LUA					// Per-object-state effect presentation ( Lua base ) : CLIENT ONLY!!!!! EVER!!! ABSOLUTE!!!
#define		__BS_ADD_CONTINENT_WEATHER		// Added continent weather ( sunny weather due to global warming, does not change for any other reason )
#define		__BS_CHANGEABLE_WORLD_SEACLOUD	// Changeable world sea clouds 
#define		__ADDWEAPON_CROSSBOW16			// 16th additional weapon: crossbow
#define		__SKILL_UI16					// 16th SKILL UI
#define		__HYPERLINK_ITEM16				// Item link..
#define		__ENCHANT_BARUNA16				// New refining ( Baruna )
#define		__AGGRO16			//Aggro
#endif


// 20th
#if __VER >= 20

#define METEONYKER_SUBSUMMON		// meteonyker monsters can summon server monsters
#define	PARTY_WARP			// When set with SetPartyWarp( 1 ) in PartyDungeon.lua, warping is possible per party
#define SCRIPT_ENTER_INSTANCEDUNGEON	// Enter dungeon from script
#define	DAILY_QUEST			// Daily quest related
#define	INVENTORY_GENERAL54		// Inventory 42->54
#define	INVENTORY_ITEM_ALIGN		// Inventory item sorting
#define CARD_UPGRADE_SYSTEM			// Card upgrade system 
#define KEYBOARD_SET
//#define PAT_LOOTOPTION			// Add pet options
//#define	NEW_GUILD_WINLOG		// New guild war winner
//#define	SKILL_BUFF21			// Skill buff increase 14->21
//#define BARUNA_ULTIMATE_UPDATE		// Add Baruna Ultimate
#define		PASSWORD_RESET_2ND
#endif

#if __VER >= 21
#define PAT_LOOTOPTION			// Add pet options
#define	SKILL_BUFF21
#define ADD_CHARACTER_INFO_DISPLAY
#define COSTUME_UPGRADE_ENHANCEMENT_GEM
#define COSTUME_UPGRADE_MIX
#define ADD_INVENTORY_EDGE
#define ENCHANT_ABSOLUTE_MIX
#define BATTERY_PREMIUM
// 21.2 Version
#define GUILD_WINNER_BUFF
#define BARUNA_UPGRADE_ENHANCEMENT_GEM
#define BARUNA_UPGRADE_SUIT_PIERCING
#define BARUNA_UPGRADE_SMELT_SAFETY
#define INVENTORY_PET_COSTUME42
#endif

#if	  defined(__INTERNALSERVER)	// Internal office test server

// BEGIN =======================================================================================
// note: The following preprocessor definitions must not be damaged or removed from the code even if commented out. ( Only client )
//	#define		__YENV
//	#define		__YENV_WITHOUT_BUMP
//	#define		__Y_INTERFACE_VER3			// Interface version 3.0 - Neuz
//	#define		__CSC_UPDATE_WORLD3D		// World3D Object Culling update
//	#define		__FLYFF_INITPAGE_EXT
//	#define		__BS_DEATH_ACTION				// Presentation effect on entering the die state 
//	#define		__BS_CONSOLE
// END =========================================================================================

#ifndef	NO_GAMEGUARD
	#define		NO_GAMEGUARD
#endif

//	#define		__CPU_UTILDOWN_060502		// CPU usage reduction work TODO why only internal?
	#define		__SLIDE_060502				// Fix for sinking into the ground TODO why only internal?

	#define		__GUILDVOTE					// Guild vote 

	#define		__IAOBJ0622					// Send opponent target coordinates	// World, Neuz
	#define		__YNOTICE_UNI1026			// Notice Unicode support
	#define		__SKILL0517					// Skill level parameter

	#define		__TRAFIC_1218				// Packet info sent from the server
	#define		__Y_HAIR_BUG_FIX			// TODO Is this for testing?


	#define		__GLOBAL_COUNT_0705			// CTime::GetTimer TODO why is it not used?

	#define		__ATTACH_MODEL				// Attach another model to a model (wings...)

	#define		__BS_ADJUST_COLLISION		// Collision routine improvement ( 2009. 07. 28 )

//	#define		__USE_SOUND_LIB_FMOD		// change the FMOD

//	#define		__BS_TEST_MTE

#elif defined(__MAINSERVER)  // External live server

#endif	// end - defines per server type 

#ifndef NO_GAMEGUARD 
	#define	__NPROTECT_VER	4	
#endif	

#endif // VERSION_COMMON_H

//================================================================================================================================================================
//Note BEGIN
// The following symbols indicate that the code is meant as a comment. ( #define is not used for code brevity )
// Used regardless of version for work convenience and for other users.
//	_SUN_CHECKDATA_	,				gmpbigsun( 20100705 ) : Data verification and error fixes  
//  _SUN_LOCALIZE_WNDSTATUS ,		gmpbigsun( 20100727 ) : Localizing as a single whole image for windows that do not use Tile
//  _SUN_DEFAULT_WINDOW,			gmpbigsun( 20100830 ) : Windowed mode on first launch
//  _SUN_SKILLSFX_TO_LUA,			gmpbigsun( 20100928 ) : // skill sfx -> lua ( routine improvement, XI_SKILL_ removed ), PropSkill->sfxfields deleted
//	_SUN_PICKING_WITH_WND,			gmpbigsun( 20101006 ) : Window check when attempting object picking
//  _SUN_RESPWANINFO_VER8,			gmpbigsun( 20101012 ) : Added respawn info ( AI )
//	_SUN_JAPAN_HANGAME_UI,			gmpbigsun( 20101021 ) : Japan Hangame user UI function change
//	_JIN_SHOP_CART,					flyingjin( 20101012 ) : 17th shopping cart implementation
//	_JIN_ITEM_CANCELLATION,			flyingjin( 20101109 ) : 17th unbind scroll
//	_JIN_NEW_INVENTORY,				flyingjin( 201011010 ): 17th inventory expansion
//  _JIN_NEW_BARUNA_PEARCING,		flyingjin( 20101115 ) : 17th Baruna piercing
//  _JIN_ITEM_CHARGE,				flyingjin( 20101221 ) : 17th paid item (premium) system
//  _SUN_ENCHANT_EFFECT17,			gmpbigsun( 20110116 ) : 17th new refining effect
//  _JIN_COSTUME_MIX,				flyingjin( 20110119 ) : 17th costume synthesis
//	_JIN_TELEPORT,					flyingjin( 20110221 ) : 17th teleport map
//  _SUN_RIDER_ANIMATION			gmpbigsun( 20110328 ) : Added rider animation
//  _SUN_RENDER_QUESTEMOTICON		gmpbigsun( 20110414 ) : Render quest emoticons ( character, minimap, full map )
//  _SUN_SEMI_INDOOR				gmpbigsun( 20110414 ) : Same as outdoor but some ( like light objects ) behave like indoor
//	_JIN_WORLD_FREETICKET			flyingjin( 20010628 ) : 18th paid area free pass
//	_JIN_TREASURE_CHEST				flyingjin( 20010712 ) : 18th treasure chest item
//  _SUN_UPGRADE_WNDMANAGER			gmpbigsun( 20110725 ) : CWndManager improvement
//  _JIN_CHAR_SERVER_MOVEMENT       flyingjin( 20110822 ) : Character server transfer
//	_SUN_CIRCLE_MINIMAP				gmpbigsun( 20111020 ) : Circular minimap

//Note END
//================================================================================================================================================================

