#ifndef __FLSPECSTRUCT_H__
#define __FLSPECSTRUCT_H__


#include "../../Common/data.h"


typedef struct _T_ITEM_SPEC
{
	int		nVer;							// Version
	DWORD	dwID;							// Variable name
	TCHAR	szName[ ITEM_NAME_BUFFER_LEN ];	// Korean name
	DWORD	dwNum;							// Default creation count
	DWORD	dwPackMax;						// Maximum stack count

	DWORD	dwItemKind1;					// 1st item kind, Skill: job skill kind? (Vagrant, 1st/2nd/3rd job skills)
	DWORD	dwItemKind2;					// 2nd item kind
	DWORD	dwItemKind3;					// 3rd item kind
	DWORD	dwItemJob;						// Item job affiliation
	BOOL	bPermanence;					// Not consumable

	DWORD	dwUseable;						// Time of use
	DWORD	dwItemSex;						// Gender for use
	DWORD	dwCost;							// Price
	DWORD	dwEndurance;					// Durability
	int		nLog;							// Log

	int		nAbrasion;						// Wear rate
	int		nMaxRepair;						// Repair count
	DWORD	dwHanded;						// Grip type
	DWORD	dwFlag;							// Multipurpose flag
	DWORD	dwParts;						// Equip position

	DWORD	dwPartsub;						// Equip position
	BOOL	bPartsFile;						// Whether to use parts file
	DWORD	dwExclusive;					// Position to be removed
	DWORD	dwBasePartsIgnore;
	DWORD	dwItemLV;						// Item level

	DWORD	dwItemRare;						// Rarity
	DWORD   dwShopAble;
	int		nShellQuantity;					// Maximum loaded count	- When IK is a gathering tool, it becomes the maximum gather amount. (to be deleted)
	DWORD	dwActiveSkillLv;				// Triggered magic level
	DWORD   dwFuelRe;						// Fuel charge per pack

	DWORD	dwAFuelReMax;					// Accelerator fuel charge
	DWORD	dwSpellType;					// Magic attribute
	DWORD	dwLinkKindBullet;				// Required consumable equipment item
	DWORD	dwLinkKind;						// Required item kind
	DWORD	dwAbilityMin;					// Minimum stats - attack power, defense, performance, etc.

	DWORD	dwAbilityMax;					// Maximum stats - attack power, defense, performance, etc.
	BOOL	bCharged;
	SAI79::ePropType	eItemType;
	short	wItemEatk;						// Attribute damage ( attack power is set using the attribute type above. )
	DWORD   dwParry;						// Evasion rate

	DWORD   dwblockRating;					// Block value
	int		nAddSkillMin;					// Minimum additional skill
	int		nAddSkillMax;					// Maximum additional skill.
	DWORD	dwAtkStyle;						// Attack style
	DWORD	dwWeaponType;					// Weapon kind

	DWORD	dwItemAtkOrder1;				// Item 1st attack order
	DWORD	dwItemAtkOrder2;				// Item 2nd attack order
	DWORD	dwItemAtkOrder3;				// Item 3rd attack order
	DWORD	dwItemAtkOrder4;				// Item 4th attack order
	DWORD	tmContinuousPain;				// Continuous damage

	DWORD	dwRecoil;						// Recoil
	DWORD	dwLoadingTime;					// Reload time	- When IK is a gathering tool, it becomes the gathering speed (ability).
	LONG	nAdjHitRate;					// Additional attack success rate
	FLOAT	fAttackSpeed;					// Attack speed
	DWORD	dwDmgShift;						// Recoil on hit

	DWORD	dwAttackRange;					// Attack range
	int		nProbability;					// Application probability

	DWORD	dwDestParam[ MAX_ITEM_PARAM ];					// Application target 1		// TODO :
	LONG	nAdjParamVal[ MAX_ITEM_PARAM ];				// Application value 1
	DWORD	dwChgParamVal[ MAX_ITEM_PARAM ];				// Application change value 1
	int		nDestData1[ MAX_ITEM_PARAM ];					// 3 application data values, apply only to destParam1.

	DWORD	dwActiveSkill;					// Triggered magic
	DWORD	dwActiveSkillRate;				// Triggered magic probability.
	DWORD	dwReqMp;						// Required MP
	DWORD	dwReqFp;						// Required FP

	DWORD	dwReqDisLV;						// Required level
	DWORD   dwReSkill1;						// Prerequisite skill 1
	DWORD   dwReSkillLevel1;				// Prerequisite skill 1 required level
	DWORD   dwReSkill2;						// Prerequisite skill 2
	DWORD   dwReSkillLevel2;				// Prerequisite skill 2 required level

	DWORD	dwSkillReadyType;
	DWORD	dwSkillReady;					// Skill preparation time
	DWORD	_dwSkillRange;					// Skill cast range
	DWORD	dwSfxElemental;
	DWORD	dwSfxObj;						// Effect object to create

	DWORD	dwSfxObj2;						// Effect object to create
	DWORD	dwSfxObj3;						// Trigger effect, target
	DWORD	dwSfxObj4;						// Persistent effect.
	DWORD	dwSfxObj5;						// Trigger effect, caster
	DWORD	dwUseMotion;					// Use motion

	DWORD	dwCircleTime;					// Hold time
	DWORD	dwSkillTime;					// Duration
	DWORD	dwExeTarget;					// Trigger target
	DWORD	dwUseChance;					// Time of use?
	DWORD	dwSpellRegion;					// Magic range

	DWORD   dwReferStat1;
	DWORD   dwReferStat2;
	DWORD   dwReferTarget1;					// Weapon setting to convert to
	DWORD   dwReferTarget2;					// Conversion probability setting		// Penya consumed on conversion
	DWORD   dwReferValue1;					// Red chip

	DWORD   dwReferValue2;					// Reference value
	DWORD	dwSkillType;					// Skill attribute
	int		nItemResistElecricity;
	int		nItemResistFire;

	int		nItemResistWind;
	int		nItemResistWater;
	int		nItemResistEarth;
	LONG	nEvildoing;						// Evil deed
	DWORD	dwExpertLV;

	DWORD	dwExpertMax;					// Maximum mastery level
	DWORD	dwSubDefine;
	DWORD	dwExp;							// Current EXP
	DWORD	dwComboStyle;
	FLOAT	fFlightSpeed;					// Flight thrust (speed)

	FLOAT	fFlightLRAngle;					// Left/right turn angle.
	FLOAT	fFlightTBAngle;					// Up/down turn angle.
	DWORD	dwFlightLimit;					// Flight limit level
	DWORD	dwFFuelReMax;					// Flight fuel charge
	DWORD	dwLimitLevel1;					// Limit level 1		<< not used

	int		nReflect;						// Reflection option.
	DWORD	dwSndAttack1;					// Sound effect: attack 1
	DWORD	dwSndAttack2;					// Sound effect: attack 2
	DWORD	dwQuestId;
	TCHAR	szTextFileName[64];				// Used to put a GM command into an item

	TCHAR	szIcon[64];						// dds file name
	TCHAR	szCommand[256];					// Description text

//////////////////////////////////////////////////////////////////////////
// Additional column...
//////////////////////////////////////////////////////////////////////////

	int		nMinLimitLevel;					// Minimum use level (<=)
	int		nMaxLimitLevel;					// Maximum use level (<=)


	int		nItemGroup;						// Item group
	int		nUseLimitGroup;					// Use restriction group

	int		nMaxDuplication;				// Stacked use count
	int		nEffectValue;					// Effect application value
	int		nTargetMinEnchant;				// Minimum refine value of the use target (<=)
	int		nTargetMaxEnchant;				// Maximum refine value of the use target (<=)

	BOOL	bResetBind;						// Whether unbinding is possible
	int		nBindCondition;					// Current binding state
	int		nResetBindCondition;			// Binding state after using unbind

	DWORD	dwHitActiveSkillId;				// Skill index triggered on hit
	DWORD	dwHitActiveSkillLv;				// Skill level triggered on hit
	DWORD	dwHitActiveSkillProb;			// Skill probability triggered on hit
	DWORD	dwHitActiveSkillTarget;			// Skill target triggered on hit

	DWORD	dwDamageActiveSkillId;			// Skill index triggered when damaged
	DWORD	dwDamageActiveSkillLv;			// Skill level triggered when damaged
	DWORD	dwDamageActiveSkillProb;		// Skill probability triggered when damaged
	DWORD	dwDamageActiveSkillTarget;		// Skill target triggered when damaged

	DWORD	dwEquipActiveSkillId;			// Skill index triggered on equip
	DWORD	dwEquipActiveSkillLv;			// Skill level triggered on equip

	DWORD	dwGeneralEnchantMode;			// Whether normal refine is possible ( 1 : possible, 0 : impossible, = : no data..because of tooltip..? )
	DWORD	dwAttributeEnchantMode;			// Whether attribute refine is possible
	DWORD	dwGemEnchantMode;				// Whether gem refine is possible?
	DWORD	dwPiercingMode;					// Whether piercing is possible
	DWORD	dwRandomOptionMode;				// Whether awakening is possible

	BOOL	bAbsoluteTime;					// Whether a time-limited item uses absolute time

	DWORD	dwItemGrade;					// Item grade
	BOOL	bCanTrade;						// Whether tradable
	DWORD	dwMainCategory;					// Item classification 1st
	DWORD	dwSubCategory;					// Item classification 2nd

	BOOL	bCanHaveServerTransform;		// Whether the item can be taken along when transferring server groups

	BOOL	bCanSavePotion;					// Whether it is a potion that can be stored.

	BOOL	bCanLooksChange;				// Whether it is an item whose appearance can be changed
	BOOL	bIsLooksChangeMaterial;			// Whether it is a material usable for appearance change

	BOOL	bCanSellNPC;					// Whether it can be sold to NPC shops


	//////////////////////////////////////////////////////////////////////////
	DWORD	GetCoolTime() const;
	BOOL	IsUltimate() const;
	BOOL	IsBaruna() const;
	BOOL	IsBarunaWeapon() const;
	BOOL	IsBarunaArmor() const;
#ifdef BARUNA_ULTIMATE_UPDATE
	BOOL	IsBarunaUltimate() const;
#endif
	BOOL	IsVisPet() const;
	BOOL	IsVis() const;
	BOOL	IsVisKey() const;
	BOOL	IsPickupToBuff() const;
	BOOL	IsGold() const;
	int		GetInventoryType() const;
	BOOL	IsUpgradeAble( int nUpgradeType ) const;
	BOOL	IsAbsoluteTime() const;
	BOOL	IsDebuff() const;

	BOOL	IsAccessory() const;
	BOOL	IsCollector() const;
	BOOL	IsWeaponParts() const;
	BOOL	IsArmorParts() const;
	BOOL	IsCostumeParts() const;
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	BOOL	IsCostumeEnhanceParts() const;
#endif
	BOOL	IsSystemPet() const;
	BOOL	IsEatPet() const;
	//////////////////////////////////////////////////////////////////////////

} T_ITEM_SPEC, *PT_ITEM_SPEC;



//////////////////////////////////////////////////////////////////////////
// Teleport map
enum
{
	TELEPORT_MAP_TYPE_SPEC,	// Points registered in the spec
	TELEPORT_MAP_TYPE_USER,	// User-registered point
};


#ifdef __DBSERVER
#include "ProjectCmn.h"
#endif
#pragma pack( 1 )
typedef	struct	_T_WORLD_POSITION
{
	DWORD		dwWorldID;		// World ID
#if !defined (__CLIENT) && !defined(__WORLDSERVER) && !defined(__DBSERVER)
	vector3 tPos;
#else
	D3DXVECTOR3	tPos;			// Position
#endif
	int			layer;

	_T_WORLD_POSITION() : dwWorldID( 0 ), tPos( 0.0F, 0.0F, 0.0F ), layer( 0 )
	{
	}

} T_WORLD_POSITION, * PT_WORLD_POSITION;


typedef	struct	_T_TELEPORTMAP_POINT
{
	DWORD				dwIndex;		// Index
	BYTE				byType;			// Teleport type

	T_WORLD_POSITION	tPosition;		// Position

	TCHAR				szName[64+1];	// Name (description); fixed points use catalog texts (English up to 36 characters), user points MAX_TELEPORT_MAP_USER_POINT_NAME

} T_TELEPORTMAP_POINT, * PT_TELEPORTMAP_POINT;

#pragma pack()

typedef struct _T_WORLD_EXPAND_LAYER
{
	DWORD			dwWorldID;			// World index
	BYTE			byExpandLayerCount;	// Number of layers to expand

} T_WORLD_EXPAND_LAYER, *PT_WORLD_EXPAND_LAYER;

typedef struct _T_CHARGE_ZONE_WORLD
{
	DWORD			dwIndex;			// Index
	DWORD			dwWorldID;			// World index
	BYTE			byChannelCount;		// Number of channels
#if !defined (__CLIENT) && !defined(__WORLDSERVER)
	vector3		kStartingPos;		// Entry position
#else
	D3DXVECTOR3		kStartingPos;		// Entry position
#endif
	TCHAR			szWorldName[128+1];	// World name

} T_CHARGE_ZONE_WORLD, *PT_CHARGE_ZONE_WORLD;

typedef struct	_T_CHARGE_ZONE_TICKET
{
	DWORD			dwItemID;			// Paid area entry ticket item index
	DWORD			dwPointID;			// Paid area world data index

} T_CHARGE_ZONE_TICKET, *PT_CHARGE_ZONE_TICKET;


enum
{
	TREASURE_KEY_LOW_LEVEL = 0
	, TREASURE_KEY_MEDIUM_LEVEL
	, TREASURE_KEY_SUPERIOR_LEVEL
	, TREASURE_KEY_MAX
};

typedef struct	_T_TREASURE_CHEST
{
	DWORD		dwItemID;							// Treasure chest item index
	DWORD		arrKeyItemID[ TREASURE_KEY_MAX ];	// Treasure chest key item index

} T_TREASURE_CHEST, *PT_TREASURE_CHEST;

typedef struct	_T_TREASURE_KEY
{
	DWORD		dwItemID;					// Treasure chest key item index
	DWORD		dwTreasureItemID;			// Treasure item index
	DWORD		dwProb;						// Treasure item probability
	DWORD		dwMaxQuantity;				// Treasure item maximum quantity
	DWORD		dwLoopCount;				// Roll count
	DWORD		dwLimitCount;				// Limit quantity
	bool		bNotice;					// Whether to notify

} T_TREASURE_KEY, *PT_TREASURE_KEY;

typedef struct	_T_TREASURE_ITEM
{
	DWORD		dwItemID;
	DWORD		dwQuantity;
	bool		bNotice;

} T_TREASURE_ITEM, *PT_TREASURE_ITEM;


// imParkth - 2012. 05. 17 - FLSpecStruct.h - Struct
typedef struct	_T_VIS_GROUP_LIST
{
	DWORD		dwVisGroupID;							// Vis group
	DWORD		dwGroupName;							// Vis item name
	DWORD		dwVisID[MAX_VIS_GROUP_ITEM_COUNT];		// Items of that group

} T_VIS_GROUP_LIST, *PT_VIS_GROUP_LIST;

typedef struct	_T_VIS_GROUP_LIST_BY_ITEM_ID
{
	DWORD		dwVisItemID;							// Item of that group
	DWORD		dwVisGroupID;							// Vis group

} T_VIS_GROUP_LIST_BY_ITEM_ID, *PT_VIS_GROUP_LIST_BY_ITEM_ID;

typedef struct	_T_VIS_CHECK_LIST
{
	DWORD		dwVisItemID;							// Vis item ID
	DWORD		dwGroupID[MAX_VIS_CONDITION_COUNT];		// Groups of prerequisites ( AND condition )

} T_VIS_CHECK_LIST, *PT_VIS_CHECK_LIST;


#endif // __FLSPECSTRUCT_H__
