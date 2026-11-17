#ifndef __DEFINE_H_BEAST_3D
#define __DEFINE_H_BEAST_3D

#define FALSE                0 
#define TRUE                 1

// Item use timing (WhenUseItem)

#define WUI_NONE              0 // 
#define WUI_NOW               1 // Immediate use : used on the currently targeted object.
#define WUI_TARGETOBJ         2 // Target selection : used immediately upon selection. (Those needing a motion are used after the motion.)
#define WUI_TARGETOBJ2        3 // Target selection : two are selected, and it is used immediately upon the second selection. (Those needing a motion are used after the motion.)
#define WUI_TARGETINGOBJ      4 // Used immediately on the selected target. When there is no target, the cursor changes to a target selection icon. (Those needing a motion are used after the motion.)
#define WUI_TARGETOBJPTZ      5 // Target selection : two are selected; the first is an object, the second is a coordinate. (Those needing a motion are used after the motion.)
#define WUI_TARGETPTZ         6 // Target selection : used immediately upon selection. (Those needing a motion are used after the motion.)
#define WUI_TARGETMOVEOBJ     7 // Target selection : used after moving to the selected object.
#define WUI_TARGETMOVEPTZ     8 // Target selection : used after moving to the selected coordinate.
#define WUI_MENU              9 // Method where a related menu appears when using knowledge
#define	WUI_MENU_TOBJ        10 // Method of calling a menu and then using it on the target object
#define WUI_TARGETPTZ_IB     11 // Target selection : coordinate selection, Ignore Blocking
#define WUI_TARGETCURSORPTZ  12 // Target selection : on use, immediately uses the coordinate under the mouse cursor.

// Trigger timing (WhenExcuTe)
#define WET_NONE              0 // 
#define WET_NOW               1 // Immediately, no trigger timing needed
#define WET_DEAD              2 // When dying
#define WET_ATK               3 // When attacked
#define WET_ATKOTHER          4 // When the selected target is attacked 
#define WET_BODYSTATE         5 // When the body is in a specific state
#define WET_PARRY             6 // After a successful dodge
#define WET_ARROW             7 // When attacked by arrows
#define WET_BULLET            8 // When attacked by bullets 
#define WET_RANGE             9 // When attacked by both arrows and bullets
#define WET_MAGIC            10 // When attacked by a direct attack spell
#define WET_HIT              11 // When the target attacks 

// Execute Target (EXecuteTarget)
#define EXT_NONE             	 0 // 
#define EXT_SELFCHGPARAMET   	 1 // Change own parameter
#define EXT_OBJCHGPARAMET    	 2 // Change another's parameter
#define	EXT_MAGICSHOT		 	 3 // Triggers after the projectile has flown, but the projectile itself does not deal damage.
#define EXT_MAGICATK         	 4 // Direct magic attack
#define EXT_AMPLIFICATION    	 5 // Amplifies magic
#define EXT_ATTACKER         	 6 // Applies to the attacked target
#define EXT_MAGIC            	 7 // Other general magic
#define EXT_ANOTHER          	 8 // Applies to others only (unused)
#define EXT_ANOTHERWITH      	 9 // Applies to others or self
#define EXT_SUMMON           	10 // Summons a creature.
#define EXT_AROUNDATK		 	11 // Attacks surrounding enemies.
#define EXT_OTHER            	12 // Other miscellaneous
#define EXT_TROUPE           	13 // Targets the troupe
#define EXT_MAGICATKSHOT     	14 // Magic attack skill with a projectile
#define EXT_MENTALATK		 	15 // Mental attack 
#define EXT_MELEEATKSHOT     	16 // Physical attack skill with a projectile
#define EXT_MELEEATK	     	17 // Close-range melee attack
#define EXT_RANGEATK	     	18 // Long-range non-magic attack
#define EXT_PET					19 // Long-range non-magic attack
#define EXT_TROUPEWITH			20 // Targets the troupe or myself
#define	EXT_ITEM				21 // An item use target is required.
#define	EXT_ITEM_ENCHANT		22 // An item use target is required, and an enchant effect is generated on use. 


// Who executed the script. (WhoExecuteScript)

#define WES_NONE             0 
#define WES_WORLD            1 // The field executed it.
#define WES_DEATH            2 // Executed upon death.
#define WES_DAMAGE           3 // Executed when damage is taken.
#define WES_EXECUTE          4 // Executed inside the Execute procedure.
#define WES_DIALOG           5 // Executed during dialogue.
#define WES_EVENT            6 // Executed in an event.
#define WES_SCHEDULE_BEGIN   7 // Executed when the schedule runs.
#define WES_SCHEDULE_END     8 // Executed when the schedule ends.

// Gender 
#define SEX_MALE             0
#define SEX_FEMALE           1
#define SEX_SEXLESS          2

// Monster flags: the flags column of Mover/propMover.csv (MoverProp::dwFlags)
#define MPF_FORCE_DROP       0x00000001 // a player's kill has no drop penalty for the level difference (Colosseum and event monsters)
#define MPF_SHARED_EXP       0x00000002 // the EXP of the kill goes to everyone around it (50 m) instead of the killer
#define MPF_STEAL_FREE       0x00000004 // anyone may join the fight: no kill steal check (event monsters)

// Object Type

#define OT_OBJ          0 // Background object 
#define OT_ANI          1 // Animated object 
#define OT_CTRL         2 // Special background object   
#define OT_SFX          3 // Special effect object 
#define OT_ITEM         4 // Item 
#define OT_MOVER        5 // Moving object 
#define OT_REGION       6 // Region (event, attribute)
#define OT_SHIP			7 // Airship
#define OT_PATH			8 // Airship
#define MAX_OBJTYPE     9

// Object Filter (source)

#define OF_OBJ          0x00000001 // Background object 
#define OF_ANI          0x00000002 // Animated background 
#define OF_CTRL         0x00000004 // Special background   
#define OF_SFX          0x00000008 // Special effect object 
#define OF_ITEM         0x00000010
#define OF_MOVER        0x00000020
#define OF_REGION       0x00000040
#define OF_SHIP			0x00000080

// Model Type

#define MODELTYPE_NONE               0
#define MODELTYPE_MESH               1
#define	MODELTYPE_ANIMATED_MESH		 2
#define MODELTYPE_BILLBOARD          3 
#define MODELTYPE_SFX                4 
#define MODELTYPE_ASE				 5		// ASE model

// Model Distant 
#define MD_FAR  0 //- Visible from far away. Houses, trees, giant objects
#define MD_MID  1 //- 
#define MD_NEAR 2 //- Prop 
#define MD_FIX  3 //- Fixed prop, always visible.

// Addition Texture
#define ATEX_NONE	0 //- Additional mapping not used
#define ATEX_00		0	// Texture set 00 (default)
#define ATEX_USE	1 //- Additional mapping used
#define ATEX_01		1	// Texture set 01
#define ATEX_02		2	// Texture set 02
#define ATEX_03		3	// Texture set 03
#define ATEX_04		4	// Texture set 04
#define ATEX_05		5	// Texture set 05
#define ATEX_06		6	// Texture set 06
#define ATEX_07		7	// Texture set 07
// Item Type

#define ITYPE_ITEM      0
#define ITYPE_CARD      1
#define ITYPE_CUBE      2 
#define ITYPE_PET		3

// Region attribute
#define RA_WORLD         0x00000001
#define RA_DUNGEON       0x00000002
#define RA_NEWBIE        0x00000004
#define RA_BEGIN         0x00000008
#define RA_SAFETY        0x00000010
#define RA_SHRINE        0x00000020
#define RA_FIGHT         0x00000040
#define RA_INN           0x00000080
#define RA_SIGHT         0x00000100
#define RA_DAMAGE        0x00000200
#define RA_TOWN          0x00000400
#define RA_DAYLIGHT      0x00000800
#define RA_PK            0x00001000
#define RA_OX            0x00002000
#define RA_DANGER        0x00004000
#define RA_NO_CHAT       0x00008000
#define RA_NO_ATTACK     0x00010000
#define RA_NO_DAMAGE     0x00020000
#define RA_NO_SKILL      0x00040000
#define RA_NO_ITEM       0x00080000
#define RA_NO_TELEPORT   0x00100000
#define RA_SCHOOL        0x00200000
#define RA_PENALTY_PK    0x00400000
#define	RA_COLLECTING	0x00800000

// Guild Logo
#define CUSTOM_LOGO_MAX		27

#define GM_LOGO_CH			21
#define GM_LOGO_EU			22
#define GM_LOGO_JP			23
#define GM_LOGO_PH			24
#define GM_LOGO_TH			25
#define GM_LOGO_TW			26
#define GM_LOGO_US			27

#define CITYN_FLARIS        1
#define CITYN_SAINTMORNING  2

#define LANDN_FLARIS        1
#define LANDN_SAINTMORNING  2




// Guide define
#define GUIDE_EVENT_MOVE				0
#define GUIDE_EVENT_KEY_MOVE			1
#define GUIDE_EVENT_KEY_RUN				2
#define GUIDE_EVENT_KEY_JUMP			3
#define GUIDE_EVENT_TRACKING_MOVE		4
#define GUIDE_EVENT_KEY_ZOOM			5
#define GUIDE_EVENT_CAMERAMOVE			6
#define GUIDE_EVENT_KEY_CAMERAMOVE		7
#define GUIDE_EVENT_INTRO				8
#define GUIDE_EVENT_END                 9
#define GUIDE_EVENT_BERSERKERMODE		10
#define GUIDE_FLIGHT					11
#define GUIDE_FLIGHT_METHOD				12

#define APP_SKILL_BEFOREJOB				13
#define APP_SKILL_AFTERJOB				14
#define APP_DEATH_FIELD					15
#define GUIDE_ESSENSE					16
#define GUIDE_CHANGEJOB					17
#define GUIDE_APP_GUILD					18


#define GUIDE_EVENT_MOUSE_MOVE					19
#define GUIDE_EVENT_KEY_WALK					20
#define GUIDE_EVENT_MOUSE_CAMERAMOVE			21
#define GUIDE_EVENT_WORLD_MAP					22
#define GUIDE_EVENT_WORLD_NAVI					23
#define GUIDE_EVENT_NORMAL_CHAT					24
#define GUIDE_EVENT_SHOUT_CHAT					25
#define GUIDE_EVENT_TROUPE_CHAT					26
#define GUIDE_EVENT_WHISPER_CHAT				27
#define GUIDE_EVENT_GUILD_CHAT					28
#define GUIDE_EVENT_SYSTEM_CHAT					29
#define GUIDE_EVENT_FILTER_CHAT					30
#define GUIDE_EVENT_STATUS_WIN					31
#define GUIDE_EVENT_CHARACTER_WIN				32
#define GUIDE_EVENT_INVENTORY_WIN				33
#define GUIDE_EVENT_QUEST_WIN					34
#define GUIDE_EVENT_QUICKSLOT					35
#define GUIDE_EVENT_TROUPE						36
#define GUIDE_EVENT_TROUPE_WIN					37
#define GUIDE_EVENT_CHARACTER_MENU				38
#define GUIDE_EVENT_TRADE						39
#define GUIDE_EVENT_STORE						40
#define GUIDE_EVENT_BANK						41
#define GUIDE_EVENT_MESSENGER					42
#define GUIDE_EVENT_MOTION						43
#define GUIDE_EVENT_CHEER						44



// AI
#define		MAX_SUMMON		8		// Maximum number of minions that can be summoned

// Useing attribute
#define UA_ITEM          0x00000001
#define UA_LEVEL         0x00000002
#define UA_QUEST         0x00000004
#define UA_CLASS         0x00000008
#define UA_GENDER        0x00000010
#define UA_TELEPORT      0x00000020
#define UA_QUEST_END     0x00000040
#define UA_PLAYER_ID     0x00000080

//Trap trigger type
#define TOT_RANDOM			0    // Random trigger
#define TOT_NOENDU		1    // Triggers when durability is 0

//#define	PK_NPC			-1
#define	PK_TIGER		0
#define	PK_LION			1
#define	PK_RABBIT		2
#define	PK_FOX			3
#define	PK_DRAGON		4
#define	PK_GRIFFIN		5
#define	PK_UNICORN		6
#define PK_MAX			7
const BYTE	PK_NPC		=	static_cast< BYTE >( -1 );


// Type of item created by the egg conversion result
#define	TI_GENERIC	0
#define	TI_PET	1

#define	PERIN_VALUE		100000000L

// point type
#define POINTTYPE_CAMPUS	1

// weather type
#define SEASON_NONE			0
#define SEASON_SPRING		1
#define SEASON_SUMMER		2
#define SEASON_FALL			3
#define SEASON_WINTER		4
#define SEASON_MAX			5


// Target when using an item with a skill attached (Item Skill Target)
#define IST_SELF			1	// Triggers on oneself
#define IST_ANOTHER			2	// Triggers on the opponent


#endif