

#include "StdAfx.h"
#include "WndFontColorManager.h"


//---------------------------------------------------------------------------------------------
// Constructor 
//---------------------------------------------------------------------------------------------
CFLColorManager::CFLColorManager()
{
}


//---------------------------------------------------------------------------------------------
// Destructor 
//---------------------------------------------------------------------------------------------
CFLColorManager::~CFLColorManager()
{
}


//---------------------------------------------------------------------------------------------
// Get Instance  ( get object )
// param	: void
// return	: CFLColorManager* 
//---------------------------------------------------------------------------------------------
CFLColorManager* CFLColorManager::GetInstance()
{
	static CFLColorManager FLColorManager;
	return &FLColorManager;
}

