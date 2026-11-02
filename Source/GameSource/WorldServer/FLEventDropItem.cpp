
#include "StdAfx.h"
#include "FLEventDropItem.h"
#include "FLDropItemCommon.h"


static const int	MAX_EVENT_ITEM_DROP_LEVEL_GAP	= 10;


FLEventDropItem_Mng::FLEventDropItem_Mng()
{

}

FLEventDropItem_Mng::~FLEventDropItem_Mng()
{

}

// void FLEventDropItem_Mng::Load()
// 
// 
// 	CLuaBase kLua;
// 
// 
// 
// 
// 	//while( kLua.TableLoop( -2 ) )
// 		FLEventSet kEventSet;
// 
// 
// 
// 			FLPeriod kPeriod;
// 
// 
// 
// 
// 
// 		
// 			DropItem_Data kDropItem;
// 
// 
// 
// 
// 
// 		/************************************************************************/
// 		// check
// 
// 		/************************************************************************/
// 
// 
// 

void	FLEventDropItem_Mng::DropItem( CMover & kMonster, FLWSUser & kUser )
{
// 
// 

	/************************************************************************/
	if( kUser.IsPlayer() == FALSE || kMonster.IsPlayer() == TRUE ) {
		return;
	}

	if( kUser.GetLevel() - kMonster.GetLevel() >= MAX_EVENT_ITEM_DROP_LEVEL_GAP ) {
		return;
	}

	std::map< DWORD, int > eventItem( prj.m_EventLua.GetItem( kMonster.GetLevel() ) );
	if( eventItem.empty() ) {
		return;
	}

	for( std::map< DWORD, int >::const_iterator pos = eventItem.begin(); pos != eventItem.end(); ++pos ) {
		FLDoDrop::DropItem( kMonster, kUser, kUser.GetId(), pos->first, pos->second );
	}
	/************************************************************************/
}

FLEventDropItem_Mng & FLEventDropItem_Mng::GetInstance()
{
	static FLEventDropItem_Mng inst;
	return inst;
}

//---------------------------------------------------------------------------------------------------------------//

// BOOL FLEventDropItem_Mng::FLEventSet::CheckEvent( CMover & kMonster/*, FLWSUser & kUser*/ )
// 	// 1. CHECK LANG
// 	
// 
// 	// 2. CHECK LEVEL
// 
// 	// 3. CHECK PERIOD
// 	
// 
// 
// void FLEventDropItem_Mng::FLEventSet::DropItem( CMover & kMonster, FLWSUser & kUser )
// 
// 
// 			
