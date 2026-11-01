#ifndef __VERSION_COMMON__
#define __VERSION_COMMON__
#define	__VER	21

#if !defined( _DEBUG )
	#define	__MAINSERVER
#endif

#if !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

#define		__SERVER					// define to avoid building client-only code

#define		__S1108_BACK_END_SYSTEM		// Back-end system Trans, World, Neuz TODO not used by CoreServer
#define		__SKILL_0205				// Save only the skill-changed part TODO used only by DatabaseServer
#define		__VENDOR_1106				// Characters allowed in a personal shop title TODO not used by CoreServer
#define		__LAYER_1015				// Save layer
#define		__PERIN_BUY_BUG				// Code for checking the Penya repeated-purchase bug TODO not used by client

#define		DAILY_QUEST

#define		PASSWORD_RESET_2ND

// 16th
#if __VER >= 16
	#define		__GUILD_HOUSE_MIDDLE		// Guild house medium
	#define		__ENCHANT_BARUNA16			// New refinement ( Varuna )
#endif

// 20th
#if __VER >= 20
#define	INVENTORY_GENERAL54		// Inventory 42->54
#endif


#if __VER >= 21
#define COSTUME_UPGRADE_ENHANCEMENT_GEM
#define BARUNA_UPGRADE_ENHANCEMENT_GEM
#define INVENTORY_PET_COSTUME42
#endif


#if	  defined(__INTERNALSERVER)			// Internal office test server

	#define		__GUILDVOTE				// Guild vote 

#elif defined(__MAINSERVER)				// External live server 

	#define		__IDC

#endif	// end - defines per server type 

#endif