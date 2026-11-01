#ifndef __RT_MESSENGER_H__
#define	__RT_MESSENGER_H__


#include <network/FLAr.h>

#define FRS_ONLINE		0	// Default : in game
#define FRS_OFFLINE		1	// Auto : logged off
#define FRS_BLOCK	2	// Set : blocked
#define FRS_ABSENT	3	// Set : away
#define FRS_HARDPLAY	4	// Set : leveling
#define FRS_EAT		5	// Set : eating
#define FRS_REST	6	// Set : resting
#define FRS_MOVE	7	// Set : moving
#define FRS_DIE		8	// Auto : dead
#define FRS_DANGER		9	// Auto : danger
#define FRS_OFFLINEBLOCK	10
#define	FRS_AUTOABSENT		11	// Auto : automatic away\t
#define MAX_FRIENDSTAT		12	// Max value

#define MAX_FRIEND		200 // Max friend registration count


typedef struct	_Friend
{
	BOOL	bBlock;
	DWORD	dwState;
	_Friend()
	{
		bBlock	= FALSE;
		dwState		= 0;
	}
}	Friend;

class CRTMessenger	: public	std::map<u_long, Friend>
{
public:
	CRTMessenger();
	virtual	~CRTMessenger();
//
//	void	SetFriend( u_long idFriend, BOOL bBlock, DWORD dwState );
	void	SetFriend( u_long idFriend, Friend * pFriend );
	void	RemoveFriend( u_long idFriend )		{	erase( idFriend );	}
	Friend*	GetFriend( u_long idFriend );

	void	SetBlock( u_long idFriend, BOOL bBlock );
	BOOL	IsBlock( u_long idFriend );

	DWORD	GetState( void )	{	return m_dwState;	}
	void	SetState( DWORD dwState )	{	m_dwState	= dwState;	}

//	void	Serialize( CAr & ar );
	int	Serialize( CAr & ar );

	virtual	CRTMessenger &	CRTMessenger::operator =( CRTMessenger & rRTMessenger );
private:
	DWORD	m_dwState;
};

#endif	// __RT_MESSENGER_H__
