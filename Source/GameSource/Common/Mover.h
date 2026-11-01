#if !defined(AFX_MOVER_H__4B7B21D7_A2D3_4115_946C_68DC9045A845__INCLUDED_)
#define AFX_MOVER_H__4B7B21D7_A2D3_4115_946C_68DC9045A845__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "pocket.h"		//sun: 11, pouch
#include "buff.h"

#include "Ctrl.h"
#include "..\AIInterface\ActionMover.h"
#include "SkillInfluence.h"
#include "CooltimeMgr.h"
#include <memory/FLMemPooler.h>

#ifdef __WORLDSERVER
	#include "NpcProperty.h"
	#include "SfxHitArray.h"
	#include "..\AIInterface\AIInterface.h"
	#include "FLAggro.h"
	#ifdef __ENCHANT_BARUNA16
	#include "NPCSummoner.h"
	#endif //__ENCHANT_BARUNA16
#else
	#include "CooltimeMgr.h"
#endif

#include "Synchronizer.h"
#include "Stat.h"


//#define	MAX_NAME				64


#define	COLOR_PLAYER			0xffffffff
#define	COLOR_NPC				0xffa0a0ff  
#define	COLOR_MONSTER			0xffffffa0
#define	COLOR_PARTY				0xff70f070
#define COLOR_GUILDCOMBAT		0xff00ff00

/// SetMotion() option
#define	MOP_NONE				0x00000000
#define	MOP_SWDFORCE			0x00000001		/// Generate sword trail
#define	MOP_FIXED				0x00000002		/// Load the dwMotion value as is ( do not add +100.. )
#define	MOP_NO_TRANS			0x00000004		/// No motion transition.
#define	MOP_HITSLOW				0x00000008		/// Slow motion after the hit point.

#define	REQ_USESKILL			0x00000001		/// Response request flag - skill use response
#define	REQ_MOTION				0x00000002		/// Response request flag - motion response

#define	OBJTYPE_PLAYER			0x00000001		
#define	OBJTYPE_MONSTER			0x00000002		
#define OBJTYPE_CTRL			0x00000004		
#define	OBJTYPE_FLYING			0x00010000		/// Used in m_dwTypeFlag.

#define	CRITICAL_PROBABILITY	3
#define	CRITICAL_BERSERK_HP		30
#define	CRITICAL_BERSERK_PROB	22
#define	CRITICAL_AFTER_DEATH	22

// UPDATEITEM
#define	UI_NUM							0
#define	UI_HP							1
#define	UI_RN							2
#define	UI_AO							3
#define	UI_RAO							4
#define	UI_IR							5
#define	UI_PIERCING_SIZE				6
#define	UI_PIERCING						7
#define UI_COOLTIME						8
#define	UI_FLAG							9
#define	UI_RANDOMOPTITEMID				10
#define	UI_KEEPTIME						11
#define UI_REPAIR_NUM					12
#define UI_ULTIMATE_PIERCING_SIZE		13
#define UI_ULTIMATE_PIERCING			14
#define UI_PETVIS_SIZE					15
#define UI_PETVIS_ITEM					16
#define UI_PETVIS_ITEMSWAP				17
#define UI_TRANSFORM_VISPET				18
#define UI_EQUIP_LEVEL					19
#define UI_LOOKS_CHANGE					20
// UPDATEITEM


const int PETVIS_DEFAULT_VIS_SLOT_SZIE	=	2;

#define RESTATE_LOW				50


//sun: 10th succession system  Neuz, World, Trans

#define MAX_SKILL_JOB	( MAX_JOB_SKILL + MAX_EXPERT_SKILL + MAX_PRO_SKILL + MAX_MASTER_SKILL + MAX_HERO_SKILL + MAX_LEGEND_HERO_SKILL )


#ifdef __INTERNALSERVER
#define	TICK_CHEERPOINT	MIN( 1 )
#else	// __INTERNALSERVER
#define	TICK_CHEERPOINT	MIN( 60 )
#endif	// __INTERNALSERVER

#define	MAX_CHEERPOINT	3
#define	NULL_CHGPARAM	0x7FFFFFFF

const DWORD NEXT_TICK_DUEL          = SEC(1);
const DWORD NEXT_TICK_ENDDUEL       = MIN(3);
const DWORD NEXT_TICK_RECOVERY      = SEC(2);
const DWORD NEXT_TICK_RECOVERYSTAND = SEC(3);


//sun: 10th succession system  Neuz, World, Trans

#define	LEGEND_CLASS_NORMAL			0
#define	LEGEND_CLASS_MASTER			1
#define	LEGEND_CLASS_HERO			2
#define	LEGEND_CLASS_LEGEND_HERO	3


/// Type used by the Replace function
enum REPLACE_TYPE
{
	REPLACE_NORMAL,				/// Blocked if inventory is full while riding a flying object
	REPLACE_FORCE,				/// Unconditional move
};

/// Skill use type
enum SKILLUSETYPE
{
	SUT_NORMAL,			/// Normal way: put it in a shortcut slot and use it.
	SUT_QUEUESTART,		/// Skill that starts first from the skill queue. (casting is done all at once)
	SUT_QUEUEING,		/// Skill during consecutive firing of the skill queue. (fires immediately without a casting motion)
};

////////////////////////////////////////////////////////////////////////////////
// PVP related
////////////////////////////////////////////////////////////////////////////////

/// Player vs Player mode
enum PVP_MODE
{
	PVP_MODE_NONE,				/// PVP not allowed
	PVP_MODE_GUILDWAR,			/// Guild war
	PVP_MODE_PK,				/// PK
	PVP_MODE_DUEL				/// Duel
};

/// Trade confirmation type
enum TRADE_CONFIRM_TYPE
{
	TRADE_CONFIRM_ERROR,		/// When inventory has no room, or GOLD would OVERFLOW
	TRADE_CONFIRM_OK,			/// Other party is also OK (final trade)
};

/// Trade state
enum TRADE_STATE
{
	TRADE_STEP_ITEM,			/// Item stage - putting items up and taking them down
	TRADE_STEP_OK,			    /// OK stage - the OK button was pressed
	TRADE_STEP_CONFIRM,			/// CONFIRM stage - final confirmation stage
};

////////////////////////////////////////////////////////////////////////////////
// struct
////////////////////////////////////////////////////////////////////////////////

/// Equipment info struct
typedef	struct	_EQUIP_INFO
{
	DWORD	dwItemID;
	int		nOption;
	BYTE	byFlag;

	DWORD	dwLooksChangeItemID;
	bool	bIsCombined;

	_EQUIP_INFO()
	{
		Init();
	}

	void	Copy( FLItemElem & kItemElem )
	{
		dwItemID			= kItemElem.m_dwItemId;
		nOption				= kItemElem.GetAttrOption();
		byFlag				= kItemElem.m_byFlag;
		dwLooksChangeItemID	= kItemElem.GetLooksChangeItemID();
		bIsCombined			= kItemElem.IsSetCombinedOption();
	}

	void	Init()
	{
		dwItemID			= 0;
		nOption				= 0;
		byFlag				= 0;
		dwLooksChangeItemID	= 0;
		bIsCombined			= false;
	}

}	EQUIP_INFO,	*PEQUIP_INFO;

/// Additional equipment info struct
// typedef	struct	_EQUIP_INFO_ADD
// {
// 	BYTE				byItemResist;
// 	int					nResistAbilityOption;
// 	WORD				wRandomOptionOriginId;
// 	int					nLevelDown;
// 
// 	DWORD				dwCombinedAddDamage;
// 	WORD				wCombinedRandomOptionOriginID;
// 
// 	FLPiercingOption	kPiercingOption;
// 	FLRandomOption		kRandomOption;
// 
// #ifdef __CLIENT
// 	CTexture*			pTexture;
// #endif	// __CLIENT
// 	_EQUIP_INFO_ADD()
// 	{
// 		byItemResist					= SAI79::NO_PROP;
// 		nResistAbilityOption			= 0;
// 		wRandomOptionOriginId			= 0;
// 		nLevelDown						= 0;
// 
// 		dwCombinedAddDamage				= 0;
// 		wCombinedRandomOptionOriginID	= 0;
// 
// 		kPiercingOption.Clear();
// 		kRandomOption.Clear();
// 
// #ifdef __CLIENT
// 		pTexture	= NULL;
// #endif	// __CLIENT
// 	}
// 
// 	void	CopyItemOption( FLItemElem & kItemElem )
// 	{
// 		byItemResist					= kItemElem.GetItemResist();
// 		nResistAbilityOption			= kItemElem.GetResistAbilityOption();
// 		wRandomOptionOriginId			= kItemElem.GetRandomOptionOriginID();
// 		nLevelDown						= kItemElem.GetLevelDown();
// 
// 		dwCombinedAddDamage				= kItemElem.GetCombinedAddDamage();
// 		wCombinedRandomOptionOriginID	= kItemElem.GetCombinedRandomOptionOriginID();
// 
// 		kItemElem.GetPiercingOption( kPiercingOption );
// 		kItemElem.GetRandomOption( kRandomOption );
// 	}
// 
// 	void	Serialize( CAr & ar )
// 	{
// 		ar << byItemResist;
// 		ar << nResistAbilityOption;
// 		ar << wRandomOptionOriginId;
// 		ar << nLevelDown;
// 
// 		ar << dwCombinedAddDamage;
// 		ar << wCombinedRandomOptionOriginID;
// 
// 		kPiercingOption.SerializePiercingOption( ar );
// 		kPiercingOption.SerializeCombinedPiercingOption( ar );
// 		kRandomOption.SerializeRandomOptionExtension( ar );
// 		kRandomOption.SerializeCombinedRandomOptionExtension( ar );
// 	}
// 
// 	void	Deserialize( CAr & ar )
// 	{
// 		ar >> byItemResist;
// 		ar >> nResistAbilityOption;
// 		ar >> wRandomOptionOriginId;
// 		ar >> nLevelDown;
// 
// 		ar >> dwCombinedAddDamage;
// 		ar >> wCombinedRandomOptionOriginID;
// 
// 		kPiercingOption.DeserializePiercingOption( ar );
// 		kPiercingOption.DeserializeCombinedPiercingOption( ar );
// 		kRandomOption.DeserializeRandomOptionExtension( ar );
// 		kRandomOption.DeserializeCombinedRandomOptionExtension( ar );
// 	}
// 
// }	EQUIP_INFO_ADD, *PEQUIP_INFO_ADD;

/// Player appearance struct
typedef struct tagPLAYER
{
	EQUIP_INFO	m_aEquipInfo[MAX_HUMAN_PARTS];
	char		m_byCostume;
	char		m_bySkinSet;
	char		m_byFace;
	char		m_byHairMesh;
	char		m_byHairColor;
	char		m_byHeadMesh;
	char		m_bySex;
	char		m_byJob;
	u_short		m_uSlot;
} PLAYER,* LPPLAYER;

/// Quest struct
typedef struct tagQuest
{
	BYTE		m_nState;
	WORD		m_wTime;
	WORD		m_wId;
//	BYTE		m_nKillNPCNum[ 2 ];	// chipi_091015 - NPC Kill Quest count expansion( BYTE -> WORD )
	WORD		m_nKillNPCNum[ MAX_QUEST_KILL_NPC_COUNT ];	// chipi_091015 - NPC Kill Quest count expansion( BYTE -> WORD )
	BYTE		m_bPatrol   : 1;
	BYTE		m_bDialog   : 1;
	BYTE		m_bReserve3 : 1;
	BYTE		m_bReserve4 : 1;
	BYTE		m_bReserve5 : 1;
	BYTE		m_bReserve6 : 1;
	BYTE		m_bReserve7 : 1;
	BYTE		m_bReserve8 : 1;

	QuestProp* GetProp() { return prj.m_aPropQuest.GetAt( m_wId ); }

} QUEST,* LPQUEST;

/// Hit info struct
struct HIT_INFO
{
	int		nHit;		/// Damage taken
	DWORD	dwTick;		/// Time attacked
};

typedef std::map<OBJID, HIT_INFO> SET_OBJID;		

/// Attack type
enum HITTYPE
{
	HITTYPE_FAIL	= 0,
	HITTYPE_GENERIC,			/// Player vs Monster
	HITTYPE_PVP,				/// Player vs Player
	HITTYPE_WAR,				/// Guild battle
	HITTYPE_SCHOOL,				/// School competition event type
	HITTYPE_PK,					/// Player Killing
	HITTYPE_GUILDCOMBAT,		/// Guild battle
	HITTYPE_ARENA,				// Arena
	HITTYPE_EVENTARENA,			// Event arena
};

/// Resurrection data struct
typedef struct RESURRECTION_DATA
{
	u_long		  dwPlayerID;
	BOOL		  bUseing;
	SkillProp	 *pSkillProp;
	AddSkillProp *pAddSkillProp;
	int			  nDamage;
} RESURRECTION_DATA;

/// Post-trade result struct
struct VENDOR_SELL_RESULT
{
	FLItemElem	item;			/// Item sold
	int			nRemain;		/// Remaining count after sale
	int			nErrorCode;		/// Error code
};

/// Personal shop (Vendor) and trade (Trade) class
class CVTInfo
{
public:
	CVTInfo();

private:
	DWORD					m_dwTradeGold;					/// Money being traded
	FLItemBase*				m_apItem_VT[MAX_VENDITEM];		/// vendor and trader share pointer array
	OBJID					m_objId;						/// Other party's id
	CMover*					m_pOwner;						/// Class owner
	TRADE_STATE				m_state;						/// Trade state

	std::string					m_strTitle;						/// Personal shop title

public:
	void					Clear();


	OBJID					GetOtherID() { return m_objId; }
	CMover*					GetOther() const;
	void					SetOther( CMover* pMover );
	void					Init( CMover* pMover );
	FLItemBase*				GetItem( BYTE byNth );
	void					SetItem( BYTE byNth, FLItemBase* pItemBase );
	LPCTSTR					GetTitle();
	void					SetTitle( LPCTSTR szTitle );
	BOOL					IsVendorOpen();

	void					TradeClear();
	void					TradeSetItem( DWORD dwItemObjID, BYTE byNth, int nItemNum );
	BOOL					TradeClearItem( BYTE byNth );
	void					TradeSetGold( DWORD dwGold );
	int						TradeGetGold();
	BOOL					TradeConsent( CAr & ar );
	DWORD					TradeSetItem2( DWORD dwItemObjID, BYTE byNth, int & nItemNum );	// Return: dwText 
	TRADE_CONFIRM_TYPE		TradeLastConfirm( CAr& ownerar, CAr& traderar, CAr & logar );
	TRADE_STATE				TradeGetState();
	void					TradeSetState( TRADE_STATE state );

	void					VendorClose( BOOL bClearTitle = TRUE );	// Close personal shop
	void					VendorCopyItems( FLItemBase** ppItemVd );
	void					VendorItemNum( BYTE byNth, int nNum );
	void					VendorSetItem( DWORD dwItemObjID, BYTE byNth, int nNum, int nCost );
	BOOL					VendorClearItem( BYTE byNth );
	BOOL					VendorSellItem( CMover* pBuyer, BYTE byNth, DWORD dwItemId, int nNum, VENDOR_SELL_RESULT& result );
	BOOL					VendorIsVendor(); 
	BOOL				IsTrading( FLItemElem* pItemElem );
};

/// Data type created on the server because of SFX hacking
struct SFXHIT_INFO
{
	OBJID	idTarget;
	int		nMagicPower;
	DWORD	dwSkill;
	int		nDmgCnt;
	float	fDmgAngle;
	float	fDmgPower;
	DWORD	dwAtkFlags;

	BOOL	bControl;		//sun: 8, // __S8_PK

	DWORD	dwTickCount;
};

struct	SFXHIT_COUNT
{
	DWORD	dwSkill;
	DWORD	dwTickCount;
};

class	CGuild;
class	CGuildWar;
class	CNpcProperty;
struct	ATTACK_INFO;
struct	REGIONELEM;
class	CParty;
class	CActionMover;

#ifdef __LAYER_1015
#define	REPLACE( uMulti, dwWorld, vPos, type, nLayer )	Replace( (uMulti), (dwWorld), (vPos), (type), (nLayer) )
#else	// __LAYER_1015
#define	REPLACE( uMulti, dwWorld, vPos, type )			Replace( (uMulti), (dwWorld), (vPos), (type) )
#endif	// __LAYER_1015

#ifdef __CLIENT
class CClientPet
{
public:
	CClientPet();
	virtual	~CClientPet();
public:
	void	SetObj( CMover* pObj )	{	m_pObj	= pObj;	}
	CMover*	GetObj()	{	return m_pObj;		}
	void	SetLevelup( BYTE nLevelup )		{	m_nLevelup	= nLevelup;		}
	BYTE	GetLevelup()	{	return m_nLevelup;	}
//sun: ?, __PET_1024
	void	SetName( char* szName );
	char*	GetName()	{	return m_szName;	}
	BOOL	HasName()	{	return strlen( m_szName ) > 0;	}

private:
	CMover*	m_pObj;
	BYTE	m_nLevelup;		// If PLU_LEVEL_UP, create the pet level-up effect on pet creation and reset to 0
	
//sun: ?, __PET_1024
	char	m_szName[MAX_PET_NAME];

};
#endif	// __CLIENT

typedef	struct	_T_MOVE_CHECK_DATA
{
	DWORD	dwPrevMoveTick;
	DWORD	dwLastMoveTick;

} T_MOVE_CHECK_DATA, *PT_MOVE_CHECK_DATA;

namespace nsRevival
{
	struct DECREASE_EXP_DATA
	{
		float	decreaseExpRate;
		bool	downLevel;

		DECREASE_EXP_DATA() : decreaseExpRate( 0.0f ), downLevel( false )	{}
	};
}

/// Player and NPC
class CMover : public CCtrl
{	
public:	
	CMover();
	virtual ~CMover();

	friend			CActionMover;
	enum			{ PLAYER, NPC };			/// CMover type

public:
	//DWORD			m_dwUpdateDestTick;

	T_MOVE_CHECK_DATA	m_tMoveCheckData;

	T_CONNECTION_POINT	m_kMadrigalGiftPoint;

#ifdef __WORLDSERVER
	int					m_nNearPCCount;
#endif 

	BOOL			m_bPlayer;					/// Is it a Player; if not, an NPC
	u_long			m_idPlayer;					/// Player's db number; 0xffffffff for NPC
	CActionMover*	m_pActMover;				/// Object that moves the mover. The mover's movement is controlled here.
	DWORD			m_dwTypeFlag;				/// Flag used only by OBJTYPE_FLYING
	DWORD			m_dwMode;					/// Flags: invincible, invisible, super-kill, etc.
	DWORD			m_dwFlag;					/// MVRF_ related flag series
	DWORD			m_dwStateMode;				/// Flags: PK, PVP, flight casting ...
	float			m_fAniSpeed;				/// Animation speed multiplier. 1.0 is default. 2.0 is twice as fast. 2.0 is the max.
	float			m_fArrivalRange;			/// How close it must get to the target. In meters. Default 0
	OBJID			m_idDest;					/// Target object id
	D3DXVECTOR3		m_vDestPos;					/// Target position
	CShip*          m_pIADestPos;				/// If there is a pointer here, the m_vDestPos coordinates become coordinates relative to the m_pIADestPos object.
	BOOL			m_fWaitQueryGetPos;			/// Sync related
	bool			m_bForward;					/// Moving forward?
	bool			m_bPositiveX;				/// GetPos().x - m_vDestPos.x > 0.0f
	bool			m_bPositiveZ;				/// GetPos().z - m_vDestPos.z > 0.0f
	DWORD			m_dwRegionAttr;				/// Region attribute of current position
	DWORD			m_dwOldRegionAttr;			/// Region attribute of previous position
	DWORD			m_dwMotion;					/// Motion number
	DWORD			m_dwMotionOption;			/// Additional motion option
	OBJMSG			m_dwMotionArrive;			/// Motion after movement completes

	DWORD			m_dwTickRecovery;			/// HP, MP recovery timer while sitting
	DWORD			m_dwTickRecoveryStand;		/// HP, MP recovery timer while standing

#if defined __WORLDSERVER && defined __AGGRO16
	FLAggro::MapAggroOwner		m_AggroOwnerList;	/// List of targets I have aggro on (mutual reference)
#endif // __WORLDSERVER

#ifdef __WORLDSERVER
	BOOL			m_IsReturnToBegin;

	BOOL			TryDelete_IntoIdleMode();
	void			SetDelete_IntoIdleMode( const BOOL bDelete );
private:
    BOOL			m_bDelete_IntoIdleMode;		///Delete the object when returning to IDLE mode in AI ( when it must be deleted after combat ends )
#endif // __WORLDSERVER

public:
	int				m_nAccountPlayTime;		//Account play time in ms

	BOOL	HasBuff( WORD wType, WORD wId );
	void	RemoveBuff( WORD wType, WORD wId );
	BOOL	HasBuffByIk3( DWORD dwIk3 );

	//////////////////////////////////////////////////////////////////////////
	// mirchang_101101
	bool	HasUseLimitGroupItemBuff( int nUseLimitGroup );
	int		GetCountBuffByItemGroup( int nItemGroup );
	int		GetCountBuffByItemId( DWORD dwId );
	int		GetAdjValueDuplicationBuff( DWORD dwItemKind3 );
	int		GetRemainCountBuff( const DWORD dwItemKind3 );

	IBuff*	GetBuffByIk3( DWORD dwItemKind3 );
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	void	DoApplyHitActiveSkill( CMover* pDest, const DWORD dwProb );
	void	DoApplyDamageActiveSkill( CMover* pDest, const DWORD dwProb );
	//////////////////////////////////////////////////////////////////////////

#ifdef __WORLDSERVER
	BOOL	HasPet();
	void	RemovePet();
#endif	// __WORLDSERVER
	DWORD	GetDisguise();
	BOOL	AddBuff( WORD wType, WORD wId, DWORD dwLevel, DWORD tmTime, DWORD tmPain, BYTE byBuffTickType, OBJID oiAttacker = NULL_ID );
	void	RemoveCommonBuffs();
	void	RemoveChrStateBuffs( DWORD dwChrState );
	void	RemoveIk3Buffs( DWORD dwIk3 );
	void	RemoveAllBuff();
	void	RemoveAttackerBuffs( OBJID oiAttacker );
	void	RemoveDstParamBuffs( DWORD dwDstParam );
	void	RemoveDebufBuffs();
	void	ProcessBuff();

	void	RemoveDebuffOnDamaged();
#ifdef __CLIENT
	void	ClearBuffInst();
	int		GetCurrentMaxSkillPoint();
#endif	// __CLIENT

	CBuffMgr		m_buffs;

	DWORD			m_dwSMTime[SM_MAX];			/// Holds the paid item time value

	SKILL			m_aJobSkill[ MAX_SKILL_JOB ];		/// Skill array
	DWORD			m_tmReUseDelay[ MAX_SKILL_JOB ];	/// Skill reuse time
	
	Stat			m_Stat;
	LONG			m_nLevel;					/// Level
	LONG			m_nDeathLevel;				/// Level at death
	EXPINTEGER		m_nExp1, m_nDeathExp;		/// m_nExp1 - experience, DeathExp - experience at death

private:
	int		m_nTutorialState;	//sun: 12, tutorial improvement

public:
//sun: 12, tutorial improvement
	LONG	GetFlightLv( void )	{	return ( GetLevel() >= 20? 1: 0 );		}
	void	SetFlightLv( LONG /*nFlightLv*/ )	{}
	int		GetTutorialState( void )	{	return m_nTutorialState;	}
	void	SetTutorialState( int nTutorialState )	{	m_nTutorialState	= nTutorialState;	}

	LONG			m_nFxp;		/// Flight level,
	LONG			m_nHitPoint;				/// HP
	LONG			m_nManaPoint;				/// MP
	LONG			m_nFatiguePoint;			/// FP ( stamina )
	LONG			m_nDefenseMin, m_nDefenseMax;	/// Defense min, defense max
	int				m_nAdjHitRate, m_nAdjParry;		/// Adjustment value
	LONG			m_nJob;						/// Job

	BYTE			m_bySex;						/// Gender
	DWORD			m_dwSkinSet, m_dwFace, m_dwHairMesh, m_dwHairColor, m_dwHeadMesh;	/// Appearance
	FLOAT			m_fHairColorR, m_fHairColorG, m_fHairColorB;						/// Hair color

	DWORD			m_dwAuthorization;			/// User authority ( from normal up to top administrator )

	TCHAR			m_szCharacterKey[32];		/// NPC key string
	DWORD			m_dwBelligerence;			/// Whether aggressive
	BOOL			m_bActiveAttack;			/// Is it a pre-emptive (aggro) mob?
	DWORD			m_dwVirtItem;				/// Item the NPC uses (attacks with). Or the default item a player uses when no weapon is equipped.
	DWORD			m_dwVirtType;				/// Determines whether m_dwVirtItem is an item or a skill: VT_ITEM, VT_SKILL
//private:
	OBJID	m_oiEatPet;
public:
	int				m_nFuel;					/// Current fuel of the flying object.
	int				m_tmAccFuel;				/// Acceleration fuel (in time units)
	BOOL			m_bItemFind;				/// Check whether the item exists after casting?
	int				m_nReadyTime;				/// Casting time for riding the flying object
	OBJID			m_dwUseItemId;				/// Item id for riding the flying object

	DWORD			m_dwCtrlReadyTime;			/// box open casting type
	OBJID			m_dwCtrlReadyId;			/// Casting target box id

	OBJID			m_idAttacker;				/// The one that actually attacked this
	OBJID			m_idTargeter;				/// The one that has targeted and claimed this.
	OBJID			m_idTracking;				/// Target being auto-tracked during flight.
	OBJID			m_idLastHitMover;			/// Id of the mover that this hit last
	float			m_fExpRatio;				/// exp reward rate. What percent of this's exp is given when this is killed. Default is 1.0. This does not apply in a party.
	int				m_nAtkCnt;					/// On attack the counter resets to 0 and keeps increasing.
	int				m_nReflexDmg;				/// Accumulated reflex damage (server only)
	LONG			m_nPlusMaxHitPoint;			/// Additional MAX HP
	DWORD			m_tmPoisonUnit;				/// Poison application time
	DWORD			m_tmBleedingUnit;			/// Once every how many seconds?
	OBJID			m_idPoisonAttacker;			/// Poison attacker
	OBJID			m_idBleedingAttacker;		/// Bleeding attacker
	short			m_wStunCnt;					/// Stun state time
	short			m_wPoisonCnt;				/// Poison state time
	short			m_wPoisonDamage;			/// Damage dealt by poison
	short			m_wDarkCnt;					/// Darkness duration
	short			m_wDarkVal;					/// Hit rate adjustment reduced during darkness
	short			m_wBleedingCnt;				/// Bleeding state time
	short			m_wBleedingDamage;			/// Damage dealt by bleeding
	short			m_wDarkCover;				/// Hide from view

	short			m_nHealCnt;					//sun: 9, 9-10th pet //	auto-heal only when 0

//sun: 9, //__AI_0509
	FLOAT	m_fSpeedFactor;
	void	SetSpeedFactor( FLOAT fSpeedFactor );
	FLOAT	GetSpeedFactor( void )	{	return m_fSpeedFactor;	}
#ifdef __WORLDSERVER
	BOOL	IsReturnToBegin( void );
#endif	// __WORLDSERVER

//sun: 10, Meteonyker AI fix
	BOOL	IsRank( DWORD dwClass )	
		{
			MoverProp* pProp	= GetProp();
			return( pProp && pProp->dwClass == dwClass );
		}

	BYTE			m_nAttackResistLeft;		/// Code exists but is not used in game ( adds left-hand element attack power )
	BYTE			m_nAttackResistRight;		/// Code exists but is not used in game ( adds right-hand element attack power )
	BYTE			m_nDefenseResist;			/// Code exists but is not used in game ( element defense )
	
	u_long			m_idparty;					/// Party number ( the client must not use this except in special cases; use g_Party.m_uPartyId )
	u_long			m_idGuild;					/// Guild number
	BOOL			m_bGuildBank;				/// Check whether the guild bank is in use
	DWORD			m_idGuildCloak;				/// Holds the guild number of the cloak
	u_long			m_idWar;					/// Guild battle unique number

	DWORD			m_tmActionPoint;			/// Action point auto-increase timer (3 sec) TODO : not used in the 19th.
	DWORD			m_dwTickCheer;				/// Cheer timer
	int				m_nCheerPoint;				/// Cheer value received from others

	DWORD			m_dwTickDuel;				/// Duel state timer
	DWORD			m_dwTickEndDuel;			/// Duel end timer
	int				m_nDuelState;				/// Duel state
	int				m_nDuel;					/// In-duel state ( 0:none 1:personal duel 2:party duel )
	OBJID			m_idDuelOther;				/// Duel opponent's id
	u_long			m_idDuelParty;				/// If in a party duel, the opposing party's id
	
	int				m_nFame;					/// Fame value
	u_long			m_idMurderer;				/// Player id of the one who last killed me
//sun: 8, // __S8_PK
	DWORD			m_dwPKTime;					/// Pink state time
	int				m_nPKValue;					/// PK value
	DWORD			m_dwPKPropensity;			/// PK disposition
	DWORD			m_dwPKExp;					/// PK disposition acquisition experience
	
	EXPINTEGER		m_nAngelExp;				/// Angel experience
	LONG			m_nAngelLevel;				/// Angel Level

	BYTE			m_nLegend;					//sun: 10th succession system  Neuz, World, Trans

//sun, 11, probability skill effect fix world,neuz
	DWORD			dwRemoveSfxObj[MAX_SKILLBUFF_COUNT];			// Effect objects to delete
	DWORD			GetRemoveSfxObj(DWORD	dwRemoveSfxObjID);
	void			SetRemoveSfxObj(DWORD	dwRemoveSfxObjID);

//sun: 13, master
	int				m_nHonor;					// Master selection
	DWORD			m_dwHonorCheckTime;			//Master time check
	int				m_aHonorTitle[MAX_HONOR_TITLE];			// Master value
	int				GetHonorTitle(int nIdx)	{	return m_aHonorTitle[nIdx];	}
	void			SetHonorCount(int nIdx , int nCount );
	void			CheckHonorStat();
	void			CheckHonorTime();
	void			SetHonorAdd(int nSmallIdx,int nLargeGroup,int nDefault = 0);
	CString			m_strTitle;
	LPCTSTR			GetTitle();
	void			SetTitle(LPCTSTR	pTitle);

#ifdef __CLIENT
	CSfx*			m_pSfxWing;
	DWORD			m_dwWingTime;

	CSfx*			m_pSfxBuffPet;
	void			SetSfxBuffPet( const DWORD idEffect );
#endif //__CLIENT

	DWORD		m_dwMute;

	RESURRECTION_DATA				m_Resurrection_Data;		/// Resurrection skill info
	CItemContainer< FLItemElem  >*	m_ShopInventory[ MAX_VENDOR_INVENTORY_TAB ];	/// Merchant NPC goods info
	CItemContainer< FLItemElem  >	m_Inventory;				/// Inventory

	CPocketController	m_Pocket;	//sun: 11, pouch

	EQUIP_INFO		m_aEquipInfo[MAX_HUMAN_PARTS];				/// Equipment info
	CVTInfo			m_vtInfo;					/// Trade and personal shop number

	BYTE			m_nDBDataSlot;					/// Order number of the 3 characters on the login screen
	BOOL			m_bBank;					/// Using bank?
	u_long			m_idPlayerBank[MAX_CHARACTER_SLOT];			/// idPlayer of the 3 characters
	DWORD			m_dwGoldBank[MAX_CHARACTER_SLOT];			/// Guild money of the 3 characters
	CItemContainer< FLItemElem >	m_Bank[MAX_CHARACTER_SLOT];		/// Bank items of the 3 characters

	BYTE			m_nQuestKeeping;			/// Clockworks guild quest number
	BYTE			m_nPartyQuestKeeping;		/// Giant monster quest number
	size_t			m_nQuestSize;				/// Quest count
	LPQUEST			m_aQuest;					/// Array of quests currently in progress
	size_t			m_nCompleteQuestSize;		/// Completed quest count
	LPWORD   		m_aCompleteQuest;			/// Completed quest array
	size_t			m_nCheckedQuestSize;
	LPWORD			m_aCheckedQuest;

	int				m_nDead;					/// Invincible for 5 seconds after death
	int				m_nGuildCombatState;		/// Guild battle state
	D3DXVECTOR3		m_vMarkingPos;				/// Coordinates marked with Lodelight
	OBJID			m_idMarkingWorld;			/// World id marked with Lodelight

#ifdef __CLIENT
	static BOOL		m_bQuestEmoticonAdd;		/// Quest icon scale up/down process
	static FLOAT	m_fQuestEmoticonScale;
	int				m_nQuestEmoticonIndex;
	bool			m_bShowQuestEmoticon;

	NaviPoint		m_nvPoint;
	V_NaviPoint		m_vOtherPoint;
	int				m_idSfxHit;
	BYTE			m_nWaterCircleCount;
	DWORD			m_dwReqFlag;				/// Response request flag.
	char			m_szPartyName[32];
	float			m_fDestScale;				/// To make shrinking smooth..
	float			m_fDestScaleSlerp;			/// Changes from 1.0f to 0.0.
	CCooltimeMgr	m_cooltimeMgr;	
	LPDIRECT3DTEXTURE9		m_pCloakTexture;	/// Cloak texture.

	//sun: eye blinking... Neuz
	static LPDIRECT3DTEXTURE9		m_pTextureEye[2][MAX_HEAD];
	static LPDIRECT3DTEXTURE9		m_pTextureEyeFlash[2][MAX_HEAD];

#endif // __CLIENT

#ifdef __WORLDSERVER
	CNpcProperty*	m_pNpcProperty;				/// NPC unique info ( dialogue, quests, file name ); currently the town NPC dialogue handler
	CTimer          m_timerQuestLimitTime;		/// Quest time limit timer
	DWORD	        m_dwPKTargetLimit;			/// PK pre-emptive attack restriction time
	DWORD			m_dwTickCreated;			/// Creation time
//	BOOL			m_bLastPK;					/// Did I last die to a player (including duels), or to something else..
//	BOOL			m_bLastDuelParty;			/// Died in a party duel??
	CTime			m_tGuildMember;				/// Guild leave time
//	BOOL			m_bGuildCombat;				/// In guild battle??
//	OBJID			m_idCollecter;				/// thisGathering owner of this..
//	int				m_nResource;				/// Resource amount held. - used on the monster side..
//	int				m_nCollectOwnCnt;			/// > 0 case: this belongs to m_idCollecter..
	CSfxHitArray	m_sfxHitArray;				/// sfx hit info array
	std::map< OBJID, std::queue< SFXHIT_INFO> >	m_mapSFXInfo;		/// Because of sfx hacking ....
//	std::map< OBJID, int>					m_mapSFXCount;		/// sfx is fired ++
	std::map< OBJID, std::queue< SFXHIT_COUNT > >	m_mapSFXCount;
#endif	// __WORLDSERVER

#ifdef __WORLDSERVER
//private:
	void	DoUseEatPet( FLItemElem* PitemElem );
	void	DoUseSystemPet( FLItemElem* pItemElem );
	void	ActivateEatPet( FLItemElem* pItemElem );
	void	ActivateSystemPet( FLItemElem* pItemElem );
public:
	void	InactivateEatPet( void );
	void	InactivateSystemPet( FLItemElem* pItemElem );

	void	SetPetVisDST( FLItemElem* pItemElem );
	void	ResetPetVisDST( FLItemElem* pItemElem );
	void	ProcessVisPet();

#if defined __WORLDSERVER && defined __ENCHANT_BARUNA16		
public:
	void					SetNPCOwner( const OBJID OwnerOBJID );
	OBJID					GetNPCOwner() const;

	void					DoUseSummonNPC( FLItemElem & ItemElem );
	FLNPCSummoner &			GetBarunaNPCSummoner();

protected:	
	FLNPCSummoner			m_BarunaNPCSummoner;			//NPC summon object ( for User objects )

	OBJID					m_NPCOwnerOBJID;					//Owner of this object (NPC). (for NPC objects)
#endif //__ENCHANT_BARUNA16		

#endif	// __WORLDSERVER

public:
	BOOL	IsUsingEatPet( FLItemElem* pItemElem ) const;	//sun: 12, pet awakening // Is it a Eat Pet in use?

	BOOL	HasActivatedEatPet( void ) const		{	return m_oiEatPet != NULL_ID;	}
	BOOL	HasActivatedSystemPet( void )	{	return m_dwPetId != NULL_ID;	}

	OBJID	GetEatPetId( void ) const		{	return m_oiEatPet;		}
	void	SetEatPetId( OBJID oiEatPet )		{	m_oiEatPet	= oiEatPet;	}
	DWORD	GetPetId( void ) const	{	return m_dwPetId;	}
	void	SetPetId( DWORD dwPetId )		{	m_dwPetId	= dwPetId;	}
//private:
	DWORD	m_dwPetId;	// Inventory position of the summoned pet (self), index of the summoned pet (others)

	int		DoUseItemPetTonic( FLItemElem* pItemElem );	//sun: 12, pet awakening // pet nutrient use
private:
	BOOL	SetValidNeedVis( FLItemElem* pItemElem, int nPos, std::vector<BYTE> & vecValid );
public:
	std::vector<BYTE>	GetValidVisTable( FLItemElem* pItemElem );
	BYTE		IsSatisfyNeedVis( FLItemElem* pItemElemVisPet, PT_ITEM_SPEC ptItemSpecVis );			
	FLItemElem*	GetVisPetItem( void )	{ return m_Inventory.GetAtId( m_objIdVisPet ); }
	void		SetVisPetItem( OBJID objId )	{ m_objIdVisPet = objId; }
	BOOL		HasActivatedVisPet()	{ return m_objIdVisPet != NULL_ID; }
	DWORD		m_dwMoverSfxId;	// Effect attached to the mover
private:
	OBJID		m_objIdVisPet;	// Inventory position of the summoned Vis pet

public:
//sun: 9, 9-10th pet
	CPet*	GetPet( void );
	FLItemElem*	GetPetItem( void );
	void	PetLevelup( void );
	void	PetRelease( void );

#ifdef __CLIENT
	CClientPet	m_pet;
	CModelObject*	GetPetModel( void )		{	return (CModelObject*)( m_pet.GetObj()? m_pet.GetObj()->m_pModel: NULL );	}
	void	CreatePetSfx( void );

	BOOL	IsOptionRenderMask()	{	return !IsMode( MODE_OPTION_DONT_RENDER_MASK );	}	//sun: 12, options window improvement
	BOOL	IsOptionRenderCostume(int nCostumeIdx);

#else	// __CLIENT	// __WORLDSERVER
	void	ProcessPetAvail( void );
	void	ProcessPetEnergy( void );
	void	ProcessPetExp( void );
	int		DoUseItemFeedPocket( FLItemElem* pItemElem );
#endif	// __CLIENT

//sun: 11, pouch
	FLItemElem*	GetItemId2( int nPocket, DWORD dwItemObjID, BOOL bExpiration = TRUE );
	BOOL	CreateItem2( FLItemElem* pItem, int nPocket );
	void	RemoveItem2( DWORD dwItemObjID, int nNum, int nPocket, BOOL bExpiration = TRUE );

//sun: 11, gathering system
	int						m_nMaxCltTime;
	int						m_nCltTime;
	BOOL	IsCollecting( void )	{	return	m_pActMover->GetActionState() == OBJSTA_COLLECT;	}
	virtual	void	ProcessCollecting( void );
	virtual	void	StartCollecting( void );
	virtual	void	StopCollecting( void );
	FLItemElem*	GetCollector( void );

	int				m_nSkillLevel;				/// Skill levels raised so far
	int				m_nSkillPoint;				/// Skill points available to assign

	CTimer			m_SkillTimer;
	BOOL			m_SkillTimerStop;
	
	//sun: 8th Angel summon Neuz, World, Trans
	BOOL			m_pAngelFlag;				/// Angel Buff Exist?
	CModelObject*	m_pAngel;					/// Angel Model Object.
	D3DXVECTOR3		m_AngelPos;					/// Angel Position.
	D3DXMATRIX		m_AngelWorldM;				/// Angel Matrix.
	DWORD			m_dwAngelKind;				/// Angel Kind.
	
//sun:10, __EVE_BALLOON
	BOOL			m_pBalloonFlag;				/// Balloon Buff Exist?
	CModelObject*	m_pBalloon;					/// Balloon Model Object.
	D3DXVECTOR3		m_BalloonPos;				/// Balloon Position.
	D3DXMATRIX		m_BalloonWorldM;			/// Balloon Matrix.
	DWORD			m_dwBalloonKind;			/// Balloon Kind.
	float			m_fBalloonYPos;				/// Balloon Y Position
	BOOL			m_bBalloon;

private:
	SET_OBJID		m_idEnemies;				/// Info on being attacked by enemies

	OBJACT			m_oaCmd;					/// Object command
	int				m_nCParam[3];				/// Generic command parameter
	OBJACT			m_oaAct;					/// Object action state

	int				m_nAParam[5];				/// Generic action parameter

	LONG			m_adjParamAry[ MAX_ADJPARAMARY ];		/// Adjustment parameter ( e.g.: hp + adjusted hp )
	LONG			m_chgParamAry[ MAX_ADJPARAMARY ];		/// Replacement parameter ( e.g.: replacement hp )

	BOOL			m_bRegenItem;				/// Flag: whether the NPC merchant has generated the items to sell
	int				m_nMovePattern;				/// NPC pattern movement type
	int				m_nMoveEvent;				/// State change used in NPC pattern movement; 99 means state end
	int				m_nMoveEventCnt;			/// State change counter used in NPC pattern movement

#ifdef	__CLIENT
	DWORD			m_dwLadolfFlag;
	CModelObject*   m_pLadolf;					/// Rudolph model
	int				m_nDmgCnt;					/// Damage count
	enum WingStateFlag
	{
		FLOATING, FLYING, TURNING_L, TURNING_R
	};

	WingStateFlag	m_eWingStateFlag;		/// Animation flag switch
	float			m_fOldLengthSq;			/// Variable to store the start point of the wing animation speed change amount
	CTimer			m_tmEye[2];				//sun: eye blinking... Neuz
public:
	BOOL			m_bExclusiveLowBody;
	
	// Code that tried to attach wings to the cloak		2016.07.11
	//CModelObject*   m_pCloakWing;					/// Wear wings at the cloak position
#endif // __CLIENT

private:
	u_long	m_idCampus;			// Priest id
	int		m_nCampusPoint;		// Priest points
public:
	u_long	GetCampusId()		{	return m_idCampus;	}
	void	SetCampusId( u_long idCampus )		{	m_idCampus = idCampus;	}
	int		GetCampusPoint()	{	return m_nCampusPoint;	}
	void	SetCampusPoint( int nMPPoint )		{	m_nCampusPoint = nMPPoint;	}

//protected:
	int				m_nCount;					/// Sequential counter the mover uses for general purposes. Do not reset it to 0 except in the constructor.
	DWORD			m_dwGold;					/// Penya
	DWORD			m_dwRideItemIdx;			/// Item index of the flying object
	CModelObject*	m_pRide;					/// Flying object pointer
	TCHAR			m_szName[MAX_NAME];			/// Name
	
public:
	static CMover*  GetActiveMover() { return (CMover*)m_pObjActive; }	// Get the main character object
	static	int		GetHairCost( CMover* pMover, BYTE nR, BYTE nG, BYTE nB, BYTE nHair );
	static void		UpdateParts( int nSex, int nSkinSet, int nFace, int nHairMesh, int nHeadMesh, PEQUIP_INFO pEquipInfo, CModelObject* pModel, CItemContainer< FLItemElem  >* pInventory, BOOL bIfParts = TRUE, CMover* pMover = NULL );
	static BOOL		DoEquip( int nSex, int nSkinSet, FLItemElem* pItemElem, int nPart, const EQUIP_INFO & rEquipInfo, CItemContainer< FLItemElem  >* pInventory, PEQUIP_INFO pEquipeInfo, CModelObject* pModel, BOOL bEquip, CMover *pMover );
	static	float	GetItemEnduranceInfluence( int nEndurance );	
	static	int		GetItemEnduranceWeight( int nEndurance );	

	virtual	BOOL	SetIndex( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwIndex, BOOL bInitProp = FALSE, BOOL bDestParam = TRUE );
	virtual BOOL	Read( CFileIO* pFile );
	virtual void	Process();
	virtual	void	Serialize( CAr & ar, int nMethod ); // Serialize; packet contents exchanged between server and client, and client and server, over the network
	virtual	CModel* LoadModel( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwType, DWORD dwIndex );
	virtual void	InitProp( BOOL bInitAI = TRUE );		// Initialize the object with the property contents
//	virtual int		OnActCollecting();				// UserOnly used by User, so look in FLWSUser..
	virtual int		SendDamage( DWORD dwAtkFlag, OBJID idAttacker, int nParam = 0, BOOL bTarget = TRUE ) { return m_pActMover->SendDamage( dwAtkFlag, idAttacker, nParam, bTarget );  }
	virtual int		SendDamageForce( DWORD dwAtkFlag, OBJID idAttacker, int nParam = 0, BOOL bTarget = TRUE ) { return m_pActMover->SendDamageForce( dwAtkFlag, idAttacker, nParam, bTarget ); }	// Strong attack

	void			Init();										// Initialize object
	void			InitLevel( int nJob, LONG nLevel, BOOL bGamma = TRUE );			// Change the object to nLevel

	void			SetDefaultLowerBody(CModelObject* pModel);

	//////////////////////////////////////////////////////////////////////////
// #ifdef __WORLDSERVER
// public:
// 	void			CorrectErrorsSkillPoint();
// 	int				GetUseSkillPoint() const;
// #endif // __WORLDSERVER
	//////////////////////////////////////////////////////////////////////////

	void			ProcessAniSpeed();
	void			AllocShopInventory( LPCHARACTER pCharacter );
	BOOL			IsVendorNPC();
	void			CheckTickCheer();
	void			SetCheerParam( int nCheerPoint, DWORD dwTickCount, DWORD dwRest );
	void			ClearEquipInfo();
	int				GetMaxPoint(int nDest);
	DWORD			GetReuseDelay( int nIndex );
	BOOL			InitSkillExp();
	void			InitCharacter( LPCHARACTER lpCharacter );	// Initialize name; calls LoadDialog
	LPCHARACTER		GetCharacter();								// 
	void			InitNPCProperty();							// Initialize NPC related scripts
	BOOL			LoadDialog();								// Load dialog script
	void			ProcessRecovery();							// Handles HP, MP, FP recovery.
	BOOL			IsActiveMover() { return m_pObjActive == this; }	// Am I the main character object?
	int				IsSteal( CMover *pTarget );		// Is it trying to steal pTarget?
	int				IsSteal( OBJID idTaget );		// Version that checks by id.
	u_long			GetPartyId() { return m_idparty; }
	BOOL			IsMode( DWORD dwMode ); 
	void			SetMode( DWORD dwMode )		{ m_dwMode |= dwMode; }	// Set user state
	void			SetNotMode( DWORD dwMode )	{ m_dwMode &= (~dwMode); } // Reset user state
	BOOL			SetDarkCover( BOOL bApply, DWORD tmMaxTime = 0 );
	BOOL			SetStun( BOOL bApply, DWORD tmMaxTime = 0 );
	BOOL			SetPoison( BOOL bApply, OBJID idAttacker = NULL_ID, DWORD tmMaxTime = 0, DWORD tmUnit = 0, short wDamage = 0 );	// Poison this.
	BOOL			SetDark( BOOL bApply, DWORD tmMaxTime = 0, int nAdjHitRate = 0 );	// Put this into the darkness state.
	BOOL			SetBleeding( BOOL bApply, OBJID idAttacker = NULL_ID, DWORD tmMaxTime = 0, DWORD tmUnit = 0, short wDamage = 0 );	// Make this bleed.
	void			RemoveDebuff( DWORD dwState );		// Remove debuff
	void			RemoveBuffOne( DWORD dwSkill = 0 );		// Remove one buff
	void			RemoveBuffAll();				// Remove all buffs.
	BOOL			IsStateMode( DWORD dwMode ); 
	void			SetStateMode( DWORD dwMode, BYTE nFlag );		// Set user state
	void			SetStateNotMode( DWORD dwMode, BYTE nFlag );	// Reset user state
	BOOL			IsUseItemReadyTime( PT_ITEM_SPEC pItemProp, OBJID dwObjItemId );
	BOOL			IsMonster();		// NPC & MONSTER
	BOOL			IsCitizen();		// NPC & !MONSTER
	BOOL			IsNPC()				{ return !m_bPlayer; }
	BOOL			IsPlayer() const			{ return m_bPlayer; }
	BOOL			IsEquipableNPC()	{	return( GetCharacter() && GetCharacter()->m_nEquipNum > 0 );	}
	BOOL			IsFlyingNPC()		{ return (m_dwTypeFlag & OBJTYPE_FLYING) ? TRUE : FALSE; }		// Is it a flying mob.
	BOOL			IsFly();
	MoverProp*		GetProp() { return prj.GetMoverProp( m_dwIndex ); }	// Get the object's properties
	PT_ITEM_SPEC	GetActiveHandItemProp( int nParts = PARTS_RWEAPON );							// Get the properties of the item held in hand
	PT_ITEM_SPEC	GetTransyItem( PT_ITEM_SPEC pItemProp, BOOL bCheck = FALSE, LPCTSTR lpszFileName = NULL );
	OBJID			GetDestId()			{ return m_idDest; }
	CCtrl*			GetDestObj()		{ return prj.GetCtrl( m_idDest ); }
	void			SetDestObj( CCtrl* pObj, float fRange = 0.0f );
	D3DXVECTOR3		GetDestPos()		{ return m_vDestPos; }
	void			SetDestPos( CONST D3DXVECTOR3& vDestPos, bool bForward = true, BOOL fTransfer = TRUE );
	void			SetDestPos( CShip *pIAObj, const D3DXVECTOR3 &vDestPos );
	
	void			ClearDestObj();
	void			ClearDestPos()		{ m_vDestPos = D3DXVECTOR3( 0.0f, 0.0f, 0.0f ); }		
	void			ClearDest();
	void			SetStop()			{ SendActMsg( OBJMSG_STAND ); ClearDestObj(); } // Stop

	BOOL			IsEmptyDestObj()	{ return m_idDest == NULL_ID; }
	BOOL			IsEmptyDestPos()	{ return m_vDestPos.x == 0.0f && m_vDestPos.z == 0.0f; }
	BOOL			IsEmptyDest()		{ return IsEmptyDestPos() && IsEmptyDestObj(); }
	BOOL			IsRegionAttr( DWORD dwAttribite ) { return ( m_dwRegionAttr & dwAttribite ) == dwAttribite ? TRUE : FALSE; }
	REGIONELEM*		UpdateRegionAttr();
	//REGIONELEM*		UpdateRegion_ToIndun( const DWORD dwWorldID );
	


	DWORD			GetRideItemIdx()	{ return m_dwRideItemIdx; }
	void			SetRide( CModel *pModel, int nRideItemIdx = 0 ) { m_dwRideItemIdx = nRideItemIdx; m_pRide = (CModelObject*)pModel; 	};
	void			ClearDuel();
	void			ClearDuelParty();		
	int				SendActMsg( OBJMSG dwMsg, int nParam1 = 0, int nParam2 = 0, int nParam3 = 0, int nParam4 = 0 ); 		
	void			SendAIMsg( DWORD dwMsg, DWORD dwParam1 = 0, DWORD dwParam2 = 0 );
	void			PostAIMsg( DWORD dwMsg, DWORD dwParam1 = 0, DWORD dwParam2 = 0 );
	BOOL			SetMotion(DWORD dwMotion, int nLoop = ANILOOP_LOOP, DWORD dwOption = 0 );	// MOP_SWDFORCE, MOP_FIXED, MOP_NO_TRANS, MOP_HITSLOW
	BOOL			InitMotion(DWORD dwMotion);
	void			SetDamagedMotion( CMover* pAttacker, DWORD dwAtkFlags );
	FLItemElem*		GetWeaponItem( int nParts = PARTS_RWEAPON );					// Get the equipped weapon
	FLItemElem*		GetLWeaponItem();					// Get the weapon equipped in the left hand.
	FLItemElem*		GetEquipItem( int nParts );			// Get the equipped item
	PT_ITEM_SPEC	GetEquipItemProp( CItemContainer<FLItemElem>* pInventory, PEQUIP_INFO pEquipInfo, int nParts );
	BOOL			IsDualWeapon();
	void			RedoEquip( BOOL fFakeParts, BOOL bDestParam = TRUE );	
	void			UpdateParts( BOOL bFakeParts  = FALSE ); // normal or fake
	int				InvalidEquipOff( BOOL fFakeparts );		// Take off the specified equipment.
	BOOL			DoEquip( FLItemElem* pItemElem, BOOL bEquip, int nPart = -1 ); // for normal

	BOOL			IsEquipAble( FLItemElem* pItem,BOOL bIgnoreLevel = FALSE );						//sun: 11, awakening, blessing // can it be equipped?

	BOOL			IsUnEquipAble( PT_ITEM_SPEC pItemProp );					// Can it be taken off?
	void			SetEquipDstParam();
	void			SumEquipAdjValue( int* pnAdjHitRate, int* pnAdjParray );
	int				SumEquipDefenseAbility( LONG* pnMin, LONG* pnMax );
	void			SetDestParamEquip( PT_ITEM_SPEC pItemProp, FLItemElem* pItemElem, BOOL bIgnoreSetItem = FALSE );
	void			ResetDestParamEquip( PT_ITEM_SPEC pItemProp, FLItemElem* pItemElem );
	LPQUEST			FindQuest( int nQuestId );
	LPQUEST			GetQuest( int nQuestId );
	BOOL			RemoveQuest( int nQuestId );
	BOOL			IsCompleteQuest( int nQuestId );
	BOOL			MakeCompleteQuest( int nQuestId, LPQUEST lpQuest );
	BOOL			SetQuest( int nQuestId, int nState, LPQUEST lpReturnQuest );
	BOOL			SetQuest( LPQUEST lpQuest );
	void			RemoveAllQuest();
	void			RemoveCompleteQuest();

#ifdef	__WORLDSERVER
	DWORD			m_dwDisguiseID;
#endif
	BOOL            IsDisguise();
	BOOL			NoDisguise( LPDIRECT3DDEVICE9 pd3dDevice = NULL );
	BOOL			Disguise( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwMoverIndex );
	BOOL			IsAuthorization( DWORD dwAuthorization ) { return dwAuthorization == m_dwAuthorization; }
	BOOL			IsAuthHigher( DWORD dwAuthorization ) { return dwAuthorization <= m_dwAuthorization; }
	void			UpdateParam();		
	int				GetParam( int nDestParameter, int nParam = 0 );
	void			SetDestParam( int nDstParameter, int nAdjParameterValue, int nChgParameterValue, BOOL fSend = TRUE );
	void			SetDestParam( int nItemIdx2, BOOL fSend = TRUE );
	void			SetDestParam( int nIdx, SkillProp* pProp, BOOL bSend = TRUE );
	
	void			ResetDestParam( int nDstParameter, int nAdjParameterValue, BOOL fSend = TRUE );

	void			ResetDestParamSync( int nDstParameter,int nAdjParameterValue, int nParameterValue, BOOL fSend = TRUE );

	void			ResetDestParam( int nIdx, SkillProp* pProp, BOOL bSend = TRUE );
	
	int				GetAdjParam( int nDestParameter );
	int				GetChgParam( int nDestParameter );
	int				GetPointParam( int nDstParameter );
	void			SetPointParam( int nDstParameter, int nValue, BOOL bTrans = FALSE ); // If bTrans is TRUE, force transmission
	void			OnApplySM();
	LPSKILL			GetSkill( int nType, int nIdx );
	LPSKILL			GetSkill( DWORD dwSkill );
	int				GetSkillIdx( DWORD dwSkill );
	BOOL			CheckSkill( DWORD dwSkill );
	bool			isLearnSkill( const int job_skill_array_index ) const;
	void			SetHair( int nHair );
	void			SetHairColor( DWORD dwHairColor );
	void			SetHairColor( FLOAT r, FLOAT g, FLOAT b );
	void			SetHead( int nHead );
	void			SetSkinSet( int nSkinSet );
	void			SetName( const char* lpszName )		{	FLStrcpy( m_szName, _countof( m_szName ), lpszName );	}
	LPCTSTR			GetName( BOOL bNickname = FALSE );	// Get the object's name
	BYTE			GetSex() { return m_bySex; }
	void			SetSex( BYTE bySex ) { m_bySex = bySex; }
	BOOL			IsPeaceful() { return m_dwBelligerence == BELLI_PEACEFUL; }
	BOOL			IsBaseJob();
	BOOL			IsExpert();
	BOOL			IsPro();
	BOOL			IsInteriorityJob( int nJob );
	BOOL			SetExpert( int nExpert );
	BOOL			AddChangeJob( int nJob );
	int				GetJob();
	int				GetExpPercent();
	int				SetLevel( int nSetLevel );
	int				AddGPPoint( int nAddGPPoint );
	void			SetJobLevel( int nLevel, int nJob );
	BOOL			IsJobType( DWORD dwJobType ); 
	int				GetLevel() const { return m_nLevel; }
	int				GetDeathLevel() const { return m_nDeathLevel; }
	int				GetFxp() { return m_nFxp; }
	int				GetTxp() { return m_nFxp; }
	EXPINTEGER		GetExp1()	{	return m_nExp1;	}
	EXPINTEGER		GetMaxExp1()	{	return prj.m_aExpCharacter[m_nLevel+1].nExp1;	}
	EXPINTEGER		GetMaxExp2()	{	return prj.m_aExpCharacter[m_nLevel].nExp2;	}
	int				GetRemainGP(); // growth
	void			IncHitPoint( int nVal) ;
	void			IncManaPoint(int nVal) ;
	void			IncFatiguePoint(int nVal) ;
	void			SetHitPoint( int nVal) ;
	void			SetManaPoint( int nVal ) ;
	void			SetFatiguePoint( int nVal ) ;
#ifdef __WORLDSERVER
	float			GetExpFactor();
#endif // __WORLDSERVER
	float			GetItemDropRateFactor( CMover* pAttacker );
	float			GetPieceItemDropRateFactor( CMover* pAttacker );
	BOOL			AddExperience( EXPINTEGER nExp, BOOL bFirstCall = TRUE, BOOL bMultiply = TRUE, BOOL bMonster = FALSE );	// bMultiply: apply commercial items? // bMonster: is it experience gained from killing a monster?
//	BOOL			DecExperience( EXPINTEGER nExp, BOOL bExp2Clear, BOOL bLvDown );	// Reduces experience..
//	BOOL			DecExperiencePercent( float fPercent, BOOL bExp2Clear, BOOL bLvDown  );	// Reduces experience by percent..
	BOOL			AddFxp( int nFxp );
	BOOL			SetFxp( int nFxp, int nFlightLv );

	BOOL			IsPVPTarget( CMover* pMover );
	BOOL			IsWarTarget( CMover* pMover );
	BOOL			IsSchoolTarget( CMover* pMover );
	HITTYPE			GetHitType( CMover* pMover, BOOL bTarget, int nReflect );

	BOOL	IsArenaTarget( CMover* pMover );
	BOOL			IsEventArenaTarget( CMover* pMover );

//sun: 8, // __S8_PK
	HITTYPE			GetHitType2( CMover* pMover, BOOL bTarget, BOOL bGood );

	void			ReSetDuelTime( CMover* pAttacker , CMover* pDefender);
	int				GetHR();
	int				GetStr();
	int				GetDex();
	int				GetInt();
	int				GetSta();
	FLOAT			GetSpeed(FLOAT fSrcSpeed);    
	int				GetGold();

	bool			HasZeroSpeedStateParam_hardcoding();


	//////////////////////////////////////////////////////////////////////////
	// mirchang_20100705
	bool			CheckUserGold( int nGold, bool bAdd );
	//////////////////////////////////////////////////////////////////////////


//sun: 12, lord
	int		GetPerinNum( void );
	__int64		GetTotalGold( void );
#ifdef __WORLDSERVER
	int		RemoveTotalGold( __int64 iGold );	// Number of removed Perin
	int		RemovePerin( int nPerin );
#endif	// __WORLDSERVER

	void			SetGold( int nGold );
	BOOL			AddGold( int nGold, BOOL bSend = TRUE );
	int				GetHitPointPercent( int nPercent = 100 );
	int				GetManaPointPercent( int nPercent = 100 );
	int				GetFatiguePointPercent( int nPercent = 100 );
	int				GetHitPoint();
	int				GetManaPoint();
	int				GetFatiguePoint();
	int				GetMaxHitPoint();
	int				GetMaxManaPoint();
	int				GetMaxFatiguePoint();
	int				GetMaxOriginHitPoint( BOOL bOrinal = TRUE );
	int				GetMaxOriginManaPoint( BOOL bOrinal = TRUE );
	int				GetMaxOriginFatiguePoint( BOOL bOrinal = TRUE );
	int				GetHPRecovery();
	int				GetMPRecovery();
	int				GetFPRecovery();
	int				GetNaturalArmor();
 	float			GetAttackSpeed();
	float			GetCastingAniSpeed();
	int				GetCastingTime( int nCastingTime );

	//////////////////////////////////////////////////////////////////////////
	// Calculation formula
	float			GetDamageMultiplier( ATTACK_INFO* pInfo );
	int				PostCalcMagicSkill( int nATK, ATTACK_INFO* pInfo );
	int				PostCalcGeneric( int nATK, ATTACK_INFO* pInfo );
	float			GetMagicSkillFactor( CMover* pDefender, SAI79::ePropType skillType );
	float			GetATKMultiplier( CMover* pDefender, DWORD dwAtkFlags );
	float			GetDEFMultiplier( ATTACK_INFO* pInfo );
	float			GetBlockFactor( CMover* pAttacker, ATTACK_INFO* pInfo );
	int				GetWeaponATK( DWORD dwWeaponType );
	int				GetPlusWeaponATK( DWORD dwWeaponType );
	int				GetWeaponPlusDamage( int nDamage, BOOL bRandom = TRUE );
	void			GetDamagePropertyFactor( CMover* pDefender, int* pnATKFactor, int* pnDEFFactor, int nParts );
	int				GetPropATKPlus( int nParts );
	int				GetPropDEFPlus();
	void			GetDamageRange( int& nMin, int& nMax );
	BOOL			IsBlocking( CMover* pAttacker );
	BOOL			CanFlyByAttack();
	BOOL			IsCriticalAttack( CMover* pDefense, DWORD dwAtkFlags );
	int				GetCriticalProb();

	int				GetReqMp( int nReqMp );
	int				GetReqFp( int nReqFp );
	bool			isUnconditionedHit( CMover* pDefender ) const;
	int				calculateHitRate( CMover* pDefender );
	BOOL			GetAttackResult( CMover* pHitObj );
	int				GetAdjHitRate();
	int				GetHitPower( ATTACK_INFO* pInfo );
	int				GetRangeHitPower( ATTACK_INFO* pInfo );
	int				GetParrying();
	int				GetDefenseByItem( BOOL bRandom = TRUE );
	int				GetShowDefense( BOOL bRandom );
	int				GetResistMagic();
	int				GetResistSpell( int nDestParam );
	int				GetMeleeSkillPower( ATTACK_INFO* pInfo );	// Melee attack skill damage
	int				GetMagicHitPower( int nMagicPower );			// Wand attack damage
	int				GetItemAbility( int nItem );
	int				GetItemAbilityMin( int nItem );
	int				GetItemAbilityMax( int nItem );
	void			GetHitMinMax( int* pnMin, int* pnMax, ATTACK_INFO *pInfo = NULL );
	BOOL			IsAfterDeath();
	BOOL			IsDie() const { return m_pActMover->IsDie() || m_nHitPoint == 0; }
	BOOL			IsLive() { return m_pActMover->IsDie() == FALSE || m_nHitPoint > 0; }		// Changed && to ||.  Changed != to >
	int				GetCount() { return m_nCount; }
//sun: 8, // __S8_PK
	void			SetPKPink( DWORD dwTime ) { if( dwTime == 0 || m_dwPKTime < dwTime ) m_dwPKTime = dwTime; }
	DWORD			GetPKPink( void ) { return m_dwPKTime; }
	BOOL			IsPKPink( void )	{ return m_dwPKTime > 0; }			/// Is in PK pink mode
	BOOL			IsChaotic( void ) { return m_dwPKPropensity > 0; }	/// Is chaotic (Chao)
	void			SetPKValue( int nValue );
	int				GetPKValue( void ) { return m_nPKValue; }
	void			SetPKPropensity( DWORD dwValue );
	DWORD			GetPKPropensity( void ) { return m_dwPKPropensity; }
	DWORD			NextPKPropensity( int nPKValue );

	float			GetResist(SAI79::ePropType p_PropType);
	int				GetSetItemParts(DWORD dwParts);
	int				GetSetItemClient();
	int				GetSetItem( FLItemElem* pItemElem = NULL );
	BOOL			IsSetItemPart( DWORD dwParts );
	void			SetSetItemAvail( int nAbilityOption );
	void			ResetSetItemAvail( int nAbilityOption );
	void			DestParamPiercingAvail( FLItemElem* pItemElem, BOOL bSET = TRUE );
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	void			DestParamGemAvail( FLItemElem* pItemElem, BOOL bSET );
#endif
	BOOL			Pierce( FLItemElem *pItemElem, const DWORD dwPierceItemID );
	void			SetDestParamSetItem( FLItemElem* pItemElem );
	void			ResetDestParamSetItem( FLItemElem* pItemElem );
	int				GetEquipedSetItemNumber( CSetItem* pSetItem, FLItemElem* pUnequipItem = NULL );
	void			GetEquipedSetItem( CSetItem* pSetItem, int* pbEquipedCount,  int* pnTotal, int* pnEquip );
	void			SetDestParamRandomOpt( FLItemElem* pItemElem );
	void			ResetDestParamRandomOpt( FLItemElem* pItemElem );
	
	void	SetDestParamRandomOptOrigin( FLItemElem* pItemElem );
	void	SetDestParamRandomOptExtension( FLItemElem* pItemElem );
	void	ResetDestParamRandomOptOrigin( FLItemElem* pItemElem );
	void	ResetDestParamRandomOptExtension( FLItemElem* pItemElem );

	void			GetItemATKPower( int *pnMin, int *pnMax, PT_ITEM_SPEC pItemProp, FLItemElem *pWeapon ); 
	float			GetItemMultiplier( FLItemElem* pItemElem );
	BOOL			SubLootDropNotMob( CItem *pItem );
	BOOL			SubLootDropMobSingle( CItem *pItem );
	BOOL			SubLootDropMobParty( CItem *pItem, CParty *pParty );
	BOOL			SubLootDropMob( CItem *pItem );
	BOOL			DoLoot( CItem *pItem );		// Pick up the pItem lying on the ground.
	void			PickupGoldCore( int nGold );
	void			PickupGold( int nGold, BOOL bDropMob );
	BOOL			IsDropable( FLItemElem* pItemElem, BOOL bPK );
 	BOOL			IsDropableState( BOOL bPK );
	CItem*			DropGold( DWORD dwGold, const D3DXVECTOR3& vPos, BOOL bPK = FALSE );

	void			UpdateItem( DWORD dwId, CHAR cParam, DWORD dwValue, DWORD dwTime = 0 );
//	void			UpdateItemEx( unsigned char id, char cParam, __int64 iValue );		//sun: 11, awakening, blessing

	CItem*			_DropItemNPC( DWORD dwItemType, DWORD dwID, int nDropNum, const D3DXVECTOR3 &vPos );
	CItem*			DropItem( DWORD dwID, int nDropNum, const D3DXVECTOR3 &vPos, BOOL bPlayer = FALSE );
	int				DoDropItemRandom( BOOL bExcludeEquip, CMover* pAttacker, BOOL bOnlyEquip = FALSE );
	int				GetItemNum( DWORD dwItemId );
#ifdef __CLIENT
	int				GetItemNumForClient( DWORD dwItemId ); // Get item count, used only on the client (only a Null check; no Usable check)
#endif //__CLIENT
	int				RemoveAllItem( DWORD dwItemId );
	BOOL			AddItem( FLItemBase* pItemBase );
	FLItemBase*		GetItemId( DWORD dwId );
	void			RemoveItemId( DWORD dwId  );
	void			SetKeeptimeInven( DWORD dwItemId, DWORD dwTime );
	void			SetKeeptimeBank( DWORD dwItemId, DWORD dwTime );
	void			SetKeeptimeItem( FLItemElem* pItemElem, DWORD dwTime );
	void			OnTradeRemoveUser();
	BOOL			AddItemBank( int nSlot, FLItemElem* pItemElem );
	void			UpdateItemBank( int nSlot, DWORD dwItemObjID, CHAR cParam, DWORD dwValue );
	FLItemBase*		GetItemBankId( int nSlot, DWORD dwId );
	void			RemoveItemBankId( int nSlot, DWORD dwId );
	void			GenerateVendorItem( T_ITEM_SPEC** pItemProp, int* pcbSize, int nMax, LPVENDOR_ITEM pVendor );
	BOOL			DropItemByDied( CMover* pAttacker );		// Drop on death.
	BOOL			OnDie( CMover & kAttacker );

	void			SetPKTargetLimit( int nSec );
	void			ClearCmd(); 
	OBJACT			GetCmd() { return m_oaCmd; }
	OBJACT			GetAct() { return m_oaAct; }
	int				GetCmdParam( int nIdx ) { return m_nCParam[nIdx]; }	
	void			ClearActParam(); 
	int				GetEnemyCount();
	OBJID			GetMaxEnemyHitID();
	DWORD			AddEnemy( OBJID objid, int nHit );
	int				GetEnemyHit( OBJID objid, DWORD* pdwTick = NULL );
	void			RemoveEnemy( OBJID objid  );
	void			RemoveAllEnemies();
	BOOL			IsAttackAble( CObj *pObj );
	FLOAT			GetAttackRange( DWORD dwAttackRange );
	BOOL			IsAttackAbleNPC( CMover* pNPC );
	BOOL			IsPKInspection( CMover* pMover );
	int				IsPKPVPInspectionBase( DWORD dwRegionAttr, BOOL bPVP = TRUE );
//sun: 8,     // 8th: allow PVP regardless of the duel zone   Neuz, World
	int				IsPVPInspectionBase( DWORD dwRegionAttr,DWORD dwWorldID, BOOL bPVP = TRUE );//8th: allow PVP regardless of the duel zone   Neuz, World

	BOOL			SubPKPVPInspectionBase( CMover* pMover, CMover* pMover1, DWORD dwPKAttr, int nFlag );
	void			PrintString( CMover* pMover, DWORD dwId );
	int				CMD_SetUseSkill( OBJID idTarget, int nSkillIdx, SKILLUSETYPE sutType = SUT_NORMAL );
	void			CMD_SetMeleeAttack( OBJID idTarget, FLOAT fRange = 0.0f );
	void			CMD_SetMagicAttack( OBJID idTarget, int nMagicPower );
	void			CMD_SetRangeAttack( OBJID idTarget, int nPower );
	void			CMD_SetMoveToPos( const D3DXVECTOR3 &vPos );
	void			CMD_SetMoveToObj( OBJID idObj );
	void			CMD_SetUseItem( CCtrl *pCtrl );
//	void			CMD_SetCollect( CObj *pObj );
	void			OnAfterUseItem( const PT_ITEM_SPEC pItemProp );
	void			UnequipRide();		
	void			EquipItem( FLItemElem *pItemElem, BOOL bEquip, int nPart );
	BOOL			DoUseItemVirtual( DWORD dwItemId, BOOL bEffectSkip );

//	int				GetCountApplyESScroll();
//	bool			HasBuffESScroll();

	void			DoPickupItemAround();
	int				DoAttackMagic( CObj *pTargetObj, int nMagicPower,int idSfxHit = 0 );
	int				DoAttackRange( CObj *pTargetObj, DWORD dwItemID, int idSfxHit );
	int				DoAttackSP( CObj *pTargetObj, DWORD dwItemID );
	int				DoAttackMelee( CMover *pTarget, OBJMSG dwMsg = OBJMSG_ATK1, DWORD dwItemID = 0 );
	int				DoAttackMelee( OBJID idTarget, OBJMSG dwMsg = OBJMSG_ATK1, DWORD dwItemID = 0 );
	int				DoDie( CCtrl *pAttackCtrl, DWORD dwMsg = 0 );	// Drop dead.
	void			ChangeFame( CMover *pLose );
	int				DuelResult( CMover *pLose );
	PVP_MODE		GetPVPCase( CMover *pAttacker );
	void			SubPVP( CMover *pAttacker, int nReflect );	// When killed in a fight between players.
	int				SubDuel( CMover *pAttacker );	// When killed during a duel
	int				SubPK( CMover *pAttacker, int nReflect );		// When killed by PK.
	int				SubWar( CMover *pAttacker );	// Died in war
	int				SubExperience( CMover *pDead );
	void			AddKillRecovery();
	BOOL			IsValidArea( CMover* pMover, float fLength );
	void			SetJJim( CMover *pJJimer );		// Mark that pJJimer has claimed this.
	void			SubReferTime( DWORD *pTime1, DWORD *pTime2, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp );

	BOOL			GetSkillProp( SkillProp **ppSkillProp, AddSkillProp **ppAddSkillProp, int nSkill, DWORD dwLevel, LPCTSTR szErr );
	void			RemoveInvisible();		// Release it if invisibility is applied.
	void			SendDamageAround( int nDmgType, CMover *pAttacker, int nApplyType, int nAttackID, float fRange, float fTargetRatio, float fAroundRatio );	// Deal damage around this as the center.
	void			SendDamageAroundByItem( int nDmgType, CMover *pAttacker, int nApplyType, int nAttackID, float fRange, float fTargetRatio, float fAroundRatio );
	void			ChangeExpRatio( CMover* pAttacker, CMover* pDefender );
	void			OnAttacked( CMover* pAttacker, int nDamage, BOOL bTarget, int nReflect );
	BOOL			OnDamage( int nItemID, DWORD dwState, CMover *pHitObj, const D3DXVECTOR3 *pvDamagePos = NULL, DWORD dwAtkFlag = AF_GENERIC );

	void			SetCoolTime( AddSkillProp* pAddSkillProp, LPCTSTR szCall );	//sun: 9, add and apply AddSkillProp column for PvP

	BOOL			OnAttackRange();		// Event that occurs when a ranged weapon is fired
	BOOL			OnAttackMelee( DWORD dwState, CMover *pHitObj );		// Event that occurs at the hit point during a melee attack.
	BOOL			OnAttackMeleeContinue( DWORD dwState );		// Continues from the first hit point until the animation ends.
	void			OnAttackMelee_ClockWorks( DWORD dwState, CMover *pHitObj );
	void			OnAttackMelee_BigMuscle( DWORD dwState, CMover *pHitObj );	
	void			OnAttackMelee_Krrr( DWORD dwState, CMover *pHitObj );	
	void			OnAttackMelee_Bear( DWORD dwState, CMover *pHitObj );	
	void			OnAttackMelee_Meteonyker( DWORD dwState, CMover *pHitObj );	//sun: Meteonyker fire shot!!!
	BOOL			OnAttackMagic();		// Event that occurs when a wand attack is fired.
	BOOL			OnAttackSP();			// Special attack.
	void			OnActDrop();			// Occurs when the character starts falling from a high place.
	void			OnActCollision();		//
	void			OnActEndMeleeSkill();	// Occurs when a melee skill motion ends.
	void			OnActEndMagicSkill();	// Occurs when a magic skill motion ends.
	void			OnEndMeleeAttack( DWORD dwState );		// Occurs when a normal action attack ends (mobs only).
	void			OnActEndJump4();		// The moment the landing flag disappears.
	void			OnActLanding();		// The moment of landing.
	void			OnActFMove();
	void			OnActIALanding( CObj *pIAObj, const D3DXVECTOR3 &vPos );		// When landing on an Interact object.
	void			OnAttackStart( CMover *pTarget, OBJMSG dwMsg );					// When an attack has just started (normal/skill/wand, etc.)

	BOOL			IsBullet( PT_ITEM_SPEC pItemProp );
	BOOL			IsBullet( SkillProp* pSkillProp );
	void			ProcessMovePattern();
	int				GetMovePattern() { return m_nMovePattern; }
	int				GetMoveEvent() { return m_nMoveEvent; }
	void			SetMovePattern( int nPattern );		// Set movement pattern.
//	BOOL			DoCollect( CMover *pTarget );
	CGuild*			GetGuild();
	CGuildWar*		GetWar();
	BOOL			IsSMMode( int nType ) { return ( m_dwSMTime[nType] > 0 ) ? TRUE : FALSE; }
	void			ReState();
	void			ReStateOne( int nKind );	//sun: 10, __S_ADD_RESTATE

	void			ReStateOneLow( int nKind );

	float			GetJobPropFactor( JOB_PROP_TYPE type );
#ifdef ADD_CHARACTER_INFO_DISPLAY
	int				CalcDefense( ATTACK_INFO* pInfo, BOOL bRandom = TRUE, BOOL bItemDivision = TRUE );
	int				CalcDefenseCore( CMover* pAttacker, DWORD dwAtkFlags, BOOL bRandom = TRUE, BOOL bItemDivision = TRUE);	
#else
	int				CalcDefense( ATTACK_INFO* pInfo, BOOL bRandom = TRUE );
	int				CalcDefenseCore( CMover* pAttacker, DWORD dwAtkFlags, BOOL bRandom = TRUE );
#endif
	int				CalcDefensePlayer( CMover* pAttacker, DWORD dwAtkFlags );
	int				CalcDefenseNPC( CMover* pAttacker, DWORD dwAtkFlags );
	void			PutLvUpSkillName_1( DWORD dwLevel );
	void			PutLvUpSkillName_2( DWORD dwSkill );
	BOOL			IsRegionMove( DWORD dwOlgRegionAttr, DWORD dwRegionAttr );
	DWORD			GetPKPVPRegionAttr();
	FLItemBase*		GetVendorItem();		
	BOOL			IsAttackMode();
	void			AddSkillPoint( int nPoint);
	
//sun: 8,     // 8th: allow PVP regardless of the duel zone   Neuz, World
	void			DoPVPEnd( CCtrl *pAttackCtrl, bool bWinner , DWORD dwMsg = 0 );	// Handling after the duel ends
	void			EndPVP(int	nPVPHP);	// Handling after the duel ends
	BOOL			m_bPVPEnd;			//Has the duel ended

//sun: 10th succession system  Neuz, World, Trans
	BYTE			GetLegendChar()	;
	void			SetLegendChar(	BYTE	nLegend	)	{	m_nLegend	=	nLegend;	}
	BOOL			IsMaster();
	BOOL			IsHero();
	BOOL			IsLegendClass();	// Is it hero or above..

	BOOL			IsLegendHero();

	void			SetMasterSkillPointUp();


	DWORD			GetJobType( int nJob = NULL_ID )	{	if( nJob == NULL_ID ) nJob = m_nJob;	return prj.m_aJob[ nJob ].dwJobType;	}	// Job type

	void			AngelMoveProcess();		//sun: 8th Angel summon Neuz, World, Trans
	void			BalloonMoveProcess();	//sun:10, __EVE_BALLOON

//sun: 8, // __S8_PK
	void			OnAttackSFX( OBJID	idTarget, int nMagicPower, DWORD dwSkill, int nDmgCnt, float	fDmgAngle, float fDmgPower,  DWORD dwAtkFlags, BOOL bControl );

	BOOL			IsGuildCombatTarget( CMover* pMover );
#ifdef __WORLDSERVER
	void	ProcessSFXDamage( void );
	void	ProcessSFXExpire( void );
#endif	// __WORLDSERVER

	void	ProcessPet( void );		//sun: 9, 9-10th pet

#ifdef __WORLDSERVER
	void			SetDestObj( OBJID idObj, float fRange = 0.0f, BOOL bSend = FALSE );
#else
	void			SetDestObj( OBJID idObj, float fRange = 0.0f, BOOL bSend = TRUE );
#endif

#if defined(__WORLDSERVER)
	BOOL			IsPVPInspection( CMover* pMover, int nFlag = 0 );
	void			AddExperienceKillMember( CMover *pDead, EXPFLOAT fExpValue, MoverProp* pMoverProp, float fFxpValue );
	void			AddExperienceSolo( EXPFLOAT fExpValue, MoverProp* pMoverProp, float fFxpValue, BOOL bParty );
	void			AddExperienceParty( CMover *pDead, EXPFLOAT fExpValue, MoverProp* pMoverProp, float fFxpValue, CParty* pParty, FLWSUser* apMember[], int* nTotalLevel, int* nMaxLevel10, int* nMaxLevel, int* nMemberSize );
	void			AddExperiencePartyContribution( CMover *pDead, FLWSUser* apMember[], CParty* pParty, EXPFLOAT fExpValue, float fFxpValue, int nMemberSize, int nMaxLevel10 );
	void			AddExperiencePartyLevel( FLWSUser* apMember[], CParty* pParty, EXPFLOAT fExpValue, float fFxpValue, int nMemberSize, int nMaxLevel10 );
	BOOL			GetPartyMemberFind( CParty* pParty, FLWSUser* apMember[], int* nTotalLevel, int* nMaxLevel10, int* nMaxLevel, int* nMemberSize );
	float			GetExperienceReduceFactor( int nLevel, int nMaxLevel );
//	BOOL			IsResourceMonster() { return m_nResource != -1; }		// Is it a resource monster? -1 means it is not a resource monster. 0 ~ means it is a resource monster..
	void			ArrowDown( int nCount );
	int				GetQueueCastingTime();

	DWORD			DoUseSkill( const int nType, const int nIdx, const OBJID idFocusObj, const SKILLUSETYPE sutType, const BOOL bControl );
//	float			SubDieDecExp( BOOL bTransfer = TRUE, DWORD dwDestParam = 0, BOOL bResurrection = FALSE  );	// Part that reduces experience on death..

	void			SubAroundExp( CMover *pAttacker, float fRange );		// Distribute experience to users within fRange of this.
	void			AddPartyMemberExperience( FLWSUser * pUser, EXPINTEGER nExp, int nFxp );
//	void			GetDieDecExp( int nLevel, FLOAT& fRate, FLOAT& fDecExp, BOOL& bPxpClear, BOOL& bLvDown );

//	void			GetDieDecExpRate( FLOAT& fDecExp, DWORD dwDestParam, BOOL bResurrection );

	BOOL			CreateItem( FLItemBase* pItemBase, DWORD* pItemObjID = NULL, int* pQuantity = NULL, DWORD* pCount = NULL );
	void			RemoveItem( DWORD dwItemObjID, int nNum );
	int				RemoveItemByItemID( const DWORD dwItemID, const int nTotalQuantity, const TCHAR* pszLogAction = NULL, const TCHAR* pszLogContext = NULL );
	int				RemoveItemA( DWORD dwItemId, int nNum );
	void			RemoveVendorItem( CHAR chTab, DWORD dwItemObjID, int nNum );
	void			RemoveItemIK3( DWORD dwItemKind3 );
	BOOL			DoUseItemSexChange( int nFace );
	BOOL			ReplaceInspection( REGIONELEM* pPortkey );
#ifdef __LAYER_1015
	BOOL			Replace( u_long uIdofMulti, DWORD dwWorldID, const D3DXVECTOR3& vPos, REPLACE_TYPE type, int nLayer );
#else	// __LAYER_1015
	BOOL			Replace( u_long uIdofMulti, DWORD dwWorldID, const D3DXVECTOR3& vPos, REPLACE_TYPE type );
#endif	// __LAYER_1015

	BOOL			IsLoot( CItem *pItem, BOOL bPet = FALSE );
	void			ProcInstantBanker();
	void			ProcInstantGC();
	BOOL			IsItemRedyTime( PT_ITEM_SPEC pItemProp, OBJID dwObjid, BOOL bItemFind );
	int				ApplyDPC( int ATK, ATTACK_INFO* pInfo );
	int				CalcLinkAttackDamage( int nDamage ); // Party skill: Link Attack additional damage calculation
	int				CalcPropDamage( CMover* pDefender, DWORD dwAtkFlags );
	int				CalcGenericDamage( CMover* pDefender, DWORD& dwAtkFlags );
	int				GetMagicSkillPower( ATTACK_INFO* pInfo );
	void			SubSMMode();
	void			ClearAllSMMode();
	BOOL			SetSMMode( int nType, DWORD dwTime );
	void			Abrade( CMover* pAttacker, int nParts = PARTS_RWEAPON );
	DWORD			GetRandomPartsAbraded();
	void			SetMarkingPos();
	void			RemoveSFX( OBJID idTarget, int id, BOOL bForce, DWORD dwSkill );
	int				GetSFXCount( OBJID idTarget );
	void			IncSFXCount( OBJID idTarget, DWORD dwSkill );
	void			AddSFXInfo( OBJID idTarget, SFXHIT_INFO& info );
	void			ClearSFX( OBJID idTarget );
	int				GetSummonState();
	BOOL			IsDoUseBuff( PT_ITEM_SPEC pItemProp );
#ifdef __AGGRO16
	FLAggro *		GetAggroMng();
#endif //__AGGRO16

	void			ClearAbnormalState();

	
#endif // __WORLDSERVER

#ifdef __CLIENT
	virtual void	Render( LPDIRECT3DDEVICE9 pd3dDevice );

	BOOL			IsStateDbuff();
	BOOL			EndMotion();
	BOOL			IsPKAttackAble( CMover* pMover );
	BOOL			IsPVPAttackAble( CMover* pMover );
	CSfx*			CreateSfxArrow( DWORD dwSfxObjArrow, DWORD dwSfxObjHit, D3DXVECTOR3 vPosDest, int idTarget );
	void			SetDmgCnt( int nDmgCnt ) { m_nDmgCnt = nDmgCnt; }

	void			GetItemSFXIndex( IN const int nAbilityOption, OUT DWORD& dwSFXIndex, OUT DWORD& dwSFXHandsIndex );
	void			CreateAbilityOption_SetItemSFX( int nAbilityOption );
	BOOL			GetEquipFlag( int nParts, BYTE* pbyFlag );
	void			OverCoatItemRenderCheck(CModelObject* pModel);
	void			PlayCombatMusic();
	BOOL			IsLoot( CItem *pItem ) { return TRUE; }
	LPCTSTR			GetFameName();						// Get fame name

	LPCTSTR			GetJobString();						// Get job name
	void			DialogOut( LPCTSTR lpszText );		// Output dialogue via speech bubble
	BOOL			DoFakeEquip( const EQUIP_INFO & rEquipInfo, BOOL bEquip, int nPart, CModelObject* pModel = NULL ); // for Fake
	void			RenderGauge( LPDIRECT3DDEVICE9 pd3dDevice, int nValue );
	void			RenderTurboGauge( LPDIRECT3DDEVICE9 pd3dDevice, DWORD nColor, int nValue, int nMaxValue );
	void			SetRenderPartsEffect( int nParts );
	void			RenderPartsEffect( LPDIRECT3DDEVICE9 pd3dDevice );
	void			RenderName( LPDIRECT3DDEVICE9 pd3dDevice, CD3DFont* pFont, DWORD dwColor = 0xffffffff );
	void			RenderHP(LPDIRECT3DDEVICE9 pd3dDevice);

	void			RenderCltGauge(LPDIRECT3DDEVICE9 pd3dDevice);	//sun: 11, gathering system

	void			RenderChrState(LPDIRECT3DDEVICE9 pd3dDevice);
	void			RenderFlag( int nType );
	void			RenderCasting( LPDIRECT3DDEVICE9 pd3dDevice );
	void			RenderCtrlCasting( LPDIRECT3DDEVICE9 pd3dDevice );
	void			RenderSkillCasting( LPDIRECT3DDEVICE9 pd3dDevice );		//sun: 10th succession system  Neuz, World, Trans

	void			RenderPVPCount( LPDIRECT3DDEVICE9 pd3dDevice );
	void			RenderQuestEmoticon( LPDIRECT3DDEVICE9 pd3dDevice );
	void			RenderGuildNameLogo( LPDIRECT3DDEVICE9 pd3dDevice, CD3DFont* pFont, DWORD dwColor );
	void			RenderNameBox( LPDIRECT3DDEVICE9 pd3dDevice, const CRect& rect );
//sun: 8, // __S8_PK
	DWORD			DoUseSkill( const int nType, const int nIdx, const OBJID idFocusObj, const SKILLUSETYPE sutType, const BOOL bControl, const int nCastingTime, DWORD dwSkill = 0, DWORD dwLevel = 0 );

	void			RenderAngelStatus(LPDIRECT3DDEVICE9 pd3dDevice);		//sun: 8th Angel summon Neuz, World, Trans

#endif	// __CLIENT

	int				GetSkillLevel( SKILL* pSkill );
	BOOL			SetExperience( EXPINTEGER nExp1, int nLevel );

	BOOL	IsUsing( FLItemElem* pItemElem );

	BOOL	IsShoutFull( void );
	BOOL	IsCommBank( void );

	//////////////////////////////////////////////////////////////////////////
	void			SetActParam( OBJACT act, int nParam1 = 0, int nParam2 = 0, int nParam3 = 0, int nParam4 = 0, int nParam5 = 0 );
	int				GetActParam( int nIdx ) { return m_nAParam[nIdx]; }
	//////////////////////////////////////////////////////////////////////////

private:
	void			ProcessMove();
	void			ProcessMoveArrival( CCtrl *pObj );
	void			ProcessRegenItem();
	void			ProcessRegion();
	void			ProcessQuest();
	void			ProcessIAObjLink( D3DXVECTOR3& vPos);
	void			ProcessActionPoint();
#ifdef __CLIENT
	void			ProcessScaleSlerp();
	void			ProcessWaterCircle( const D3DXVECTOR3& vPosTemp, const D3DXVECTOR3& vPos );
	void			ProcessWalkSound();
	void			ProcessDustSFX();
	void			ProcessETC();
#else
	void			ProcessScript();
	void			ProcessAbnormalState();
	void			ProcessTarget();
#endif // __CLIENT

#ifdef __WORLDSERVER
	bool			IsForceItemDropMonster( CMover* pAttacker );
#endif // __WORLDSERVER

	BOOL			DropItem( CMover* pAttacker );		// Drop on death.

	BOOL			DropItem( CMover & kAttacker );

	void			OnArriveAtPos();
	void			OnArrive( DWORD dwParam1, DWORD dwParam2 );

	void			SetCmd( OBJACT cmd, int nParam1 = 0, int nParam2 = 0, int nParam3 = 0 );
	void			SetCmdParam( int nIdx, int nValue ) { m_nCParam[nIdx] = nValue; }
	BOOL			__SetQuest( LPQUEST lpQuest, LPQUEST lpNewQuest );

public:
#ifdef __CLIENT

	void			CreateAngelParticle(D3DXVECTOR3 vPos);		//sun: 8th Angel summon Neuz, World, Trans
	void			CreatePetParticle(D3DXVECTOR3 vPos);		//sun: 9, 9-10th pet

	void			ProcessEyeFlash();
	void			WingMotionSetting( const CModelObject* pModel );
	float			GetRideFrameSpeed( void );

#ifdef __BS_EFFECT_LUA
	const char*		GetNameO3D( );
	BOOL			SetDataMTE( const char* fname1, const char* fname2 );
#endif

	void			SetAngle( FLOAT fAngle );

#ifdef _DEBUG
	//New refining test
	BOOL			CreateEnchantEffect_NEW( const int nKind, const TCHAR* fname );
	CModelObject*	DeleteEnchantEffect_NEW( const int nKind );
#endif //_DEBUG

#endif //__CLIENT

private:	

	OBJID			m_dwRegisterElldinsJarID;	


public:		

	void			SetRegisterElldinsJarID( OBJID dwID )	{	m_dwRegisterElldinsJarID = dwID;	}
	OBJID			GetRegisterElldinsJarID( void )			{	return m_dwRegisterElldinsJarID;	}


private:
	DWORD	m_dwSleepingDuration;

public:
	bool	SetSleeping( bool bApply, DWORD dwDuration = 0 );

	void	SetSleepingDuration( DWORD dwSleepingDuration )	{	m_dwSleepingDuration = dwSleepingDuration;	}

	bool	IsNoActionState();

	int		GetUsableItemQuantityByItemID( const DWORD dwItemID ) const;

	DWORD	CanSellItemToNPC( const DWORD dwItemObjID, const int nSellQuantity );

	bool	GetUnitCostSellItemToNPC( int & nSellCost, const DWORD dwItemObjID );

#ifdef __CLIENT
	//Event Arena
	int		m_nEATeam;		// Spectator, red team, blue team: in the Event Arena world, friend/foe identification rendering references this value
#endif //__CLIENT

	bool	IsAbnormalState( const int nCHS );

	bool	CheckAttackDistance( CObj* pTarget, const DWORD AttackRangeType );

	MEMPOOLER_DECLARE( CMover );


#ifdef __CLIENT
	int		GetSetItemSFX_EffectValue( void );
#endif
private:
	AutoSynchronizer	m_autoSynchronizer;
public:
	AutoSynchronizer*	AutoSynchronizer()	{	return &m_autoSynchronizer;	}
	virtual D3DXVECTOR3		GetScrPos()		{	return AutoSynchronizer()->GetSyncPos();	}
	float	GetScrAngle()	{	return AutoSynchronizer()->GetSyncAngle();	}
	float	GetScrAngleX()	{	return AutoSynchronizer()->GetSyncAngleX();	}
#ifdef __WORLDSERVER
	void	ProcessMoveArrivalBySynchronizer();
#endif // __WORLDSERVER


	/************************************************************************/
#ifdef __WORLDSERVER
	private:
		virtual float	GetRateRecoveryRevival()	{	return 0.0f;	}
		virtual bool	GetDecreaseExperienceRevival( nsRevival::DECREASE_EXP_DATA& /*decreaseExpData*/ ) const	{	return false;	}
		virtual void	DoRecoveryRevival( const float /*recoveryRate*/ ) {	return;	}
		virtual bool	DoDecreaseExperience( const nsRevival::DECREASE_EXP_DATA& /*decreaseExpData*/, bool& /*downLevel*/ )	{	return false;	}

		void			DecreaseExperience( const bool Transfer, const bool Resurrection );
		void			RecoveryRevival();

		bool			m_decreaseExperience;

	public:
		void			Revival( const bool bTransfer = true, const bool bResurrection = false );
		bool			CanRevival() const;
		
		void			SetDecreaseExperienceRevival( const bool decreaseExperience )	{	m_decreaseExperience = decreaseExperience;	}
		bool			CanDecreaseExperienceRevival() const {	return m_decreaseExperience;	}

		bool			pushedByAnotherPower( const float angle, const float power );
#endif // __WORLDSERVER
	/************************************************************************/

public:
#ifdef PAT_LOOTOPTION
	int m_nPetLootType;		// Set the pickup type of the loot pet.
#endif // PAT_LOOTOPTION
#ifdef SCRIPT_ENTER_INSTANCEDUNGEON
	bool				EnterInstanceDungeon( DWORD dwTeleWorld, int nX, int nY, int nZ );
#endif	// SCRIPT_ENTER_INSTANCEDUNGEON
};

// Check user state
inline	BOOL CMover::IsMode( DWORD dwMode ) 
{ 
	switch( dwMode )
	{
		case MATCHLESS_MODE:		// Invincible state
		case ONEKILL_MODE:		// Super-kill state
		case MATCHLESS2_MODE:	// Invincible state 2
			if( m_dwAuthorization == AUTH_GENERAL )
				return FALSE;
			break;
	}
	if( (dwMode & TRANSPARENT_MODE) )	// When coming in to check invisibility
		if( GetAdjParam(DST_CHRSTATE) & CHS_INVISIBILITY )	// Is magic invisibility applied?
			return TRUE;
	return ( ( m_dwMode & dwMode ) == dwMode ) ? TRUE : FALSE; 
}	

inline	BOOL CMover::IsStateMode( DWORD dwMode ) 
{ 
	return ( ( m_dwStateMode & dwMode ) == dwMode ) ? TRUE : FALSE; 
}	

inline BOOL CMover::IsFly() 
{ 
	if( IsPlayer() )
	{
		return m_pActMover->IsFly();
	}
	else
	{
		return IsFlyingNPC();
	}
}

inline int	CMover::DoAttackMelee( OBJID idTarget, OBJMSG dwMsg, DWORD dwItemID )
{
	CMover *pTarget = (CMover *)prj.GetMover( idTarget );
	if( IsInvalidObj(pTarget) )
		return 0;

	return DoAttackMelee( pTarget, dwMsg, dwItemID );
}

#if !defined(__WORLDSERVER)
inline int CMover::IsSteal( OBJID idTaget )		// Version that checks by id.
{
	CMover *pTarget = prj.GetMover( idTaget );
	if( IsInvalidObj(pTarget) )		
		return 0;
	else
		return 	IsSteal( pTarget );
}
#endif	// __WORLDSERVER

// Send an action message; control the object's movement via messages
inline int CMover::SendActMsg( OBJMSG dwMsg, int nParam1, int nParam2, int nParam3, int nParam4 ) 	
{	
	if( m_pActMover )	
		return m_pActMover->SendActMsg( dwMsg, nParam1, nParam2, nParam3, nParam4 );	
	else
		return 0;
}

//raiders.2006.11.28	 Removed trade money from the calculation
inline int CMover::GetGold()
{
	int nGold = m_dwGold;
//	nGold -= m_vtInfo.TradeGetGold();
	if( nGold < 0 || nGold > INT_MAX )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Invalid. UserId:[%07d], Gold:[%d]" ), m_idPlayer, m_dwGold );
	}
	return nGold;
}

#ifndef __CLIENT //_SUN_CHECKDATA_
inline void CMover::SetGold( int nGold )
{
	if( nGold < 0 || nGold > INT_MAX )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Invalid. UserId:[%07d], Gold:[%d]" ), m_idPlayer, nGold );
		return;
	}
	m_dwGold = (DWORD)nGold;
}
#endif 

inline void CMover::ClearCmd() 
{ 
//	FLTRACE_LOG( PROGRAM_NAME, _T( "ClearCmd %d->0" ), m_oaCmd );
	m_oaCmd = OBJACT_NONE; 
//	memset( m_nCParam, 0xcd, sizeof(m_nCParam) );	// 0xcd??
	memset( m_nCParam, 0, sizeof(m_nCParam) );
}

inline void CMover::ClearActParam() 
{ 
	m_oaAct = OBJACT_NONE; 
//	memset( m_nAParam, 0xcd, sizeof(m_nAParam) );	// 0xcd??
	memset( m_nAParam, 0, sizeof(m_nAParam) );
}


extern int GetWeaponPlusDamage( int nDamage, BOOL bRandom, PT_ITEM_SPEC pItemProp , int nOption );
extern bool __IsEndQuestCondition( CMover* pMover, int nQuestId );

extern bool __IsBeginQuestCondition( CMover* pMover, int nQuestId );

extern bool __IsNextLevelQuest( CMover* pMover, int nQuestId );
extern	BOOL AttackBySFX( CMover* pAttacker, SFXHIT_INFO & info );

#endif // !defined(AFX_MOVER_H__4B7B21D7_A2D3_4115_946C_68DC9045A845__INCLUDED_)