
#ifndef	__FLPACKETITEMUPGRADE_H__
#define	__FLPACKETITEMUPGRADE_H__

#include "FLPacket.h"
#include "../Common/FLRandomOption.h"


//////////////////////////////////////////////////////////////////////////
// client -> world

// Normal refine request
class	FLPacketItemUpgradeGeneralEnchantReq : public FLPacket
{
public:

	FLPacketItemUpgradeGeneralEnchantReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item
	DWORD	dwProbIncreaseItemObjID;		// Probability increase item
	bool	bSafetyUpgrade;					// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute refine request
class	FLPacketItemUpgradeAttributeEnchantReq : public FLPacket
{
public:

	FLPacketItemUpgradeAttributeEnchantReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item
	DWORD	dwProbIncreaseItemObjID;		// Probability increase item
	bool	bSafetyUpgrade;					// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute change request
class	FLPacketItemUpgradeAttributeChangeReq : public FLPacket
{
public:

	FLPacketItemUpgradeAttributeChangeReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	BYTE	byAttribute;					// Attribute to apply the change


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute removal request
class	FLPacketItemUpgradeAttributeRemoveReq : public FLPacket
{
public:

	FLPacketItemUpgradeAttributeRemoveReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket increase request
class	FLPacketItemUpgradePiercingSizeIncreaseReq : public FLPacket
{
public:

	FLPacketItemUpgradePiercingSizeIncreaseReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item
	DWORD	dwProbIncreaseItemObjID;		// Probability increase item
	bool	bSafetyUpgrade;					// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket refine request
class	FLPacketItemUpgradePiercingItemInsertReq : public FLPacket
{
public:

	FLPacketItemUpgradePiercingItemInsertReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item
	DWORD	dwProbIncreaseItemObjID;		// Probability increase item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket option removal request
class	FLPacketItemUpgradePiercingItemRemoveReq : public FLPacket
{
public:

	FLPacketItemUpgradePiercingItemRemoveReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item
	DWORD	dwProbIncreaseItemObjID;		// Probability increase item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option creation request
class	FLPacketItemUpgradeRandomOptionGenerateReq : public FLPacket
{
public:

	FLPacketItemUpgradeRandomOptionGenerateReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option reroll request
class	FLPacketItemUpgradeRandomOptionGenerateRetryReq : public FLPacket
{
public:

	FLPacketItemUpgradeRandomOptionGenerateRetryReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	BYTE	byIndex;						// Option index to retry


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option removal request
class	FLPacketItemUpgradeRandomOptionInitializeReq : public FLPacket
{
public:

	FLPacketItemUpgradeRandomOptionInitializeReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Equip level reduction request
class	FLPacketItemUpgradeEquipLevelDecreaseReq : public FLPacket
{
public:

	FLPacketItemUpgradeEquipLevelDecreaseReq();

	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Equip level reduction removal request
class	FLPacketItemUpgradeEquipLevelInitializeReq : public FLPacket
{
public:

	FLPacketItemUpgradeEquipLevelInitializeReq();

	DWORD	dwMainItemObjID;				// Item to apply to


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Item option combine request
class	FLPacketItemUpgradeCombineReq : public FLPacket
{
public:

	FLPacketItemUpgradeCombineReq();

	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item
	DWORD	dwProtectionItemObjID;			// Protection item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Request for data related to item option combine removal
class	FLPacketItemUpgradeCombineInitializeDataReq : public FLPacket
{
public:

	FLPacketItemUpgradeCombineInitializeDataReq();

	DWORD	dwMainItemObjID;				// Item to apply to


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Item option combine removal request
class	FLPacketItemUpgradeCombineInitializeReq : public FLPacket
{
public:

	FLPacketItemUpgradeCombineInitializeReq();

	DWORD	dwMainItemObjID;				// Item to apply to


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Appearance change request
class	FLPacketItemUpgradeLooksChangeReq : public FLPacket
{
public:

	FLPacketItemUpgradeLooksChangeReq();

	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Appearance change removal request
class	FLPacketItemUpgradeLooksInitializeReq : public FLPacket
{
public:

	FLPacketItemUpgradeLooksInitializeReq();

	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;			// Material item


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

#ifdef BARUNA_ULTIMATE_UPDATE
// Baruna -> Baruna Ultimate conversion
class	FLPacketItemUpgradeUltimateTransReq : public FLPacket
{
public:

	FLPacketItemUpgradeUltimateTransReq();

	DWORD	dwUpgradeNpcObjID;				// Refining spirit NPC
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID1;			// Material item 1
	DWORD	dwMaterialItemObjID2;			// Material item 2


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif

#ifdef CARD_UPGRADE_SYSTEM
class	FLPacketItemUpgradeCardReq : public FLPacket
{
public:
	FLPacketItemUpgradeCardReq();
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwProtectionItemObjID;				// Protection item
private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif	// CARD_UPGRADE_SYSTEM

#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
class	FLPacketItemUpgradeSetGemReq : public FLPacket
{
public:
	FLPacketItemUpgradeSetGemReq();
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwGemItemObjID;				// Gem item
private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

class	FLPacketItemUpgradeRemoveGemReq : public FLPacket
{
public:
	FLPacketItemUpgradeRemoveGemReq();
	DWORD	dwMainItemObjID;				// Item to apply to
	DWORD	dwMaterialItemObjID;				// Material item
private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif

#ifdef COSTUME_UPGRADE_MIX
class	FLPacketItemUpgradeMixReq : public FLPacket
{
public:
	FLPacketItemUpgradeMixReq();
	DWORD	dwMaterialItemObjID[5];				// Material item
private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif

//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
// world -> client

// Normal refine result response
class	FLSnapshotItemUpgradeGeneralEnchantResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeGeneralEnchantResultAck();

	DWORD	dwResult;			// Result value
	bool	bSafetyUpgrade;		// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute refine result response
class	FLSnapshotItemUpgradeAttributeEnchantResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeAttributeEnchantResultAck();

	DWORD	dwResult;			// Result value
	bool	bSafetyUpgrade;		// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute change result response
class	FLSnapshotItemUpgradeAttributeChangeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeAttributeChangeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Attribute removal result response
class	FLSnapshotItemUpgradeAttributeRemoveResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeAttributeRemoveResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket increase result response
class	FLSnapshotItemUpgradePiercingSizeIncreaseResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradePiercingSizeIncreaseResultAck();

	DWORD	dwResult;			// Result value
	bool	bSafetyUpgrade;		// Whether safe refine


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket refine result response
class	FLSnapshotItemUpgradePiercingItemInsertResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradePiercingItemInsertResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Piercing socket refine removal response
class	FLSnapshotItemUpgradePiercingItemRemoveResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradePiercingItemRemoveResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option creation result response
class	FLSnapshotItemUpgradeRandomOptionGenerateResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeRandomOptionGenerateResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option reroll result response
class	FLSnapshotItemUpgradeRandomOptionGenerateRetryResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeRandomOptionGenerateRetryResultAck();

	DWORD	dwMainItemObjID;	// Item to apply to
	BYTE	byIndex;			// Option index that was retried
	DWORD	dwResult;			// Result value
	
	BYTE	byDummyIndex;								// Index of the retried option in the dummy data
	RandomOptionExtensionVec	vecDummyRandomOption;	// Dummy data containing the retried option


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Awakening option removal result response
class	FLSnapshotItemUpgradeRandomOptionInitializeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeRandomOptionInitializeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Equip level reduction result response
class	FLSnapshotItemUpgradeEquipLevelDecreaseResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeEquipLevelDecreaseResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Equip level reduction removal result response
class	FLSnapshotItemUpgradeEquipLevelInitializeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeEquipLevelInitializeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Item option combine result response
class	FLSnapshotItemUpgradeCombineResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeCombineResultAck();

public:
	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Item option combine removal data response
class	FLSnapshotItemUpgradeCombineInitializeDataAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeCombineInitializeDataAck();

	bool	bCanInitialize;			// Whether reset is possible
	int		nInitializePenya;		// Penya consumed on reset


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Item option combine removal result response
class	FLSnapshotItemUpgradeCombineInitializeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeCombineInitializeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Appearance change result response
class	FLSnapshotItemUpgradeLooksChangeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeLooksChangeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Appearance change removal result response
class	FLSnapshotItemUpgradeLooksInitializeResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeLooksInitializeResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

#ifdef BARUNA_ULTIMATE_UPDATE
// Baruna -> Baruna Ultimate conversion
class	FLSnapshotItemUpgradeUltimateTransResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeUltimateTransResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif

#ifdef CARD_UPGRADE_SYSTEM
class	FLSnapshotItemUpgradCardResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradCardResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif	// CARD_UPGRADE_SYSTEM

#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
// Gem combine response
class	FLSnapshotItemUpgradeSetGemResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeSetGemResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Gem delete response
class	FLSnapshotItemUpgradeRemoveGemResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeRemoveGemResultAck();

	DWORD	dwResult;			// Result value


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif

#ifdef COSTUME_UPGRADE_MIX
// Item combine response
class	FLSnapshotItemUpgradeMixResultAck : public FLPacket
{
public:

	FLSnapshotItemUpgradeMixResultAck();

	DWORD	dwResult;			// Result value

	DWORD	dwResultItemObjID;	// Item to apply to
private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};
#endif



//////////////////////////////////////////////////////////////////////////

#endif // __FLPACKETITEMUPGRADE_H__
