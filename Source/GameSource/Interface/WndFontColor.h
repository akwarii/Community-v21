
#pragma once

#include "WndFontColorInfo.h"

//---------------------------------------------------------------------------------------------
// Please give struct names the same name as the class that uses the font color :)
//---------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------
// Window base
//---------------------------------------------------------------------------------------------
typedef struct stWndBase
{
	CWndFontColorInfo	m_stDefault;					// Default font color

	stWndBase()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_WNDBASE, *PFONTCOLOR_WNDBASE;


//---------------------------------------------------------------------------------------------
// Window tree control
//---------------------------------------------------------------------------------------------
typedef struct stWndTreeCtrl
{

	CWndFontColorInfo	m_stDefault;					// Default font color
	CWndFontColorInfo	m_stSelect;						// Selected tree item font color

	stWndTreeCtrl()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 64, 64, 64 );
			m_stSelect.SetFontColorInfo( 0, 0 ,255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 255, 255, 255 );
			m_stSelect.SetFontColorInfo( 150, 221, 59 );
		}
	}

}FONTCOLOR_WNDTREECTRL, *PFONTCOLOR_WNDTREECTRL;


//---------------------------------------------------------------------------------------------
// Window tab control
//---------------------------------------------------------------------------------------------
typedef struct stWndTabCtrl
{

	CWndFontColorInfo	m_stDefault;					// Default font color
	CWndFontColorInfo	m_stSelectTab;					// Selected tab font color

	stWndTabCtrl()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 255, 255, 255 );
			m_stSelectTab.SetFontColorInfo( 0, 0 ,0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 150, 137, 112 );
			m_stSelectTab.SetFontColorInfo( 255, 255 ,255 );
		}
	}

}FONTCOLOR_WNDTABCTRL, *PFONTCOLOR_WNDTABCTRL;


//---------------------------------------------------------------------------------------------
// Window button control
//---------------------------------------------------------------------------------------------
typedef struct stWndButton
{

	CWndFontColorInfo	m_stMainMenuDesc;					// Main menu description font color
	CWndFontColorInfo	m_stMainMenuShortcut;				// Main menu shortcut font color

	CWndFontColorInfo	m_stPush;							// Font color when button is pressed
	CWndFontColorInfo	m_stHighLight;						// Font color when button is highlighted
	CWndFontColorInfo	m_stDisable;						// Font color when button is disabled
	CWndFontColorInfo	m_stShadow;							// Button text shadow font color

	stWndButton()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stMainMenuDesc.SetFontColorInfo( 0, 0, 0 );
			m_stMainMenuShortcut.SetFontColorInfo( 0, 0 ,0 );

			m_stPush.SetFontColorInfo( 255, 255, 100 );
			m_stHighLight.SetFontColorInfo( 64, 64, 255 );
			m_stDisable.SetFontColorInfo( 140, 140, 140 );
			m_stShadow.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stMainMenuDesc.SetFontColorInfo( 255, 255, 255 );
			m_stMainMenuShortcut.SetFontColorInfo( 255, 255 ,255 );

			m_stPush.SetFontColorInfo( 0, 0, 0 );
			m_stHighLight.SetFontColorInfo( 116, 107, 85 );
			m_stDisable.SetFontColorInfo( 23, 23, 23 );
			m_stShadow.SetFontColorInfo( 255, 244, 204 );
		}
	}

}FONTCOLOR_WNDBUTTON, *PFONTCOLOR_WNDBUTTON;


//---------------------------------------------------------------------------------------------
// Window text
//---------------------------------------------------------------------------------------------
typedef struct stWndText
{

	CWndFontColorInfo	m_stDefault;					// Default font color

	stWndText()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_WNDTEXT, *PFONTCOLOR_WNDTEXT;


//---------------------------------------------------------------------------------------------
// Window list box
//---------------------------------------------------------------------------------------------
typedef struct stWndListBox
{

	CWndFontColorInfo	m_stSelectColor;			// Selected font color
	CWndFontColorInfo	m_stMouseOverColor;			// Mouse-over font color
	CWndFontColorInfo	m_stInvalidColor;			// Invalid font color

	stWndListBox()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelectColor.SetFontColorInfo( 64, 64, 255 );
			m_stMouseOverColor.SetFontColorInfo( 255, 128, 0 );
			m_stInvalidColor.SetFontColorInfo( 170, 170, 170 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelectColor.SetFontColorInfo( 64, 64, 255 );
			m_stMouseOverColor.SetFontColorInfo( 255, 128, 0 );
			m_stInvalidColor.SetFontColorInfo( 170, 170, 170 );
		}
	}

}FONTCOLOR_WNDLISTBOX, *PFONTCOLOR_WNDLISTBOX;


//---------------------------------------------------------------------------------------------
// Window dialog
//---------------------------------------------------------------------------------------------
typedef struct stWndDialog
{
	CWndFontColorInfo	m_stGroupBoxTitle;				// Group box title font color

	CWndFontColorInfo	m_stKeyButtonDetault;			// Key button default font color
	CWndFontColorInfo	m_stKeyButtonSelect;			// Key button selected font color
	CWndFontColorInfo	m_stKeyButtonRollOver;			// Key button mouse roll-over font color

	stWndDialog()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stGroupBoxTitle.SetFontColorInfo( 128, 0, 64 );
			
			m_stKeyButtonDetault.SetFontColorInfo( 80, 80, 80 );
			m_stKeyButtonSelect.SetFontColorInfo( 128, 0, 255 );
			m_stKeyButtonRollOver.SetFontColorInfo( 16, 16, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stGroupBoxTitle.SetFontColorInfo( 246, 204, 77 );

			m_stKeyButtonDetault.SetFontColorInfo( 255, 255, 255 );
			m_stKeyButtonSelect.SetFontColorInfo( 29, 252, 255 );
			m_stKeyButtonRollOver.SetFontColorInfo( 246, 204, 77 );
		}
	}

}FONTCOLOR_WNDDIALOG, *PFONTCOLOR_WNDDIALOG;


//---------------------------------------------------------------------------------------------
// Edit string
//---------------------------------------------------------------------------------------------
typedef struct stEditSring
{

	CWndFontColorInfo	m_stDefault;					// Default font color

	stEditSring()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDefault.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_EDITSTRING, *PFONTCOLOR_EDITSTRING;


//---------------------------------------------------------------------------------------------
// Server selection
//---------------------------------------------------------------------------------------------
typedef struct stWndSelectServer
{

	CWndFontColorInfo	m_stServerListSelect;			// Server list selection
	CWndFontColorInfo	m_stServerListMouseOver;		// Server list mouse over
 	CWndFontColorInfo	m_stServerListInvalid;			// Server list unselectable
	CWndFontColorInfo	m_stMultiListSelect;			// Channel list selection
	CWndFontColorInfo	m_stMultiListMouseOver;			// Channel list mouse over
	CWndFontColorInfo	m_stMultiListInvalid;			// Channel list unselectable

	stWndSelectServer()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stServerListSelect.SetFontColorInfo( 0, 0, 255 );
			m_stServerListMouseOver.SetFontColorInfo( 255, 128, 0 );
			m_stServerListInvalid.SetFontColorInfo( 170, 170, 170 );
			m_stMultiListSelect.SetFontColorInfo( 0, 0, 255 );	
			m_stMultiListMouseOver.SetFontColorInfo( 255, 128, 0 );	
			m_stMultiListInvalid.SetFontColorInfo( 170, 170, 170 );

		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stServerListSelect.SetFontColorInfo( 39, 196, 203 );
			m_stServerListMouseOver.SetFontColorInfo( 253, 95, 255 );
			m_stServerListInvalid.SetFontColorInfo( 170, 170, 170 );
			m_stMultiListSelect.SetFontColorInfo( 39, 196, 203 );	
			m_stMultiListMouseOver.SetFontColorInfo( 253, 95, 255 );	
			m_stMultiListInvalid.SetFontColorInfo( 170, 170, 170 );
		}
	}

}FONTCOLOR_WNDSELECTSERVER, *PFONTCOLOR_WNDSELECTSERVER;


//---------------------------------------------------------------------------------------------
// Quest
//---------------------------------------------------------------------------------------------
typedef struct stWndQuestDetail
{

	CWndFontColorInfo	m_stQuestCondition;				// Quest completion condition	
	CWndFontColorInfo	m_stQuestConditionSelect;		// Quest completion condition selected
	CWndFontColorInfo	m_stQuestConditionComplete;		// Quest completion condition completed

	stWndQuestDetail()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stQuestCondition.SetFontColorInfo( 0, 0, 0 );
			m_stQuestConditionSelect.SetFontColorInfo( 0, 0, 255 );
			m_stQuestConditionComplete.SetFontColorInfo( 64, 64, 64 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stQuestCondition.SetFontColorInfo( 255, 255, 255 );
			m_stQuestConditionSelect.SetFontColorInfo( 39, 196, 203 );
			m_stQuestConditionComplete.SetFontColorInfo( 255, 255, 0 );
		}
	}

}FONTCOLOR_WNDQUESTDETAIL, *PFONTCOLOR_WNDQUESTDETAIL;


//---------------------------------------------------------------------------------------------
// Taskbar
//---------------------------------------------------------------------------------------------
typedef struct stWndTaskBar
{
	CWndFontColorInfo	m_stToolTip_ShortCutApplet;		// Window on the taskbar
	CWndFontColorInfo	m_stToolTip_ShortCutHotKey;		// Shortcut on the taskbar
	CWndFontColorInfo	m_stToolTip_ShortCutMotion;		// Action on the taskbar
	
	stWndTaskBar()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stToolTip_ShortCutApplet.SetFontColorInfo( 0, 0, 0 );
			m_stToolTip_ShortCutHotKey.SetFontColorInfo( 0, 0, 255 );
			m_stToolTip_ShortCutMotion.SetFontColorInfo( 0, 0, 0 );

		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stToolTip_ShortCutApplet.SetFontColorInfo( 255, 255, 255 );
			m_stToolTip_ShortCutHotKey.SetFontColorInfo( 255, 255, 0 );
			m_stToolTip_ShortCutMotion.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_WNDTASKBAR, *PFONTCOLOR_WNDTASKBAR;


//---------------------------------------------------------------------------------------------
// Tooltip
//---------------------------------------------------------------------------------------------
typedef struct stToolTip
{
	CWndFontColorInfo	m_stToolTip;					// General tooltip
	CWndFontColorInfo	m_stPutEquipItemText;			// Font color of the "[ Equipped item ]" tooltip

	stToolTip()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stToolTip.SetFontColorInfo( 0, 0, 0 );
			m_stPutEquipItemText.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stToolTip.SetFontColorInfo( 255, 255, 255 );
			m_stPutEquipItemText.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_WNDTOOLTIP, *PFONTCOLOR_WNDTOOLTIP;


//---------------------------------------------------------------------------------------------
// Window character info
//---------------------------------------------------------------------------------------------
typedef struct stWndCharInfo
{
	CWndFontColorInfo	m_stPropertyNameColor;					// Character info attribute name font color
	CWndFontColorInfo	m_stPropertyNumberColor;				// Character info attribute number font color
	CWndFontColorInfo	m_stIncreasePropertyNumberColor;		// Character info attribute number increase font color

	CWndFontColorInfo	m_stIncreaseAbilityNumberColor;			// Character stat number increase font color
	CWndFontColorInfo	m_stDecreaseAbilityNumberColor;			// Character stat number decrease font color

	stWndCharInfo()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stPropertyNameColor.SetFontColorInfo( 0, 0, 180 );
			m_stPropertyNumberColor.SetFontColorInfo( 0, 0, 0 );
			m_stIncreasePropertyNumberColor.SetFontColorInfo( 255, 0, 0 );
			m_stIncreaseAbilityNumberColor.SetFontColorInfo( 0, 0, 255 );
			m_stDecreaseAbilityNumberColor.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stPropertyNameColor.SetFontColorInfo( 246, 204, 77 );
			m_stPropertyNumberColor.SetFontColorInfo( 255, 255, 255 );
			m_stIncreasePropertyNumberColor.SetFontColorInfo( 121, 80, 255 );
			m_stIncreaseAbilityNumberColor.SetFontColorInfo( 74, 123, 197 );
			m_stDecreaseAbilityNumberColor.SetFontColorInfo( 255, 0, 0 );
		}
	}

}FONTCOLOR_WNDCHARINFO, *PFONTCOLOR_WNDCHARINFO;



//---------------------------------------------------------------------------------------------
// Pet status window
//---------------------------------------------------------------------------------------------
typedef struct stWndPetStatus
{
	CWndFontColorInfo	m_stPropertyNameColor;				// Pet info attribute name font color
	CWndFontColorInfo	m_stPropertyNameShadowColor;		// Pet info attribute name shadow font color
	CWndFontColorInfo	m_stPropertyValueColor;				// Pet info attribute number font color
	CWndFontColorInfo	m_stGaugeValueColor;				// Pet info gauge number font color

	stWndPetStatus()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stPropertyNameColor.SetFontColorInfo( 74, 74, 173 );
			m_stPropertyNameShadowColor.SetFontColorInfo( 160, 160, 240 );
			m_stPropertyValueColor.SetFontColorInfo( 255, 28, 174 );
			m_stGaugeValueColor.SetFontColorInfo( 255, 255, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stPropertyNameColor.SetFontColorInfo( 246, 204, 77 );
			m_stPropertyNameShadowColor.SetFontColorInfo( 30, 30, 30 );
			m_stPropertyValueColor.SetFontColorInfo( 145, 203, 255 );
			m_stGaugeValueColor.SetFontColorInfo( 255, 255, 255 );
		}
	}

}FONTCOLOR_WNDPETSTATUS, *PFONTCOLOR_WNDPETSTATUS;


//---------------------------------------------------------------------------------------------
// Party info window
//---------------------------------------------------------------------------------------------
typedef struct stWndPartyInfo
{
	CWndFontColorInfo	m_stLeader;						// Party leader info font color

	stWndPartyInfo()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stLeader.SetFontColorInfo( 31, 183, 45 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stLeader.SetFontColorInfo( 255, 95, 95 );
		}
	}

}FONTCOLOR_WNDPARTYINFO, *PFONTCOLOR_WNDPARTYINFO;


//---------------------------------------------------------------------------------------------
// Party skill window
//---------------------------------------------------------------------------------------------
typedef struct stWndPartySkill
{
	CWndFontColorInfo	m_stlessPoint;						// Font color for a skill that was learned but lacks points
	CWndFontColorInfo	m_stNoLearnSkill;					// Font color for a skill that was not learned

	stWndPartySkill()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stlessPoint.SetFontColorInfo( 0, 0, 255 );
			m_stNoLearnSkill.SetFontColorInfo( 255, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stlessPoint.SetFontColorInfo( 0, 0, 255 );
			m_stNoLearnSkill.SetFontColorInfo( 255, 0, 0 );
		}
	}

}FONTCOLOR_WNDPARTYSKILL, *PFONTCOLOR_WNDPARTYSKILL;


//---------------------------------------------------------------------------------------------
// Messenger
//---------------------------------------------------------------------------------------------
typedef struct stWndMessengerEx
{
	CWndFontColorInfo	m_stName;					// Name font color
	CWndFontColorInfo	m_stNameShadow;				// Name shadow font color
	CWndFontColorInfo	m_stState;					// State font color
	CWndFontColorInfo	m_stCampusPoint;			// Campus point font color
	CWndFontColorInfo	m_stServer;					// Server font color
	CWndFontColorInfo	m_stChannel;				// Channel font color

	stWndMessengerEx()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stName.SetFontColorInfo( 96, 96, 96 );
			m_stNameShadow.SetFontColorInfo( 96, 96, 96 );
			m_stState.SetFontColorInfo( 96, 96, 96 );
			m_stCampusPoint.SetFontColorInfo( 96, 96, 96 );
			m_stServer.SetFontColorInfo( 96, 96, 96 );
			m_stChannel.SetFontColorInfo( 96, 96, 96 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stName.SetFontColorInfo( 255, 255, 255 );
			m_stNameShadow.SetFontColorInfo( 96, 96, 96 );
			m_stState.SetFontColorInfo( 54, 224, 82 );
			m_stCampusPoint.SetFontColorInfo( 246, 204, 77 );
			m_stServer.SetFontColorInfo( 246, 204, 77 );
			m_stChannel.SetFontColorInfo( 246, 204, 77 );
		}
	}

}FONTCOLOR_WNDMESSENGEREX, *PFONTCOLOR_WNDMESSENGEREX;


//---------------------------------------------------------------------------------------------
// Friend window ( In Messenger )
//---------------------------------------------------------------------------------------------
typedef struct stWndFriendCtrlEx
{
	CWndFontColorInfo	m_stVisitAllow;					// Miniroom entry permission
	CWndFontColorInfo	m_stSelect;						// Selected font color
	CWndFontColorInfo	m_stBlock;						// Blocked font color

	stWndFriendCtrlEx()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stVisitAllow.SetFontColorInfo( 0, 255, 0 );
			m_stSelect.SetFontColorInfo( 96, 96, 255 );
			m_stBlock.SetFontColorInfo( 255, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stVisitAllow.SetFontColorInfo( 0, 255, 0 );
			m_stSelect.SetFontColorInfo( 39, 196, 203 );
			m_stBlock.SetFontColorInfo( 255, 0, 0 );
		}
	}

}FONTCOLOR_WNDFRIENDCTRLEX, *PFONTCOLOR_WNDFRIENDCTRLEX;



//---------------------------------------------------------------------------------------------
// Guild window ( In Messenger )
//---------------------------------------------------------------------------------------------
typedef struct stWndGuildCtrlEx
{
	CWndFontColorInfo	m_stSelect;						// Selected font color

	stWndGuildCtrlEx()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 96, 96, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 39, 196, 203 );
		}
	}

}FONTCOLOR_WNDGUILDCTRLEX, *PFONTCOLOR_WNDGUILDCTRLEX;


//---------------------------------------------------------------------------------------------
// Master-disciple window ( In Messenger )
//---------------------------------------------------------------------------------------------
typedef struct stWndCampus
{
	CWndFontColorInfo	m_stSelect;						// Selected font color

	stWndCampus()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 96, 96, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 39, 196, 203 );
		}
	}

}FONTCOLOR_WNDCAMPUS, *PFONTCOLOR_WNDCAMPUS;


//---------------------------------------------------------------------------------------------
// Window housing
//---------------------------------------------------------------------------------------------
typedef struct stWndHousing
{
	CWndFontColorInfo	m_stSelect;						// Selected font color

	stWndHousing()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 39, 196, 203 );
		}
	}

}FONTCOLOR_WNDHOUSING, *PFONTCOLOR_WNDHOUSING;


//---------------------------------------------------------------------------------------------
// Window guild housing
//---------------------------------------------------------------------------------------------
typedef struct stWndGuildHousing
{
	CWndFontColorInfo	m_stDeploy;						// Entry permission font color

	stWndGuildHousing()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDeploy.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stDeploy.SetFontColorInfo( 237, 20, 91 );
		}
	}

}FONTCOLOR_WNDGUILDHOUSING, *PFONTCOLOR_WNDGUILDHOUSING;


//---------------------------------------------------------------------------------------------
// Window guild contribution
//---------------------------------------------------------------------------------------------
typedef struct stWndGuildMetricCtrl
{
	CWndFontColorInfo	m_stItemCount;				// Font color of each count
	CWndFontColorInfo	m_stItemCountShadow;		// Shadow font color of each count

	stWndGuildMetricCtrl()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 16, 16, 255 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDGUILDMETRICCTRL, *PFONTCOLOR_WNDGUILDMETRICCTRL;


//---------------------------------------------------------------------------------------------
// Window guild war individual ranking
//---------------------------------------------------------------------------------------------
typedef struct stWndGuildCombatRank_Class
{
	CWndFontColorInfo	m_st1stPlayer;			// 1st place user font color
	CWndFontColorInfo	m_stSelfPlayer;			// Player's own font color

	stWndGuildCombatRank_Class()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_st1stPlayer.SetFontColorInfo( 200, 0, 0 );
			m_stSelfPlayer.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_st1stPlayer.SetFontColorInfo( 200, 0, 0 );
			m_stSelfPlayer.SetFontColorInfo( 97, 97, 255 );
		}
	}

}FONTCOLOR_WNDGUILDCOMBATRANK_CLASS, *PFONTCOLOR_WNDGUILDCOMBATRANK_CLASS;


//---------------------------------------------------------------------------------------------
// Window shop
//---------------------------------------------------------------------------------------------
typedef struct stWndShop_Cart
{
	CWndFontColorInfo	m_stlessUserMoney;						// Font color of the expected purchase price when money is low
	CWndFontColorInfo	m_stEnoughUserMoney;					// Font color of the expected purchase price when money is sufficient

	CWndFontColorInfo	m_stShoppingBagItemCount;				// Font color of the count of each item in the shopping bag
	CWndFontColorInfo	m_stShoppingBagItemCountShadow;			// Shadow font color of the count of each item in the shopping bag

	CWndFontColorInfo	m_stTotalShoppingBagItemCount;			// Font color of the total item count in the shopping bag

	stWndShop_Cart()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stlessUserMoney.SetFontColorInfo( 255, 0, 0 );
			m_stEnoughUserMoney.SetFontColorInfo( 46, 112, 169 );

			m_stShoppingBagItemCount.SetFontColorInfo( 0, 204, 0 );
			m_stShoppingBagItemCountShadow.SetFontColorInfo( 0, 0, 0 );

			m_stTotalShoppingBagItemCount.SetFontColorInfo( 255, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stlessUserMoney.SetFontColorInfo( 242, 7, 29 );
			m_stEnoughUserMoney.SetFontColorInfo( 150, 221, 59 );

			m_stShoppingBagItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stShoppingBagItemCountShadow.SetFontColorInfo( 0, 0, 0 );

			m_stTotalShoppingBagItemCount.SetFontColorInfo( 246, 204, 77 );
		}
	}

}FONTCOLOR_WNDSHOP_CART, *PFONTCOLOR_WNDSHOP_CART;



//---------------------------------------------------------------------------------------------
// Window Eldin's Jar
//---------------------------------------------------------------------------------------------
typedef struct stWndElldinsJar
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndElldinsJar()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDELLDINSJAR, *PFONTCOLOR_WNDELLDINSJAR;


//---------------------------------------------------------------------------------------------
// Window inventory ( the equipment above the inventory... I didn't do the naming )
//---------------------------------------------------------------------------------------------
typedef struct stWndInventory
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndInventory()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDINVENTORY, *PFONTCOLOR_WNDINVENTORY;


//---------------------------------------------------------------------------------------------
// Window item control ( the items below the inventory... I didn't do the naming )
//---------------------------------------------------------------------------------------------
typedef struct stWndItemCtrl
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndItemCtrl()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDITEMCTRL, *PFONTCOLOR_WNDITEMCTRL;


//---------------------------------------------------------------------------------------------
// Window send letter
//---------------------------------------------------------------------------------------------
typedef struct stWndPostSend
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndPostSend()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDPOSTSEND, *PFONTCOLOR_WNDPOSTSEND;


//---------------------------------------------------------------------------------------------
// Window receive letter
//---------------------------------------------------------------------------------------------
typedef struct stWndPostReceive
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndPostReceive()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDPOSTRECEIVE, *PFONTCOLOR_WNDPOSTRECEIVE;


//---------------------------------------------------------------------------------------------
// Window read letter
//---------------------------------------------------------------------------------------------
typedef struct stWndPostRead
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color

	stWndPostRead()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 176, 176, 240 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemCount.SetFontColorInfo( 136, 255, 133 );
			m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDPOSTREAD, *PFONTCOLOR_WNDPOSTREAD;


//---------------------------------------------------------------------------------------------
// Window guild member tab
//---------------------------------------------------------------------------------------------
typedef struct stWndGuildTabMember
{
	CWndFontColorInfo	m_stSelect;								// Selected font color
	CWndFontColorInfo	m_stOffLine;							// Offline font color

	stWndGuildTabMember()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 0, 0, 255 );
			m_stOffLine.SetFontColorInfo( 144, 144, 144 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelect.SetFontColorInfo( 39, 196, 203 );
			m_stOffLine.SetFontColorInfo( 82, 82, 82 );
		}
	}

}FONTCOLOR_WNDGUILDTABMEMBER, *PFONTCOLOR_WNDGUILDTABMEMBER;



//---------------------------------------------------------------------------------------------
// Buff
//---------------------------------------------------------------------------------------------
typedef struct stWndBuffStatus
{
	CWndFontColorInfo	m_stBuffSkillTime;						// Skill buff duration font color
	CWndFontColorInfo	m_stBuffSkillTimeShadow;				// Skill buff duration shadow font color

	stWndBuffStatus()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBuffSkillTime.SetFontColorInfo( 255, 255, 255 );
			m_stBuffSkillTimeShadow.SetFontColorInfo( 0, 0, 0 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBuffSkillTime.SetFontColorInfo( 118, 255, 177 );
			m_stBuffSkillTimeShadow.SetFontColorInfo( 0, 0, 0 );
		}
	}

}FONTCOLOR_WNDBUFFSTATUS, *PFONTCOLOR_WNDBUFFSTATUS;


//---------------------------------------------------------------------------------------------
// Buff
//---------------------------------------------------------------------------------------------
typedef struct stWndMgr
{
	CWndFontColorInfo	m_stBuffSkillToolTipAbility;						// Font color of the stat option in the skill buff tooltip

	stWndMgr()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBuffSkillToolTipAbility.SetFontColorInfo( 0, 0, 255 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBuffSkillToolTipAbility.SetFontColorInfo( 97, 97, 255 );
		}
	}

}FONTCOLOR_WNDMGR, *PFONTCOLOR_WNDMGR;


//---------------------------------------------------------------------------------------------
// Madrigal's gift
//---------------------------------------------------------------------------------------------
typedef struct stWndMadrigalGift
{
	CWndFontColorInfo	m_stToolTip;							// Tooltip font color

	stWndMadrigalGift()
	{
		m_stToolTip.SetFontColorInfo( 75, 145, 220 );					
	}

}FONTCOLOR_WNDMADRIGALGIFT, *PFONTCOLOR_WNDMADRIGALGIFT;


//---------------------------------------------------------------------------------------------
// Flyff Piece system
//---------------------------------------------------------------------------------------------
typedef struct stWndFlyffPieceSystem
{
	CWndFontColorInfo	m_stGuildText;							// Guide text font color
	CWndFontColorInfo	m_stLoadingText;						// Loading text font color
	CWndFontColorInfo	m_stItemListEmptyText;					// Font color of the text saying the item list is empty


	stWndFlyffPieceSystem()
	{
		m_stGuildText.SetFontColorInfo( 255, 255, 255 );
		m_stLoadingText.SetFontColorInfo( 255, 255, 255 );
		m_stItemListEmptyText.SetFontColorInfo( 255, 255, 255 );
	}

}FONTCOLOR_WNDFLYFFPIECESYSTEM, *PFONTCOLOR_WNDFLYFFPIECESYSTEM;


//---------------------------------------------------------------------------------------------
// Window world
//---------------------------------------------------------------------------------------------
typedef struct stWndWorld
{
	CWndFontColorInfo	m_stExpBuffIconToolTipItemName;			// EXP buff icon tooltip item name color

	stWndWorld()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stExpBuffIconToolTipItemName.SetFontColorInfo( 0, 0, 255 );
		}
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stExpBuffIconToolTipItemName.SetFontColorInfo( 47, 190, 109 );
		}
	}

}FONTCOLOR_WNDWORLD, *PFONTCOLOR_WNDWORLD;


//---------------------------------------------------------------------------------------------
// Window item duration control
//---------------------------------------------------------------------------------------------
typedef struct stWndCommItemCtrl
{
	CWndFontColorInfo	m_stItemName;						// Item name color
	CWndFontColorInfo	m_stToolTipItemName;				// Tooltip item name color
	
	stWndCommItemCtrl()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemName.SetFontColorInfo( 0, 0, 255 );
			m_stToolTipItemName.SetFontColorInfo( 0, 0, 255 );
		}

		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stItemName.SetFontColorInfo( 47, 190, 109 );
			m_stToolTipItemName.SetFontColorInfo( 47, 190, 109 );
		}
	}

}FONTCOLOR_WNDCOMMITEMCTRL, *PFONTCOLOR_WNDCOMMITEMCTRL;


//---------------------------------------------------------------------------------------------
// Window instance message
//---------------------------------------------------------------------------------------------
typedef struct stWndInstantMsg
{
	CWndFontColorInfo	m_stMessage;						// Message color
	
	stWndInstantMsg()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stMessage.SetFontColorInfo( 0, 0, 255 );
		}

		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stMessage.SetFontColorInfo( 246, 204, 77 );
		}
	}

}FONTCOLOR_WNDINSTANTMSG, *PFONTCOLOR_WNDINSTANTMSG;


//---------------------------------------------------------------------------------------------
// General item exchange window
//---------------------------------------------------------------------------------------------
typedef struct stWndCommonItemExchange
{
	CWndFontColorInfo	m_stItemCount;							// Item count font color
	CWndFontColorInfo	m_stItemCountShadow;					// Item count shadow font color
	CWndFontColorInfo	m_stNotEnoughItemCount;					// Item count font color when insufficient

	stWndCommonItemExchange()
	{
		m_stItemCount.SetFontColorInfo( 136, 255, 133 );
		m_stItemCountShadow.SetFontColorInfo( 0, 0, 0 );
		m_stNotEnoughItemCount.SetFontColorInfo( 255, 0, 0 );
	}

}FONTCOLOR_WNDCOMMONITEMEXCHANGE, *PFONTCOLOR_WNDCOMMONITEMEXCHANGE;