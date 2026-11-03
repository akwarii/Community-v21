
#ifndef	__FLEVENTARENASPECLOADER_H__
#define	__FLEVENTARENASPECLOADER_H__


#include "FLEventArenaSpec.h"
#include "FLEventArenaTeamManager.h"


class	FLEventArenaSpecLoader
{
public:

	FLEventArenaSpecLoader();
	~FLEventArenaSpecLoader();

	bool	Load( const TCHAR* pszConfigFile, FLEventArenaSpec* pSpec, FLEventArenaTeamManager* pTeamManager );

};





#endif
