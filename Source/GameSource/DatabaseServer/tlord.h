#ifndef __TLORD_H__
#define	__TLORD_H__


#include <lord.h>
#include "dbcontroller.h"
#include <post.h>

////////////////////////////////////////////////////////////////////////////////
class CLController;
// Lord class for the Trans server
class CTLord
	: public CLord
{
public:
	// Request processing
	enum	{	eBeginCandidacy, eBeginVote, eEndVote, eAddDeposit, eSetPledge, eIncVote, eInit, eLEventCreate, eLEventInitialize, eLordSkillUse	};
public:
	CTLord();
	virtual	~CTLord();
	static	CTLord*	Instance( void );
	// Create collaborator object
	virtual	void	CreateColleagues( void );
	// Remove collaborator object
	virtual void	DestroyColleagues( void );
	// Restore all lord system collaborator objects
	BOOL	RestoreAll( void );
	// Restore lord variables
	BOOL	Restore( CQuery* pQuery );
	// Handler for lord operation requests
	void	Handler( LPDB_OVERLAPPED_PLUS pov, ULONG_PTR dwCompletionKey );
	// Tick
	void	OnTimer( void );
	// Request processing
	BOOL	PostRequest( int nQuery, BYTE* lpBuf = NULL, int nBufSize = 0, ULONG_PTR dwCompletionKey = 0 );
	virtual	CLController*	GetController( void )	{	return m_pController;	}
private:
	CLController*	m_pController;
};

////////////////////////////////////////////////////////////////////////////////
typedef	struct	_PostItemStruct
{
	int	nItem;
	DWORD dwKeepTime;
	_PostItemStruct() : nItem( 0 ), dwKeepTime( 0 )
	{
	}
}	PostItemStruct;

class CQuery;
// Election class for the Trans server
class CTElection :
	public IElection
{
public:
	CTElection( CLord* pLord );
	virtual	~CTElection();
	// Initialization and script loading
	BOOL	Initialize( const char* szFile );
	// Bid refund rate according to that user's rank
	float	GetRetRate( u_long idPlayer );
	// Set process enable/disable
	void	SetRun( BOOL bRun )		{	m_bRun	= bRun;		}
	// Is the current lord process running?
	BOOL	IsRunable( void )	{	return m_bRun;	}
	// Tick
	void	OnTimer( void );
	// Restore
	BOOL	Restore( CQuery* pQuery );

public:
	// Time
	static	CString	ttos( time_t t );
	static	time_t	stot( const char* sz );

protected:
	// Template method functions
	// Save and send the candidacy-start state
	virtual	BOOL	DoTestBeginCandidacy( void );
	// Return bids via mail
	virtual	void	DoReturnDeposit( void );
	// Save and send the voting-start state
	virtual	BOOL	DoTestBeginVote( int & nRequirement );
	// Save and send the voting-end state (set lord)
	virtual	BOOL	DoTestEndVote( u_long idPlayer );
	// Save lord bid and send result
	virtual	BOOL	DoTestAddDeposit( u_long idPlayer, __int64 iDeposit, time_t tCreate );
	virtual	void	DoAddDepositComplete( u_long idPlayer, __int64 iDeposit, time_t tCreate );
	// Save pledge settings and send result
	virtual	BOOL	DoTestSetPledge( u_long idPlayer, const char* szPledge );
	// Save vote and send result
	virtual	BOOL	DoTestIncVote( u_long idPlayer, u_long idElector );

private:
	// Load script
	BOOL	ReadIni( const char* szFile );
	// Pay out item by mail	- needs to be changed to a general-purpose function
	void	PostItem( u_long idPlayer, PostItemStruct & pi );
	// Return bids to candidates
	void	PostDepositToAllCandidate( void );
	// Pay the lord item by mail to the elected lord
	void	PostLordItems( u_long idLord );

private:
	// Whether the process is running
	BOOL	m_bRun;
};

// Lord skill for the Trans server
class CTLordSkill
	: public CLordSkill
{
public:
	CTLordSkill( CLord* pLord );
	virtual	~CTLordSkill();
	virtual	CLordSkillComponentExecutable*	CreateSkillComponent( int nType );	// template method
	// Restore
	BOOL	Restore( CQuery* pQuery );
	// Tick
	void	OnTimer( void );
};

////////////////////////////////////////////////////////////////////////////////
class CQuery;
// Lord event for the Trans server
class CLEvent : public ILordEvent
{
public:
	CLEvent( CLord* pLord );
	virtual	~CLEvent();
	// Restore
	BOOL	Restore( CQuery * pQuery );
	// Tick
	void	OnTimer( void );
protected:
	// Template method function
	// Save lord event addition and send result
	virtual	BOOL	DoTestAddComponent( CLEComponent* pComponent );
	// Apply lord event reset and send result
	virtual	BOOL	DoTestInitialize( void );
	// Decrease the duration of all lord events
	BOOL	DecrementAllComponentTick( void );
};

// Functor class for handling bid refunds
/*struct	PostDeposit :
	public unary_function< SPC, void >	{
	void operator() ( const SPC & lhs )	const;
	PostDeposit( CQuery* pQuery )	{	m_pQuery	= pQuery;	}
private:
	CQuery* m_pQuery;
};*/

////////////////////////////////////////////////////////////////////////////////
class CLordSkillComponentODBC;
// Class for serializing all lord-related processing
// Create a separate thread
// Create database access object
class CLController : public CDbController
{
public:
	CLController( CTLord* pLord );
	virtual	~CLController();

	// Restore
	BOOL	Restore( void );
	// Save candidacy-start state
	BOOL	BeginCandidacy( void );
	// Save voting-start state
	int		BeginVote( void );
	// Save voting-end state
	BOOL	EndVote( u_long idPlayer );
	// Save lord bid
	BOOL	AddDeposit( u_long idPlayer, __int64 iDeposit, time_t tCreate );
	// Save pledge settings
	BOOL	SetPledge( u_long idPlayer, const char* szPledge );
	// Save vote
	BOOL	IncVote( u_long idPlayer, u_long idElector );
	// Save lord event creation
	BOOL	AddLEComponent( CLEComponent* pComponent );
	// Save lord event reset
	BOOL	InitializeLEvent( void );
	// Save lord skill cooldown
	BOOL	UpdateLordSkillTick( CLordSkillComponent* pSkill, int nTick );
	// Save lord event duration
	BOOL	UpdateLordEventTick( CLEComponent* pComponent );
	// Delegate processing to m_pLord
	virtual	void	Handler( LPDB_OVERLAPPED_PLUS pov, ULONG_PTR dwCompletionKey );
	// Delegate processing to m_pLord
	virtual	void	OnTimer( void ); 

private:
	CTLord*	m_pLord;	// Lord object
};


#endif	// __TLORD_H__
