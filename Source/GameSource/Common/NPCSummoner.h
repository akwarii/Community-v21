#pragma once


#if defined __WORLDSERVER && defined __ENCHANT_BARUNA16

class FLNPCSummoner
{
public:
	struct E_OPERATION {	enum E {
		NO_OPERATION,
		INACTIVE,
		ACTIVE,
	};						};

public:
	FLNPCSummoner();
	virtual ~FLNPCSummoner();

	//run once to summon, run again to unsummon 
	E_OPERATION::E			ExcuteCallNPCByItem( FLWSUser & Owner, FLItemElem & ItemElem/*, const DWORD dwMoverIndex*//*, const TCHAR * szCharacterName*/ );
	OBJID					GetNPCOBJID() const;
	DWORD					GetNPCItemOBJID() const;

	E_OPERATION::E			TryInactivateNPCByRange( FLWSUser & Owner, const float fRange );				// ( return TRUE = summoned : FALSE = released )

	E_OPERATION::E			InactivateNPC( FLWSUser & Owner );

protected:
	E_OPERATION::E			activateNPC( FLWSUser & Owner, FLItemElem & ItemElem/*, const DWORD dwMoverIndex*//*, const TCHAR * szCharacterName*/ );
	
private:
	DWORD					m_dwNPCItemOBJID;					//@ to make it more generic, add a single-execution && ignore-existing-execution option to ItemSpec.
	OBJID					m_CalledNPCOBJID;
};



// ItemObjID, 
// NPCObjID -> ItemObjID
// ItemID,	( item use count & cooltime manager )

//class FLCalledNPCMng
//public:
//	struct E_OPERATION {	enum E {
//		NO_OPERATION,
//		INACTIVE,
//		ACTIVE,
//	};						};
//
//
//public:
//	
//
//
//private:
//
//private:
//	//typedef					boost::bimap< DWORD/*ItemID */, OBJID /*NPC ObjID*/ >	ItemID_NPCBimap;
//	//typedef					boost::bimap< DWORD/*ItemObjID */, DWORD /*ItemID*/ >	ItemObjID_ItemIDBimap;
//	//typedef					std::map< OBJID/*NPC ObjID*/, u_long/*Range*/ >				NPC_RangeMap;
//
//	//ItemID_NPCBimap			bimapCalledNPC;
//	//ItemObjID_ItemIDBimap	bimapUsedItem;
//	//NPC_RangeMap			mapRangeInfo;
//
//
//



#endif //__WORLDSERVER && defined __ENCHANT_BARUNA16