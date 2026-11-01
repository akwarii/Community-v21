#ifndef __PET_H__
#define	__PET_H__

#ifdef __CLIENT
#include "..\AIInterface\AIInterface.h"
#endif	// __CLIENT

//////////////////////////////////////////////////////////////////////////
//	BEGINTEST100913
//#include "defineItem.h"
//	ENDTEST100913
//////////////////////////////////////////////////////////////////////////

// Wouldn't it be fine for the client to just move them separately?
// In that case, (transmission and processing become lighter, which is an advantage.)
	// The server only needs pet data objects,
	// and the client only needs to create a CMover object that holds the CPet data.

enum	PETLEVEL	{	PL_EGG,	PL_D,	PL_C,	PL_B,	PL_A,	PL_S,	PL_MAX,	};

const BYTE MAX_PET_AVAIL_LEVEL	= 9;
#define	MAX_ADD_LIFE	5

typedef	struct	_FEEDENERGY
{
	DWORD	dwCostMin;
	DWORD	dwCostMax;
	WORD	wEnergyMin;
	WORD	wEnergyMax;
}	FEEDENERGY,	*PFEEDENERGY;

typedef struct	_PETPENALTY
{
	FLOAT	fExp;
	WORD	wEnergy;
	_PETPENALTY()
	{
		fExp	= 0.0f;
		wEnergy	= 0;
	}
}	PETPENALTY, *PPETPENALTY;

#define	MAX_PET_SHAPE	3
typedef	struct	_PETAVAILPARAM
{
	DWORD	dwDstParam;		// Stat increase parameter
	DWORD	m_anParam[MAX_PET_AVAIL_LEVEL];		// Stat increase value
	DWORD	m_dwItemId;	// Pet item
	DWORD	m_adwIndex[MAX_PET_SHAPE];	// Pet object appearance
	DWORD	m_dwProbability;	// Hatch chance
}	PETAVAILPARAM, *PPETAVAILPARAM;

class CPetProperty
{
public:
	CPetProperty();
	virtual	~CPetProperty();

	PPETAVAILPARAM	GetAvailParam( BYTE nKind );	// Added healing attribute
	BYTE	GetLevelupAvailLevel( BYTE wLevel );		// Stat level raised on level up (arbitrary)
	WORD	GetFeedEnergy( DWORD dwCost, int nIndex = 0 );		// Food creation by price (arbitrary)
	DWORD	GetIncrementExp( BYTE nLevel );	// Experience gained per minute
	WORD	GetMaxEnergy( BYTE nLevel );
	WORD	GetAddLife( void );		// Life added by lifespan recovery amount

	LPDWORD		GetLevelupAvailLevelProbabilityPtr( void )	{	return &m_adwLevelupAvailLevelProbability[0][0];	}
	LPBYTE	GetLevelupAvailLevelMaxPtr( void )		{	return m_anLevelupAvailLevelMax;	}
	std::vector<WORD>*	GetAddLifeProbabilityPtr( void )	{	return &m_awAddLifeProbability;		}

	static	CPetProperty*	GetInstance( void );
	BOOL	LoadScript( LPCTSTR szFile );
	BYTE	Hatch( void );
	PPETPENALTY		GetPenalty( BYTE nLevel );
private:
	PETAVAILPARAM	m_aPetAvailParam[PK_MAX];
	BYTE	m_anLevelupAvailLevelMax[PL_MAX];
	DWORD	m_adwLevelupAvailLevelProbability[PL_MAX][MAX_PET_AVAIL_LEVEL];	// Chance
	std::vector<FEEDENERGY>	m_aFeedEnergy[2];	// Amount of food by loot price when making food
	DWORD	m_adwIncrementExp[PL_MAX];		// Experience gained per minute
	WORD	m_awMaxEnergy[PL_MAX];
	std::vector<WORD>	m_awAddLifeProbability;

	PETPENALTY	m_aPenalty[PL_MAX];
};

#define	MAX_PET_LIFE	99
#define	MAX_PET_EGG_EXP		(DWORD)50000
#define	MAX_PET_EXP		(DWORD)100000

#define	PF_PET	0
#define	PF_PET_LEVEL_UP	1
#define	PF_PET_LEVEL_DOWN	2
#define	PF_PET_GET_AVAIL	3

#define	PETLOGTYPE_CALL	0
#define	PETLOGTYPE_LEVELUP	1
#define	PETLOGTYPE_RELEASE	2
#define	PETLOGTYPE_DEATH		4
#define	PETLOGTYPE_FEED	5
#define	PETLOGTYPE_MIRACLE	6
#define	PETLOGTYPE_MISTAKE	7
#define	PETLOGTYPE_LIFE	8

//sun: ?, __PET_1024
#define	MAX_PET_NAME_FMT	33	// 16 * 2 + 1
#define	MAX_PET_NAME	17	// 8 Korean characters
#define MAX_PET_KIND	7

class CPet
{
public:
//	Constructions
	CPet();
	virtual	~CPet();

//	Operations
	void	Serialize( CAr & ar );

//	Attributions
	void	SetAvailLevel( BYTE nLevel, BYTE nAvailLevel );

	DWORD	GetIndex( void );
	BYTE	GetAvailLevel( BYTE nLevel );
	LPBYTE	GetAvailLevel( void )	{	return m_anAvailLevel;	}

	void	GetAvailDestParam( DWORD & dwDestParam, int & nParam );
	BYTE	GetKind( void )	{	return m_nKind;	}
	void	SetKind( BYTE nKind )	{	m_nKind	= nKind;	}
	BYTE	GetLevel( void )	{	return m_nLevel;	}
	void	IncLevel( void )		{	m_nLevel++;	}
	void	SetLevel( BYTE nLevel )	{	m_nLevel	= nLevel;	}
	DWORD	GetExp( void )	{	return m_dwExp;		}
	void	SetExp( DWORD dwExp );
	WORD	GetLife( void );
	void	SetLife( WORD wLife )	{	m_wLife	= wLife;	}
	WORD	GetEnergy( void )	{	return m_wEnergy;	}
	void	SetEnergy( WORD wEnergy );
	WORD	GetMaxEnergy( void )	{	return CPetProperty::GetInstance()->GetMaxEnergy( m_nLevel );	}
	int		GetEnergyPercent( void )	{	return GetEnergy() * 100 / GetMaxEnergy();	}
	int		GetExpPercent( void )	{	return( GetExp() * 100 / GetMaxExp() );		}
	int		GetMaxExp( void )	;//{	return ( m_nLevel == PL_EGG? MAX_PET_EGG_EXP: MAX_PET_EXP );	}
//sun: ?, __PET_1024
	void	SetName( const char* szName );
	const char*	GetName()	{	return m_szName;	}
	BOOL	HasName()	{	return strlen( m_szName ) > 0;	}

	void	InitEgg( void );
	DWORD	GetItemId( void )
		{
			if( m_nLevel == PL_EGG )
			{
				return	( ITEM_INDEX( 21029, II_PET_EGG ) );
			}

			return	( CPetProperty::GetInstance()->GetAvailParam( m_nKind )->m_dwItemId );
		}
	DWORD	GetKind ( DWORD	dwItemId )		// Get the pet type by item index.
	{
		for ( int i = 0; i < MAX_PET_KIND; i++ )
		{
			if ( CPetProperty::GetInstance()->GetAvailParam(i)->m_dwItemId == dwItemId )
				return i;
		}
		return -1;
	}
	CPet&	operator=( CPet & pet );

#ifdef __ENCHANT_BARUNA16
	void						InitNPC();
#endif //__ENCHANT_BARUNA16

private:
	BYTE	m_nKind;	// Type : 0~6
	BYTE	m_nLevel;	// Level : e\t\t// e = 0, d = 1, c = 2, b = 3, a = 4, s = 5
	DWORD	m_dwExp;	// Experience : 0
	WORD	m_wEnergy;		// Energy : 0
	WORD	m_wLife;	// Life :  0 ~ 99\t// Default : 1\t// Object removed on death when life is 0
	BYTE	m_anAvailLevel[PL_MAX];	// Stats
//sun: ?, __PET_1024
	char	m_szName[MAX_PET_NAME];
};

#ifdef __CLIENT

class CAIEgg: public CAIInterface
{
private:
	OBJID m_idOwner;	// Master
	int		m_nState;	// Current state.
	void MoveToDst(	OBJID idTarget );
	void MoveToDst(	D3DXVECTOR3 vDst );
	BOOL  MoveProcessIdle( const AIMSG & msg );
	BOOL  MoveProcessRage( const AIMSG & msg );
	void Init( void );
	void Destroy( void );
public:
	CAIEgg( CObj* pObj, OBJID idOwner );
	virtual ~CAIEgg();

	virtual void InitAI();
	virtual BOOL IsIdleMode();

	int		GetState( void )	{	return m_nState;	}
	OBJID	GetOwnerId( void )	{	return m_idOwner;	}

	BOOL	StateInit( const AIMSG & msg );
	BOOL	StateIdle( const AIMSG & msg );
	BOOL	StateRage( const AIMSG & msg );

	DECLARE_AISTATE( CAIEgg )
};
#endif	// __CLIENT


// Individual item element needed for conversion
typedef	struct	_TransformStuffComponent
{
	DWORD	dwItemObjID;
	int		nNum;
	_TransformStuffComponent()
	{
		dwItemObjID	= NULL_ID;
		nNum		= 0;
	}
	_TransformStuffComponent( DWORD dwItemObjID, int nNum )
	{
		this->dwItemObjID	= dwItemObjID;
		this->nNum			= nNum;
	}
}	TransformStuffComponent, *PTransformStuffComponent;
typedef	std::vector<TransformStuffComponent>	VTSC;

// Set of items needed for conversion
class CTransformStuff
{
public:
	CTransformStuff();
	CTransformStuff( int nTransform );
	virtual	~CTransformStuff();
	void	AddComponent( DWORD dwItemObjID, int nNum );		// Add required item element
	virtual	void	Serialize( CAr & ar );
	int		GetTransform( void )		{	return m_nTransform;	}	// Return conversion type
	size_t	GetSize( void )		{	return m_vComponents.size();		}
	TransformStuffComponent*	GetComponent( int i )	{	return &m_vComponents.at( i );	}
private:
	int	m_nTransform;	// Conversion type
	VTSC	m_vComponents;	// Required item set
};

#ifdef __WORLDSERVER
class ITransformer
{
protected:
	ITransformer()	{}
public:
	virtual	~ITransformer()	= 0;
	static	ITransformer*	Transformer( int nTransform );
	virtual	BOOL	IsValidStuff( FLWSUser* pUser, CTransformStuff & stuff );
	// Convert the user's items
	void	Transform( FLWSUser* pUser, CTransformStuff& stuff );
	// Remove conversion materials from the user
	void	RemoveItem( FLWSUser* pUser, CTransformStuff& stuff );
	// Create the conversion result item for the user
	bool	CreateItem( FLWSUser* pUser, CTransformStuff& stuff );
};

// Egg conversion class
class CTransformerEgg
	: public ITransformer
{
public:
	CTransformerEgg();
	virtual	~CTransformerEgg();
	virtual	BOOL	IsValidStuff( FLWSUser* pUser, CTransformStuff & stuff );
	static	CTransformerEgg*	Instance( void );
};

// Conversion result item element
// Use a modified prototype pattern
typedef	struct _TransformItemElement
{
	FLItemElem*	pItem;	// Conversion result item
	int		nProb;	// Chance
	_TransformItemElement( FLItemElem* pItem, int nProb )
	{
		this->pItem	= pItem;
		this->nProb	= nProb;
	}
}	TransformItemElement;

typedef	std::vector<TransformItemElement>	VTIE;

// An element representing one specific conversion
class CTransformItemComponent
{
private:
	enum	{	eMaxProb	= 1000000	};
public:
	CTransformItemComponent( int nTransform );
	virtual	~CTransformItemComponent();
	void	Clear( void );
	void	AddElement( TransformItemElement element );
	void	AdjustmentProbability( TransformItemElement & element );
	FLItemElem*	GetItem( void );
	void	SetStuffSize( u_int nStuffSize )	{	m_nStuffSize	= nStuffSize;	}
	u_int	GetStuffSize( void )	{	return m_nStuffSize;	}
	int		GetTransform( void )	{	return m_nTransform;	}
private:
	const	int		m_nTransform;
	u_int	m_nStuffSize;
	int		m_nTotalProb;
	VTIE	m_vTransformItemElements;
};

typedef	std::map<int, CTransformItemComponent*>	MPTIC;
// Manages all conversions
class CTransformItemProperty
{
public:
	CTransformItemProperty();
	virtual	~CTransformItemProperty();
	static	CTransformItemProperty*	Instance( void );
	void	AddComponent( CTransformItemComponent* pComponent );
	u_int	GetStuffSize( int nTransform );
	FLItemElem*	GetItem( int nTransform );
	BOOL	LoadScript( const char* szFile );
	FLItemElem*	CreateItemGeneric( CScript& s );
	FLItemElem*	CreateItemPet( CScript& s );
private:
	CTransformItemComponent* GetComponent( int nTransform );
private:
	MPTIC	m_mapComponents;
};

#endif	// __WORLDSERVER


#endif	// __PET_H__
