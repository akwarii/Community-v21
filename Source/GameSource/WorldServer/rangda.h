#ifndef __RANGDA_H__
#define	__RANGDA_H__

// Structure representing a location where a random event monster appears
typedef	struct	_RANGDA_POS
{
	DWORD	dwWorldId;	// World identifier of the place where it can appear
	D3DXVECTOR3 vPos;	// Coordinates of the place where it can appear
}	RANGDA_POS,	*PRANGDA_POS;

typedef	std::vector<RANGDA_POS>	VRP;
// Class that controls a single random event monster
class CRangda
{
public:
	CRangda( DWORD dwMonster );
	CRangda( DWORD dwMonster, int nInterval, int nReplace, BOOL bActiveAttack );
	virtual	~CRangda();
	void	AddPos( const RANGDA_POS & vPos );	// Add coordinates
	void	OnTimer();	// Tick processing
	void	SetInterval( int nInterval )	{	m_nInterval	= nInterval;	}	// Set respawn interval
	void	SetReplace( int nReplace )	{	m_nReplace	= nReplace;		}	// Set move interval
	void	SetActiveAttack( BOOL bActiveAttack )	{	m_bActiveAttack		= bActiveAttack;	}	// Set whether aggressive

private:
	RANGDA_POS	GetRandomPos( void );	// Return random coordinates
	void	SetObj( OBJID objid );		// Set real object
	BOOL	HavetoGenerate( void );		// Is the respawn condition met?
	BOOL	HavetoReplace( void );		// Is the move condition met?
	void	CreateMonster( void );	// Create real object
	BOOL	IsDamaged( CMover* pMonster );	// Is it wounded?
	void	ProcessReplace( CMover* pMonster );		// Move processing
	void	ProcessGenerate( void );	// Respawn processing
	CMover*		GetMonster( void );		// Return real object
private:
	const DWORD	m_dwMonster;	// Identifier of the monster type to create
	int		m_nInterval;	// Respawn interval
	int		m_nReplace;		// Move interval
	BOOL	m_bActiveAttack;	// Whether aggressive
	VRP	m_vvPos;	// Set of coordinates where it can appear
	int		m_nGenerateCountdown;	// Respawn wait time, decreases by 1 per tick
	int		m_nReplaceCountdown;	// Move wait time, decreases by 1 per tick
	BOOL	m_bReplaceable;		// Movable flag
	int		m_nOldPos;		// Previous coordinates
	OBJID	m_objid;	// Real object identifier
};

typedef	std::vector<CRangda*>	VR;
// Control class for all random event monsters
class CRangdaController
{
public:
	virtual	~CRangdaController();
	static	CRangdaController*	Instance( void );
	void	AddRangda( CRangda* pRangda );	// Add random event monster
	void	OnTimer( void );	// Tick
	BOOL	LoadScript( const char* szFile );
private:
	CRangdaController();
private:
	VR	m_vRangda;
};
#endif	// __RANGDA_H__
