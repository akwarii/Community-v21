#pragma once

class FLEventDropItem_Mng
{
public:
// 	struct FLPeriod
// 		FLTm				kStartDate;
// 		FLTm				kEndDate;
// 
// 	struct DropItem_Data
// 		DropItem_Data() : lastTick( 0 ), skipCount( 0 ), itemID( 0 ), limitQuantityPerOneDay( 0 ), randomQuantityPerOneMonster( 0 ) {}
// 
// 
// 		/************************************************************************/
// 		/************************************************************************/
// 
// 	class FLEventSet
// 	public:
// 		FLEventSet() : m_nLevelMin( 0 ), m_nLevelMax( 0 ) {}
// 
//      
// 	public:
// 
// 
// 		LangVec				m_vecLang;
// 		PeriodVec			m_vecPeriod;		
// 		DropItemVec			m_vecDropItem;		
// 

public:
	FLEventDropItem_Mng();
	virtual ~FLEventDropItem_Mng();


	void					DropItem( CMover & kMonster, FLWSUser & kUser );

	static FLEventDropItem_Mng &	GetInstance();

private:
// 
//     EventSetMap				m_mapEventSet;			
};


inline static  FLEventDropItem_Mng & EVENTDROPITEM_MNG()		{	return FLEventDropItem_Mng::GetInstance();	}
