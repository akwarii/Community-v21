
#ifndef	__FLEVENTARENAGLOBAL_H__
#define	__FLEVENTARENAGLOBAL_H__


#include "FLEventArena.h"
#include "FLEventArenaSpec.h"


class	FLEventArenaGlobal
{
public:

	static FLEventArenaGlobal*	GetInstance();

private:

	FLEventArenaGlobal();
	~FLEventArenaGlobal();

public:

	bool			Build();
	void			Clear();

	void			SetArenaChannel();
	void			SetConfigFile( const TCHAR* pszConfigFile );

	bool			IsArenaChannel()	const;
	FLEventArena*	GetEventArena()		const;


private:

	bool					m_bIsArenaChannel;			// Is this an arena channel?
	TCHAR					m_szConfigFile[MAX_PATH];	// Arena settings file

	FLEventArenaSpec		m_kSpec;					// Arena spec
	FLEventArenaTeamManager	m_kTeamManager;				// Team list
	FLEventArena*			m_pEventArena;				// Arena

};


#define	g_pEventArenaGlobal		FLEventArenaGlobal::GetInstance()
#define	g_pEventArena			g_pEventArenaGlobal->GetEventArena()





#endif
