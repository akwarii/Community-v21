#ifndef __PROJECTCMN_H__
#define	__PROJECTCMN_H__

#include <map>
#include <set>
#include <string>
#include <vector>

#define	MAX_OBJARRAY			8
#define	MAX_QUICKSLOT			21
#define	MAX_EQUIPMENT			18

#define	MAX_INVENTORY_OLD		42
#ifdef INVENTORY_GENERAL54
#define MAX_INVENTORY_GENERAL	54
#else
#define MAX_INVENTORY_GENERAL	42
#endif	// INVENTORY_GENERAL54
#ifdef INVENTORY_PET_COSTUME42
#define MAX_INVENTORY_PET		42
#define MAX_INVENTORY_COSTUME	42
#else
#define MAX_INVENTORY_PET		24
#define MAX_INVENTORY_COSTUME	24
#endif
#define MAX_INVENTORY_QUEST		24

#define MAX_INVENINDEX_GENERAL		( MAX_HUMAN_PARTS + MAX_INVENTORY_GENERAL )
#define MAX_INVENINDEX_PET			( MAX_HUMAN_PARTS + MAX_INVENTORY_GENERAL + MAX_INVENTORY_PET )
#define MAX_INVENINDEX_COSTUME		( MAX_HUMAN_PARTS + MAX_INVENTORY_GENERAL + MAX_INVENTORY_PET + MAX_INVENTORY_COSTUME )
#define MAX_INVENINDEX_QUEST		( MAX_HUMAN_PARTS + MAX_INVENTORY_GENERAL + MAX_INVENTORY_PET + MAX_INVENTORY_COSTUME + MAX_INVENTORY_QUEST )

#if __VER >= 17

#define	MAX_INVENTORY			( MAX_INVENTORY_GENERAL + MAX_INVENTORY_PET + MAX_INVENTORY_COSTUME + MAX_INVENTORY_QUEST )

#else // __VER >= 17

#define	MAX_INVENTORY			MAX_INVENTORY_OLD

#endif // __VER >= 17


#define MAX_HUMAN_PARTS_OLD		31	// Previous parts size..
#define MAX_HUMAN_PARTS_ADD		19	// Parts size increased with the inventory expansion so that future expansion is easier..

#define	MAX_HUMAN_PARTS         ( MAX_HUMAN_PARTS_OLD + MAX_HUMAN_PARTS_ADD )



#define MAX_GUILDBANK			42
#define	MAX_BANK				42
#define	MAX_DEFAULT_POCKET		6
#define	MAX_EXTENSION_POCKET	24
#define	MAX_REPAIR				16
//#define	MAX_TRADE				25
const	BYTE MAX_TRADE			=	25;
#define	MAX_VENDITEM			30
#define	MAX_REPAIRINGITEM		25
#define	MAX_VENDORNAME			48
#define	MAX_STUFF				( MAX_INVENTORY + MAX_QUICKSLOT )
#define	MAX_EXPSKILL			21
#define	MAX_EXPCHARACTER		200
#define	MAX_FXPCHARACTER		200
#define	MAX_VENDOR_INVENTORY	100
#define	MAX_VENDOR_INVENTORY_TAB 4

//#define	MAX_QUEST				100
//#define	MAX_COMPLETE_QUEST		300
//#define 	MAX_CHECKED_QUEST		5

const size_t	MAX_QUEST				= 100;
const size_t	MAX_DOING_QUEST			= 60;
const size_t	MAX_COMPLETE_QUEST		= 500;
const size_t	MAX_CHECKED_QUEST		= 5;
const size_t	MAX_QUEST_INDEX			= 9999;

#define MAX_VENDOR_NEW_INVENTAB 4


#define MAX_PARTYLEVEL			10
#define MAX_ADDEXPPARTY			16
#define MAX_RENEWEVENT			8000
#define MAX_REALITEM			8			// Event prize item
#define MAX_EVENTREALITEM		4096
#define MAX_EXPJOBLEVEL			90
#define	ITEM_KIND_MAX			100

//#define	MAX_SKILL_PARAM			2
//#define	MAX_ITEM_PARAM			3

const int	MAX_PROPMOVER =		2000;		// Maximum count of the MoverProp array

#define	MAX_HONOR_TITLE		150	// Master title limit

#define MAX_VENDOR_REVISION		20			//sun: 8, // __S8_VENDOR_REVISION
#define MAX_SHOP_BASESLOT		24

// #define dwDestParam1	dwDestParam[0]
// #define dwDestParam2	dwDestParam[1]
// #define nAdjParamVal1	nAdjParamVal[0]
// #define nAdjParamVal2	nAdjParamVal[1]
// #define dwChgParamVal1	dwChgParamVal[0]
// #define dwChgParamVal2	dwChgParamVal[1]
//
// //sun: 10, __PROP_0827
// #define dwDestParam3	dwDestParam[2]
// #define nAdjParamVal3	nAdjParamVal[2]
// #define dwChgParamVal3	dwChgParamVal[2]

#include <defineItemKind.h>		//sun: 9,
#ifdef __DBSERVER
#include "defineJob.h"
#endif


struct vector3
{
	float x;
	float y;
	float z;

	vector3() {
		x = .0f;
		y = .0f;
		z = .0f;
	}
	vector3(const float&& xx, const float&& yy, const float&&zz)
	{
		x = xx;
		y = yy;
		z = zz;
	}
};


struct tagColorText
{
	DWORD dwColor;
	TCHAR * lpszData;
};

struct ObjProp
{
	DWORD	dwID;			// Variable name
	TCHAR	szName[64];	// Korean name
	DWORD	dwType;
	DWORD	dwAI;			// AIInterface
	DWORD	dwHP;
	ObjProp()
	{
		szName[0]	= '\0';
		dwID	= dwType	= dwAI	= dwHP	= 0;
	}
};

struct CtrlProp : ObjProp
{
	DWORD   dwCtrlKind1;
	DWORD   dwCtrlKind2;
	DWORD   dwCtrlKind3;
	DWORD   dwSfxCtrl;
	DWORD   dwSndDamage;
	CtrlProp() : ObjProp()
	{
		dwCtrlKind1	= dwCtrlKind2	= dwCtrlKind3	= dwSfxCtrl	= dwSndDamage	= 0;
	}

	BOOL IsGuildHousingObj( )	{ return CK1_GUILD_HOUSE == dwCtrlKind1; } //Is this a guild-housing-only object?
	BOOL IsHousingObj( )		{ return CK1_HOUSING == dwCtrlKind1; }		//Personal-housing-only object

};

// TODO It would be better to rename it to SkillLevelProp.
struct AddSkillProp
{
	// TODO Are PvP stats needed?
	// Unify them if possible.
	DWORD	dwID;							// ID
	DWORD	dwSkillPropID;					// Skill Prop ID

	DWORD	dwSkillLvl;						// Skill level

	DWORD	dwAbilityMin;					// Min ability
	DWORD	dwAbilityMax;					// Max ability

	DWORD	dwDmgShift;						// Recoil on hit
	DWORD	dwProbability;					// Activation chance

	DWORD	dwDestParam[MAX_SKILL_PARAM];	// Apply target 1
	DWORD	dwAdjParamVal[MAX_SKILL_PARAM];	// Apply value 1;
	DWORD	dwChgParamVal[MAX_SKILL_PARAM];	// Apply change value 1
	int		arrAddSkillDestNumData1[3];			// 3 apply data entries, corresponds to DestParam[0]. TODO why 3?


	DWORD	dwActiveSkill;					// Triggered spell (unclear in which situations this value is referenced.?)
	DWORD	dwActiveSkillRate;				// Triggered spell chance.
	DWORD	dwActiveSkillRatePVP;			// Triggered spell chance (PvP)

	int		nReqMp;							// Required MP
	int		nReqFp;							// Required FP

	DWORD	dwCooldown;						// Cooldown
	DWORD	dwCastingTime;					// Skill preparation time
	DWORD	dwSkillRange;					// Skill cast range

	DWORD	dwCircleTime;					// Duration (cannot understand this.)
	DWORD   dwPainTime;						// Damage-over-time duration
	DWORD	dwSkillTime;					// Duration

	int		nSkillCount;					// Number of projectiles fired. Attack per projectile = total attack / nSkillCount;

	DWORD	dwAbilityMinPVP;				// Min ability (PvP)
	DWORD	dwAbilityMaxPVP;				// Max ability (PvP)
	DWORD	dwProbabilityPVP;				// Activation chance (PvP)

	DWORD	dwAttackSpeed_;					// Attack speed	// unused
	DWORD	dwTaunt_;						// Taunt	// unused
	DWORD   dwSkillExp_;						// Skill EXP	// unused
	DWORD	dwExp__;							// Current EXP	// unused
	DWORD	dwComboSkillTime_;				// Combo skill time	// unused


	AddSkillProp()
	{
		dwID = 0;				// Variable name
		dwSkillPropID = 0;		// Skill Prop ID
		dwSkillLvl = 0;			// Skill level
		dwAbilityMin = 0;		// Min ability
		dwAbilityMax = 0;		// Max ability
		dwDmgShift = 0;			// Recoil on hit
		dwProbability = 0;		// Activation chance

		memset( dwDestParam, 0, sizeof( dwDestParam ) );		// Apply target 1
		memset( dwAdjParamVal, 0, sizeof( dwAdjParamVal ) );	// Apply value 1;
		memset( dwChgParamVal, 0, sizeof( dwChgParamVal ) );	//Apply change value 1
		memset( arrAddSkillDestNumData1, 0, sizeof( arrAddSkillDestNumData1 ) );		// 3 apply data entries, corresponds to DestParam[0].

		dwActiveSkill = 0;		// Triggered spell
		dwActiveSkillRate = 0;	// Triggered spell chance.

		nReqMp = 0;				//Required MP
		nReqFp = 0;				//Required FP

		dwCooldown = 0;			// Cooldown
		dwCastingTime = 0;		//Skill preparation time

		dwSkillRange = 0;		// Skill cast range
		dwCircleTime = 0;		//Duration
		dwPainTime = 0;         // Damage-over-time duration
		dwSkillTime = 0;		//Duration
		nSkillCount = 0;		// Number of projectiles fired. Attack per projectile = total attack / nSkillCount;

		dwActiveSkillRatePVP = 0;	// Triggered spell chance (PvP)
		dwAbilityMinPVP = 0;	// Min ability (PvP)
		dwAbilityMaxPVP = 0;	// Max ability (PvP)
		dwProbabilityPVP = 0;	// Activation chance (PvP)

		dwAttackSpeed_ = 0;		// Attack speed
		dwTaunt_ = 0;			// Taunt
		dwSkillExp_ = 0;         //Skill EXP
		dwExp__ = 0;				//Current EXP
		dwComboSkillTime_ = 0;	//Combo skill time
	}
};

// the per-language files of GetLangFileName (Text/<language>/<name>.txt), in the order of its name table
enum
{
	FILE_FILTER,
	FILE_INVALID,
	FILE_NOTICE,
	FILE_GUILDCOMBAT_TEXT_1,
	FILE_GUILDCOMBAT_TEXT_2,
	FILE_GUILDCOMBAT_TEXT_3,
	FILE_GUILDCOMBAT_TEXT_5,
	FILE_GUILDCOMBAT_TEXT_6,
	FILE_GUILDCOMBAT_1TO1_TEXT_1,
	FILE_GUILDCOMBAT_1TO1_TEXT_2,
	FILE_GUILDCOMBAT_1TO1_TEXT_3,
	FILE_GUILDCOMBAT_1TO1_TEXT_4,
	FILE_GUILDCOMBAT_1TO1_TEXT_5
};

// Item Property Type
enum IP_TYPE
{
	IP_FLAG_NONE	= 0x00,				// No flag
//	IP_FLAG_BINDS	= 0x01,				// 1 - bound item			// Binding is determined by the bind column value of the item property. This value is not used.
	IP_FLAG_UNDESTRUCTABLE	= 0x02	//	2 - undeletable item
//	,IP_FLAG_EQUIP_BIND	= 0x04			// Bound on equip				// Binding is determined by the bind column value of the item property. This value is not used.
	, IP_FLAG_PERIOD = 0x08		// Set usage period when creating item..
};


struct SkillProp : CtrlProp
{
	DWORD	dwMotion_;			// Action		// declared only
	DWORD	dwNum_;				// Default creation count
	DWORD	dwPackMax_;			// Max stack count

	BOOL	bPermanence_;		// Non-consumable
	DWORD	dwUseable_;			// Time of use
	DWORD	dwItemSex_;			// Usable gender
	DWORD	dwCost_;				// Price
	DWORD	dwEndurance_;		// Durability

	int		nAbrasion_;			// Wear rate
	int		nMaxRepair_;			// Repair count	// nHardness

	DWORD	dwFlag_;				// Multipurpose flag	// dwHeelH
	DWORD	dwParts_;			// Equip position
	DWORD	dwPartsub_;			// Equip position
	DWORD	bPartsFile_;			// Whether to use parts file
	DWORD	dwExclusive_;		// Position to be removed
	DWORD	dwBasePartsIgnore_;
	DWORD	dwItemLV_;			// Item level

	DWORD   dwShopAble_;
	int		nShellQuantity_;		// Max load count - when IK is a gathering tool, it becomes the max gather amount. (to be deleted)
	DWORD   dwFuelRe_;			// Fuel charge per pack
	DWORD	dwAFuelReMax_;		// Boost fuel charge

	BOOL	bCharged_;			//

	short	wItemEatk_;			// Attribute damage (attack power is set using the attribute type above)
	DWORD   dwParry_;			// Evasion rate
	DWORD   dwblockRating_;		// Block value
	int		nAddSkillMin_;		// Min additional skill
	int		nAddSkillMax_;		// Max additional skill.

	DWORD	dwWeaponType_;		// Weapon type
	DWORD	dwItemAtkOrder1_;	// Item 1st attack order
	DWORD	dwItemAtkOrder2_;	// Item 2nd attack order
	DWORD	dwItemAtkOrder3_;	// Item 3rd attack order
	DWORD	dwItemAtkOrder4_;	// Item 4th attack order

	DWORD	dwRecoil_;			// Recoil
	DWORD	dwLoadingTime_;		// Load time - when IK is a gathering tool, it becomes the gather speed (ability).
	LONG	nAdjHitRate_;		// Additional attack success rate
	FLOAT	fAttackSpeed_;		// Attack speed

	DWORD	dwSkillReadyType_;

	DWORD	dwSfxElemental_;

	DWORD	dwCircleTime_;		// Duration

	int		nItemResistElecricity_;
	int		nItemResistDark_;	// declared only
	int		nItemResistFire_;
	int		nItemResistWind_;
	int		nItemResistWater_;
	int		nItemResistEarth_;

	FLOAT	fFlightSpeed_;		// Flight thrust (speed)
	FLOAT	fFlightLRAngle_;		// Left/right turn angle.
	FLOAT	fFlightTBAngle_;		// Up/down turn angle.
	DWORD	dwFlightLimit_;		// Flight limit level
	DWORD	dwFFuelReMax_;		// Flight fuel charge
	DWORD	dwLimitLevel1_;		// Limit level 1
	int		nReflect_;			// Reflection option.

	DWORD	dwSndAttack2_;		// Sound effect: attack 2
	DWORD	dwQuestId_;
	TCHAR	szTextFileName_[64];	// Used for putting items in GM commands

	DWORD	dwSkillRare_;		// Rarity (TODO no input value, can be deleted, needs testing)
	int		nSkillLog_;			// Log (no input value, can be deleted)
	DWORD	dwSkillKind3_;		// 3rd skill type, looks like an item remnant, seems safe to delete.
	DWORD	dwExpertLV_;			// (can't tell what this is)
	DWORD	dwSkillJob_;			// Skill job affiliation (TODO used in DatabaseServer, unclear what for. Seems to duplicate skillKine2. Probably safe to delete.)


	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////

	// To be deleted?
	DWORD	dwReqMp_;			// Required MP - only used for displaying the Troupe skill tooltip. No data in this script column.
	DWORD	dwReqFp_;			// Required FP - only used for displaying the Troupe skill tooltip. No data in this script column.



	// Shared trait?
	DWORD	dwSkillKind1;		// Something like transcendence?
	DWORD	dwSkillKind2;		// Job

	DWORD	dwSkillType;		// Skill attribute (used in various ways. KT_SKILL... BUFF_SKILL...)

	LONG	nEvildoing;			// Misdeed

	DWORD	dwSubDefine;		// AddSkillProp index?
	DWORD	dwComboStyle;


	DWORD	dwExpertMax;		// Max mastery level

	// Learning conditions
	DWORD	dwReqDisLV;			// Required level
	DWORD   dwReqSkill1;		// Prerequisite skill 1
	DWORD   dwReqSkillLevel1;	// Prerequisite skill 1 required level
	DWORD   dwReqSkill2;		// Prerequisite skill 2
	DWORD   dwReqSkillLevel2;	// Prerequisite skill 2 required level

	// Use conditions
	DWORD	dwNeedItemHanded;	// Grip type
	DWORD	dwNeedItemKind3;	// Required item type??
	DWORD	dwNeedItemBulletKind2;	// Projectile? Consumable equipment item

	DWORD	dwExeTarget;		// Activation target (somewhat ambiguous, used both as a target and as a skill form.)
	DWORD	dwUseChance;		// Time of use?

	DWORD	dwSpellRegion;		// Spell range


	DWORD	dwSkillReady;		// Skill preparation time (cooltime)
	DWORD	dwSkillRange;		// Skill cast range



	DWORD	dwReqPartyPoint;	// Current EXP (points to delete for party skills)


	// Apply
	DWORD	dwSkillSpellType;		// Magic attribute (damage calculation?) (magic skill?)
	SAI79::ePropType	eSkillType;	// Seems to overlap with dwSkillSpellType but differs. Ambiguous.

	BYTE	byBuffTickType;		// Buff effect apply type (at start and every tick, every tick only)

	DWORD	dwAtkStyle;			// Attack style (only used here for dwAtkStyle == AS_BACK. What is this.)

	DWORD   dwReferStat1;
	DWORD   dwReferStat2;
	DWORD   dwReferTarget1;
	DWORD   dwReferTarget2;
	DWORD   dwReferValue1;
	DWORD   dwReferValue2;


	DWORD	dwAbilityMin;		// Min ability - attack, defense, performance, etc.; default for skills without AddSkillProp?
	DWORD	dwAbilityMax;		// Max ability - attack, defense, performance, etc.; default for skills without AddSkillProp?

	DWORD	tmContinuousPain;	// Damage over time

	DWORD	dwDmgShift;			// Recoil on hit
	DWORD	dwAttackRange;		// Attack range (used in only one place)
	int		nProbability;		// Apply chance

	DWORD	dwDestParam[3];		// Apply target 1
	LONG	nAdjParamVal[3];	// Apply value 1
	DWORD	dwChgParamVal[3];	// Apply change value 1
	int		nDestData1[3];		// 3 apply data values, applies to destParam1 only.

	DWORD	dwSkillTime;		// Duration


	DWORD	dwActiveSkill;		// Triggered spell
	DWORD	dwActiveSkillLv;	// Triggered spell level (unused, but seems like it should be used.)
	DWORD	dwActiveSkillRate;	// Triggered spell chance.

	DWORD	dwSfxObj;			// Effect object to create
	DWORD	dwSfxObj2;			// Effect object to create
	DWORD	dwSfxObj3;			// Triggered effect, target
	DWORD	dwSfxObj4;			// Persistent effect.
	DWORD	dwSfxObj5;			// Triggered effect, caster
	DWORD	dwUseMotion;		// Use motion

	DWORD	dwSndAttack1;		// Sound effect: attack 1 //client only

#ifdef __CLIENT
	TCHAR	szIcon[64];			// dds file name
	TCHAR	szCommand[256];		// Description text
#endif
	int		nVer;

	DWORD	dwAdjMonsterGrade;		// Applicable monster grade

	// Maintain conditions
	DWORD	dwEquipItemKeepSkill;	// Item required to maintain the used skill

	bool	bCanUseActionSlot;		// Whether the skill can be registered in an action slot


//////////////////////////////////////////////////////////////////////////

	BOOL	IsDebuff()
	{
		if( nEvildoing < 0 )
		{
			return TRUE;
		}

		return FALSE;
	}
};


// Per-job factor ENUM
enum JOB_PROP_TYPE
{
	JOB_PROP_SWD,
	JOB_PROP_AXE,
	JOB_PROP_STAFF,
	JOB_PROP_STICK,
	JOB_PROP_KNUCKLE,
	JOB_PROP_WAND,
	JOB_PROP_BLOCKING,
	JOB_PROP_YOYO,
	JOB_PROP_CRITICAL,
};

// Per-job properties (read from Character/Jobs.csv)
struct JobProp
{
	float	fAttackSpeed;			//Attack speed
	float	fFactorMaxHP;			//Factor used in max HP calculation
	float	fFactorMaxMP;			//Factor used in max MP calculation
	float	fFactorMaxFP;			//Factor used in max FP calculation
	float   fFactorDef;				//Factor used in physical defense calculation
	float	fFactorHPRecovery;		//HP recovery factor
	float	fFactorMPRecovery;		//MP recovery factor
	float	fFactorFPRecovery;		//FP recovery factor
	float	fMeleeSWD;				//WT_MELEE_SWD ATK factor
	float	fMeleeAXE;				//WT_MELEE_AXE ATK factor
	float   fMeleeSTAFF; 			//WT_MELEE_STAFF ATK factor
	float   fMeleeSTICK;			//WT_MELEE_STICK ATK factor
	float   fMeleeKNUCKLE;			//WT_MELEE_KNUCKLE ATK factor
	float   fMagicWAND;				//WT_MAGIC_WAND ATK factor
	float   fBlocking;				//Blocking factor
	float	fMeleeYOYO;				//Yoyo ATK factor
	float   fCritical;				//Critical handling
	TCHAR	szMarkFileName[ 32 ];		//Mark file name
};

typedef	struct	tagRANDOM_ITEM
{
	BYTE	m_lpQuestFlagArray[ITEM_KIND_MAX / 8 + 1];

	void	SetItemKind( int nItemKind,BOOL bBool );
	BOOL	IsItemKind( int nItemKind );

	BYTE	m_nTotalNum;	// Generated item count
	BYTE	m_nUniqueMax;	// Unique item max
	BYTE	m_nUniqueMin;	// Unique item min
	WORD	m_nGoldMax;		// Gold max
	WORD	m_nAmmoMax;		// Bullet max
	WORD	m_nDartMax;		// Shuriken max
	WORD	m_nGoldMin;		// Gold max
	WORD	m_nAmmoMin;	// Bullet max
	WORD	m_nDartMin;	// Shuriken max
	tagRANDOM_ITEM()
	{
		::memset( m_lpQuestFlagArray, 0, sizeof( m_lpQuestFlagArray ) );

		m_nTotalNum		= 0;
		m_nUniqueMax	= 0;
		m_nUniqueMin	= 0;
		m_nGoldMax		= 0;
		m_nAmmoMax		= 0;
		m_nDartMax		= 0;
		m_nGoldMin		= 0;
		m_nAmmoMin		= 0;
		m_nDartMin		= 0;
	}
}
RANDOM_ITEM,* LPRANDOM_ITEM;

/*----------------------------------------------------------------------------------------------------*/
enum DROPTYPE
{
	DROPTYPE_NORMAL,
	DROPTYPE_SEED,
};

typedef struct	tagDROPITEM
{
	DROPTYPE	dtType;
	DWORD	dwIndex;
	DWORD	dwProbability;
	DWORD	dwLevel;
	DWORD	dwNumber;
	DWORD	dwNumber2;	// Of Min and Max, Max is used.
}
DROPITEM,	*LPDROPITEM;

typedef	struct	tagDROPKIND
{
	DWORD	dwIK3;
	short	nMinUniq;
	short	nMaxUniq;
}
DROPKIND,	*LPDROPKIND;

typedef	struct	tagQUESTITEM
{
	DWORD	dwQuest;
	DWORD   dwState;
	DWORD	dwIndex;
	DWORD	dwProbability;
	DWORD	dwNumber;
}
QUESTITEM,	*PQUESTITEM;

typedef struct tagEVENTITEM
{
	DWORD	dwIndex;
	DWORD	dwPrabability;
}
EVENTITEM,	*PEVENTITEM;

#define MAX_QUESTITEM	16
#define	MAX_DROPKIND	80

class CDropItemGenerator
{
private:
	std::vector<DROPITEM>	m_dropItems;

public:
	DWORD				m_dwMax;

public:
//	Contructions
	CDropItemGenerator() { m_dwMax = 0; }
	virtual	~CDropItemGenerator()	{	Clear();	}

//	Operations
	void		AddTail( CONST DROPITEM & rDropItem, const char* s );
	void	Clear( void )	{	m_dropItems.clear();	}
	DWORD		GetSize( void )	{	return m_dropItems.size();	}
	DROPITEM*	GetAt( int nIndex, BOOL bUniqueMode, float fProbability = 0.0f );
};

class CDropKindGenerator
{
private:
	int		m_nSize;
	DROPKIND	m_aDropKind[MAX_DROPKIND];
public:
//	Contructions
	CDropKindGenerator()
		{
			m_nSize	= 0;
			memset( m_aDropKind, 0, sizeof( m_aDropKind ) );
		}
	virtual	~CDropKindGenerator()	{}
//	Operations
	void	AddTail( const DROPKIND & rDropKind );	// memcpy
	int		GetSize( void )		{	return m_nSize;	}
	LPDROPKIND	GetAt( int nIndex );
};

class CQuestItemGenerator
{
private:
	u_long	m_uSize;
	QUESTITEM	m_pQuestItem[MAX_QUESTITEM];
public:
	CQuestItemGenerator()		{	m_uSize	= 0;	::memset( m_pQuestItem, 0, sizeof( m_pQuestItem ) );	}
	~CQuestItemGenerator()	{}
	void	AddTail( const QUESTITEM & rQuestItem );
	u_long	GetSize( void )	{	return m_uSize;	}
	QUESTITEM*	GetAt( int nIndex );
};

struct MonsterTransform
{
	float fHPRate;
	DWORD dwMonsterId;
	MonsterTransform() : fHPRate( 0.0f ), dwMonsterId( NULL_ID ) {}
};

/*----------------------------------------------------------------------------------------------------*/

struct MoverProp : CtrlProp
{
#ifdef __WORLDSERVER
	struct FLDropItemAttr
	{
		FLDropItemAttr() : bDropOwnerShipOff( FALSE ), bLevelDropPanaltyOff( FALSE ) {}
		BOOL			bDropOwnerShipOff;
		BOOL			bLevelDropPanaltyOff;
	};

	FLDropItemAttr		m_kDropItemAttr;
#endif //__WORLDSERVER

	DWORD	dwStr;	// Str,
	DWORD	dwSta;	// Sta,
	DWORD	dwDex;	// Dex,
	DWORD	dwInt;	// Int,
	DWORD	dwHR;
	DWORD   dwER;
	DWORD	dwRace;		// Race,
	DWORD	dwBelligerence;		// Aggressiveness,
	DWORD	dwGender;	// Gender,
	DWORD	dwLevel;	// Level,
	DWORD	dwFlightLevel;	// Flight level
	DWORD	dwSize;		// Size,
	DWORD   dwClass;
	BOOL	bIfParts;	// Is it parts?
	int		nChaotic;	// Bad guy minus / good guy plus
#ifdef __S1108_BACK_END_SYSTEM
	DWORD	dwUseable;	// Defending character count,
#else // __S1108_BACK_END_SYSTEM
	DWORD	dwDefExtent;	// Defending character count,
#endif // __S1108_BACK_END_SYSTEM
	DWORD	dwActionRadius;		// Combat action change,
	DWORD	dwAtkMin;	// Min hit value,
	DWORD	dwAtkMax;	// Max hit value,
	DWORD	dwAtk1;
	DWORD	dwAtk2;
	DWORD	dwAtk3;
	DWORD	dwAtk4;		// dwHorizontalRate was replaced by this.
//sun: 9,	//__AI_0509
	FLOAT	fFrame;	// Frame weight when moving
	DWORD	dwOrthograde;

	DWORD	dwThrustRate;	// Thrust ratio,

	DWORD	dwChestRate;
	DWORD	dwHeadRate;
	DWORD	dwArmRate;
	DWORD	dwLegRate;

	DWORD	dwAttackSpeed;	// Attack speed,
	DWORD	dwReAttackDelay;
	DWORD	dwAddHp;		// ,
	DWORD	dwAddMp;		// ,
	DWORD	dwNaturalArmor;	// Natural defense
	int		nAbrasion;	// Wear degree
	int		nHardness;	// Hardness
	DWORD	dwAdjAtkDelay;	// Additional attack speed reduction,

	SAI79::ePropType	eElementType;
	short				wElementAtk;		// Attribute damage (attack power is set using the attribute type above)

	DWORD	dwHideLevel;	// Is this a level-hidden one..
	FLOAT	fSpeed;	// Move speed,
	DWORD	dwShelter;	// Habitat,
	DWORD	dwFlying;	// Flying or not,
	DWORD	dwJumpIng;	// High jump
	DWORD	dwAirJump;	// Long jump
	DWORD	bTaming;	// Tameable or not
	DWORD	dwResisMgic;	//Magic resistance

	int		nResistElecricity;
	int		nResistDark;
	int		nResistFire;
	int		nResistWind;
	int		nResistWater;
	int		nResistEarth;

	DWORD	dwCash;		// Provided amount
	DWORD	dwSourceMaterial;	// Provided material
	DWORD	dwMaterialAmount;	// Material amount
	DWORD	dwCohesion;	// Material cohesion
	DWORD	dwHoldingTime;	// Corpse duration
	DWORD	dwCorrectionValue;	// Item generation correction value
	EXPINTEGER	nExpValue;
	int		nFxpValue;		// Flight EXP.
	DWORD	nBodyState;		// Body state,
	DWORD	dwAddAbility;	// Additional ability,
	DWORD	bKillable;	// Dead or not,

	DWORD   dwSndAtk1  ;
	DWORD   dwSndAtk2  ;
	DWORD   dwSndDie1  ;
	DWORD   dwSndDie2  ;
	DWORD   dwSndDmg1  ;
	DWORD   dwSndDmg2  ;
	DWORD   dwSndDmg3  ;
	DWORD   dwSndIdle1 ;
	DWORD   dwSndIdle2 ;

	//gmpbigsun( 20111226 ) added
	DWORD	dwAreaColor;
	TCHAR	szMarkFileName[32];

	int		nMadrigalGiftPoint;
	DWORD	dwFlags;			// MPF_ flags (define.h), the flags column of Mover/propMover.csv

	short   m_nEvasionHP;
	short	m_nEvasionSec;
	short   m_nRunawayHP          ; // Flee if HP is 10 or below
	short   m_nCallHelperMax       ; // Total count
	short   m_nCallHP              ; // HP threshold for calling for help
	short   m_nCallHelperIdx  [ 5 ]; // Call-for-help Id
	short   m_nCallHelperNum  [ 5 ]; // Call-for-help Id
	short   m_bCallHelperParty[ 5 ]; // Call-for-help Id

	short   m_dwAttackMoveDelay;
	short   m_dwRunawayDelay;
	short   m_bPartyAttack;
	short   m_nHelperNum;

#if !defined(__CORESERVER)
	int		m_nScanJob;		// Whether to search targets by a specific job. 0 means ALL
	// These attack conditions apply when set as aggressive in the beast.
	int		m_nHPCond;		// Attack when the target is at or below hp%.
	int		m_nLvCond;		// Compare level with target and attack if lower.
	int		m_nRecvCondMe;	// Recovery condition. When my hp drops to what % or below?
	int		m_nRecvCondHow;	// Amount to recover when recovering, in %
	int		m_nRecvCondMP;	// MP consumed when recovering, in %
	BYTE	m_bMeleeAttack;	// Is there a melee attack AI?
	BYTE	m_bRecvCondWho;	// Whom to heal. 0:unspecified 1:others 2:self 3:all.
	BYTE	m_bRecvCond;	// Heal? 0:no heal 1:heal in combat only 2:heal in both combat and non-combat
	BYTE	m_bHelpWho;		// When calling for help - 0:don't call 1:anyone 2:same race only.
	BYTE	m_bRangeAttack[ MAX_JOB ];		// Ranged attack distance for each job.
	int		m_nSummProb;	// Summon chance: 0 means no summon ability.
	int		m_nSummNum;		// How many to summon at once.
	int		m_nSummID;		// Which monster?
	int		m_nHelpRangeMul;	// Call-for-help distance. Multiple of sight range
	DWORD	m_tmUnitHelp;			// Help timer.
	int		m_nBerserkHP;		// HP% needed to become berserk
	float	m_fBerserkDmgMul;	// Damage multiplier when berserk.
	int		m_nLoot;			// Is it a looting mob.
	int		m_nLootProb;		// Looting chance
	DWORD   m_dwScanQuestId;
	DWORD   m_dwScanItemIdx;
	int		m_nScanChao;		// Chaos / non-chaos search
#endif // !__CORESERVER

#ifdef __S1108_BACK_END_SYSTEM
	float	m_fHitPoint_Rate;		// Monster max HP rate // dwAddHp * m_nHitPoint_Rate
	float	m_fAttackPower_Rate;	// Monster max attack rate // dwAtkMin * m_nAttackPower_Rate
	float	m_fDefence_Rate;		// Monster max defense rate // dwAddHp * m_nDefence_Rate
	float	m_fExp_Rate;			// Monster max EXP rate // dwAddHp * m_nExp_Rate
	float	m_fItemDrop_Rate;		// Monster max item drop rate // dwAddHp * m_nItemDrop_Rate
	float	m_fPenya_Rate;			// Monster max Penya rate // dwAddHp * m_nPenya_Rate
	BOOL	m_bRate;
#endif // __S1108_BACK_END_SYSTEM


	short	m_nAttackItemNear;
	short	m_nAttackItemFar;
	short	m_nAttackItem1;
	short	m_nAttackItem2;
	short	m_nAttackItem3;
	short	m_nAttackItem4;
	short	m_nAttackItemSec;
	short	m_nMagicReflection;
	short	m_nImmortality;
	BOOL 	m_bBlow;
	short	m_nChangeTargetRand;

	short   m_nAttackFirstRange;
	RANDOM_ITEM		m_randomItem  ;
	CDropItemGenerator	m_DropItemGenerator;
	CQuestItemGenerator		m_QuestItemGenerator;
	CDropKindGenerator	m_DropKindGenerator;
	MonsterTransform	m_MonsterTransform;


// Party monster
	struct	FLMonsterKey		//Object that allows using duplicate MoverIndex values
	{
		DWORD				dwMoverID;
		DWORD				dwSequence;
		bool operator < ( const FLMonsterKey & l ) const	{	return ( dwMoverID < l.dwMoverID ) || ( dwMoverID == l.dwMoverID && dwSequence < l.dwSequence ); }
		bool operator == ( const FLMonsterKey & l ) const	{	return ( dwMoverID == l.dwMoverID && dwSequence == l.dwSequence ); }
	};
	typedef					std::map< FLMonsterKey, DWORD /* MoverIndex */ >	SummonMonstersMap;
	SummonMonstersMap		m_mapSummonMonsters;
// Party monster

	MoverProp()
	{
		dwStr	= dwSta	= dwDex	= dwInt	= dwHR	= dwER	= dwRace	= dwBelligerence	=dwGender
		= dwLevel	= dwFlightLevel	= dwSize	= dwClass	= bIfParts	= nChaotic
		#ifdef __S1108_BACK_END_SYSTEM
		= dwUseable
		#else // __S1108_BACK_END_SYSTEM
		= dwDefExtent
		#endif // __S1108_BACK_END_SYSTEM
		= dwActionRadius	= dwAtkMin	= dwAtkMax	= dwAtk1	= dwAtk2	= dwAtk3	= dwAtk4	= 0;
		//sun: 9,	//__AI_0509
			fFrame	= 1.0F;
			dwOrthograde	= 0;

		//!	dwVerticalRate	= dwDiagonalRate	= 0;

		dwThrustRate		= 0;
		dwChestRate			= 0;
		dwHeadRate			= 0;
		dwArmRate			= 0;
		dwLegRate			= 0;
		dwAttackSpeed		= 0;
		dwReAttackDelay		= 0;
		dwAddHp				= 0;
		dwAddMp				= 0;
		dwNaturalArmor		= 0;
		nAbrasion			= 0;
		nHardness			= 0;
		dwAdjAtkDelay		= 0;
		dwHideLevel			= 0;
		eElementType		= SAI79::NO_PROP;
		wElementAtk			= 0;
		fSpeed				= 0.0F;
		dwShelter			= 0;
		dwFlying			= 0;
		dwJumpIng			= 0;
		dwAirJump			= 0;
		bTaming				= 0;
		dwResisMgic			= 0;
		nResistElecricity	= 0;
		nResistDark			= 0;
		nResistFire			= 0;
		nResistWind			= 0;
		nResistWater		= 0;
		nResistEarth		= 0;
		dwCash				= 0;
		dwSourceMaterial	= 0;
		dwMaterialAmount	= 0;
		dwCohesion			= 0;
		dwHoldingTime		= 0;
		dwCorrectionValue	= 0;
		nExpValue			= 0;
		nFxpValue			= 0;
		nBodyState			= 0;
		dwAddAbility		= 0;
		bKillable			= 0;
		dwFlags				= 0;

		dwSndAtk1			= 0;
		dwSndAtk2			= 0;
		dwSndDie1			= 0;
		dwSndDie2			= 0;
		dwSndDmg1			= 0;
		dwSndDmg2			= 0;
		dwSndDmg3			= 0;
		dwSndIdle1			= 0;
		dwSndIdle2			= 0;
		m_nEvasionHP		= 0;
		m_nEvasionSec		= 0;
		m_nRunawayHP		= 0;
		m_nCallHelperMax	= 0;
		m_nCallHP			= 0;

		memset( m_nCallHelperIdx, 0, sizeof(m_nCallHelperIdx) );
		memset( m_nCallHelperNum, 0, sizeof(m_nCallHelperNum) );
		memset( m_bCallHelperParty, 0, sizeof(m_bCallHelperParty) );

		m_dwAttackMoveDelay	= 0;
		m_dwRunawayDelay	= 0;
		m_bPartyAttack		= 0;
		m_nHelperNum		= 0;

#if !defined(__CORESERVER)
		m_nScanJob			= 0;
		m_nHPCond			= 0;
		m_nLvCond			= 0;
		m_nRecvCondMe		= 0;
		m_nRecvCondHow		= 0;
		m_nRecvCondMP		= 0;
		m_bMeleeAttack		= 0;
		m_bRecvCondWho		= 0;
		m_bRecvCond			= 0;
		m_bHelpWho			= 0;
		memset( m_bRangeAttack, 0, sizeof(m_bRangeAttack) );
		m_nSummProb			= 0;
		m_nSummNum			= 0;
		m_nSummID			= 0;
		m_nHelpRangeMul		= 0;
		m_tmUnitHelp		= 0;
		m_nBerserkHP		= 0;
		m_fBerserkDmgMul	= 0;
		m_nLoot				= 0;
		m_nLootProb			= 0;
		m_dwScanQuestId		= 0;
		m_dwScanItemIdx		= 0;
		m_nScanChao			= 0;
#endif // !__CORESERVER

#ifdef __S1108_BACK_END_SYSTEM
		m_fHitPoint_Rate	=
		m_fAttackPower_Rate	=
		m_fDefence_Rate	=
		m_fExp_Rate	=
		m_fItemDrop_Rate	=
		m_fPenya_Rate	= 0.0F;
		m_bRate	=		FALSE;
#endif // __S1108_BACK_END_SYSTEM
		m_nAttackItemNear	=
		m_nAttackItemFar	=
		m_nAttackItem1	=
		m_nAttackItem2	=
		m_nAttackItem3	=
		m_nAttackItem4	=
		m_nAttackItemSec	=
		m_nMagicReflection	=
		m_nImmortality	=	0;
		m_bBlow	=		FALSE;
		m_nChangeTargetRand	=
		m_nAttackFirstRange	= 0;
	}
};

typedef	struct	tagBeginItem
{
	DWORD	dwItemType;
	DWORD	dwItemId;
	DWORD	dwNum;
}
BEGINITEM, *LPBEGINITEM;

#define MAX_BEGINEQUIP  10
#define MAX_BEGINITEM   42 //20
#define MAX_JOBITEM     10

typedef struct tagJOBITEM
{
	DWORD adwMale[ MAX_BEGINEQUIP ][ 2 ];
	BEGINITEM beginItem[ MAX_BEGINITEM ];

} JOBITEM,* LPJOBITEM;

#define	MAX_BEGINPOS	16

typedef	struct tagBEGINPOSARR
{
	u_long uSize;
#if !defined(__CLIENT) && !defined(__WORLDSERVER) && !defined(__DBSERVER)
	vector3 avPos[MAX_BEGINPOS];
#else
	D3DXVECTOR3 avPos[MAX_BEGINPOS];
#endif
}
BEGINPOSARR, *LPBEGINPOSARR;

#define TASKBAR_TOP    0
#define TASKBAR_BOTTOM 1
#define TASKBAR_LEFT   2
#define TASKBAR_RIGHT  3

// short cut
#if __VER < 19

#define MAX_SLOT_APPLET			18
#define MAX_SLOT_ITEM			9
#define MAX_SLOT_QUEUE			5
#define	MAX_SLOT_ITEM_COUNT		8

#else

const size_t	MAX_SLOT_APPLET			= 18;
const size_t	MAX_SLOT_ITEM_COUNT		= 5;
const size_t	MAX_SLOT_ITEM			= 10;
const size_t	MAX_SLOT_QUEUE			= 6;

#endif // __VER < 19

#define	SHORTCUT_NONE    0
#define	SHORTCUT_ETC     1
#define	SHORTCUT_APPLET  2
#define	SHORTCUT_MOTION  3
#define	SHORTCUT_SCRIPT  4
#define	SHORTCUT_ITEM    5
//#define	SHORTCUT_CARD    5
//#define	SHORTCUT_JACKBOX 6
#define	SHORTCUT_SKILL   6
#define SHORTCUT_OBJECT  7
#define SHORTCUT_CHAT    8
#define SHORTCUT_SKILLFUN 9
#define SHORTCUT_EMOTICON 10
#define SHORTCUT_LORDSKILL	 11


#if defined ( __CLIENT )
class CWndBase;
#endif	// __CLIENT



//---------------------------------------------------------------------------------------------
// Shortcut icon info - lenahyang initialization fix
//---------------------------------------------------------------------------------------------
typedef struct tagSHORTCUT
{
// Original code
//	CWndBase* m_pFromWnd   ;
//	CTexture* m_pTexture   ;
//
//	tagSHORTCUT::tagSHORTCUT( void ) : m_pFromWnd( NULL ), m_pTexture( NULL ), m_nExtraFrame ( 0 ) {}
//#endif	// __CLIENT
//	TCHAR     m_szString[MAX_SHORTCUT_STRING]; // SHORTCUT_CHAT case: stored.
//	BOOL IsEmpty() { return m_dwShortcut == SHORTCUT_NONE; }
//	void Empty() { m_dwShortcut = SHORTCUT_NONE; }


#if defined ( __CLIENT )

	CWndBase*		m_pFromWnd;
	CTexture*		m_pTexture;
	DWORD			m_dwItemId;							//sun: 8th work
	int				m_nExtraFrame;						//v19 quick slot bar
	DWORD			m_dwShortcut;
	DWORD     		m_dwId;
	DWORD     		m_dwType;
	DWORD     		m_dwIndex;
	DWORD     		m_dwUserId;
	DWORD     		m_dwData;
	TCHAR     		m_szString[MAX_SHORTCUT_STRING];	// SHORTCUT_CHAT case: stored.

	tagSHORTCUT::tagSHORTCUT( void )
	:	m_pFromWnd( NULL )
	,	m_pTexture( NULL )
	,	m_dwItemId( NULL )
	,	m_nExtraFrame( NULL )
	,	m_dwShortcut( SHORTCUT_NONE )
	,	m_dwId( NULL )
	,	m_dwType( NULL )
	,	m_dwIndex( NULL )
	,	m_dwUserId( NULL )
	,	m_dwData( NULL )
	{
		ZeroMemory( m_szString, sizeof(TCHAR) * MAX_SHORTCUT_STRING );
	}

	void	Empty( void )
	{
		m_pFromWnd		= NULL;
		m_pTexture		= NULL;
		m_dwItemId		= NULL;
		m_nExtraFrame	= NULL;
		m_dwShortcut	= SHORTCUT_NONE;
		m_dwId			= NULL;
		m_dwType		= NULL;
		m_dwIndex		= NULL;
		m_dwUserId		= NULL;
		m_dwData		= NULL;

		ZeroMemory( m_szString, sizeof(TCHAR) * MAX_SHORTCUT_STRING );
	}

#else

	DWORD			m_dwShortcut;
	DWORD     		m_dwId;
	DWORD     		m_dwType;
	DWORD     		m_dwIndex;
	DWORD     		m_dwUserId;
	DWORD     		m_dwData;
	TCHAR     		m_szString[MAX_SHORTCUT_STRING];	// SHORTCUT_CHAT case: stored.

	tagSHORTCUT::tagSHORTCUT( void )
	:	m_dwShortcut( SHORTCUT_NONE )
	,	m_dwId( NULL )
	,	m_dwType( NULL )
	,	m_dwIndex( NULL )
	,	m_dwUserId( NULL )
	,	m_dwData( NULL )
	{
		ZeroMemory( m_szString, sizeof(TCHAR) * MAX_SHORTCUT_STRING );
	}

	void	Empty( void )
	{
		m_dwShortcut	= SHORTCUT_NONE;
		m_dwId			= NULL;
		m_dwType		= NULL;
		m_dwIndex		= NULL;
		m_dwUserId		= NULL;
		m_dwData		= NULL;

		ZeroMemory( m_szString, sizeof(TCHAR) * MAX_SHORTCUT_STRING );
	}

#endif

	BOOL	IsEmpty( void ) const		{ return m_dwShortcut == SHORTCUT_NONE; }

} SHORTCUT,* LPSHORTCUT;


typedef struct tagEXPPARTY
{
	DWORD	Exp;
	DWORD	Point;
}
EXPPARTY, *LPEXPPARTY;

typedef struct tagRENEWEVENT
{
	int		nLevel;
	DWORD	dwItemId;
	TCHAR	strItemName[64];
	float	fPercent;
}
RENEWEVENT, *LPRENEWEVENT;

typedef struct tagRENEWEVENTITEM
{
	TCHAR strTime[32];
	int nLevel;
	int	nRealitem[ MAX_REALITEM ];
	int nRealitemCount[ MAX_REALITEM ];
	int nSendRealitemCount[ MAX_REALITEM ];
	int nPercent[ MAX_REALITEM ];
	int nNextIndex;
}
RENEWEVENTITEM, *LPRENEWEVENTITEM;


typedef struct tagExpCharacter
{
	EXPINTEGER	nExp1;
	EXPINTEGER	nExp2;
	DWORD dwLPPoint;
	EXPINTEGER	nLimitExp;
}
EXPCHARACTER, *LPEXPCHARACTER;

// Item/BuffGroups.csv: item buffs that the game keeps and shows as one buff (the EXP amplification scroll families).
// Loaded by the database server (a saved buff of a member item becomes its group item) and by the client (buff icons).
class FLBuffGroups
{
public:
	static FLBuffGroups&	GetInstance();

	BOOL	Load( const char* szFile );					// logged; FALSE leaves the groups empty
	DWORD	Group( DWORD dwItemId ) const;				// the group item of dwItemId, or dwItemId when it is in no group
	bool	IsExpIcon( DWORD dwItemId ) const;			// an EXP scroll buff: one icon and one tooltip for all of them (client)

private:
	std::map< DWORD, DWORD >	m_mapGroup;				// member item -> group item
	std::set< DWORD >			m_setExpIcon;
};

// Item/ScrollGroups.csv: the groups of smelting, protection and amplification scrolls that the client and the world server treat alike.
// Loaded by the client and the world server; the groups are looked up by the names below.
class FLScrollGroups
{
public:
	static const char* const	USE_HINT;				// scrolls whose buff and tooltip show the "use" hint
	static const char* const	NO_BUFF_TIME;			// buffs shown without a remaining time
	static const char* const	PROTECTION_CONFIRM;		// protection scrolls that open the "use regardless" dialog
	static const char* const	ACCESSORY_PROTECTION;	// the accessory protection scrolls

	static FLScrollGroups&	GetInstance();

	BOOL	Load( const char* szFile );		// logged; FALSE leaves the groups empty
	bool	Has( const char* szGroup, DWORD dwItemId ) const;
	const std::vector< DWORD >&	Items( const char* szGroup ) const;		// in table order

	// true when pMover has the buff of any item of the group
	template< class T >
	bool	HasAnyBuff( T* pMover, WORD wType, const char* szGroup ) const
	{
		const std::vector< DWORD >& vecItems	= Items( szGroup );
		for( size_t i = 0; i < vecItems.size(); ++i )
		{
			if( pMover->HasBuff( wType, static_cast< WORD >( vecItems[ i ] ) ) )
				return true;
		}
		return false;
	}

	// removes the buff of every item of the group pMover has; true when there was one
	template< class T >
	bool	RemoveBuffs( T* pMover, WORD wType, const char* szGroup ) const
	{
		bool bRemoved	= false;
		const std::vector< DWORD >& vecItems	= Items( szGroup );
		for( size_t i = 0; i < vecItems.size(); ++i )
		{
			if( pMover->HasBuff( wType, static_cast< WORD >( vecItems[ i ] ) ) )
			{
				bRemoved	= true;
				pMover->RemoveBuff( wType, static_cast< WORD >( vecItems[ i ] ) );
			}
		}
		return bRemoved;
	}

private:
	std::map< std::string, std::vector< DWORD > >	m_mapGroup;
};

#endif	// __PROJECTCMN_H__
