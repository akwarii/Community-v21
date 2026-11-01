
#ifndef __FLPACKETGUILDBANKUPDATE_H__
#define __FLPACKETGUILDBANKUPDATE_H__


#include "FLPacket.h"


//////////////////////////////////////////////////////////////////////////
// world -> trans

class	FLPacketGuildBankInputItemReq : public FLPacket
{
	public:
		FLPacketGuildBankInputItemReq();

		DWORD							dwGuildID;				// Guild ID
		DWORD							dwPlayerID;				// Player ID
		CItemContainer< FLItemElem >	GuildBank;				// Guild bank
		FLItemElem						kInputItemElem;			// Item info


	private:
		bool	BodySerialize( CAr & kAr ) const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankOutputItemReq : public FLPacket
{
	public:
		FLPacketGuildBankOutputItemReq();

		DWORD							dwGuildID;				// Guild ID
		DWORD							dwPlayerID;				// Player ID
		CItemContainer< FLItemElem >	GuildBank;				// Guild bank
		FLItemElem						kOutputItemElem;		// Item info


	private:
		bool	BodySerialize( CAr & kAr ) const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankInputGoldReq : public FLPacket
{
	public:
		FLPacketGuildBankInputGoldReq();

		DWORD		dwGuildID;					// Guild ID
		DWORD		dwPlayerID;					// Player ID
		DWORD		dwGuildGold;				// Guild gold
		DWORD		dwInputGold;				// Gold
		bool		bUpdateContribution;		// Whether to update player contribution info


	private:
		bool	BodySerialize( CAr & kAr ) const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankOutputGoldReq : public FLPacket
{
	public:
		FLPacketGuildBankOutputGoldReq();

		DWORD		dwGuildID;					// Guild ID
		DWORD		dwPlayerID;					// Player ID
		DWORD		dwGuildGold;				// Guild gold
		DWORD		dwOutputGold;				// Gold
		bool		bUpdateContribution;		// Whether to update player contribution info


	private:
		bool	BodySerialize( CAr & kAr ) const;
		bool	BodyDeserialize( CAr & kAr );
};

// client -> world
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// trans -> world

class	FLPacketGuildBankInputItemAck : public FLPacket
{
	public:
		FLPacketGuildBankInputItemAck();

		bool			bSuccess;
		DWORD			dwGuildID;
		DWORD			dwPlayerID;
		FLItemElem		kInputItemElem;


	private:
		bool	BodySerialize( CAr & kAr )	const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankOutputItemAck : public FLPacket
{
	public:
		FLPacketGuildBankOutputItemAck();

		bool			bSuccess;
		DWORD			dwGuildID;
		DWORD			dwPlayerID;
		FLItemElem		kOutputItemElem;


	private:
		bool	BodySerialize( CAr & kAr )	const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankInputGoldAck : public FLPacket
{
	public:
		FLPacketGuildBankInputGoldAck();

		bool			bSuccess;
		DWORD			dwGuildID;
		DWORD			dwPlayerID;
		DWORD			dwInputGold;


	private:
		bool	BodySerialize( CAr & kAr )	const;
		bool	BodyDeserialize( CAr & kAr );
};

class	FLPacketGuildBankOutputGoldAck : public FLPacket
{
	public:
		FLPacketGuildBankOutputGoldAck();

		bool			bSuccess;
		DWORD			dwGuildID;
		DWORD			dwPlayerID;
		DWORD			dwOutputGold;


	private:
		bool	BodySerialize( CAr & kAr )	const;
		bool	BodyDeserialize( CAr & kAr );
};

// world -> client
//////////////////////////////////////////////////////////////////////////

#endif // __FLPACKETGUILDBANKUPDATE_H__
