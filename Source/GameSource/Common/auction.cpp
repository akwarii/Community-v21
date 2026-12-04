#include "StdAfx.h"
#include "auction.h"

CAuction::CAuction()
{
}

CAuction::~CAuction()
{
}

CAuction* CAuction::GetInstance( void )
{
	static CAuction sAuction;
	return &sAuction;
}


void CAuction::Bid( int /*nAuctionId*/, DWORD /*dwBid*/, BOOL /*bKnockdown*/ )
{
}

