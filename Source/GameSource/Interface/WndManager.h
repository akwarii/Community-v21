
#if !defined(AFX_WNDMANAGER_H__A93F3186_63D6_43C1_956F_EC8691E0C7D9__INCLUDED_)
#define AFX_WNDMANAGER_H__A93F3186_63D6_43C1_956F_EC8691E0C7D9__INCLUDED_

#if _MSC_VER > 1000
	#pragma once
#endif 

//---------------------------------------------------------------------------------------------
// Header
//---------------------------------------------------------------------------------------------
#pragma region HeaderInclude

#include "rtmessenger.h"

#ifdef __GUILD_HOUSE_MIDDLE
	#include "WndHousing.h"
#endif 


#ifdef __ENCHANT_BARUNA16
	#include "WndEnchantBaruna.h"
#endif 

#include "WndPvp.h"						// PVP
#include "WndLord.h"					// 12th: Lord
#include "WndParty.h"					// Party
#include "WndBank.h"					// Bank
#include "WndHelp.h"					// Help
#include "WndGuild.h"					// Guild
#include "WndWorld.h"					// World
#include "WndQuest.h"					// Quest
#include "WndExtra.h"			
#include "WndPetRes.h"			
#include "WndPetSys.h"			
#include "WndRankWar.h"
#include "WndSealChar.h"				// 11th: Character sealing trade feature
#include "WndCommItem.h"
#include "WndRankInfo.h"
#include "WndPiercing.h"				// Piercing
#include "WndSelectCh.h"
#include "WndRoomList.h"				// 13th: Housing
#include "WndQuitRoom.h"				
#include "WndMiniGame.h"				// 10th: Mini-game
#include "WndRankGuild.h"				// Guild ranking
#include "WndGuildBank.h"				// Guild bank
#include "WndAwakening.h"				// 11th: Awakening, Blessing
#include "WndLvReqDown.h"
#include "FLWndCostume.h"				// Costume
#include "WndQuizEvent.h"				// Quiz event
#include "WndRepairItem.h"				// Repair window
#include "WndCollecting.h"				// Gathering
#include "WndChangeName.h"				// Name change
#include "WndElldinsJar.h"				// 19th: Eldin's Jar
#include "WndSecretRoom.h"				// 12th: Secret Room
#include "WndRainbowRace.h"				// 13th: Rainbow Race
#include "WndUpgradeBase.h"
#include "WndSummonAngel.h"				// 8th: Angel summon
#include "WndMadrigalGift.h"			// Madrigal's Gift
#include "WndQuestQuickInfo.h"			// Quest quick info
#include "FLWndCancellation.h"			// Release binding
#include "WndBlessingCancel.h"	
#include "FLWndTeleporterMng.h"			// Teleport map
#include "FLWndTreasurechest.h"			// Treasure chest
#include "WndGuildWarRequest.h"
#include "WndInvenRemoveItem.h"
#include "WndGuildCombat1to1.h"			// 11th: One-on-one guild battle
#include "WndCommonInputCount.h"		// Common count input message box
#include "WndCommonItemExchange.h"		// General-purpose item exchange
#include "FLWndInventorySlotProc.h"		// Inventory expansion
#include "WndChattingBlockingList.h"
#include "WndGuildWarPeaceConfirm.h"
#include "FLWndCharServerMovement.h" 
#ifdef PAT_LOOTOPTION
#include "WndPetLootOption.h"
#endif // PAT_LOOTOPTION

#include "../Neuz/WebBox.h"
#include "../Neuz/WorldMap.h"

#include <guildwar.h>
#include <eveschool.h>

#pragma endregion HeaderInclude


//---------------------------------------------------------------------------------------------
// Forward declaration
//---------------------------------------------------------------------------------------------
#pragma region ForwardDeclearation

class CWndMap;
class CWndMessage;
class CWndCommand;
class CWndTextBook;
class CWndDonation;
class CWndGHUpkeep;
class CWndAddFriend;
class CWndGHMainMenu;
class CWndDuelResult;
class CWndInstantMsg;
class CWndTextLetter;
class CWndTextScroll;
class CWndScoreTitle;
class CWndReawakening;
class CWndMessageNote;
class CWndDuelConfirm;
class CWndPartyConfirm;
class CWndMessengerNote;
class CWndFriendConFirm;
class CWndSelectVillage;
class CWndDonationRanking;
class CWndPartyChangeName;
class CWndPartyLeaveConfirm;
class CWndCloseExistingConnection;
class CWndColosseumModalBox;
class CWndColosseumJoin;
class CWndColosseumRetry;
class CWndColosseumRanking;
class CWndColosseumCleared;
class CWndColosseumModelessBox;
class CWndColosseumReadyToStart;
class CFLWndCostume_NPC;
class CFLWndCancellation;
class CFLWndTeleporterMng;
class CWndEArenaTeam;
class CWndEArenaUserMessage_Summons;
class CWndEArenaReferee;
class CWndEArenaTeamMng;
class CWndEArenaWinner;
class CWndConsignmentMarket;
class CWndComposeTwohandWeapon;
class CWndCancel_ComposeWeapon;
class CWndChangeLook;
class CWndTargetInfo_HUD;
class CFLWndTreasurechest_Open;
class CFLWndTreasurechest_Result;
class CFLWndCharServerMovement_Warning;
class CFLWndCharServerMovement_Select;
class CWndPartyUpgradeScroll;

#pragma endregion ForwardDeclearation


//---------------------------------------------------------------------------------------------
// Definitions
//---------------------------------------------------------------------------------------------
#pragma region Definition

#define DECLAREAPPLET( AddMain_Func, AllocClass) CWndBase* AddMain_Func() { return AllocClass; }
#define REG_VERSION				1
#define MAX_SKILL				16
#define WID_MESSAGEBOX			10
#define CLIENT_WIDTH			FULLSCREEN_WIDTH
#define CLIENT_HEIGHT			FULLSCREEN_HEIGHT


// Chat style
#define CHATSTY_GENERAL   		0x0001
#define CHATSTY_WHISPER   		0x0002
#define CHATSTY_SHOUT     		0x0004
#define CHATSTY_PARTY     		0x0008
#define CHATSTY_GUILD     		0x0010
#define CHATSTY_ALL				0x0020

#define CHATSTY_HELP          	0x0060
#define CHATSTY_HELP_CLIENT   	0x0020
#define CHATSTY_HELP_CHAT     	0x0040
#define CHATSTY_SYSTEM        	0x0180
#define CHATSTY_SYSTEM_CLIENT 	0x0080
#define CHATSTY_SYSTEM_CHAT   	0x0100
#define CHATSTY_GAME          	0x0600
#define CHATSTY_GAME_CLIENT   	0x0200
#define CHATSTY_GAME_CHAT     	0x0400

#define PS_USE_MACRO			0x00000001
#define PS_NOT_MACRO			0x00000002
#define PS_REALADDING_CHATWND	0x00000004		//gmpbigsun: the one that actually goes into the chat window

typedef CMap<DWORD, DWORD, void *, void *> CMapDWordToPtr;

#pragma endregion Definition


//---------------------------------------------------------------------------------------------
// Structures
//---------------------------------------------------------------------------------------------
#pragma region Structure

typedef struct tagWNDREGINFO
{
	DWORD		dwWndId;
	CRect		rect;
	BOOL		bOpen;
	DWORD		dwVersion;
	DWORD		dwWndSize;
	DWORD		dwSize;
	BYTE*		lpArchive;
} WNDREGINFO,* LPWNDREGINFO;


struct AppletFunc
{
	CWndBase*	(*m_pFunc)();
	DWORD		m_dwIdApplet;
	LPCTSTR		m_pAppletName;
	LPCTSTR		m_pAppletDesc;
	LPCTSTR		m_pszIconName;
	CHAR		m_cHotkey;
};


struct ToolTipItemTextColor
{
	DWORD dwName0;					// Name stage 0
	DWORD dwName1;					// Name stage 1
	DWORD dwName2;					// Name stage 2
	DWORD dwName3;					// Name stage 3
	DWORD dwName4;					// Name stage 4
	DWORD dwName5;					// Name stage 5
	DWORD dwGeneral;				// General
	DWORD dwGeneralOption;			// General option
	DWORD dwPiercing;				// Piercing
	DWORD dwPlusOption;				// Plus option
	DWORD dwResist;					// Attribute: none
	DWORD dwResistFire;				// Attribute: fire
	DWORD dwResistWater;			// Attribute: water
	DWORD dwResistEarth;			// Attribute: earth
	DWORD dwResistElectricity;		// Attribute: electricity
	DWORD dwResistWind;				// Attribute: wind
	DWORD dwResistSM;				// Attribute: commercial weapon
	DWORD dwResistSM1;				// Attribute: commercial armor
	DWORD dwTime;					// Time and effect
	DWORD dwEffective0;				// Item effect
	DWORD dwEffective1;				// Item effect 1
	DWORD dwEffective2;				// Item effect 2
	DWORD dwEffective3;				// Item effect 3
	DWORD dwRandomOption;			// Random option
	DWORD dwEnchantOption;			// Enchant option
	DWORD dwSetName;				// Set name
	DWORD dwSetItem0;				// Set list (not equipped)
	DWORD dwSetItem1;				// Set list (equipped)
	DWORD dwSetEffect;				// Set effect
	DWORD dwGold;					// Price
	DWORD dwCommand;				// Description
	DWORD dwNotUse;					// Unusable
	DWORD dwAddedOpt1;				//Weapon additional option 1
	DWORD dwAddedOpt2;				//Weapon additional option 2
	DWORD dwAddedOpt3;				//Weapon additional option 3
	DWORD dwAddedOpt4;				//Weapon additional option 4
	DWORD dwAddedOpt5;				//Weapon additional option 5
	DWORD dwAddedOpt6;				//Weapon additional option 6
	DWORD dwAddedOpt7;				//Weapon additional option 7
	DWORD dwAddedOpt8;				//Weapon additional option 8
	DWORD dwAddedOpt9;				//Weapon additional option 9
	DWORD dwAwakening;				// Item awakening
	DWORD dwBlessing;				// Goddess's blessing
	DWORD dwBlessingWarning;		// Goddess's blessing warning
	DWORD dwBarunaRunePiercing;		// Varuna rune piercing
};

#pragma endregion Structure


//---------------------------------------------------------------------------------------------
// Window manager
//---------------------------------------------------------------------------------------------
#pragma region WindowManager

class CWndMgr : public CWndBase
{ 

	friend CWndApplet;


public:


	// Enumerations
	enum 
	{
		FIRST_TC,
		SECOND_TC,
		THIRD_TC,
		MAX_TC
	};

	enum
	{ 
		BANNING_POINT							= 5,
		BANNING_2_POINT 						= 2 
	};
	
	enum
	{ 
		WARNING_MILLISECOND						= 700, 
		WARNING_2_MILLISECOND					= 1000, 
		SHORTCUT_WARNING_MILLISECOND			= 3000, 
		BANNING_MILLISECOND						= 180000
	};

	enum
	{ 
		TOOL_TIP_SWITCH_MAIN 					= 0, 
		TOOL_TIP_SWITCH_SUB1 					= 1, 
		TOOL_TIP_SWITCH_SUB2 					= 2
	};



public:



												CWndMgr( void );
	virtual										~CWndMgr( void );


	HRESULT 									InvalidateDeviceObjects( void );
	HRESULT 									DeleteDeviceObjects( void );
	HRESULT										RestoreDeviceObjects( void );

	// Window messages
	void										AlighWindow( CRect rcOld, CRect rcNew );
	virtual	BOOL								Initialize( CWndBase* pWndParent = NULL );
	virtual	void								OnInitialUpdate( void );
	virtual void								OnDraw( C2DRender* p2DRender );
	virtual	void								OnDestroyChildWnd( CWndBase* pWndChild );
	virtual	void								OnKeyDown( UINT nChar, UINT nRepCnt, UINT nFlags );
	virtual void								OnKeyUp( UINT nChar, UINT nRepCnt, UINT nFlags );
	virtual	void								OnSize( UINT nType, int cx, int cy );
	virtual BOOL    							OnDropIcon( LPSHORTCUT pShortcut, CPoint point = 0 );
	virtual	BOOL								OnEraseBkgnd( C2DRender* p2DRender );
	virtual	BOOL								OnChildNotify( UINT message,UINT nID,LRESULT* pLResult );
	virtual	BOOL								OnCommand( UINT nID,DWORD dwMessage );
	virtual	BOOL    							Process( void );


	BOOL										IsShortcutCommand( void ) const;
	void 										SetWarningCounter( int nWarningCounter );
	void 										SetWarning2Counter( int nWarning2Counter );
	int 										GetWarningCounter( void ) const;
	int 										GetWarning2Counter( void ) const;
	CTimer& 									GetWarningTimer( void );
	CTimer& 									GetWarning2Timer( void );
	CTimer& 									GetShortcutWarningTimer( void );
	CTimer& 									GetBanningTimer( void );


	// Quest
	void 										OpenQuestItemInfo( CWndBase* pWndParent = NULL, FLItemBase* pItemBase = NULL );
	void 										ChangeQuestItemInfo( FLItemBase* pItemBase = NULL );


	BOOL										IsConsignmentMarket_Register( void );									// Is registration being used during brokered trade?
	BOOL										DoModalConsignmentMarket_Register( DWORD dwItemId );					// Open the input window with that item


	void 										OpenTextBook( CWndBase* pWndParent = NULL, FLItemBase* pItemBase = NULL);
	void 										ChangeTextBook( FLItemBase* pItemBase = NULL );
	void 										OpenTextScroll( CWndBase* pWndParent = NULL, FLItemBase* pItemBase = NULL);
	void 										ChangeTextScroll( FLItemBase* pItemBase = NULL );
	void 										OpenTextLetter( CWndBase* pWndParent = NULL, FLItemBase* pItemBase = NULL);
	void 										ChangeTextLetter( FLItemBase* pItemBase = NULL );


	// Chat
	void 										ParsingChat( CString string );
	void 										WordChange( CString& rString );
	void 										PutDefinedString( DWORD dwText, ... );
	void 										PutDestParam( DWORD dwDst1, DWORD dwDst2, DWORD dwAdj1, DWORD dwAdj2, CEditString &str );	
	void 										PutString( LPCTSTR lpszString, CObj* pObj = NULL, DWORD dwColor = 0xffffffff, DWORD dwChatStyle = CHATSTY_GAME, DWORD dwPStyle = 0x00000001 );


	BOOL										OpenMenu( void );
	void										OpenField( void );
	BOOL										OpenTaskBar( void );
	CWndMap*									OpenMap( LPCTSTR lpszMapFileName );


	void										OpenTitle( BOOL bFirstTime = FALSE );
	BOOL										IsTitle( void )				{	return m_bTitle;		}

	// Gathering
	CCollectingWnd*								OpenCollecting( void );
	BOOL										CloseCollecting(void);


	void										UpdateContentsByBuff( WORD wType, WORD wID );


	void										ObjectExecutor( DWORD dwShortcut, DWORD dwId, DWORD dwType = 0 );
	void										ObjectExecutor( LPSHORTCUT lpShortcut );
	void										UseSkillShortCut( DWORD dwType, DWORD dwSkillIdx );


	// Messenger
	CWndMessage*								GetMessage( LPCTSTR lpszFrom );
	CWndMessage*								OpenMessage( LPCTSTR lpszFrom );
	CWndInstantMsg*								GetInstantMsg( LPCTSTR lpszFrom );
	CWndInstantMsg*								OpenInstantMsg( LPCTSTR lpszFrom );
	BOOL										UpdateMessage( LPCTSTR pszOld, LPCTSTR pszNew );


	// Message box
	BOOL										OpenCustomBox( LPCTSTR strMessage, CWndMessageBox* pWndMessageBox, CWndBase* pWndParent = NULL );
	BOOL										OpenMessageBox( LPCTSTR strMessage, UINT nType = MB_OK, CWndBase* pWndParent = NULL );
	BOOL    									OpenMessageBoxUpper( LPCTSTR lpszMessage, UINT nType = MB_OK, BOOL bPostLogoutMsg = FALSE );
	BOOL										OpenMessageBoxWithTitle( LPCTSTR lpszMessage, const CString& strTitle, UINT nType = MB_OK, CWndBase* pWndParent = NULL );
	void										CloseMessageBox( void );
	CWndMessageBox*								GetMessageBox( void )		{	return 	m_pWndMessageBox;	}


	// Tooltip
	void 										MakeToolTipText( FLItemBase* pItemBase, CEditString& strEdit, int flag = 0 );
	void 										PutToolTip_Troupe( DWORD dwSkill, CPoint point, CRect* pRect );
	void 										PutToolTip_Item( FLItemBase* pItemBase, CPoint point, CRect* pRect, int flag = 0 );
	void 										PutToolTip_Item( DWORD dwType, DWORD dwId, CPoint point, CRect* pRect, int flag = 0 );
	void 										PutToolTip_Skill( DWORD dwSkill, DWORD dwLevel, CPoint point, CRect* pRect, BOOL bActive = TRUE );
	void 										PutToolTipItemAndSubToolTip( FLItemBase* pItemBase, CPoint point, CRect* pRect, int nFlag = 0 );
	void 										PutToolTipParts( FLItemBase* pPartsItemBase, CPoint point, CRect* pRect, const int nFlag, const int nSubToolTipFlag );
	void										PutToolTip_Character( int SelectCharacter, CPoint point, CRect* pRect );
	DWORD										PutItemName( FLItemElem* pItemElem, CEditString* pEdit );
	void										PutItemAbilityPiercing( FLItemElem* pItemElem, CEditString* pEdit, DWORD dwColorBuf, int nFlag = 0 );
	void										PutItemResist( FLItemElem* pItemElem, CEditString* pEdit );
	void										PutItemSpeed( FLItemElem* pItemElem, CEditString* pEdit );
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	void										PutItemMinMax( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit, bool bCostume = FALSE );
#else
	void										PutItemMinMax( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
#endif
	void										PutRandomOpt( FLItemElem* pItemElem, CEditString* pEdit, int nType = 0 );					// Two-handed weapon synthesis
	void										PutAwakeningBlessing( FLItemElem* pItemElem, CEditString* pEdit );							// Awakening, Blessing
	void										PutBubbleTime( CEditString* pEdit );														// Bubble time (rest EXP)
	void 										PutPiercingOpt( FLItemElem* pItemElem, CEditString* pEdit, int nType = 0 );					// Two-handed weapon synthesis
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	void										PutGemOpt( FLItemElem* pItemElem, CEditString* pEdit );
#endif
	void 										PutEnchantOpt( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit, int flag );
	void 										PutSetItemOpt( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutBaseItemOpt( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutMedicine( FLItemElem* pItemElem, DWORD dwParam, LONG nParamVal, CEditString* pEdit );
	void 										PutBaseResist( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutItemGold( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit, int flag );
	void 										PutCoolTime( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutKeepTime( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutCommand( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutEndurance( FLItemElem* pItemElem, CEditString* pEdit, int flag );
	void 										PutSex( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutJob( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutLevel( CMover* pMover, FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutChangedLook( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutWeapon( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutAddedOpt( FLItemElem* pItemElem, CEditString* pEdit );									// 9th: Succession (Transcendence) related Client
	void 										PutPetInfo( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutPetFeedPocket( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutSealChar( FLItemElem* pItemElem, CEditString* pEdit );									// 11th: Character sealing trade feature
	void 										PutNeededVis( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutVisPetInfo( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutPetKind( FLItemElem* pItemElem, CEditString* pEdit );
	void 										PutBind( FLItemElem* pItemElem, CEditString* pEdit );										// Display binding status
	void										PutHitPoint( FLItemElem* pItemElem, CEditString* pEdit );									// 19th: Eldin's Jar
	void										PutBarunaPearcing( FLItemElem* pItemElem, CEditString* pEdit );								// Varuna piercing
	void										PutTHCombinedOption( FLItemElem* pItemElem, CEditString* pEdit );							// Two-handed weapon synthesis
	void										PutItemCharge( FLItemElem* pItemElem, CEditString* pEdit );
	void										PutEquipItemText( CEditString* pEdit );


	// Applet
	CWndBase*									CreateApplet( DWORD dwIdApplet );
	void										DestroyApplet( void );
	CWndBase*									GetApplet( DWORD dwIdApplet );
	DWORD										GetAppletId( TCHAR* lpszAppletName );
	void										AddAllApplet( void );
	void										AddAppletFunc( LPVOID pAppletFunc, DWORD dwIdApplet, LPCTSTR lpszKeyword, LPCTSTR pszIconName, LPCTSTR lpszAppletDesc = NULL, CHAR cHotkey = 0 );
	AppletFunc*									GetAppletFunc( DWORD dwIdApplet );


	// Window registration
	LPWNDREGINFO								GetRegInfo( DWORD dwWndId );
	BOOL										LoadRegInfo( LPCTSTR lpszFileName );
	BOOL										SaveRegInfo( LPCTSTR lpszFileName );
	BOOL 										PutRegInfo( DWORD dwWndId, CRect rect, BOOL bOpen );
	BOOL 										PutRegInfo( LPWNDREGINFO lpRegInfo );
	BOOL 										PutRegInfo( CWndNeuz* pWndNeuz, BOOL bOpen );


	// Exit
	void										PreDelete( CWndBase* pBase );					// Must be called when deleting without using the registered variable.
	void										CloseBoundWindow(void);							// Forcibly close every window that has items attached or could manipulate items.
	void										CloseFuncApp( void );
	void										ClearAllWnd( void );
	void										RestoreWnd( void );
	void 										Free( void );


	// Capture
	BOOL										ScreenCapture( void );
	BOOL										SaveJPG( LPCTSTR lpszName );	
	BOOL										SaveBitmap( LPCTSTR lpszName );

	// Custom child
	void 										RegisterCustomChild( CWndBase*& pWndChild );	//Initialization and registration
	void 										DeleteAllCustomChild( void );	


	// HUD
	BOOL 										EnableHUD( BOOL bEnable );						// HUD window ON/OFF


	DWORD										GetDSTStringId( int nDstParam );				// Improved piercing removal window and added Ultimate jewel removal window
	BOOL										IsDstRate( int nDstParam );


	void 										InitSetItemTextColor( void );
	void 										SetMessengerAutoState( void );
	void										SetPlayer( CMover* pMover );
	BOOL										CheckConfirm( FLItemBase* pItem );
	CWndBase*									GetWndVendorBase( void );
	BOOL 										IsMakingRevivalWnd( void );						// Is it OK to show the revival window? It would actually be better as a static function of CWndRevival, but...
	CWndCommonInputCount*						GetWndCommonInputCount( CWndBase* pParentWnd );


#ifdef __HYPERLINK_ITEM16
	DWORD										GetItemTitleTextColor( FLItemElem* pItemElem );
#endif 


protected:

	void										OpenMadrigalGift( void );
	void										OpenQuestQuickInfo( void );	
	
	bool										IsDontDestroy( DWORD dwWndId );
	void										RegisterAllCustomChild( void );							


	void										__HotKeyChange( DWORD dwId, char* pch );
	void										FormalizeChatString( CString & str );


public:


	// Window variables
	CWndWorld*     								m_pWndWorld;							// World
	CWndFaceShop*								m_pWndFaceShop;							// Appearance change
	CWndBeautyShop*								m_pWndBeautyShop;						// Appearance change
	CWndUseCouponConfirm*						m_pWndUseCouponConfirm;					// Coupon use
	CWndSummonAngel*							m_pWndSummonAngel;						// Angel summon
	CWndShop*									m_pWndShop;								// Shop
	CFLWndShop_Cart*							m_pWndShop_Cart;						// Shop (cart)
	CWndTrade*     								m_pWndTrade;							// Exchange
	CWndTradeGold* 								m_pWndTradeGold;						// Exchange (money)
	CWndConfirmTrade * 							m_pWndConfirmTrade;						// Exchange
	CWndTradeConfirm * 							m_pWndTradeConfirm;						// Exchange
	CWndBank*	   								m_pWndBank;								// Bank
	CWndGuildBank*								m_pWndGuildBank;						// Guild bank
	CWndPost*									m_pWndPost;								// Mail
	CCollectingWnd*								m_pWndCollecting;						// Gathering
	CWndAwakening*								m_pWndAwakening;						// Awakening
	CWndDropItem*  								m_pWndDropItem;							// Item drop
	CWndDropConfirm*  							m_pWndDropConfirm;						// Item drop
	CWndSmeltJewel*								m_pWndSmeltJewel;						// Jewel refining
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
	CWndNewSmeltJewel*							m_pWndNewSmeltJewel;						// Jewel refining (icon)
#endif
	CWndMixJewel*								m_pWndSmeltMixJewel;					// Jewel refining
#ifdef COSTUME_UPGRADE_MIX
	CWndItemMix*								m_pWndSmeltItemMix;						// Item synthesis
#endif
	CWndLordTender*								m_pWndLordTender;						// Lord
	CWndLordVote*								m_pWndLordVote;							// Lord
	CWndLordState*								m_pWndLordState;						// Lord
	CWndLordEvent*								m_pWndLordEvent;						// Lord
	CWndLordSkillConfirm*						m_pWndLordSkillConfirm;					// Lord
	CWndLordInfo*								m_pWndLordInfo;							// Lord
	CWndLordRPInfo*								m_pWndLordRPInfo;						// Lord
	CWndSecretRoomInfoMsgBox*					m_pWndSecretRoomMsg;					// Secret Room
	CWndSecretRoomSelection*					m_pWndSecretRoomSelection;				// Secret Room
	CWndSecretRoomOffer*						m_pWndSecretRoomOffer;					// Secret Room
	CWndSecretRoomOfferState*					m_pWndSecretRoomOfferState;				// Secret Room
	CWndSecretRoomChangeTaxRate*				m_pWndSecretRoomChangeTaxRate;			// Secret Room
	CWndSecretRoomCheckTaxRate*					m_pWndSecretRoomCheckTaxRate;			// Secret Room
	CWndSecretRoomBoard*						m_pWndSecretRoomBoard;					// Secret Room
	CWndSecretRoomQuick*						m_pWndSecretRoomQuick;					// Secret Room
	CWndSmeltSafety*							m_pWndSmeltSafety;
	CWndSmeltSafetyConfirm*						m_pWndSmeltSafetyConfirm;
	CWndQuickList* 								m_pWndQuickList;
	CWndExtraction*								m_pWndExtraction;
	CWndChangeWeapon*							m_pWndChangeWeapon;
	CWndPetRes*    								m_pPetRes;
	CWndPetStatus*								m_pWndPetStatus;
	CWndPetMiracle*								m_pWndPetMiracle;
	CWndChangePetName*							m_pWndChangePetName;	
	CWndFoodConfirm*							m_pWndFoodConfirm;
	CWndPetFoodMill*							m_pWndPetFoodMill;
	CWndPetLifeConfirm*							m_pWndPetLifeConfirm;
	CWndHeroSkillUp*							m_pWndHeroSkillUp;		
	CWndRemovePiercing*							m_pWndRemovePiercing;	
	CWndRemoveJewel*							m_pWndRemoveJewel;		
	CWndPetTransEggs*							m_pWndPetTransEggs;		
	CWndHeavenTower*							m_pWndHeavenTower;	
	CWndChatLog*								m_pWndChatLog;					
	CFLWndChatNotice*							m_pWndChatNotice;
	CWndRemoveAttribute*						m_pWndRemoveAttribute;	
	CWndQueryEquip*								m_pWndQueryEquip;
	CWndSelectVillage*							m_pWndSelectVillage;
	CWndQuestItemWarning*						m_pWndQuestItemWarning;
	CWndChangeName*								m_pWndChangeName;
	CWndUpgradeBase*  							m_pWndUpgradeBase;
	CWndPiercing*	  							m_pWndPiercing;
	CWndSealChar*								m_pWndSealChar;
	CWndSealCharSelect*							m_pWndSealCharSelect;
	CWndSealCharSend*							m_pWndSealCharSend;
	CWndSealCharSet*							m_pWndSealCharSet;
	CWndInvenRemoveItem*						m_pWndInvenRemoveItem;
	CWndCommercialElem*							m_pWndCommerialElem;
	CWndRemoveElem* 							m_pRemoveElem;
	CWndRepairItem* 							m_pWndRepairItem;
	CWndConfirmBank*							m_pWndConfirmBank;
	CWndBankPassword*							m_pWndBankPassword;
	CWndPenaltyPK* 								m_pWndPenaltyPK;
	CWndRankGuild* 								m_pWndRankGuild;
	CWndRankInfo*								m_pWndRankInfo;
	CWndRankWar*								m_pWndRankWar;
	CWndLvReqDown*								m_pWndLvReqDown;
	CFLWndCancellation*							m_pWndCancellation;
	CWndFunnyCoinConfirm*						m_pFunnyCoinConfirm;
	CWndGuildNickName*							m_pWndGuildNickName;
	CWndGuildBankLog*							m_pWndGuildBankLog;		
	CWndGuildConfirm*							m_pWndGuildConfirm;
	CWndGuildWarPeaceConfirm*					m_pWndGuildWarPeaceConfirm;
	CWndGuildWarRequest*						m_pWndGuildWarRequest;
	CWndGuildCombatState*						m_pWndGuildWarState;	
	CWndGuildCombatRank_Person*					m_pWndGuildCombatRanking;				// Guild war
	CWndGuildCombat1to1Offer*					m_pWndGuildCombatOffer;					// Guild war
	CWndGuildCombatSelection*					m_pWndGuildCombatSelection;				// Guild war
	CWndGuildCombatJoinSelection*				m_pWndGuildCombatJoinSelection;			// Guild war
	CWndGuildCombatBoard*						m_pWndGuildCombatBoard;					// Guild war
	CGuildCombatInfoMessageBox2*				m_pWndGuildCombatInfoMessageBox2;		// Guild war
	CGuildCombatInfoMessageBox*					m_pWndGuildCombatInfoMessageBox;		// Guild war
	CWndGuildCombatResult*						n_pWndGuildCombatResult;				// Guild war
	CWndGuildCombat1to1Selection*				m_pWndGuildCombat1to1Selection;			// Guild war
	CWndGuildCombat1to1Offer*					m_pWndGuildCombat1to1Offer;				// Guild war
	CWndBlessingCancel*							m_pWndBlessingCancel;
	CWndPetAwakCancel*							m_pWndPetAwakCancel;	
	CWndSelectCh*								m_pWndSelectCh;
	CWndDiceGame*								m_pWndDiceGame;
	CWndPuzzleGame*								m_pWndPuzzleGame;
	CWndFindWordGame*							m_pWndFindWordGame;
	CWndKawiBawiBoGame*							m_pWndKawiBawiBoGame;
	CWndKawiBawiBoGameConfirm*					m_pWndKawiBawiBoGameConfirm;
	CWndRainbowRaceOffer*						m_pWndRainbowRaceOffer;					// Rainbow Race
	CWndRainbowRaceInfo*						m_pWndRainbowRaceInfo;					// Rainbow Race
	CWndRainbowRaceRule*						m_pWndRainbowRaceRule;					// Rainbow Race
	CWndRainbowRaceRanking*						m_pWndRainbowRaceRanking;				// Rainbow Race
	CWndRainbowRacePrize*						m_pWndRainbowRacePrize;					// Rainbow Race
	CWndRainbowRaceMiniGameButton*				m_pWndRainbowRaceMiniGameButton;		// Rainbow Race
	CWndRainbowRaceMiniGame*					m_pWndRainbowRaceMiniGame;				// Rainbow Race
	CWndRainbowRaceMiniGameEnd*					m_pWndRainbowRaceMiniGameEnd;			// Rainbow Race
	CWndRRMiniGameKawiBawiBo*					m_pWndRRMiniGameKawiBawiBo;				// Rainbow Race (rock, paper, scissors)
	CWndRRMiniGameDice*							m_pWndRRMiniGameDice;					// Rainbow Race (dice)
	CWndRRMiniGameArithmetic*					m_pWndRRMiniGameArithmetic;				// Rainbow Race (arithmetic)
	CWndRRMiniGameStopWatch*					m_pWndRRMiniGameStopWatch;				// Rainbow Race (stopwatch)
	CWndRRMiniGameTyping*						m_pWndRRMiniGameTyping;					// Rainbow Race (typing)
	CWndRRMiniGameCard*							m_pWndRRMiniGameCard;					// Rainbow Race (cards)
	CWndRRMiniGameLadder*						m_pWndRRMiniGameLadder;					// Rainbow Race ranking
	CWndCoupleMessage*							m_pWndCoupleMessage;					// Couple system
	CWndChangeAttribute*						m_pWndChangeAttribute;					// Refine expansion (attribute, general)
	CWndReSkillWarning*							m_pWndReSkillWarning;	
	CWndFontEdit*								m_pWndFontEdit;
	CWndPartyChangeName*						m_pWndPartyChangeName;
	CWndPartyConfirm*							m_pWndPartyConfirm;
	CWndPartyLeaveConfirm*						m_pWndPartyLeaveConfirm;
	CWndMessageNote*							m_pWndMessageNote;
	CWndMessengerNote*							m_pWndMessengerNote;
	CWndFriendConFirm*							m_pWndFriendConfirm;
	CWndDuelConfirm*							m_pWndDuelConfirm;
	CWndDuelResult*								m_pWndDuelResult;
	CWndAddFriend*								m_pWndAddFriend;
	CWndStateConfirm*							m_pWndStateConfirm;
	CWndCloseExistingConnection*				m_pWndCloseExistingConnection;
	CWndRandomScrollConfirm*					m_pWndRandomScrollConfirm;
	CWndHelpInstant*							m_pWndHelpInstant;
	CWndRoomList*								m_pWndRoomList;							// Housing system
	CWndQuitRoom*								m_pWndQuitRoom;
	CWndEquipBindConfirm*						m_pWndEquipBindConfirm;
	CWndRestateConfirm*							m_pWndRestateConfirm;
	CWndQuizEventConfirm*						m_pWndQuizEventConfirm;					// Quiz event
	CWndQuizEventQuestionOX*					m_pWndQuizEventQuestionOX;				// Quiz event
	CWndQuizEventQuestion4C*					m_pWndQuizEventQuestion4C;				// Quiz event
	CWndQuizEventButton*						m_pWndQuizEventButton;					// Quiz event
	CWndQuestDetail*							m_pWndQuestDetail;						// Quest (detailed)
	CWndQuestQuickInfo*							m_pWndQuestQuickInfo;					// Quest (simple)
	CWndCampusInvitationConfirm*				m_pWndCampusInvitationConfirm;
	CWndCampusSeveranceConfirm*					m_pWndCampusSeveranceConfirm;
	CWndBuffPetStatus*							m_pWndBuffPetStatus;
	CWndConfirmVis*								m_pWndConfirmVis;
	CWndGHMainMenu*								m_pWndGHMain;
	CWndGHUpkeep*								m_pWndUpkeep;
	CWndSelectAwakeCase*						m_pWndSelectAwakeCase;
	CWndChattingBlockingList*					m_pWndChattingBlockingList;
	CWndColosseumJoin*							m_pWndColosseumJoin;					// Colosseum
	CWndColosseumModelessBox*					m_pWndColosseumModeless;				// Colosseum
	CWndColosseumModalBox*						m_pWndColosseumModal;					// Colosseum
	CWndColosseumCleared*						m_pWndColosseumCleared;					// Colosseum
	CWndColosseumReadyToStart*					m_pWndColosseumReadyToStart;			// Colosseum
	CWndColosseumRetry*							m_pWndColosseumRetry;					// Colosseum
	CWndColosseumRanking*						m_pWndColosseumRanking;					// Colosseum
	CWndEArenaTeam*								m_pWndEArenaTeam;						// Event Arena (user)
	CWndEArenaUserMessage_Summons*				m_pWndEArenaMessageBox;					// Event Arena (summon message box)
	CWndEArenaWinner*							m_pWndEArenaWinner;						// Event Arena (winner/loser display)
	CWndScoreTitle*								m_pWndScoreTitle;						// Event Arena (scoreboard)
	CWndEArenaReferee*							m_pWndEArenaReferee;					// Event Arena (admin main)
	CWndEArenaTeamMng*							m_pWndEArenaMng;						// Event Arena (admin team info)
	CFLWndTreasurechest_Open*					m_pWndTreasurechest;					// Treasure chest
	CFLWndTreasurechest_Result*					m_pWndTreasurechest_Result;				// Treasure chest
	CFLWndCharServerMovement_Warning*			m_pWndCharServerMovement_Warning;		// Treasure chest
	CFLWndCharServerMovement_Select*			m_pWndCharServerMovement_Select;		// Treasure chest
	CWndTargetInfo_HUD*							m_pWndTargetHUD;						// Target info
	CFLWndCostume_NPC*							m_pCostume_NPC;							// Costume
	CWndDonation*								m_pWndDonation;							// Donation
	CWndDonationRanking*						m_pWndDonationRanking;					// Donation ranking
	CFLWndTeleporterMng*						m_pWndTeleporterMng;
	CWndConsignmentMarket*						m_pWndProxyMarket;
	CWndComposeTwohandWeapon*					m_pWndComposeTwoWeapon;
	CWndCancel_ComposeWeapon*					m_pWndCancel_CTW;
	CWndChangeLook*								m_pWndChangeLook;						
	CWndQuestItemInfo*							m_pQuestItemInfo;
	CWndTextBook*								m_pWndTextBook;
	CWndTextScroll*								m_pWndTextScroll;
	CWndTextLetter*								m_pWndTextLetter;
	CWndRevival*								m_pWndRevival;
	CWndResurrectionConfirm*					m_pWndResurrectionConfirm;
	CWndReWanted*								m_pReWanted;
	CWndWanted*									m_pWanted;
	CWndLogOutWaitting* 						m_pLogOutWaitting;
	CWndCommItemDlg*							m_pWndCommItemDlg;
	CWndChangeClass1*							m_pWndChangeClass1;
	CWndChangeClass2*							m_pWndChangeClass2;
	CWndCoupon100722*							m_pWndCoupon1000722;
	CWndReawakening*							m_pWndReawakening;						// Awakening reroll
	CWndPartyUpgradeScroll*						m_pWndPartyUpgradeScroll;				// Party growth scroll
	CWndCommonInputCount*						m_pWndCommonInputCount;

	CWndTaskMenu*								m_pWndMenu;								// Menu
	CWndDialog*									m_pWndDialog;							// Dialog
	CWndCommonItemExchange*						m_pWndCommonItemExchange;				// General-purpose item exchange
	CWndTaskBar*								m_pWndTaskBar;							// Taskbar
	CWndCommand*   								m_pWndCommand;							// Command
	CWndMessageBox*								m_pWndMessageBox;						// Message box
	CWndMessageBoxUpper*						m_pWndMessageBoxUpper;					// Message box
	CWndBase*      								m_pWndActiveDesktop;
	CWndStatDice*								m_pWndStatDice;
#ifdef PAT_LOOTOPTION
	CWndPetLootOption*							m_pWndPetLootOption;				// Pet looting option box
#endif // PAT_LOOTOPTION
	
#ifdef CARD_UPGRADE_SYSTEM
	CWndCardUpgrade*							m_pWndCardUpgrade;					// Card upgrade
#endif	// CARD_UPGRADE_SYSTEM

#ifdef __GUILD_HOUSE_MIDDLE
	CWndGuildHouseBid*							m_pWndGHBid;
	CWndGuildHouseNotice*						m_pWndGHNotice;
#endif 

#ifdef __ENCHANT_BARUNA16
	CWndBarunaNPC*								m_pWndBarunaNPC;
#endif 


public:


	BOOL										m_bTitle;
	BOOL										m_bAutoRun;
	BOOL										m_bConnect;
	BOOL										m_clearFlag;
	BOOL										m_bAllAction;
	BOOL										m_bWaitRequestMail;						// Is it waiting for a mail request?

	bool										m_bIsOpenLordSkill;						// Is the lord skill window open?

	DWORD										m_dwSavePlayerTime;
	DWORD										m_dwSkillTime[MAX_SKILL];


	TCHAR										m_szTimerChat[128];
	ToolTipItemTextColor						dwItemColor[MAX_TC];

	CTexturePack 								m_texture;
	CTexturePack 								m_texCommand;
	CTexturePack 								m_texIcon;
	CTexturePack 								m_texWnd;

	CMapStringToPtr 							m_mapMap;
	CMapStringToPtr 							m_mapMessage;
	CMapStringToPtr 							m_mapInstantMsg;

	CMapDWordToPtr								m_mapAppletFunc;
	CMapDWordToPtr  							m_mapWndRegInfo;
	CMapDWordToPtr								m_mapWndApplet;

	std::list<int>									m_tempWndId;							// 8th: use 'T' key, hide opponent level, toggle all windows on screen On/Off

	CUIntArray   								m_aChatColor ;
	CUIntArray   								m_aChatStyle ;
	CStringArray 								m_aChatString;

	CEditString									m_ChatString;

	CRTMessenger								m_RTMessenger;

	CTimer										m_timerChat;
	CTimer										m_timerMessenger;

	CPtrArray									m_awndShortCut;


	typedef std::vector< CWndBase** >				vecWndContainer;
	typedef vecWndContainer::iterator			vecWndIter;
	vecWndContainer								m_vecChildWnds;

	int											m_nMaketOpen;

private:


	CString										m_strChatBackup;

	BOOL										m_bShortcutCommand;

	int 										m_nWarningCounter;
	int 										m_nWarning2Counter;

	CTimer										m_timerDobe;
	CTimer 										m_timerBanning;
	CTimer 										m_timerWarning;
	CTimer 										m_timerWarning2;
	CTimer 										m_timerShortcutWarning;

};

#pragma endregion WindowManager


//---------------------------------------------------------------------------------------------
int												_GetHeadQuest( const int nQuest );		
int												_CalcQuestEmotionOffset( const int nHeadQuest, const int nOffset );	

extern CParty									g_Party;
extern CWndMgr									g_WndMng; 
extern CPtrArray								m_wndOrder;
extern CGuildMng								g_GuildMng;
extern CGuildWarMng								g_GuildWarMng;
extern _ERROR_STATE								g_Error_State;
extern CGuildCombat								g_GuildCombatMng;

extern DWORD									FULLSCREEN_WIDTH;
extern DWORD									FULLSCREEN_HEIGHT;

extern void										RenderEnchant( C2DRender* p2DRender, CPoint pt );
extern void										RenderRadar( C2DRender* p2DRender, CPoint pt, DWORD dwValue, DWORD dwDivisor );
//---------------------------------------------------------------------------------------------


#endif 