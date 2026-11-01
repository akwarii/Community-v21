

#include "StdAfx.h"
#include "FLShortcutKeyManager.h"

//---------------------------------------------------------------------------------------------
// Constructor
//---------------------------------------------------------------------------------------------
FLShortcutKeyManager::FLShortcutKeyManager()
{
	SetShortcutKey_French();
}


//---------------------------------------------------------------------------------------------
// Destructor
//---------------------------------------------------------------------------------------------
FLShortcutKeyManager::~FLShortcutKeyManager()
{
}


//---------------------------------------------------------------------------------------------
// Get instance
//---------------------------------------------------------------------------------------------
FLShortcutKeyManager* FLShortcutKeyManager::GetInstance()
{
	static	FLShortcutKeyManager xShortcutKeyManager;
	return	&xShortcutKeyManager;
}


//---------------------------------------------------------------------------------------------
// Shortcut key setup (France)
//---------------------------------------------------------------------------------------------
void FLShortcutKeyManager::SetShortcutKey_French()
{
	if( g_xFlyffConfig->GetMainLanguage() == LANG_FRE )
	{
		m_stShortcutKey_Control.KeyUp			= 'Z';
		m_stShortcutKey_Control.KeyLeft			= 'Q';
		m_stShortcutKey_Control.KeyWalk			= 'W';
		m_stShortcutKey_Control.KeyTrace		= 'F';	

		m_stShortcutKey_UI.KeyQuest				= 'L';
		m_stShortcutKey_UI.KeyCouple			= 'X';
		m_stShortcutKey_UI.KeyLordSkill			= 'A';
	}
}

