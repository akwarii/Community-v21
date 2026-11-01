

#include "StdAfx.h"
#include "WndFontColorManager.h"


//---------------------------------------------------------------------------------------------
// Constructor 
//---------------------------------------------------------------------------------------------
CWndFontColorManager::CWndFontColorManager()
{
}


//---------------------------------------------------------------------------------------------
// Destructor 
//---------------------------------------------------------------------------------------------
CWndFontColorManager::~CWndFontColorManager()
{
}


//---------------------------------------------------------------------------------------------
// Get Instance  ( get object )
// param	: void
// return	: CWndFontColorManager* 
//---------------------------------------------------------------------------------------------
CWndFontColorManager* CWndFontColorManager::GetInstance()
{
	static CWndFontColorManager WndFontColorManager;
	return &WndFontColorManager;
}

