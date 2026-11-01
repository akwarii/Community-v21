#pragma once

#include <map>
#include <vector>
#include <string>

//sun: 13, Master

#include "defineHonor.h"

typedef struct HonorData
{
	int		nID;			// Index
	int		nLGrouping;		// Major category
	int		nSGrouping;		// Minor category
	int		nNeed;			// Title acquisition condition
	int		nValue;			// Current value
	CString	strTitle;		// Title name
	HonorData() {Init();};
	~HonorData() {};
	void Init() {nID = -1;nLGrouping =  nSGrouping = nNeed = nValue = 0; strTitle.Empty(); };
}PHonorData, *PPHonorData;

#ifdef __CLIENT
struct EarnedTitle
{
	int	nId;
	CString	strTitle;
};
#endif	// __CLIENT

class CTitleManager
{

private:
	std::map<int, HonorData>		m_mapMonster;
	std::map<int, HonorData>		m_mapItem;
	std::map<int, HonorData>		m_mapEtc;
	std::map<int, HonorData>		m_mapAll;

public:
	CTitleManager();
	~CTitleManager();
	static	CTitleManager*	Instance();

	int		m_nCurrentTitleCount;
	BOOL	LoadTitle(LPCTSTR lpszFileName);
//	BOOL	IsQualified(int nId, int nGroup);
//	BOOL	Reset(int nId, int nGroup, int nNew);
	char*	GetTitle(int nId);
	int		GetNeedCount(int nId,int nGroup);
	int		GetIdxType(int nId);
	int		GetIdx(int nId,int nGroup);
	HonorData*		GetHonorDataByID(int nId,int nGroup);
	int     GetIdxByName(LPCTSTR chName);	
	int     GetIdxByGroup(int nLarge,int nSmall);	

#ifdef __CLIENT
	// Acquired title index
	std::vector<EarnedTitle>	m_vecEarned;

	BOOL	IsEarned(int nId);
	void	AddEarned(int nId);
	BOOL	RemoveEarned(int nId);
	void	InitEarned();
#endif	// __CLIENT

};

