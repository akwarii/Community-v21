#ifndef	__MOVERMSG_H__
#define	__MOVERMSG_H__


#define		OBJSTA_NONE					0x00000000	// No state.

// stop/move
#define		OBJSTA_STAND				0x00000001	// Idle state
#define		OBJSTA_STAND2				0x00000002	// Idle state EX
#define		OBJSTA_SIT					0x00000003	// Sit
#define		OBJSTA_FMOVE				0x00000004	// Walk forward
#define		OBJSTA_BMOVE				0x00000005	// Walk backward
#define		OBJSTA_LEFT					0x00000006	// Walk sideways (horizontal movement)
#define		OBJSTA_RIGHT				0x00000007	// 
#define		OBJSTA_PICKUP				0x00000008	// Pick up (items, etc.).

#define		OBJSTA_LMOVE				0x00000009	// Walk horizontally left
#define		OBJSTA_RMOVE				0x0000000a	// Walk horizontally right
#define		OBJSTA_STOP_RUN				0x0000000b	// Run in place

#define		OBJSTA_MOVE_ALL				0x000000FF
#define		OBJSTA_NOT_STAND			(OBJSTA_MOVE_ALL & (~OBJSTA_STAND))		// Is there anything other than STAND.

// turn
#define		OBJSTA_LTURN				0x00000100	// Turn left
#define		OBJSTA_RTURN				0x00000200	// Turn right
#define		OBJSTA_TURN_ALL				0x00000300	//
// look up/down
#define		OBJSTA_LOOKUP				0x00000400	//
#define		OBJSTA_LOOKDOWN				0x00000800	//
#define		OBJSTA_LOOK_ALL				0x00000C00

// jump
#define		OBJSTA_FJUMP_READY			0x00001000	// Pre-jump leap - forward jump
#define		OBJSTA_FJUMP				0x00002000	// Jumping
#define		OBJSTA_FFALL				0x00003000	// Falling
#define		OBJSTA_FLAND				0x00004000	// Landing
#define		OBJSTA_SJUMP1				0x00005000	// Pre-jump leap - jump in place
#define		OBJSTA_SJUMP2				0x00006000	// Jumping
#define		OBJSTA_SJUMP3				0x00007000	// Falling
#define		OBJSTA_SJUMP4				0x00008000	// Landing
#define		OBJSTA_BJUMP_READY			0x00009000	// Pre-jump leap - back jump
#define		OBJSTA_BJUMP				0x0000a000	// Jumping
#define		OBJSTA_BFALL				0x0000b000	// Falling
#define		OBJSTA_BLAND				0x0000c000	// Landing
#define		OBJSTA_JUMP_ALL				0x0000F000
// attack
#define		OBJSTA_ATK1					0x00010000	// In 1st combo attack motion
#define		OBJSTA_ATK2					0x00020000	// In 2nd combo attack motion
#define		OBJSTA_ATK3					0x00030000	// ...
#define		OBJSTA_ATK4					0x00040000	// ...				// May later be merged into a concept of "attacking"....
// wand attack
#define		OBJSTA_ATK_MAGIC1    		0x00050000	// In wand attack motion
#define		OBJSTA_ATK_RANGE1    		0x00060000	// In ranged attack motion
#define		OBJSTA_RANGE3				0x00070000	// 
#define		OBJSTA_RANGE4				0x00080000	// 
// melee skill
#define		OBJSTA_ATK_MELEESKILL		0x00090000	// In melee combat skill motion
#define		OBJSTA_ATK_RANGESKILL		0x000a0000	// In long-range combat skill motion
#define		OBJSTA_ATK_CASTING1			0x000b0000	// Magic casting 1 (start)
#define		OBJSTA_ATK_CASTING2			0x000c0000	// Magic casting 2 (loop.)
#define		OBJSTA_ATK_MAGICSKILL		0x000d0000	// Magic firing motion.
#define		OBJSTA_SP_ATK1				0x00100000	// Special attack: used by monsters.
#define		OBJSTA_SP_ATK2				0x00200000	// Special attack 2: used by monsters.

#define		OBJSTA_ATK5					0x00300000	// gmpbigsun( 20120222 ) : 5-hit consecutive motion.

#define		OBJSTA_ATK_ALL				0x00FF0000
//#define		OBJSTA_RANGE_ALL			0x0f000000
// damage
#define		OBJSTA_DMG					0x01000000	// Hit
#define		OBJSTA_DMG_RESERVED1		0x04000000	
#define		OBJSTA_DMG_RESERVED2		0x05000000	

#define		OBJSTA_DMG_FLY				0x02000000	// Big hit - flying away
#define		OBJSTA_DMG_DIE				0x03000000	// After big hit, flop onto the ground!
#define		OBJSTA_DMG_LIVE				0x06000000	// Get back up from the fallen state.
#define		OBJSTA_DMG_FLY_ALL			0x02000000	// All flying damage. Be careful not to use the 2nd bit elsewhere.

#define		OBJSTA_DEAD					0x08000000	// Dead and sprawled state (dead state)
#define		OBJSTA_DISAPPEAR			0x09000000	// Dying and vanishing state
#define		OBJSTA_RESURRECTION			0x0C000000	// Resurrection 0xd = 1101
#define		OBJSTA_DEAD_RESERVED1		0x0D000000	
#define		OBJSTA_DIE_ALL				0x08000000	// Death - dead if bit 0x00800000 is on.
#define		OBJSTA_DMG_ALL				0x0F000000	// Both hit & death

// General action - no other command can affect anything during this action.
#define		OBJSTA_COLLECT				0x10000000	// Gathering.
#define		OBJSTA_APPEAR				0x20000000	// Appearance scene.
#define		OBJSTA_APPEAR2				0x30000000  // Appearance scene 2
#define		OBJSTA_STUN					0x40000000	// Stun state.



#define		OBJSTA_SLEEPING				0x50000000	// Sleeping state.



#define		OBJSTA_ACTION_ALL			0xF0000000	// 

#define		OBJSTA_ALL	(OBJSTA_MOVE_ALL | OBJSTA_TURN_ALL | OBJSTA_LOOK_ALL | OBJSTA_JUMP_ALL | OBJSTA_ATK_ALL | OBJSTA_DMG_ALL | OBJSTA_ACTION_ALL )




// State Flag
#define		OBJSTAF_COMBAT				0x00000001	// Combat mode
#define		OBJSTAF_WALK				0x00000002	// Walking mode
#define		OBJSTAF_SIT					0x00000004	// Sitting state
#define		OBJSTAF_FLY					0x00000008	// Flight mode
#define		OBJSTAF_ACC					0x00000010	// Acceleration state
#define		OBJSTAF_ETC					0x00000020	// Custom motion
#define		OBJSTAF_ACCTURN				0x00000040	// Sharp turn.
#define		OBJSTAF_TURBO				0x00000080	// Turbo mode.

// Act Message
enum OBJMSG
{
	OBJMSG_NONE,
	OBJMSG_FORWARD,		// Move forward
	OBJMSG_BACKWARD,	// Move backward
	OBJMSG_STAND,		// Stand in place
	OBJMSG_SITDOWN,		// Sit down
	OBJMSG_STANDUP,		// Stand up. (when sitting)
	OBJMSG_STOP,		// Stop
	OBJMSG_ASTOP,		// Stop
	OBJMSG_LTURN,		// Turn left
	OBJMSG_RTURN,		// Turn right
	OBJMSG_STOP_TURN,		// Stop turning
	OBJMSG_PICKUP,		// Pick up.
	OBJMSG_RESURRECTION,	// Resurrect.
	OBJMSG_COLLECT,		// Gathering.
	OBJMSG_APPEAR,		// Appear
	OBJMSG_APPEAR2,		// Appear 2
	OBJMSG_STUN,		// Stun state
	OBJMSG_JUMP,		// Jump
	OBJMSG_MODE_COMBAT,		// Enter combat mode
	OBJMSG_MODE_PEACE,		// Enter peace mode,
	OBJMSG_MODE_WALK,		// Enter walk mode
	OBJMSG_MODE_RUN,		// Enter run mode
	OBJMSG_MODE_FLY,		// Enter flight mode
	OBJMSG_MODE_GROUND,		// Enter ground mode
	OBJMSG_MODE_TURBO_ON,	// Instant acceleration mode.
	OBJMSG_MODE_TURBO_OFF,	// Release acceleration mode.
	OBJMSG_MODE_TURN,
	OBJMSG_ACC_START,	// Start acceleration
	OBJMSG_ACC_STOP,	// Stop acceleration
	OBJMSG_ATK1,		// Start combo attack 1
	OBJMSG_ATK2,		// Start combo attack 2..
	OBJMSG_ATK3,
	OBJMSG_ATK4,
	OBJMSG_ATK5,
	OBJMSG_SP_ATK1,		// Special attack: used by monsters.
	OBJMSG_SP_ATK2,
	OBJMSG_ATK_RANGE1,	// Start ranged attack 1 - like a bow...
	OBJMSG_ATK_MAGIC1,	// Wand attack
	OBJMSG_MELEESKILL,
	OBJMSG_MAGICSKILL,
	OBJMSG_MAGICCASTING,
	OBJMSG_DIE,		// Die!
	OBJMSG_DAMAGE,			// Took damage.
	OBJMSG_DAMAGE_FORCE,	// Strong damage - flies away when hit.
	OBJMSG_LOOKUP,
	OBJMSG_LOOKDOWN,
	OBJMSG_STOP_LOOK,
	OBJMSG_MOTION,
	OBJMSG_TURNMOVE,
	OBJMSG_TURNMOVE2,
	OBJMSG_BASE_RADY,		// Basic casting motion
	OBJMSG_TEMP,
	OBJMSG_TEMP2,	// Attack message for debugging
	OBJMSG_TEMP3,
	OBJMSG_DESTPOS,
	OBJMSG_DESTOBJ,
	OBJMSG_FALL,
	OBJMSG_LFORWARD,
	OBJMSG_RFORWARD,
	OBJMSG_STOP_RUN,
	OBJMSG_SLEEPING,
	OBJMSG_LFORWARD2,	// KEYBOARD_SET
	OBJMSG_RFORWARD2,	// KEYBOARD_SET
	OBJMSG_LBACKWARD,	// KEYBOARD_SET
	OBJMSG_RBACKWARD,	// KEYBOARD_SET
//	OBJMSG_KFORWARD,
};

// Object action
enum OBJACT
{
	OBJACT_NONE,
//	OBJACT_MOVETO_OBJ,	
//	OBJACT_MOVETO_POS,
	OBJACT_MELEE_ATTACK,
	OBJACT_MAGIC_ATTACK,
	OBJACT_RANGE_ATTACK,
	OBJACT_SP_ATTACK,
	OBJACT_USESKILL,
	OBJACT_USEITEM,
	OBJACT_COLLECT,

};

#define		MVRF_NONE			0x00000000
#define		MVRF_SKILL			0x00000001		// Using consecutive skills.
#define		MVRF_CRITICAL		0x00000002		// Critical mode. One-time use.
#define		MVRF_TRACKING		0x00000004		// In auto-chase mode while flying.
#define		MVRF_WARMARK		0x00000008		// Whether the combat mark is shown above the head. If 0, call CreateSfx and set it to 1.
#define		MVRF_COLLECT		0x00000010		// Gathering effect.
#define		MVRF_HITCONT		0x00000020		// ON continuously from the normal attack hit point until the animation ends
#define		MVRF_LASERCHARGE	0x00000040		// Laser charging.
#define		MVRF_EFFECT1		0x00000080		// Effect that lets each mover carry one (like Rizem..)
#define		MVRF_NOMOVE			0x00000100		// Movement prohibited. Cannot move from the spot.
#define		MVRF_NOATTACK		0x00000200		// Attack prohibited. Cannot use melee/wand/skill attacks or skills AttackSpeed Hack
#define		MVRF_NOUSERITEM		0x00000400		// Item use prohibited. 
#define		MVRF_NOANI			0x00000800		// Animation prohibited.
#define		MVRF_NOACTION		(MVRF_NOMOVE | MVRF_NOATTACK | MVRF_NOUSERITEM)		// Action prohibited ( movement/attack/skill/item combined )
#define		MVRF_FREEZE			(MVRF_NOANI | MVRF_NOACTION)	// Both animation and all actions stop.
#define		MVRF_MEDITATION_SIT	0x00001000		// Sit flag after using meditation - because it must sit only the first time.
#define		MVRF_SETITEMSFX		0x00002000		// Set item effect


#define		ENEMY_PVP_PARTY		0		// Party duel
#define		ENEMY_WAR			1		// Guild war
#define		ENEMY_PK			2		// PK
#define		ENEMY_PVP			3		// Duel

#endif	// __MOVERMSG_H__
