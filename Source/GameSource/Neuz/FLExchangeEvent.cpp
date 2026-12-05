#include "StdAfx.h"
#include "FLExchangeEvent.h"


FLExchangeEvent::FLExchangeEvent()
{

}

FLExchangeEvent::~FLExchangeEvent()
{

}

FLExchangeEvent*	FLExchangeEvent::GetInstance()
{
	static FLExchangeEvent	kExchangeEvent;

	return & kExchangeEvent;
}

bool	FLExchangeEvent::LoadScript()
{
	return m_kExchange.LoadScript();
}


bool	FLExchangeEvent::GetDescriptionTextID( DWORD dwMenuID, TextIDVec* pTextID )
{
	const T_EXCHANGE_DATA* pSetList = m_kExchange.Find( dwMenuID );
	if( pSetList != NULL )
	{
		pTextID->assign( pSetList->vecDesciprtionTextID.begin(), pSetList->vecDesciprtionTextID.end() );
	}

	if( pTextID->empty() == false )
	{
		return true;
	}

	return false;
}



bool	FLExchangeEvent::GetExchangeItemList( const DWORD dwMenuID, OUT ExchangeItemListMap& mapExchangeItemList )
{
	const T_EXCHANGE_DATA* pSetList = m_kExchange.Find( dwMenuID );
	FLERROR_ASSERT_LOG_RETURN( pSetList, false, _T("[Exchange Event] Cannot find exchange info for MMI. MMI ID - [%u]"), dwMenuID );

	mapExchangeItemList = pSetList->mapExchangeItemList;

	if( mapExchangeItemList.empty() )
		return false;

	return true;
}
