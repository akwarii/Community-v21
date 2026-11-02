#pragma once

#include <MiniGameBase.h>

class CMiniGameStopwatch :	public CMiniGameBase
{
public:
	CMiniGameStopwatch(void);
	CMiniGameStopwatch( CMiniGameBase* pMiniGame );
	virtual ~CMiniGameStopwatch(void);

	virtual BOOL Excute( FLWSUser* pUser, __MINIGAME_PACKET* pMiniGamePacket );

private:
	int		SetTargetTime();		// Up to 2 decimal places
	int		GetTargetTime() { return m_nTargetTime; }
	
	int m_nTargetTime;
};
