

#pragma once

#include "FLColorInfo.h"


//---------------------------------------------------------------------------------------------
// Please make struct names the same as the class that uses the font color :)
//---------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------
// Window button control
//---------------------------------------------------------------------------------------------
typedef struct stFLWndButton
{

	CFLColorInfo	m_stHighLightFill;							// Highlight fill color
	CFLColorInfo	m_stHighLightRound;							// Highlight border color
	CFLColorInfo	m_stMenuTriangleFill;						// Menu triangle fill color
	CFLColorInfo	m_stTopDownMenuTriangleFill;				// Top-down menu triangle fill color

	CFLColorInfo	m_stMainMenuCheckIcon;						// Main menu check icon color

	stFLWndButton()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stHighLightFill.SetColorInfo( 200, 200, 200, 155 );
			m_stHighLightRound.SetColorInfo( 240, 240, 240, 200 );
			m_stMenuTriangleFill.SetColorInfo( 0, 160, 255 );
			m_stTopDownMenuTriangleFill.SetColorInfo( 240, 240, 240, 200 );

			m_stMainMenuCheckIcon.SetColorInfo( 0, 0, 0 );

		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stHighLightFill.SetColorInfo( 200, 200, 200, 155 );
			m_stHighLightRound.SetColorInfo( 240, 240, 240, 200 );
			m_stMenuTriangleFill.SetColorInfo( 246, 204, 77 );
			m_stTopDownMenuTriangleFill.SetColorInfo( 68, 140, 203 );

			m_stMainMenuCheckIcon.SetColorInfo( 246, 204, 77 );
		}
	}

}FLCOLOR_WNDBUTTON, *PFLCOLOR_WNDBUTTON;


//---------------------------------------------------------------------------------------------
// Window party info ( party info )
//---------------------------------------------------------------------------------------------
typedef struct stFLWndPartyInfo
{

	CFLColorInfo	m_stStatusBoxOutLine;					// Status box border color
	CFLColorInfo	m_stStatusBoxFill_Normal;				// Status box fill color_normal
	CFLColorInfo	m_stStatusBoxFill_Die;					// Status box fill color_dead
	CFLColorInfo	m_stStatusBoxFill_LowHP;				// Status box fill color_low HP
	CFLColorInfo	m_stStatusBoxFill_NotFoundFromAround;	// Status box fill color_not found nearby
	CFLColorInfo	m_stStatusBoxFill_Disconnect;			// Status box fill color_not on server

	CFLColorInfo	m_stSelectMember;						// Party circle selection color


	stFLWndPartyInfo()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stStatusBoxOutLine.SetColorInfo( 0, 0, 0 );

			m_stStatusBoxFill_Normal.SetColorInfo( 0, 0, 255 );
			m_stStatusBoxFill_Die.SetColorInfo( 255, 0, 0 );					
			m_stStatusBoxFill_LowHP.SetColorInfo( 255, 255, 0 );				
			m_stStatusBoxFill_NotFoundFromAround.SetColorInfo( 135, 135, 135 );	
			m_stStatusBoxFill_Disconnect.SetColorInfo( 0, 0, 0 );	

			m_stSelectMember.SetColorInfo( 255, 255, 0, 96 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stStatusBoxOutLine.SetColorInfo( 255, 255, 255 );

			m_stStatusBoxFill_Normal.SetColorInfo( 0, 138, 255 );				
			m_stStatusBoxFill_Die.SetColorInfo( 115, 0, 0 );					
			m_stStatusBoxFill_LowHP.SetColorInfo( 192, 104, 1 );				
			m_stStatusBoxFill_NotFoundFromAround.SetColorInfo( 135, 135, 135 );	
			m_stStatusBoxFill_Disconnect.SetColorInfo( 15, 39, 39 );			

			m_stSelectMember.SetColorInfo( 255, 245, 140, 96 );
		}
	}

}FLCOLOR_WNDPARTYINFO, *PFLCOLOR_WNDPARTYINFO;


//---------------------------------------------------------------------------------------------
// Window guild housing
//---------------------------------------------------------------------------------------------
typedef struct stFLWndGuildHousing
{
	CFLColorInfo	m_stSelectBoxFill;						// Selection box fill color

	stFLWndGuildHousing()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelectBoxFill.SetColorInfo( 255, 0, 0, 85 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stSelectBoxFill.SetColorInfo( 255, 0, 0, 85 );
		}
	}

}FLCOLOR_WNDGUILDHOUSING, *PFLCOLOR_WNDGUILDHOUSING;



//---------------------------------------------------------------------------------------------
// Placing furniture in window guild housing 
//---------------------------------------------------------------------------------------------
typedef struct stFLWndGHousingShowOneUnit
{
	CFLColorInfo	m_stBoxFill;							// Box fill color

	stFLWndGHousingShowOneUnit()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBoxFill.SetColorInfo( 255, 0, 0, 85 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stBoxFill.SetColorInfo( 255, 0, 0, 85 );
		}
	}

}FLCOLOR_WNDGHOUSINGSHOWONEUNIT, *PFLCOLOR_WNDGHOUSINGSHOWONEUNIT;


//---------------------------------------------------------------------------------------------
// Window guild battle personal ranking
//---------------------------------------------------------------------------------------------
typedef struct stFLWndGuildCombatRank_Class
{
	CFLColorInfo	m_stLineUp;							// Fill color of line above
	CFLColorInfo	m_stLineDown;						// Fill color of line below

	CFLColorInfo	m_stSelectBoxFill;					// Selection box fill color

	stFLWndGuildCombatRank_Class()
	{
		if( CS_VER1 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stLineUp.SetColorInfo( 0, 0, 0, 128 );
			m_stLineDown.SetColorInfo( 0, 0, 0, 128  );

			m_stSelectBoxFill.SetColorInfo( 0, 0, 0, 64 );
		}
	
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			m_stLineUp.SetColorInfo( 246, 204, 77, 255 );
			m_stLineDown.SetColorInfo( 246, 204, 77, 255 );

			m_stSelectBoxFill.SetColorInfo( 255, 245, 140, 96 );
		}
	}

}FLCOLOR_WNDGUILDCOMBATRANK_CLASS, *PFLCOLOR_WNDGUILDCOMBATRANK_CLASS;


//---------------------------------------------------------------------------------------------
// Madrigal's Gift
//---------------------------------------------------------------------------------------------
typedef struct stFLWndMadrigalGift
{
	CFLColorInfo	m_stRoundGuage_StepNone;			// Fill color when circle gauge has no stage
	CFLColorInfo	m_stRoundGuage_Step1;				// Circle gauge stage 1 fill color
	CFLColorInfo	m_stRoundGuage_Step2;				// Circle gauge stage 2 fill color
	CFLColorInfo	m_stRoundGuage_Step3;				// Circle gauge stage 3 fill color

	stFLWndMadrigalGift()
	{
		m_stRoundGuage_StepNone.SetColorInfo( 0, 255, 0 );
		m_stRoundGuage_Step1.SetColorInfo( 255, 255, 0 );
		m_stRoundGuage_Step2.SetColorInfo( 255, 0, 0 );
		m_stRoundGuage_Step3.SetColorInfo( 255, 0, 0 );
	}

}FLCOLOR_WNDMADRIGALGIFT, *PFLCOLOR_WNDMADRIGALGIFT;


//---------------------------------------------------------------------------------------------
// Flyff Piece system
//---------------------------------------------------------------------------------------------
typedef struct stFLWndFlyffPieceSystem
{
	CFLColorInfo	m_stListBoxLineColor;				// List box line color
	CFLColorInfo	m_stListBoxSelectRect;				// List selection border color
	CFLColorInfo	m_stListBoxSelectFillRect;			// List selection fill color


	stFLWndFlyffPieceSystem()
	{
		m_stListBoxLineColor.SetColorInfo( 119, 102, 85 );
		m_stListBoxSelectRect.SetColorInfo( 0x7711ff11 );
		m_stListBoxSelectFillRect.SetColorInfo( 0x2211ff11 );
	}

}FLCOLOR_WNDFLYFFPIECESYSTEM, *PFLCOLOR_WNDFLYFFPIECESYSTEM;


//---------------------------------------------------------------------------------------------
// General-purpose item exchange window
//---------------------------------------------------------------------------------------------
typedef struct stFLWndCommonItemExchange
{
	CFLColorInfo	m_stListBoxLineColor;				// List box line color
	CFLColorInfo	m_stListBoxSelectRect;				// List selection border color
	CFLColorInfo	m_stListBoxSelectFillRect;			// List selection fill color

	stFLWndCommonItemExchange()
	{
		m_stListBoxLineColor.SetColorInfo( 119, 102, 85 );
		m_stListBoxSelectRect.SetColorInfo( 0x7711ff11 );
		m_stListBoxSelectFillRect.SetColorInfo( 0x2211ff11 );
	}

}FLCOLOR_WNDCOMMONITEMEXCHANGE, *PFLCOLOR_WNDCOMMONITEMEXCHANGE;
