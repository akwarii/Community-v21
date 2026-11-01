
#ifndef __FLPACKETITEMEXCHANGE_H__
#define __FLPACKETITEMEXCHANGE_H__


#include "FLPacket.h"
#include "../Common/FLItemElem.h"


//////////////////////////////////////////////////////////////////////////
// client -> world

class	FLPacketItemExchangeReq : public FLPacket
{
public:

	FLPacketItemExchangeReq();

	DWORD	dwMenuID;								// Menu ID
	DWORD	dwListNth;								// Exchange list order number
	int		nExchangeCount;							// Total exchange count
	bool	bMax;									// Whether to exchange as much as possible


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// client -> world
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
// world -> client

class	FLSnapshotItemExchangeAck : public FLPacket
{
public:

	FLSnapshotItemExchangeAck();

	DWORD	dwMenuID;								// Menu ID
	DWORD	dwListNth;								// Exchange list order number
	bool	bSuccess;


private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// world -> client
//////////////////////////////////////////////////////////////////////////

#endif// __FLPACKETITEMEXCHANGE_H__
