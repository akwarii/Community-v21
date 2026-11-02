#include "StdAfx.h"

#include "tlord.h"
#include "lordskillexecutable.h"
#include "dptrans.h"
#include <defineText.h>

CLordSkillComponentODBC::CLordSkillComponentODBC()
{
}

CLordSkillComponentODBC::~CLordSkillComponentODBC()
{
}

void CLordSkillComponentODBC::Execute( u_long idPlayer, u_long idTarget, VOID* pParam )
{	// Execute lord skill on the trans server
	int nRet	= 0;
	if( GetTick() > 0 )		// Not allowed if cooldown remains
		nRet	= TID_GAME_LORD_SKILL_USE_E005;
	if( !nRet )
	{	// Request the query that sets the cooldown
		CLController* pController	= reinterpret_cast<CLController*>( pParam );
		if( !pController->UpdateLordSkillTick( this, GetCooltime() ) )
			nRet	= TID_GAME_LORD_SKILL_USE_E006;
	}
	if( !nRet )		// If the query succeeds, set the cooldown
		Use();
	// Send result to the world server
	CDPTrans::GetInstance()->SendLordSkillUse( idPlayer, idTarget, GetId(), nRet );
}
