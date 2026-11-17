#include "StdAfx.h"
#include "pet.h"
#include "FLTable.h"

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
//sun: 12, Pet awakening
#endif	// __WORLDSERVER

#include "xUtil.h"

//sun: 9, 9-10th pet

const	int		nDefaultLife	= 1;

CPetProperty::CPetProperty()
{
	memset( m_aPetAvailParam, 0, sizeof(m_aPetAvailParam) );
	memset( m_anLevelupAvailLevelMax, 0, sizeof(m_anLevelupAvailLevelMax) );
	memset( m_adwLevelupAvailLevelProbability, 0, sizeof(m_adwLevelupAvailLevelProbability) );
	memset( m_adwIncrementExp, 0, sizeof(m_adwIncrementExp) );
	memset( m_awMaxEnergy, 0, sizeof(m_awMaxEnergy) );
	memset( m_aPenalty, 0, sizeof(m_aPenalty) );
}

CPetProperty::~CPetProperty()
{
	m_aFeedEnergy[0].clear();
	m_aFeedEnergy[1].clear();
	m_awAddLifeProbability.clear();
}

PPETPENALTY CPetProperty::GetPenalty( BYTE nLevel )
{
	if( nLevel >= PL_MAX )
		return NULL;
	return &m_aPenalty[nLevel];
}

PPETAVAILPARAM	CPetProperty::GetAvailParam( BYTE nKind )
{
	if( nKind >= PK_TIGER && nKind < PK_MAX )
		return &m_aPetAvailParam[nKind];
	return NULL;
}

BYTE	CPetProperty::GetLevelupAvailLevel( BYTE wLevel )
{
	DWORD dwTotal	= 0;
	DWORD dwRandom	= xRandom( 1, 10001 );	// 1 ~ 10000
	for( BYTE i = 0; i <= m_anLevelupAvailLevelMax[wLevel]; i++ )
	{
		dwTotal		+= m_adwLevelupAvailLevelProbability[wLevel][i];
		if(  dwTotal >= dwRandom )
			return i + 1;
	}
	return 0;
}

WORD	CPetProperty::GetFeedEnergy( DWORD dwCost, int nIndex )
{
	if( nIndex < 0 || nIndex > 1 )
		return 0;

	std::vector<FEEDENERGY>* pArr	= &m_aFeedEnergy[nIndex];
	for( std::vector<FEEDENERGY>::iterator i = pArr->begin(); i != pArr->end(); ++i )
	{
		if( dwCost >= i->dwCostMin && dwCost <= i->dwCostMax )
			return (WORD)xRandom( i->wEnergyMin, i->wEnergyMax + 1 );	// wEnergyMin ~ wEnergyMax
	}
	return 0;
}

BYTE	CPetProperty::Hatch( void )
{
	DWORD dwTotal	= 0;
	DWORD dwRandom	= xRandom( 1, 10001 );	// 1 - 10000
	for( BYTE i = 0; i < PK_MAX; i++ )
	{
		dwTotal	+= m_aPetAvailParam[i].m_dwProbability;
		if( dwTotal >= dwRandom )
			return i;
	}
	return 0;	// error
}

DWORD	CPetProperty::GetIncrementExp( BYTE nLevel )
{
	if( nLevel >= PL_D && nLevel <= PL_A )
		return m_adwIncrementExp[nLevel-1];
	return 0;
}

WORD CPetProperty::GetMaxEnergy( BYTE nLevel )
{
	if( nLevel >= PL_D && nLevel <= PL_S )
		return m_awMaxEnergy[nLevel-1];
	return 1;	// Prevent division by zero
}

WORD CPetProperty::GetAddLife( void )
{
	DWORD dwTotal	= 0;
	DWORD dwRandom	= xRandom( 1, 101 );	// 1 ~ 100
	for( DWORD i = 0; i < m_awAddLifeProbability.size(); i++ )
	{
		dwTotal	+= m_awAddLifeProbability.at( i );
		if( dwTotal >= dwRandom )
			return	( (WORD)( i + 1 ) );
	}
	return 1;
}

CPetProperty* CPetProperty::GetInstance( void )
{
	static	CPetProperty	sPetProperty;
	return &sPetProperty;
}

BOOL CPetProperty::LoadScript()
{
	FLTable kAvail;
	if( kAvail.Load( "Pet/Abilities.csv", { { "kind", FLColumn::SYMBOL, FLColumn::UNIQUE, "PK_" }, { "dst", FLColumn::SYMBOL, FLColumn::REQUIRED, "DST_" },
		{ "level1", FLColumn::INT }, { "level2", FLColumn::INT }, { "level3", FLColumn::INT }, { "level4", FLColumn::INT }, { "level5", FLColumn::INT },
		{ "level6", FLColumn::INT }, { "level7", FLColumn::INT }, { "level8", FLColumn::INT }, { "level9", FLColumn::INT },
		{ "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "mover1", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "mover2", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" },
		{ "mover3", FLColumn::SYMBOL, FLColumn::REQUIRED, "MI_" }, { "hatch_prob_10k", FLColumn::INT } } ) == false )
		return FALSE;
	static const char* s_aszLevel[ MAX_PET_AVAIL_LEVEL ]	= { "level1", "level2", "level3", "level4", "level5", "level6", "level7", "level8", "level9" };
	for( const FLRow& kRow : kAvail )
	{
		const int nKind	= kRow.Symbol( "kind" );
		if( nKind < 0 || nKind >= PK_MAX )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Pet/Abilities.csv row %d: kind %d is not a pet kind (0 ... %d) ]" ), (int)kRow.Index() + 1, nKind, PK_MAX - 1 );
			return FALSE;
		}
		m_aPetAvailParam[ nKind ].dwDstParam	= kRow.Symbol( "dst" );
		for( int i = 0; i < MAX_PET_AVAIL_LEVEL; i++ )
			m_aPetAvailParam[ nKind ].m_anParam[ i ]	= kRow.Int( s_aszLevel[ i ] );
		m_aPetAvailParam[ nKind ].m_dwItemId		= kRow.Symbol( "item" );
		m_aPetAvailParam[ nKind ].m_adwIndex[ 0 ]	= kRow.Symbol( "mover1" );
		m_aPetAvailParam[ nKind ].m_adwIndex[ 1 ]	= kRow.Symbol( "mover2" );
		m_aPetAvailParam[ nKind ].m_adwIndex[ 2 ]	= kRow.Symbol( "mover3" );
		m_aPetAvailParam[ nKind ].m_dwProbability	= kRow.Int( "hatch_prob_10k" );
	}

	FLTable kFeed;
	if( kFeed.Load( "Pet/FeedEnergy.csv", { { "kind", FLColumn::INT }, { "cost_min", FLColumn::UINT }, { "cost_max", FLColumn::UINT },
		{ "energy_min", FLColumn::INT }, { "energy_max", FLColumn::INT } } ) == false )
		return FALSE;
	for( const FLRow& kRow : kFeed )
	{
		const int nIndex	= kRow.Int( "kind" );
		if( nIndex < 0 || nIndex > 1 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Pet/FeedEnergy.csv row %d: kind %d is not 0 or 1 ]" ), (int)kRow.Index() + 1, nIndex );
			return FALSE;
		}
		FEEDENERGY	fe;
		fe.dwCostMin	= kRow.UInt( "cost_min" );
		fe.dwCostMax	= kRow.UInt( "cost_max" );
		fe.wEnergyMin	= static_cast< WORD >( kRow.Int( "energy_min" ) );
		fe.wEnergyMax	= static_cast< WORD >( kRow.Int( "energy_max" ) );
		m_aFeedEnergy[ nIndex ].push_back( fe );
	}

	// D, C, B, A, S: the arrays count from the first pet level (PL_D), the penalty from PL_EGG
	FLTable kLevel;
	if( kLevel.Load( "Pet/Levels.csv", { { "level", FLColumn::STRING, FLColumn::UNIQUE }, { "increment_exp", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "max_energy", FLColumn::INT },
		{ "penalty_exp", FLColumn::FLOAT }, { "penalty_energy", FLColumn::INT } } ) == false )
		return FALSE;
	static const char* s_aszPetLevel[]	= { "D", "C", "B", "A", "S" };
	for( const FLRow& kRow : kLevel )
	{
		int nLevel	= -1;
		for( int i = 0; i < 5; ++i )
		{
			if( kRow.String( "level" ) == s_aszPetLevel[ i ] )
				nLevel	= i;
		}
		if( nLevel < 0 )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Pet/Levels.csv row %d: level %s is not D, C, B, A or S ]" ), (int)kRow.Index() + 1, kRow.String( "level" ).c_str() );
			return FALSE;
		}
		m_adwIncrementExp[ nLevel ]					= kRow.Int( "increment_exp" );
		m_awMaxEnergy[ nLevel ]						= static_cast< WORD >( kRow.Int( "max_energy" ) );
		m_aPenalty[ PL_D + nLevel ].fExp			= kRow.Float( "penalty_exp" );
		m_aPenalty[ PL_D + nLevel ].wEnergy			= static_cast< WORD >( kRow.Int( "penalty_energy" ) );
	}


	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////

CPet::CPet()
{
	m_nKind	= 0;
	m_nLevel	= PL_EGG;
	m_dwExp	= 0;
	m_wEnergy	= 0;
	m_wLife	= 0;
	memset( m_anAvailLevel, 0, sizeof(m_anAvailLevel) );

	m_szName[0]	= '\0';	//sun: ?, __PET_1024
}

CPet::~CPet()
{
}

void CPet::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << m_nKind;
		ar << m_nLevel;
		ar << m_dwExp;
		ar << m_wEnergy;
		ar << m_wLife;
		ar.Write( (const void*)m_anAvailLevel, sizeof(BYTE) * PL_MAX );

		ar.WriteString( m_szName );	//sun: ?, __PET_1024
	}
	else
	{
		ar >> m_nKind;
		ar >> m_nLevel;
		ar >> m_dwExp;
		ar >> m_wEnergy;
		ar >> m_wLife;
		ar.Read( (void *)m_anAvailLevel, sizeof(BYTE) * PL_MAX );

		ar.ReadString( m_szName, _countof( m_szName ) );	//sun: ?, __PET_1024
	}
}

void CPet::SetEnergy( WORD wEnergy )
{
#ifdef __DBSERVER
	m_wEnergy	= wEnergy;		// The trans server does not read the Character/Pet_*.csv tables.
#else	// __DBSERVER
	WORD wMaxEnergy		= GetMaxEnergy();
	m_wEnergy	= wEnergy > wMaxEnergy? wMaxEnergy: wEnergy;
#endif	// __DBSERVER
}

void CPet::SetExp( DWORD dwExp )
{
	m_dwExp		= dwExp > (DWORD)( GetMaxExp() ) ? GetMaxExp(): dwExp;
}

WORD CPet::GetLife( void )
{
	return ( m_nLevel == PL_EGG )? 0: m_wLife;
}

void CPet::SetAvailLevel( BYTE nLevel,  BYTE nAvailLevel )
{
	if( nLevel >= PL_D && nLevel <= PL_S )
		m_anAvailLevel[nLevel-1]	= nAvailLevel;
}

BYTE CPet::GetAvailLevel( BYTE nLevel )
{
	if( nLevel >= PL_D && nLevel <= PL_S )
		return m_anAvailLevel[nLevel-1];
	return 0;
}

#ifdef _DEBUG
#include "defineAttribute.h"
#endif	// _DEBUG

void CPet::GetAvailDestParam( DWORD & dwDestParam, int & nParam )
{
	dwDestParam	= nParam	= 0;
	PPETAVAILPARAM pAvailParam	= CPetProperty::GetInstance()->GetAvailParam( m_nKind );
	if( pAvailParam )
	{
		dwDestParam	= pAvailParam->dwDstParam;
		for( int i = PL_D; i <= m_nLevel; i++ )
			nParam += pAvailParam->m_anParam[m_anAvailLevel[i-1] - 1];
	}
}

DWORD CPet::GetIndex( void )
{
	PPETAVAILPARAM pPetAvailParam	= CPetProperty::GetInstance()->GetAvailParam( m_nKind );
	if( m_nLevel == PL_EGG )
		return OBJECT_INDEX( 731, MI_PET_EGG );
	else if( m_nLevel > PL_EGG && m_nLevel < PL_B )
		return pPetAvailParam->m_adwIndex[0];
	else if( m_nLevel < PL_S )
		return pPetAvailParam->m_adwIndex[1];
	else
		return pPetAvailParam->m_adwIndex[2];
}


int CPet::GetMaxExp( void )
{
	int nMaxExp					= MAX_PET_EXP;
	if( m_nLevel == PL_EGG )
	{
		nMaxExp					= MAX_PET_EGG_EXP;
	}
#if defined __WORLDSERVER && defined __ENCHANT_BARUNA16
	if( m_nKind == PK_NPC )
	{
		nMaxExp					= INT_MAX;
	}
#endif	//__ENCHANT_BARUNA16

	return nMaxExp;
}

void CPet::InitEgg( void )
{
	SetLife( nDefaultLife );
	SetEnergy( GetMaxEnergy() );
}

CPet& CPet::operator=( CPet& pet )
{
	m_nKind		= pet.GetKind();
	m_nLevel	= pet.GetLevel();
	m_dwExp		= pet.GetExp();
	m_wEnergy	= pet.GetEnergy();
	m_wLife		= pet.GetLife();
	memcpy( m_anAvailLevel, pet.m_anAvailLevel, sizeof(BYTE) * PL_MAX );

	FLStrcpy( m_szName, _countof( m_szName ), pet.GetName() );	//sun: ?, __PET_1024
	return *this;
}

#ifdef __ENCHANT_BARUNA16
void		CPet::InitNPC()
{
	m_nKind			= PK_NPC;
	m_nLevel			= 1;
	m_dwExp			= 0;
	m_wEnergy		= 0;					//Not used
	m_wLife				= 0;					//Not used
	//m_anAvailLevel	= Not used
	//m_szName								//Owner name + npc name?
}
#endif //__ENCHANT_BARUNA16















#ifdef __CLIENT
enum
{
	STATE_INIT	= 1,
	STATE_IDLE,
	STATE_RAGE
};

BEGIN_AISTATE_MAP( CAIEgg, CAIInterface )

	ON_STATE( STATE_INIT, StateInit )
	ON_STATE( STATE_IDLE, StateIdle )
	ON_STATE( STATE_RAGE, StateRage )

END_AISTATE_MAP()

#define		PETSTATE_IDLE		0
#define		PETSTATE_TRACE		1

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
CAIEgg::CAIEgg( CObj* pObj, OBJID idOwner ) : CAIInterface( pObj )
{
	Init();
	m_idOwner	= idOwner;
}

CAIEgg::~CAIEgg()
{
	Destroy();
}

void CAIEgg::Init( void )
{
	m_idOwner = NULL_ID;
	m_nState = PETSTATE_IDLE;
}

BOOL CAIEgg::IsIdleMode()
{
	return ( m_nState == PETSTATE_IDLE ) ? TRUE : FALSE;
}

void CAIEgg::Destroy( void )
{
	Init();
}

void CAIEgg::InitAI()
{
	PostAIMsg( AIMSG_SETSTATE, STATE_IDLE );
}

void CAIEgg::MoveToDst(	D3DXVECTOR3 vDst )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	pMover->SetDestPos( vDst, true, FALSE );
}

void CAIEgg::MoveToDst(	OBJID idTarget )
{
	CMover* pMover = GetMover();
	if( pMover->GetDestId() == idTarget )
		return;
	pMover->SetDestObj( idTarget );
}

BOOL CAIEgg::StateInit( const AIMSG & msg )
{
	return TRUE;
}

BOOL CAIEgg::MoveProcessIdle( const AIMSG & msg )
{

	CMover *pMover = GetMover();
	CMover *pOwner = prj.GetMover( m_idOwner );
	CWorld *pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();

	// Do not perform movement processing when in damage state or dead
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

	// When the distance from the master grows, it runs toward the master.
	if( m_nState == PETSTATE_IDLE )
	{
		FLOAT fAngXZ	= pOwner->GetAngle();
		FLOAT fAngH		= pOwner->GetAngleX();

		D3DXVECTOR3 vPos;
		vPos	= pOwner->GetPos();
		vPos.y	= pOwner->GetWorld()->GetLandHeight( pOwner->GetPos() );

		D3DXVECTOR3 vPos1, vPos2;
		fAngXZ	= pOwner->GetAngle();
		fAngH  = pOwner->GetAngleX();
		fAngXZ -= 90.0f;
		if( fAngXZ < 0 )
			fAngXZ += 360.0f;
		AngleToVector( &vPos1, fAngXZ, -fAngH, 1.0f );
		vPos1 += vPos;
		fAngXZ	= pOwner->GetAngle();
		fAngH  = pOwner->GetAngleX();
		fAngXZ += 90.0f;
		if( fAngXZ > 360.0f )
			fAngXZ -= 360.0f;
		AngleToVector( &vPos2, fAngXZ, -fAngH, 1.0f );
		vPos2	+= vPos;

		D3DXVECTOR3 v1	= vPos1 - pMover->GetPos();
		D3DXVECTOR3 v2	= vPos2 - pMover->GetPos();
		double d1	= (double)D3DXVec3LengthSq( &v1 );
		double d2	= (double)D3DXVec3LengthSq( &v2 );
		if( d1 < d2 )
			vPos	= vPos1;
		else
			vPos	= vPos2;
		D3DXVECTOR3 vDist = vPos - pMover->GetPos();
		vDist.y	= 0;
		FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
		if( fDistSq >1.0f )
		{
			MoveToDst( vPos );
		}
	}
	/*
	else if( m_nState == PETSTATE_TRACE )
	{
			m_nState = PETSTATE_IDLE;	// Switch to idle state
	}
	*/
	return TRUE;
}

BOOL CAIEgg::StateIdle( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT )

#ifdef __WORLDSERVER
	if( pMover->m_bDelete_IntoIdleMode == TRUE )
	{
		pMover->Delete();
		return TRUE;
	}
#endif //__WORLDSERVER

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS )
		MoveProcessIdle( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE )
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )

	EndAIHandler( )

	return TRUE;
}

BOOL CAIEgg::MoveProcessRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();

	// Do not perform movement processing when in damage state or dead
	if( pMover->IsDie() || ( pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL ) )
		return FALSE;
	return TRUE;
}

BOOL CAIEgg::StateRage( const AIMSG & msg )
{
	CMover* pMover	= GetMover();
	CWorld* pWorld	= GetWorld();

	if( IsInvalidObj( pMover ) )
		return FALSE;

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )		// Clear the target and return to idle mode.

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS )
		MoveProcessRage( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE )
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_BEGINMOVE )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )

	EndAIHandler( )

	return TRUE;
}
#endif	// __CLIENT

//sun: 12, Pet awakening
// Egg conversion was designed with extension in mind so it can be used for general item conversion, but it is not concrete yet.
// Let's do the remaining work when a similar conversion is added
CTransformStuff::CTransformStuff()
:
m_nTransform( 0 )
{
}

CTransformStuff::CTransformStuff( int nTransform )
:
m_nTransform( nTransform )
{
}

CTransformStuff::~CTransformStuff()
{
}

void CTransformStuff::AddComponent( DWORD dwItemObjID, int nNum )
{
	TransformStuffComponent component( dwItemObjID, nNum );
	m_vComponents.push_back( component );
}

void CTransformStuff::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << m_nTransform;
		ar << m_vComponents.size();
		for( VTSC::iterator i = m_vComponents.begin(); i != m_vComponents.end(); ++i )
			ar.Write( &( *i ), sizeof(TransformStuffComponent) );
	}
	else
	{
		ar >> m_nTransform;
		size_t nSize;
		ar >> nSize;
#ifdef __WORLDSERVER
		if( nSize != CTransformItemProperty::Instance()->GetStuffSize( m_nTransform ) )
			return;
#endif	// __WORLDSERVER
		for( size_t i = 0; i < nSize; i++ )
		{
			TransformStuffComponent component;
			ar.Read( &component, sizeof(TransformStuffComponent ) );
			AddComponent( component.dwItemObjID, component.nNum );
		}
	}
}

#ifdef __WORLDSERVER
// Conversion object
ITransformer::~ITransformer()
{
}

ITransformer* ITransformer::Transformer( int nTransformer )
{
	if( nTransformer == 0 )
		return CTransformerEgg::Instance();
	FLASSERT( 0 );
	return NULL;
}

void ITransformer::Transform( FLWSUser* pUser, CTransformStuff& stuff )
{
	if( !IsValidStuff( pUser, stuff ) )
	{
		return;
	}

	if( CreateItem( pUser, stuff ) == true )
	{
		RemoveItem( pUser, stuff );
	}
}

void ITransformer::RemoveItem( FLWSUser* pUser, CTransformStuff & stuff )
{
	for( DWORD i = 0; i < stuff.GetSize(); i++ )
	{
		TransformStuffComponent* pComponent	= stuff.GetComponent( i );
		FLItemElem* pItem	= static_cast<FLItemElem*>( pUser->GetItemId( pComponent->dwItemObjID ) );
		if( pItem )
		{
			g_DPSrvr.PutItemLog( pUser, "X", "transform-removestuff", pItem, pComponent->nNum );
			pUser->RemoveItem( pComponent->dwItemObjID, pComponent->nNum );
		}
	}
}

bool ITransformer::CreateItem( FLWSUser* pUser, CTransformStuff &stuff )
{
	FLItemElem* pItem	= CTransformItemProperty::Instance()->GetItem( stuff.GetTransform() );
	if( pItem && pUser->CreateItem( pItem ) )
	{
		pUser->AddDefinedText( TID_GAME_TRANSFORM_S00 );
		g_DPSrvr.PutCreateItemLog( pUser, pItem, "X", "transform" );
		return true;
	}
	else
	{
		pUser->AddDefinedText( TID_GAME_TRANSFORM_S01 );
		return false;
	}
}

BOOL ITransformer::IsValidStuff( FLWSUser* pUser, CTransformStuff & stuff )
{
	// If the materials the user sent differ in count from the actually required materials, they are invalid materials
	if( stuff.GetSize() != CTransformItemProperty::Instance()->GetStuffSize( stuff.GetTransform() ) )
		return FALSE;

	// Whether the user owns the materials the user sent, and
	// check whether they are in a usable state
	for( DWORD i = 0; i < stuff.GetSize(); i++ )
	{
		TransformStuffComponent* pComponent		= stuff.GetComponent( i );
		FLItemElem* pItem	= static_cast<FLItemElem*>( pUser->GetItemId( pComponent->dwItemObjID ) );
		if( !pItem || pUser->IsUsing( pItem ) )
			return FALSE;
	}
	return TRUE;
}

CTransformerEgg::CTransformerEgg()
{
}

CTransformerEgg::~CTransformerEgg()
{
}

CTransformerEgg*	CTransformerEgg::Instance( void )
{
	static CTransformerEgg sTransformerEgg;
	return &sTransformerEgg;
}

BOOL CTransformerEgg::IsValidStuff( FLWSUser* pUser, CTransformStuff & stuff )
{
	// If the basic material conditions are not met, they are invalid materials
	if( !ITransformer::IsValidStuff( pUser, stuff ) )
		return FALSE;

	set<DWORD> setItems;
	for( DWORD i = 0; i < stuff.GetSize(); i++ )
	{
		TransformStuffComponent* pComponent		= stuff.GetComponent( i );
		// If there are duplicate materials, it was tampered with
		if( setItems.insert( pComponent->dwItemObjID ).second == false )
			return FALSE;
		FLItemElem* pItem	= static_cast<FLItemElem*>( pUser->GetItemId( pComponent->dwItemObjID ) );
		FLASSERT( pItem );
		// If it is not an egg, it is an invalid material
		if( !pItem->IsEgg() )
			return FALSE;
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
CTransformItemComponent::CTransformItemComponent( int nTransform )
:
m_nTransform( nTransform ),
m_nTotalProb( 0 )
{
}

CTransformItemComponent::~CTransformItemComponent()
{
	Clear();
}

void CTransformItemComponent::Clear( void )
{
	for( VTIE::iterator i  = m_vTransformItemElements.begin(); i != m_vTransformItemElements.end(); ++i )
		SAFE_DELETE( ( *i ).pItem );
	m_vTransformItemElements.clear();
}

void CTransformItemComponent::AddElement( TransformItemElement element )
{
	AdjustmentProbability( element );
	m_vTransformItemElements.push_back( element );
}

void CTransformItemComponent::AdjustmentProbability( TransformItemElement & element )
{
	m_nTotalProb	+= element.nProb;
	element.nProb	= m_nTotalProb;
}

FLItemElem* CTransformItemComponent::GetItem( void )
{
	int nProb	= xRandom( 0, eMaxProb );
	for( VTIE::iterator i  = m_vTransformItemElements.begin(); i != m_vTransformItemElements.end(); ++i )
	{
		if( nProb < ( *i ).nProb )
		{
			( *i ).pItem->SetSerialNumber();
			return ( *i ).pItem;
		}
	}
	return NULL;
}

////////////////////////////////////////////////////////////////////////////////
CTransformItemProperty::CTransformItemProperty()
{
}

CTransformItemProperty::~CTransformItemProperty()
{
	for( MPTIC::iterator i = m_mapComponents.begin(); i != m_mapComponents.end(); ++i )
		SAFE_DELETE( i->second );
	m_mapComponents.clear();
}

CTransformItemProperty*	CTransformItemProperty::Instance( void )
{
	static	CTransformItemProperty	sTransformItemProperty;
	return &sTransformItemProperty;
}

BOOL CTransformItemProperty::LoadScript()
{
	FLTable kTransforms;
	if( kTransforms.Load( "Pet/TransformItems.csv", { { "transform", FLColumn::INT, FLColumn::UNIQUE }, { "stuff", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;
	FLTable kElements;
	if( kElements.Load( "Pet/TransformElements.csv", { { "transform", FLColumn::INT }, { "prob_1m", FLColumn::INT }, { "type", FLColumn::SYMBOL, FLColumn::REQUIRED, "TI_" },
		{ "item", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "II_" }, { "count", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "kind", FLColumn::SYMBOL, FLColumn::NOT_REQUIRED, "PK_" },
		{ "stats", FLColumn::STRING, FLColumn::NOT_REQUIRED }, { "life", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "exp", FLColumn::FLOAT, FLColumn::NOT_REQUIRED } } ) == false )
		return FALSE;

	std::map< int, CTransformItemComponent* > mapComponents;
	for( const FLRow& kRow : kTransforms )
	{
		const int nTransform	= kRow.Int( "transform" );
		CTransformItemComponent* pComponent		= new CTransformItemComponent( nTransform );
		const u_int uStuffSize	= kRow.Int( "stuff" );
		pComponent->SetStuffSize( uStuffSize );
		AddComponent( pComponent );
		mapComponents[ nTransform ]	= pComponent;
	}

	for( const FLRow& kRow : kElements )
	{
		const int nTransform	= kRow.Int( "transform" );
		std::map< int, CTransformItemComponent* >::iterator it	= mapComponents.find( nTransform );
		if( it == mapComponents.end() )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Pet/TransformElements.csv row %d: transform %d is not in transformItem.csv ]" ), (int)kRow.Index() + 1, nTransform );
			return FALSE;
		}
		CTransformItemComponent* pComponent	= it->second;

		const int nProb		= kRow.Int( "prob_1m" );
		const int nType		= kRow.Symbol( "type" );
		FLItemElem* pItem	= NULL;
		if( nType == TI_GENERIC )
			pItem	= CreateItemGeneric( kRow );
		else if( nType == TI_PET )
			pItem	= CreateItemPet( kRow );
		if( pItem == NULL )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Pet/TransformElements.csv row %d: the item can not be created ]" ), (int)kRow.Index() + 1 );
			return FALSE;
		}
		pComponent->AddElement( TransformItemElement( pItem, nProb ) );
	}
	return TRUE;
}

FLItemElem* CTransformItemProperty::CreateItemGeneric( const FLRow& kRow )
{
	FLItemElem* pItem	= new FLItemElem;
	pItem->m_dwItemId	= kRow.Symbol( "item" );
	if( !pItem->GetProp() )
	{
		SAFE_DELETE( pItem );
		return NULL;
	}
	pItem->m_nItemNum	= kRow.Int( "count" );
	return pItem;
}

FLItemElem* CTransformItemProperty::CreateItemPet( const FLRow& kRow )
{
	FLItemElem* pItem	= new FLItemElem;
	pItem->m_nItemNum	= 1;
	CPet* pPet	= pItem->m_pPet	= new CPet;
	pPet->SetKind( static_cast< BYTE >( kRow.Symbol( "kind" ) ) );
	const std::string strStats	= kRow.String( "stats" );
	pPet->SetLevel( static_cast< BYTE >( strStats.size() ) );
	pItem->m_dwItemId	= pPet->GetItemId();
	BYTE anAvail[PL_MAX - 1]	= { 0,};
	char sAvail[2]	= { 0,};
	for( int i = 0; i < pPet->GetLevel(); i++ )
	{
		sAvail[0]	= strStats[ i ];
		sAvail[1]	= '\0';
		anAvail[i]	= static_cast< BYTE >( atoi( sAvail ) );
		if( anAvail[i] < 1 || anAvail[i] > 9 )
		{
			SAFE_DELETE( pItem );
			return NULL;
		}
	}
	for( BYTE i = PL_D; i <= pPet->GetLevel(); i++ )
		pPet->SetAvailLevel( i, anAvail[i-1] );
	for( BYTE i = pPet->GetLevel() + 1; i <= PL_S; i++ )
		pPet->SetAvailLevel( i, 0 );
	pPet->SetLife( static_cast< WORD >( kRow.Int( "life" ) ) );
	DWORD dwExp		= (DWORD)( pPet->GetMaxExp() * kRow.Float( "exp" ) / 100 );
	pPet->SetExp( dwExp );
	pPet->SetEnergy( pPet->GetMaxEnergy() );
	return pItem;
}

void CTransformItemProperty::AddComponent( CTransformItemComponent* pComponent )
{
	bool bResult	= m_mapComponents.insert( MPTIC::value_type( pComponent->GetTransform(), pComponent ) ).second;
	if( bResult == false )
	{
		SAFE_DELETE( pComponent );
	}
}

CTransformItemComponent* CTransformItemProperty::GetComponent( int nTransform )
{
	MPTIC::iterator i	= m_mapComponents.find( nTransform );
	if( i != m_mapComponents.end() )
		return i->second;
	return NULL;
}

u_int CTransformItemProperty::GetStuffSize( int nTransform )
{
	CTransformItemComponent* pComponent	= GetComponent( nTransform );
	if( pComponent )
		return pComponent->GetStuffSize();
	return 0;
}

FLItemElem* CTransformItemProperty::GetItem( int nTransform )
{
	CTransformItemComponent* pComponent	= GetComponent( nTransform );
	if( pComponent )
		return pComponent->GetItem();
	return NULL;
}

#endif	// __WORLDSERVER

//sun: ?, __PET_1024
void CPet::SetName( const char* szName )
{
	FLStrncpy( m_szName, _countof( m_szName ), szName, MAX_PET_NAME - 1 );
	m_szName[MAX_PET_NAME-1]	= '\0';
}
