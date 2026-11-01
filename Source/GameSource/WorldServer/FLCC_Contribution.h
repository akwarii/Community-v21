#ifndef __FLCONTRIBUTION_H__
#define __FLCONTRIBUTION_H__


#include "../CommonDefine/FLTm.h"
#include "../CommonDefine/FLStdContainer.h"
#include "../Common/post.h"
#include "FLQuestInterface.h"

#include <boost/noncopyable.hpp>

namespace nsCooperativeContributions
{

// Donation condition // Reward // Donated info
class FLContribution : boost::noncopyable
{
public:
	FLContribution( const DWORD dwContributionID );
	virtual ~FLContribution();

	//BOOL					HasEndCondition( const E_CONTRIBUTION_KIND eContributionKind, const DWORD dwIndexOfKind );
	IGlobalEndCondition *	GetGlobalEndCondition();
	IGlobalEndCondition *	GetGlobalEndCondition( const E_CONTRIBUTION_KIND eContributionKind, const DWORD dwIndexOfKind );	//Code from when the original design required that multiple conditions could be included

	void					TryRewardAllUser();								// Reward for all users

	BOOL					IsBeginCondition( FLWSUser & User ) const;		// Is the donation condition met?
	BOOL					IsComplete();									// Is the donation complete?

	BOOL					IsEventPeriod() const;							// Is it the event period?
	BOOL					IsExpired() const;								// Has the event expired?

	//void\t\t\t\t\tQuery_TryRewardItem();\t\t\t\t\t\t\t// Due to DB limits, completion of the donation cannot be checked, so it must be attempted every time it completes
	//bool					IsValid_EndCond() const;

//private:
//	void					tryRewardOneUser( FLWSUser & User );

public:
	typedef					FLVector_autoDelete< IUserBeginCondition * >	UserBeginConditionVec;
	typedef					FLVector_autoDelete< IUserReward * >			UserRewardVec;
	//typedef					FLVector_autoDelete< IUserRewards * >			UserRewardsVec;
	typedef					FLVector_autoDelete< IGlobalReward * >			GlobalRewardVec;
	typedef					FLVector_autoDelete< IGlobalEndCondition * >	GlobalConditionVec;			

public:
	// id
	DWORD					m_dwID;

	DWORD					m_dwDescription_TextID;
	DWORD					m_dwEndCond_TextID;

	BOOL					m_bRewarded;

	FLTm					m_tmStartDate;
	FLTm					m_tmEndDate;

	UserBeginConditionVec	m_vecBeginCondition_User;
	UserRewardVec			m_vecReward_User;
	//UserRewardsVec			m_vecRewards_User;
	GlobalRewardVec			m_vecReward_Global;
	GlobalConditionVec		m_vecGlobalCondition;
};


} /* nsCooperativeContributions */
//-------------------------------------------------------------------------------------------------------------------//


#endif //__FLCONTRIBUTION_H__