#ifndef __FLQUEST_INTERFACE_H__
#define __FLQUEST_INTERFACE_H__

#include <boost/noncopyable.hpp>

// User start condition.
struct IUserBeginCondition : boost::noncopyable	{
	virtual	BOOL 		IsValid( FLWSUser & User ) = 0;
};

// Global variable - completion condition
struct IGlobalEndCondition : boost::noncopyable	{
	virtual void		SerializeOut_Info( CAr & ar ) = 0;						// Donation goal info packet serializer
	//virtual DWORD\t\tGetTextID() const = 0;\t\t\t\t\t\t\t\t\t// Donation goal description text

	virtual BOOL		Query_Contribute( const DWORD dwContributionID, const FLTm & tmStartDate, const FLTm & tmEndDate, const u_long idPlayer, const TCHAR * szName ) = 0; //Donation query
	virtual BOOL		Contribute( FLWSUser & User ) = 0;						// Donation
	virtual void		SetContributed( const DWORD dwContiributedCount ) = 0;	// Set donation info

	//virtual size_t\t\tGetContributionUnit() const = 0;\t\t\t\t\t\t// Unit donated at one time
	virtual BOOL		IsSameInfo( const E_CONTRIBUTION_KIND eContributionKind, const DWORD dwIndexOfKind ) = 0;	// Check whether it is the same donation info
	virtual BOOL		IsComplete( const DWORD dwContributionID ) = 0;			// Is it complete?
	//virtual BOOL		TrySetContributedCount( const E_CONTRIBUTION_KIND eContributionKind, const DWORD dwIndexOfKind, const DWORD dwContributedCount ) = 0;
};

// Rewards that must be given to each individual user
struct IUserReward : boost::noncopyable		{
	virtual void		SerializeOut_Info( CAr & ar ) = 0;						// Reward info packet serializer

//\tvirtual DWORD\t\tGetRewardTextID() const\t= 0;\t\t\t\t\t\t\t// Reward info text
	virtual void		Query_TryWriteRewardInfo( const DWORD dwContributionID, const FLTm & tmStart, const FLTm & tmEnd ) = 0;		//Write the reward item info to the DB.
	virtual BOOL		TryReward( const DWORD dwContributionID, FLWSUser & User ) = 0;		// Attempt a donation.
};



// Set as a Global variable; once the value is set, it rewards automatically
struct IGlobalReward : boost::noncopyable	{
	virtual void		SerializeOut_Info( CAr & ar ) = 0;						// Reward info packet serializer
	//virtual DWORD\t\tGetRewardTextID() const\t= 0;\t\t\t\t\t\t\t// Reward info text

	virtual BOOL		TryReward() = 0;										// Attempt reward
	virtual void		Clean_ExpiredReward() = 0;									// Expiry check and handling

	//virtual void\t\tRewardNotify( FLWSUser & User )\t= 0;\t\t\t\t\t// Reward packet notification
};





// Multiple rewards that must be given to each individual user
//struct IUserRewards	: boost::noncopyable	{
//	typedef				std::vector< DWORD >		TextIDVec;
//
//public:
//	virtual BOOL		TryReward( const DWORD dwContributionID, FLWSUser & User ) = 0;
//	const TextIDVec &	GetRewardTextIDList() const		{		return m_vecTextID;		}
//
//protected:
//	void				pushTextID( const DWORD dwTextID )		{		m_vecTextID.push_back( dwTextID );	}
//protected:
//	TextIDVec			m_vecTextID;
//};

#endif //__FLQUEST_INTERFACE_H__