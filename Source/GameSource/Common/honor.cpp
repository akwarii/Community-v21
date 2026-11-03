
#include "StdAfx.h"
#include "FLTable.h"
#include "..\Common\honor.h"


//sun: 13, Master

CTitleManager::CTitleManager()
{
	m_mapMonster.clear();
	m_mapItem.clear();
	m_mapEtc.clear();
	m_mapAll.clear();
	m_nCurrentTitleCount = 0;
#ifdef __CLIENT
	m_vecEarned.clear();
#endif	// __CLIENT
}


CTitleManager::~CTitleManager()
{

}

CTitleManager* CTitleManager::Instance( void )
{
	static CTitleManager tManager;
	return &tManager;
}

BOOL	CTitleManager::LoadTitle(LPCTSTR lpszFileName)
{
	HonorData	TempData;

	FLTable kTable;
	if( kTable.Load( lpszFileName, { { "id", FLColumn::INT, FLColumn::UNIQUE }, { "group", FLColumn::SYMBOL, FLColumn::REQUIRED, "HI_" }, { "subgroup", FLColumn::SYMBOL },
		{ "need", FLColumn::INT }, { "title", FLColumn::STRING } } ) == false )
		return FALSE;

	for( const FLRow& kRow : kTable )
	{
		TempData.Init();
		TempData.nID		= kRow.Int( "id" );					// ID
		TempData.nLGrouping = kRow.Symbol( "group" );			// Major category
		TempData.nSGrouping = kRow.Symbol( "subgroup" );		// Minor category
		TempData.nNeed		= kRow.Int( "need" );				// Acquisition condition
		TempData.strTitle	= kRow.Text( "title" ).c_str();		// Title name
		switch(TempData.nLGrouping)
		{
			case HI_HUNT_MONSTER:
				if(m_mapMonster.size() < MONSTER_TITLE_MAX)
				{
					m_mapMonster.insert(std::map<int, HonorData>::value_type(TempData.nSGrouping, TempData));
					m_mapAll.insert(std::map<int, HonorData>::value_type(TempData.nID, TempData));
				}
				else
				{
					FLINFO_LOG( PROGRAM_NAME, _T( "Too many title about monster!" ) );
					return FALSE;
				}
				break;

			case HI_USE_ITEM:
				if(m_mapItem.size() < MONSTER_TITLE_MAX)
				{
					m_mapItem.insert(std::map<int, HonorData>::value_type(TempData.nSGrouping, TempData));
					m_mapAll.insert(std::map<int, HonorData>::value_type(TempData.nID, TempData));
				}
				else
				{
					FLINFO_LOG( PROGRAM_NAME, _T( "Too many title about item!" ) );
					return FALSE;
				}
				break;

			default:
				m_mapEtc.insert(std::map<int, HonorData>::value_type(TempData.nSGrouping, TempData));
				m_mapAll.insert(std::map<int, HonorData>::value_type(TempData.nID, TempData));
				break;
		};
		m_nCurrentTitleCount++;
	}


	return TRUE;
}
/*
BOOL	CTitleManager::AddValue( int nId, int nGroup, int nAmount)	// Used for counting values or adding time.
{

	std::map<int, HonorData>::iterator iter;

	switch(nGroup)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				iter->second.nValue += nAmount;
				if(iter->second.nNeed <= iter->second.nValue)
					return HM_SATISFIED;
				else
					return iter->second.nValue;
			}
			else
				return HM_NONE;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				iter->second.nValue += nAmount;
				if(iter->second.nNeed <= iter->second.nValue)
					return HM_SATISFIED;
				else
					return iter->second.nValue;
			}
			else
				return HM_NONE;
			break;

		default:
			for(iter = m_mapEtc.begin(); iter != m_mapEtc.end(); ++iter) // Others: linear search.. there are few entries so it should be fine..
			{
				if(iter != m_mapEtc.end())
				{
					iter->second.nValue += nAmount;
					if(iter->second.nNeed <= iter->second.nValue)
						return HM_SATISFIED;
					else
						return iter->second.nValue;
				}
				else
					return HM_NONE;
			}
			break;
	};

	return HM_NONE;

}*/

/*
BOOL	CTitleManager::IsQualified(int nId, int nGroup)		// Used only to check whether the qualification was earned.
{

	std::map<int, HonorData>::iterator iter;

	switch(nId)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				if(iter->second.nNeed <= iter->second.nValue)
					return TRUE;
				else
					return iter->second.nValue;
			}
			else
				return FALSE;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				if(iter->second.nNeed <= iter->second.nValue)
					return TRUE;
				else
					return iter->second.nValue;
			}
			else
				return FALSE;
			break;

		default:
			for(iter = m_mapEtc.begin(); iter != m_mapEtc.end(); ++iter) // Others: linear search.. there are few entries so it should be fine..
			{
				if(iter != m_mapEtc.end())
				{
					if(iter->second.nNeed <= iter->second.nValue)
						return TRUE;
					else
						return iter->second.nValue;
				}
				else
					return FALSE;
			}
			break;
	};
	return FALSE;

}
*/
/*
BOOL	CTitleManager::Reset(int nId, int nGroup, int nNew)	// Literally used to reset the current value, or to set things like qualification acquisition.
{

	std::map<int, HonorData>::iterator iter;

	switch(nGroup)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				iter->second.nValue = nNew;
				if(iter->second.nNeed <= iter->second.nValue)
					return HM_SATISFIED;
				else
					return iter->second.nValue;
			}
			else
				return HM_NONE;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				iter->second.nValue = nNew;
				if(iter->second.nNeed <= iter->second.nValue)
					return HM_SATISFIED;
				else
					return iter->second.nValue;
			}
			else
				return HM_NONE;
			break;

		default:
			for(iter = m_mapEtc.begin(); iter != m_mapEtc.end(); ++iter) // Others: linear search.. there are few entries so it should be fine..
			{
				if(iter != m_mapEtc.end())
				{
					iter->second.nValue = nNew;
					if(iter->second.nNeed <= iter->second.nValue)
						return HM_SATISFIED;
					else
						return iter->second.nValue;
				}
				else
					return HM_NONE;
			}
			break;
	};

	return HM_NONE;

}
*/

char	*CTitleManager::GetTitle(int nId)		// Return the title
{
	std::map<int, HonorData>::iterator iter;
	if(nId == -1) return NULL;
	iter = m_mapAll.find(nId);	// Search by monster ID
	if(iter != m_mapAll.end())
	{
		return (LPSTR)(LPCSTR)iter->second.strTitle;
	}/*
	switch(nGroup)
	{

		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				return (LPSTR)(LPCSTR)iter->second.strTitle;
			}
			else
				return NULL;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId); // Search by monster ID
			if(iter != m_mapItem.end())
			{
				return (LPSTR)(LPCSTR)iter->second.strTitle;
			}
			else
				return NULL;
			break;

		default:
			for(iter = m_mapEtc.begin(); iter != m_mapEtc.end(); ++iter) // Others: linear search.. there are few entries so it should be fine..
			{
				if(iter != m_mapEtc.end())
				{
					return (LPSTR)(LPCSTR)iter->second.strTitle;
				}
				else
					return NULL;
			}
			break;
	};*/

	return NULL;

}

int	CTitleManager::GetNeedCount(int nId, int nGroup)		// Return the obtainable count
{

	std::map<int, HonorData>::iterator iter;

	switch(nGroup)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				return iter->second.nNeed;
			}
			else
				return -1;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				return iter->second.nNeed;
			}
			else
				return -1;
			break;

		case -1:		// Search all
			iter = m_mapAll.find(nId);	// Search by monster ID
			if(iter != m_mapAll.end())
			{
				return iter->second.nNeed;
			}
			else
				return -1;
			break;

		default:
			iter = m_mapEtc.find(nId);	// Search by item ID
			if(iter != m_mapEtc.end())
			{
				return iter->second.nNeed;
			}
			else
				return -1;
			break;
	};
}

HonorData*		CTitleManager::GetHonorDataByID(int nId,int nGroup)
{
	std::map<int, HonorData>::iterator iter;

	switch(nGroup)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				return &iter->second;
			}
			else
				return NULL;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				return &iter->second;
			}
			else
				return NULL;
			break;

		default:
			iter = m_mapEtc.find(nId);	// Search by item ID
			if(iter != m_mapEtc.end())
			{
				return &iter->second;
			}
			else
				return NULL;
			break;
	};
}
int	CTitleManager::GetIdx(int nId, int nGroup)		//
{

	std::map<int, HonorData>::iterator iter;

	switch(nGroup)
	{
		case HI_HUNT_MONSTER:
			iter = m_mapMonster.find(nId); // Search by monster ID
			if(iter != m_mapMonster.end())
			{
				return iter->second.nID;
			}
			else
				return -1;
			break;

		case HI_USE_ITEM:
			iter = m_mapItem.find(nId);	// Search by item ID
			if(iter != m_mapItem.end())
			{
				return iter->second.nID;
			}
			else
				return -1;
			break;

		default:
			iter = m_mapEtc.find(nId);	// Search by item ID
			if(iter != m_mapEtc.end())
			{
				return iter->second.nID;
			}
			else
				return -1;
			break;
	};
}


int		CTitleManager::GetIdxType(int nId)
{
	std::map<int, HonorData>::iterator iter;

	iter = m_mapAll.find(nId); // Search by monster ID

	if(iter != m_mapAll.end())
	{
		return iter->second.nLGrouping;
	}

	return -1;
}


int CTitleManager::GetIdxByName(LPCTSTR chName)		//
{
	std::map<int, HonorData>::iterator iter;

	for(iter = m_mapAll.begin(); iter != m_mapAll.end(); ++iter) // Others: linear search.. there are few entries so it should be fine..
	{
		HonorData	TempData = iter->second;
		if(lstrcmp(TempData.strTitle,chName) == 0 )
           return TempData.nID;
	};
	return -1;

}
int     CTitleManager::GetIdxByGroup(int nLarge,int nSmall)
{
	std::map<int, HonorData>::iterator iter;

	for( iter = m_mapEtc.begin(); iter != m_mapEtc.end(); ++iter )
	{
		HonorData	TempData = iter->second;
		if( TempData.nLGrouping == nLarge && TempData.nSGrouping == nSmall  )
			return TempData.nID;
	}
	return -1;
}
#ifdef __CLIENT
BOOL	CTitleManager::IsEarned(int nId)
{
	std::vector<EarnedTitle>::iterator	iter;
	for(iter = m_vecEarned.begin(); iter != m_vecEarned.end(); ++iter)
	{
		if(iter->nId == nId) return TRUE;
	}
	return FALSE;
}

void	CTitleManager::AddEarned(int nId)
{
	EarnedTitle Temp;
	Temp.nId		= nId;
	Temp.strTitle	= GetTitle(nId);
	m_vecEarned.push_back(Temp);
}

BOOL	CTitleManager::RemoveEarned(int nId)
{
	std::vector<EarnedTitle>::iterator	iter;
	for(iter = m_vecEarned.begin(); iter != m_vecEarned.end(); ++iter)
	{
		if(iter->nId == nId)
		{
			m_vecEarned.erase(iter);
			return TRUE;
		}
	}
	return FALSE;
}

void	CTitleManager::InitEarned()
{
	m_vecEarned.clear();
}

#endif	// __CLIENT
