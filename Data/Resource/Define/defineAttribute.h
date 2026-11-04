#ifndef __DEFINEATTRIBUTE
#define __DEFINEATTRIBUTE

// Virtual item type 
#define VT_ITEM                      1
#define VT_SKILL                     2

//Definition of 2nd-tier group name for drop rate increase skills
#define	SK2_DROPRATE_UP	1

//Definition of 3rd-tier group name for drop rate increase skills
#define SK3_ITEM_ALL	1
#define	SK3_ITEM_RARE	2


#define CT_STEP      1 // Originally CT_START
#define CT_CIRCLE    2
#define CT_FINISH    3
#define CT_GENERAL   4 // Originally CT_FG


// ItemSex
//#define IS_MALE 1 // Male only use
//#define IS_FEMALE 2 // Female only use

// Handed
#define HD_ONE                       1 // One-handed
#define HD_TWO                       2 // Two-handed 
#define HD_DUAL                      3 // Two-Weapon

// AtkType
#define AT_SLASH                     1 // Slash
#define AT_BLOW                      2 // Strike
#define AT_PIERCE                    3 // Thrust

// AtkStyle
#define AS_HORIZONTAL                0 // Horizontal swing
#define AS_VERTICAL                  1 // Vertical swing
#define AS_DIAGONAL                  2 // Diagonal swing
#define AS_THRUST                    3 // Thrust
#define AS_HEAD                      4 // Head (control part)
#define AS_CHEST                     5 // Chest (torso)
#define AS_ARM                       6 // Arms (attack part)
#define AS_LEG                       7 // Legs (movement part)
#define AS_BACK                      8 // Attack from behind

#define MAX_AS                       9 //

// WeaponType
#define WT_MELEE_SWD                 1 // Basic pattern attack formula using a sword
#define WT_MELEE_AXE                 2 // Basic pattern attack formula using an axe
#define WT_MELEE_STICK               3 // Basic pattern attack formula using a Cheer Stick
#define WT_MELEE_KNUCKLE             4 // Basic pattern attack formula using a Knuckle Hammer
#define WT_MELEE_STAFF               5 // Basic pattern attack formula using a Staff
#define WT_MAGIC_WAND                6 // Basic pattern attack formula using a Wand

/* 20050329 dummy added */
#define WT_MELEE_YOYO               20 // Basic pattern attack formula using a Yoyo
#define WT_RANGE_BOW                21 // Basic pattern attack formula using a Bow

#define WT_MELEE                     7 // Basic attack formula for direct attacks (Str)
#define WT_RANGE                     8 // Basic attack formula for long-range attacks (Dex)
#define WT_MAGIC                     9 // Basic attack formula for magic attacks (Int)
#define WT_CHEER                    10 // Basic attack Cheer Stick attack formula (*Sta, Int)
#define WT_GUN                      11 // Basic attack formula using a gun (Sta,*Dex)
#define WT_DOLL                     12 // Basic attack formula using a doll (*Sta,Dex)
#define WT_EQUIP                    13 // Skill formula applied by equipped gear (skill)
#define WT_PROPERTY                 14 // Formula applied when using a prop tool skill (skill, Dex)
#define WT_ACROBAT                  15 // Formula applied when using an acrobatics skill (skill, Dex)
#define WT_THROWITEM                16 // Formula applied when using the item throw skill of Herculean Strength (item weight, Sta, Dex)
#define WT_THROWING                 17 // Formula applied when using the tree/stone throw skill of Herculean Strength (skill, Sta, Dex)
#define WT_SWING                    18 // Formula applied when using the tree swing skill of Herculean Strength (skill, Sta, Dex)
#define WT_KNUCKLE                  19 // Formula applied when using the tree swing skill of Herculean Strength (skill, Sta, Dex)

//Attribute type

#define _NONE			0 //No attribute
#define _FIRE			1 //Fire attribute
#define _WATER			2 //Water attribute
#define _ELECTRICITY	3 //Electricity attribute
#define _WIND			4 //Wind attribute
#define _EARTH			5 //Earth attribute

// AttackRange
#define AR_SHORT                     1 // One-handed melee weapon
#define AR_LONG                      2 // Two-handed melee weapon
#define AR_FAR                       3 // Weapons like whips and spears
#define AR_RANGE                     4 // Shooting weapon
#define AR_WAND                      5 // Wand range
#define AR_HRANGE                    6 // Shooting weapon
#define AR_HWAND                     7 // Long wand range

// SpellAttribute
#define SA_DIRECTDMG                 1 // Direct damage
#define SA_OBJCHGPARAMET             2 // Change target's parameter
#define SA_SELFCHGPARAMET            3 // Change own parameter
#define SA_OTHERS                    4 // Other

//	SpellType
// #define ST_MIND 2 // Mind type // x
// #define ST_POISON 3 // Poison type // x
// #define ST_DARK 9 // Darkness type // x
// #define ST_LIGHT 10 // Light type // x


#define ST_MAGIC					0x01 // General magic // resource only

#define ST_ELECTRICITY				0x02 // Electricity type
#define ST_FIRE						0x04 // Fire type
#define ST_EARTH					0x08 // Earth type
#define ST_WIND						0x10 // Wind type
#define ST_WATER					0x20 // Water type

#define ST_ELECFIRE					0x06 // Electricity/Fire type
#define ST_ELECEARTH				0x0a // Electricity/Earth type
#define ST_ELECWIND					0x12 // Electricity/Wind type
#define ST_ELECWATER				0x22 // Electricity/Water type

#define ST_FIREEARTH				0x0c // Fire/Earth type
#define ST_FIREWIND					0x14 // Fire/Wind type
#define ST_FIREWATER				0x24 // Fire/Water type

#define ST_EARTHWIND				0x18 // Earth/Wind type
#define ST_EARTHWATER				0x28 // Earth/Water type

#define ST_WINDWATER				0x30 // Wind/Water type


// Skill Ready - skill preparation time
#define SR_AFTER                     1 // Cooldown triggers after skill use
#define SR_BEFORE                    2 // Cooldown triggers before skill use  

//	Spell Region
#define SRO_DIRECT                   1 // Single target 100%
#define SRO_REGION                   2 // Centered on target (target 100%, surroundings 100%)
#define SRO_EXTENT                   3 // Centered on target (target 100%, surroundings minimum damage)
#define SRO_SURROUND                 4 // Centered on target (target minimum, surroundings 100%)
#define SRO_DOUBLE                   5 // 100% re-judgment
#define SRO_LINE                     6 // Enemies in a straight line from the target (target 100%, surroundings 100%)
#define SRO_AROUND                   7 // Centered on target (target 0%, surroundings 100%)
#define SRO_TROUPE					 8 // Party members are the target.

//	Skill Type
#define KT_MAGIC                     1 // 
#define KT_SKILL                     2 // 

// Buff Tick Type
#define	BT_START					1	// Applied at Buff start (also applied on every tick)
#define	BT_TICK						2	// Applied on Buff ticks only

// CardType
#define CT_TELEPORT                  1 // Move to a specific area
#define CT_SUMMON                    2 // Summon a specific target

// Race
#define RACE_HUMAN                   1 // Human
#define RACE_ANIMAL                  2 // Animal
#define RACE_HUMANOID                3 // Human-like
#define RACE_MONSTER                 4 // Normal monster
#define RACE_UNDEAD                  5 // Undead
#define RACE_GHOST                   6 // Bodiless ghost
#define RACE_INSECT                  7 // Insect
#define RACE_MECHANIC                8 // Mechanical creature
#define RACE_ELEMENTAL               9 // Elemental creature


// Size
#define SIZE_TINY                    1 // 
#define SIZE_SMALL                   2 // 
#define SIZE_MIDDLE                  3 // 
#define SIZE_NORMAL                  4 // 
#define SIZE_TALL                    5 // 
#define SIZE_BIG                     6 // 
#define SIZE_GAINT                   7 // 

// dwClass 
#define RANK_LOW                     1 //
#define RANK_NORMAL                  2 //
#define RANK_CAPTAIN                 3 //
#define RANK_BOSS                    4 //
#define RANK_MIDBOSS				 5 // Mid-bosses such as Big Muscle, Krrr, and Mushmoot
#define RANK_MATERIAL                6 //
#define RANK_SUPER                   7 //
#define RANK_GUARD                   8 //
#define RANK_CITIZEN                 9 //
#define RANK_MAX					 10 // Increases when a monster rank is added. Parameter for the monster applicable grade value in propskill.csv

//dwAreaColor
#define AREA_NORMAL		1 // Normal area
#define AREA_CASH		2 // Paid map area
#define AREA_DUNGEON		3 // Normal dungeon area
#define AREA_INSTANCE		4 // Instance dungeon area


// Character State (character state change)
#define CHS_NORMAL				0			// Normal
#define CHS_GUARDARROW			0x00000001	// State that blocks arrows
#define CHS_GUARDBULLET			0x00000002	// State that blocks bullets
#define CHS_GROGGY				0x00000004	// Struck state (ouch!!)
#define CHS_STUN				0x00000008	// Stunned state - nProbability: probability dwSkillTime: duration
#define CHS_ANOMY				0x00000010	// Mentally confused state (ouch!!)
#define CHS_STARVE				0x00000020	// Starving state
#define CHS_PLASYARM			0x00000040	// Unable to attack due to shaking hands
#define CHS_MISSING				0x00000080	// Missed swing due to a specific situation
#define CHS_DARK				0x00000100	// Hit rate reduction nProbability: probability dwDestData2: hit rate to be modified.
#define CHS_LITHOSKIN			0x00000200	// Takes damage equal to the amount defended. Seriously damages armor.
#define CHS_INVISIBILITY		0x00000400	// Takes damage equal to the amount defended. Seriously damages armor.
#define CHS_POISON				0x00000800	// Poisoned state. nProbability: probability (use = if used as CHANCE) dwPainTime: every how many seconds? nDestData1: damage per tick: dwSkilltime: duration
#define CHS_SLOW				0x00001000	// Slowed state.
#define CHS_DMGREFLECT			0x00002000	// Damage reflection. Reflect Hit does not use this, because it is not a buff type
#define CHS_DOUBLE				0x00004000	// Double damage .
#define CHS_BLEEDING			0x00008000	// Bleeding: used the same way as poison
#define CHS_SILENT				0x00010000	// Silence
#define CHS_DMG_COUNTERATTACK	0x00020000	// Counterattack standby: when hit, the specified skill (destData2) triggers with the specified probability (destData1).
#define CHS_ATK_COUNTERATTACK	0x00040000	// Counterattack standby: when attacked, the specified skill (destData2) triggers with the specified probability (destData1).
#define CHS_LOOT				0x00080000	// Immobile state.

#define CHS_SETSTONE			0x00100000	// Petrified state.



#define CHS_SLEEPING			0x00200000	// Sleeping state.
//#define CHS_DEBUFFALL 0x00400000 // Removes all status effects.

#define	CHS_ATTACKSPEED_DOWN	0x00400000	// Attack speed decrease
#define	CHS_CRITICALRATE_DOWN	0x00800000	// Critical hit chance decrease
#define	CHS_CRITICALDMG_DOWN	0x01000000	//	Critical hit extra damage decrease



// A combination of the above...
// Set the Windows calculator to hex and add them up.
#define CHS_DARK_POISON								0x00000900	// Poison and Darkness
#define CHS_DARK_POISON_STUN						0x00000908	// Poison, Darkness and Stun 
#define CHS_LOOT_SLOW								0x00081000	// All movement impairment states (Root, Snare, Slow, etc.)
#define	CHS_DARK_POISON_STUN_BLEEDING				0x00008908	// Poison, Darkness, Stun, Bleeding
#define CHS_DARK_POISON_STUN_BLEEDING_DEBUFFALL		0x0039D908	// Poison, Darkness, Stun, Bleeding, Silence, Petrification, Double, Slow, Sleeping, Rooting <----- changed to remove all debuffs 11.11.04 Jeong Do-young

// Belligerence
#define BELLI_PEACEFUL                1 // Peace - does not retaliate even when attacked 
#define BELLI_CAUTIOUSATTACK          2 // Retaliates when attacked
#define BELLI_ACTIVEATTACK            3 // Always attacks 
#define BELLI_ALLIANCE                4
#define BELLI_ACTIVEATTACK_MELEE2X    5 // Character that always attacks and has only direct attacks (direct only)
#define BELLI_ACTIVEATTACK_MELEE      6 // Character that always attacks and has direct/long-range attacks (direct focused)
#define BELLI_ACTIVEATTACK_RANGE      7 // Character that always attacks and has long-range/direct attacks (long-range focused)
#define BELLI_CAUTIOUSATTACK_MELEE2X  8 // Character that retaliates when attacked and has only direct attacks (direct only)
#define BELLI_CAUTIOUSATTACK_MELEE    9 // Character that retaliates when attacked and has direct/long-range attacks (direct focused)
#define BELLI_CAUTIOUSATTACK_RANGE   10 // Character that retaliates when attacked and has long-range/direct attacks (long-range focused)
#define BELLI_MELEE2X                11 // Character that always attacks and has only direct attacks (direct only)
#define BELLI_MELEE                  12 // Character that always attacks and has direct/long-range attacks (direct focused)
#define BELLI_RANGE                  13 // Character that always attacks and has long-range/direct attacks (long-range focused)

// BloodColor
#define BLOOD_RED                    1
#define BLOOD_GREEN                  2
#define BLOOD_BLUE                   3
#define BLOOD_WHITE                  4
#define BLOOD_BLACK                  5

// Shelter
#define SHELTER_BASICZONE            1
#define SHELTER_TESTZONE             2
#define SHELTER_GRASS                3

// dwSfxElemental
#define ELEMENTAL_FIRE               1
#define ELEMENTAL_WATER              2
#define ELEMENTAL_WIND               3
#define ELEMENTAL_EARTH              4
#define ELEMENTAL_LASER              5
#define ELEMENTAL_DARK               6
#define ELEMENTAL_ELEC               7
#define ELEMENTAL_ANGEL_BLUE         8
#define ELEMENTAL_ANGEL_RED          9
#define ELEMENTAL_ANGEL_WHITE        10
#define ELEMENTAL_ANGEL_GREEN        11

// dwReferTarget
#define RT_ATTACK                    1
#define RT_TIME                      2
#define RT_HEAL                      3


// DestParam1 added
// Character related
#define DST_NONE					0
#define DST_STR                      1   // Str <-in use
#define DST_DEX                      2   // Dex <-in use
#define DST_INT                      3   // Int <-in use
#define DST_STA                      4   // Sta <-in use
#define DST_YOY_DMG		             5   // Yoyo damage
#define DST_BOW_DMG		             6   // Bow damage
#define DST_CHR_RANGE                7   // Attack range <-unused
#define DST_BLOCK_RANGE              8   // Block rate increase (against ranged attacks)
#define DST_CHR_CHANCECRITICAL       9   // 
#define DST_CHR_BLEEDING            10	//
#define DST_SPEED                   11  // 		<-in use
#define DST_ABILITY_MIN             12  // AbilityMin
#define DST_ABILITY_MAX             13  // AbilityMax
#define DST_BLOCK_MELEE             14  // Block rate increase (against melee attacks)
#define DST_MASTRY_EARTH            15  // 
#define DST_STOP_MOVEMENT           16  // Target cannot move (can still attack) <-unused
#define DST_MASTRY_FIRE             17  // 
#define DST_MASTRY_WATER            18  // 
#define DST_MASTRY_ELECTRICITY      19  // 
#define DST_MASTRY_WIND             20  //
#define DST_KNUCKLE_DMG             21  // Knuckle attack power increase
#define DST_PVP_DMG_RATE			22	// Final damage taken reduction rate in PVP //#define DST_ARM_RATE 22 // Diagonal Rate
//#define DST_LEG_RATE                23  // Thrust Rate
#define DST_ATTACKSPEED             24  // Attack Speed <-in use
#define DST_SWD_DMG                 25  // Extra damage <-in use
#define DST_ADJDEF                  26  // Adjestment Defense <-in use
#define DST_RESIST_MAGIC            27  // Resist Magic - total magic resistance value
#define DST_RESIST_ELECTRICITY      28  // Resist Electticity
#define DST_REFLECT_DAMAGE          29  // Reflect damage to the attacker (%), nAdj ratio of damage returned (100%=100) dwDestData1 probability (= is 100%)
#define DST_RESIST_FIRE             30  // Resist Fire
#define DST_RESIST_WIND             31  // Resist Wind
#define DST_RESIST_WATER            32  // Resist Water
#define DST_RESIST_EARTH            33  // Resist Earth
#define DST_AXE_DMG                 34  // Extra damage <-in use									
#define DST_HP_MAX                  35  // HP <-in use
#define DST_MP_MAX                  36  // MP			
#define DST_FP_MAX                  37  // FP
#define DST_HP                      38  // HP <-in use
#define DST_MP                      39  // MP <-in use
#define DST_FP                      40  // FP <-in use
#define DST_HP_RECOVERY             41  // HPRecovery
#define DST_MP_RECOVERY             42  // MPRecovery
#define DST_FP_RECOVERY             43  // FPRecovery
#define DST_KILL_HP					44	// HP recovery amount when killing an enemy
#define DST_KILL_MP					45	// MP recovery amount when killing an enemy
#define DST_KILL_FP					46	// FP recovery amount when killing an enemy
#define DST_ADJ_HITRATE             47  // AdjHitRate <-in use
//#define DST_ADJ_SPELLRATE           48  // AdjSpellRate
#define DST_CLEARBUFF				49  // Buff destruction.
#define DST_CHR_STEALHP_IMM         50  // Absorbs the specified amount of HP from the target
#define DST_ATTACKSPEED_RATE		51	// Attack speed increase rate //#define DST_ABRASION 51 // Abrasion
#define DST_HP_MAX_RATE				52	// DST_HP_MAX percent version //#define DST_ADJROLL 52 // AdjRoll
#define DST_MP_MAX_RATE				53	// Same //#define DST_AP 53 // When it rises to the maximum, attacks are interrupted. (continuous attacks are interrupted and ReAttackDelay applies) <-in use
#define DST_FP_MAX_RATE				54	// Same //#define DST_GROGGY 54 // Value required to trigger the hit reaction (attacks stop and a hit reaction is performed. ReAttackDelay applies at the same time)
#define DST_CHR_WEAEATKCHANGE	    55	// Raises the character's attribute attack power (released if the weapon has no attribute attack power or the weapon is changed)
#define DST_CHR_STEALHP				56  // Absorbs a certain percentage of the damage dealt as HP (life steal)
#define DST_CHR_CHANCESTUN			57  // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
#define DST_AUTOHP					58  // When the character's HP drops by a certain amount, HP is recovered automatically Adj: percentage of remaining HP Chg: percentage of HP recovered
#define DST_CHR_CHANCEDARK			59  // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
//#define DST_CHR_CHANCESKILL 60 // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
#define DST_CHR_CHANCEPOISON	    60  // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
#define DST_IMMUNITY	 			61  // Immunity
#define DST_ADDMAGIC				62 	// Magic addition
#define DST_CHR_DMG                 63  // Extra damage <-in use
#define DST_CHRSTATE                64  // Changes the character's state <-in use Adj: CHR_ series Chg: do not use. nProbability: probability dwSkillTime: time.
#define DST_PARRY                   65  // Adds evasion probability. <-in use
#define DST_ATKPOWER_RATE			66  // Attack power (used as %)
#define DST_EXPERIENCE				67  // Experience //#define DST_REATTACKDELAY 67 // Changes the re-attack speed
#define DST_JUMPING                 68  // Changes the character's jump height
#define DST_CHR_CHANCESTEALHP		69  // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
#define DST_CHR_CHANCEBLEEDING      70  // While the effect lasts, when attacking (with a certain probability Adj) the specified skill (Chg) triggers.
#define DST_RECOVERY_EXP            71  // Percentage of lost Exp recovered when the character is revived after death <-in use
#define DST_ADJDEF_RATE				72	// ADJDEF version used as a percentage.

#define	DST_MP_DEC_RATE				73	// MP consumption reduction rate
#define	DST_FP_DEC_RATE				74	// FP consumption reduction rate
#define	DST_SPELL_RATE				75	// Spell speed increase rate
#define	DST_CAST_CRITICAL_RATE		76	// Spell critical chance increase <-- unused
#define	DST_CRITICAL_BONUS			77	// Extra hit on critical hit
#define	DST_SKILL_LEVEL				78	// Skill level up
#define DST_MONSTER_DMG				79	// Damage increase when hunting monsters
#define DST_PVP_DMG					80	// Damage increase in PVP
#define DST_MELEE_STEALHP			81	// Life steal on normal attacks
#define	DST_HEAL					82	// Auto heal
#define DST_ATKPOWER				83	// Attack power

//	10th Legacy Master skill 
#define DST_ONEHANDMASTER_DMG       85	
#define DST_TWOHANDMASTER_DMG       86
#define DST_YOYOMASTER_DMG          87
#define DST_BOWMASTER_DMG           88
#define DST_KNUCKLEMASTER_DMG       89
#define DST_HAWKEYE_RATE            90
#define DST_RESIST_MAGIC_RATE       91
#define DST_GIFTBOX					92

#define	DST_RESTPOINT_RATE			93	// 15th Rest Energy increase rate (%)

#define DST_IGNORE_DMG_PVP			94	// PVP damage ignore (absolute value)


// 19th new option
#define	DST_TAKE_PVP_DMG_PHYSICAL_RATE		95		// Physical damage taken change in PVP (an input value of -10 applies a 10% reduction)
#define	DST_TAKE_PVP_DMG_MAGIC_RATE			96		// Magic damage taken change in PVP (an input value of -10 applies a 10% reduction)
#define	DST_TAKE_PVE_DMG_PHYSICAL_RATE		97		// Physical damage taken change in PVE (an input value of -10 applies a 10% reduction)
#define	DST_TAKE_PVE_DMG_MAGIC_RATE			98		// Magic damage taken change in PVE (an input value of -10 applies a 10% reduction)
#define	DST_DROP_ITEM_ALLGRADE_RATE			99		// Item drop rate change (an input value of -10 applies a 10% reduction)
#define	DST_DROP_ITEM_ONEMORE_CHANCE		100		// Drop roll re-check (an input value of 10 gives a 10% chance to roll once more)
#define	DST_GIVE_PVE_DMG_ELEMENT_FIRE_RATE		101	//	Extra damage change against fire attribute monsters (an input value of 10 applies a 10% increase)
#define	DST_GIVE_PVE_DMG_ELEMENT_WATER_RATE		102	//	Extra damage change against water attribute monsters (an input value of 10 applies a 10% increase)
#define	DST_GIVE_PVE_DMG_ELEMENT_ELECT_RATE		103	//	Extra damage change against electricity attribute monsters (an input value of 10 applies a 10% increase)
#define	DST_GIVE_PVE_DMG_ELEMENT_WIND_RATE		104	//	Extra damage change against wind attribute monsters (an input value of 10 applies a 10% increase)
#define	DST_GIVE_PVE_DMG_ELEMENT_EARTH_RATE		105	//	Extra damage change against earth attribute monsters (an input value of 10 applies a 10% increase)
#define	DST_ADJ_ITEM_EQUIP_LEVEL				106	//	Item equip level change (an input value of -1 lowers the level by 1)
#define	DST_SKILL_LEVELUP_ALL					107	//	Increase all skill levels
#define	DST_GIVE_DMG_RATE_ENEMY_STUN			108	//	Extra damage change against stunned mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_DARK			109	//	Extra damage change against mobs in Darkness (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_POISON			110	//	Extra damage change against poisoned mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_SLOW			111	//	Extra damage change against slowed mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_BLEEDING		112	//	Extra damage change against bleeding mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_SILENT			113	//	Extra damage change against silenced mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_LOOT			114	//	Extra damage change against immobilized mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_SETSTONE		115	//	Extra damage change against petrified mobs (an input value of 10 applies a 10% increase)
#define	DST_GIVE_DMG_RATE_ENEMY_SLEEPING		116	//	Extra damage change against sleeping mobs (an input value of 10 applies a 10% increase)


#define MAX_ADJPARAMARY             117

// Identifier not added to ADJPARAMARRAY, used for setting and returning the current value ( GetPointParam, SetPointParam )
#define	DST_GOLD				10000
#define	DST_PXP					10001
#define DST_RESIST_ALL			10002	// Resist ALL - forms like (MAX_ADJPARAMARY + 3) are not recognized by the property.
#define DST_STAT_ALLUP			10003	//Raises all Status by +1.
#define DST_HPDMG_UP			10004
#define DST_DEFHITRATE_DOWN		10005
#define DST_CURECHR				10006		// Remove DST_CHRSTATE state
#define DST_HP_RECOVERY_RATE	10007		// HPRecovery Rate
#define DST_MP_RECOVERY_RATE	10008		// MPRecovery Rate
#define DST_FP_RECOVERY_RATE	10009		// FPRecovery Rate
#define	DST_LOCOMOTION			10010		// JUMP & SPEED
#define	DST_MASTRY_ALL			10011
#define DST_ALL_RECOVERY		10012
#define DST_ALL_RECOVERY_RATE	10013
#define DST_KILL_ALL			10014
#define DST_KILL_HP_RATE		10015
#define DST_KILL_MP_RATE		10016
#define DST_KILL_FP_RATE		10017
#define DST_KILL_ALL_RATE		10018
#define DST_ALL_DEC_RATE		10019

#define	DST_FORCE_DAMAGE_MAX_HP_RATE		10020		// Deals damage equal to x% of max HP. AdjParam ratio (max 10000%)
#define	DST_FORCE_DAMAGE_SAFE_HP_RATE		10021		// Deals damage so that x% of max HP remains. AdjParam ratio (max 10000%)
#define	DST_FORCE_DAMAGE_VALUE				10022		// Deal absolute damage AdjParam (damage)

#define DST_HEAL_HP_RATE					10030		// HP percentage recovery AdjParam (max 10000%)
#define DST_HEAL_MP_RATE					10031		// MP percentage recovery AdjParam (max 10000%)
#define DST_HEAL_FP_RATE					10032		// FP percentage recovery AdjParam (max 10000%)
#define DST_HEAL_HP_VALUE					10033		// HP absolute recovery AdjParam
#define DST_HEAL_MP_VALUE					10034		// MP absolute recovery AdjParam
#define DST_HEAL_FP_VALUE					10035		// FP absolute recovery AdjParam

#define DST_DEBUFF_ALL_CLEAR				10036

//11.10.04 Added parameter for the used buff skill maintenance condition column (skills that do not apply are marked with =)
#define	KEEP_EQUIP_YOYO					1				// Buff removed when the equipped Yoyo is unequipped
#define	KEEP_EQUIP_BOW					2				// Buff removed when the equipped Bow is unequipped
#define	KEEP_EQUIP_SWD					3				// Buff removed when the equipped sword is unequipped
#define	KEEP_EQUIP_AXE					4				// Buff removed when the equipped axe is unequipped
#define	KEEP_EQUIP_KNUCKLE				5				// Buff removed when the equipped Knuckle is unequipped
#define	KEEP_EQUIP_SHILED				6				// Buff removed when the equipped shield is unequipped
#define	KEEP_EQUIP_DUALWEAPON			7				// Buff removed when one of the two equipped weapons is unequipped
#define	KEEP_EQUIP_TWOHANDEDWEAPON		8				// Buff removed when the equipped two-handed weapon is unequipped
#define	KEEP_EQUIP_ELEMENTALWEAPON		9				// Buff removed when the equipped attribute weapon is unequipped


#endif
