#ifndef __FLCOOPERATIVE_CONTRIBUTIONS_H__
#define __FLCOOPERATIVE_CONTRIBUTIONS_H__

#include "../Common/post.h"
#include "../CommonDefine/FLTm.h"
#include "../CommonDefine/FLSingleton.h"
#include "../CommonDefine/FLStdContainer.h"

#include "FLQuestInterface.h"
#include "FLCC_Contribution.h"


class FLWUser;


#include <boost/noncopyable.hpp>

//------------------------------------------------- Cooperative donation object --------------------------------------------------//
namespace nsCooperativeContributions {

class FLCooperativeContributions : boost::noncopyable//, public FLSingleton< FLCooperativeContributions >
{
public:
	FLCooperativeContributions();
	virtual ~FLCooperativeContributions();

	static FLCooperativeContributions & GetInstance();

	void					Load( const BYTE * pBuffer, const int nBufferSize );
	FLContribution *		FindContribution( const DWORD nContributionID );	//Object for donation info and donated info

	void					TryReward_LoginUser( FLWSUser & User );				//Reward a single user : used at Login
	void					TryClean_ExpiredGlobalReward();						//Check reward period expiry and delete

	void					Send_ContributionInfo( FLWSUser & User );

	// Query
	BOOL					Query_GetContributedInfo( /*const FLContribution & contribution*/ );
	BOOL					Query_GetRanking( const u_long idPlayer, const FLContribution & contribution );
	BOOL					Query_TryWriteRewardInfo();

private:
	typedef					FLMap_DeleteSecond< DWORD/* ContributionID */, FLContribution * >	ContributionMap;

	ContributionMap			m_mapContribution;			// Donation condition & reward & donation info list
};

} //nsCooperativeContributions


inline static				nsCooperativeContributions::FLCooperativeContributions & COOPERATIVE_CONTRIBUTIONS()		
{		
	return nsCooperativeContributions::FLCooperativeContributions::GetInstance();		
}

#endif //__FLCOOPERATIVE_CONTRIBUTIONS_H__
