#ifndef __AUCTION_H__
#define	__AUCTION_H__

class FLWSUser;
class CAuction
{
public:
	CAuction();
	virtual	~CAuction();

	static	CAuction*	GetInstance( void );

	void	Bid( int nAuctionId, DWORD dwBid, BOOL bKnockdown );
};

#endif	// __AUCTION_H__
