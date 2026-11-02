#include "StdAfx.h"
#include "couple.h"
#include "FLLuaData.h"


BOOL CCoupleTestCase::Test()
{
	/*
	// Load
	CCoupleProperty* ptr	= CCoupleProperty::Instance();
	BOOL bResult	= ptr->Initialize();
	FLASSERT( bResult );

	CCouple	c( 1, 2 );
	for( int nLevel = 1; nLevel < CCouple::eMaxLevel; nLevel++ )
	{
		FLASSERT( c.GetLevel() == nLevel );
		int nExperience	= ptr->GetExperienceRequired( c.GetLevel() );
		c.AddExperience( nExperience );
	}
	return FALSE;
	*/
	/*
	// Level
	for( int nLevel = 1; nLevel <= CCouple::eMaxLevel; nLevel++ )
		FLTRACE_LOG( PROGRAM_NAME, _T( "Level: %d = Exp: %d" ), nLevel, ptr->GetTotalExperience( nLevel ) );
	// Item
	for( nLevel = 1; nLevel <= CCouple::eMaxLevel; nLevel++ )
	{
		VCI& vItems	= ptr->GetItems( nLevel );
		FLTRACE_LOG( PROGRAM_NAME, _T( "Level: %d: Item" ), nLevel );
		for( int i = 0; i < vItems.size(); i++ )
			FLTRACE_LOG( PROGRAM_NAME, _T( "nItem: %d, nFlags: %d, nLife: %d, nNum: %d" ), vItems[i].nItem, vItems[i].nFlags, vItems[i].nLife, vItems[i].nNum );
	}
	for( nLevel = 1; nLevel <= CCouple::eMaxLevel; nLevel++ )
	{
		VS& vSkills	= ptr->GetSkill( nLevel );
		FLTRACE_LOG( PROGRAM_NAME, _T( "Level: %d: Skill" ), nLevel );
		for( int i = 0; i < vSkills.size(); i++ )
			FLTRACE_LOG( PROGRAM_NAME, _T( "Skill: %d" ), vSkills[i] );
	}
	u_long idFirst	= 1;
	u_long idSecond	= 2;
	u_long idInvalid	= 0;

	CCoupleMgr* pMgr	= new CCoupleMgr;
	pMgr->Couple( idFirst, idSecond );
	FLASSERT( pMgr->GetCount() == 1 );
	pMgr->Decouple( idFirst );
	FLASSERT( pMgr->GetCount() == 0 );
	pMgr->Couple( idFirst, idSecond );
	FLASSERT( pMgr->GetCount() == 1 );
	pMgr->Decouple( idSecond );
	FLASSERT( pMgr->GetCount() == 0 );
	pMgr->Couple( idFirst, idSecond );
	FLASSERT( pMgr->GetCount() == 1 );
	BOOL bResult	= pMgr->Decouple( idInvalid );
	FLASSERT( bResult == FALSE );
	FLASSERT( pMgr->GetCount() == 1 );
	CCouple* pCoupleByFirst	= pMgr->GetCouple( idFirst );
	FLASSERT( pCoupleByFirst );
	CCouple* pCoupleBySecond	= pMgr->GetCouple( idSecond );
	FLASSERT( pCoupleBySecond );
	FLASSERT( pCoupleByFirst == pCoupleBySecond );
	CCouple* pCouple	= pCoupleByFirst;
	FLASSERT( pCouple->GetLevel() == 1 );
	pCouple->AddExperience( 1 );
	FLASSERT( pCouple->GetExperience() == 1 );
	pCouple->AddExperience( 1 );
	FLASSERT( pCouple->GetExperience() == 2 );
	pMgr->OnTimer();
	FLASSERT( pCouple->GetExperience() == 3 );
*/
	return TRUE;
}

////////////////////////////////////////////////////////////
CCouple::CCouple()
:
m_nExperience( 0 ),
m_idFirst( 0 ),
m_idSecond( 0 ),
m_nLevel( 1 )
{
}

CCouple::CCouple( u_long idFirst, u_long idSecond )
:
m_nExperience( 0 ),
m_idFirst( idFirst ),
m_idSecond( idSecond ),
m_nLevel( 1 )
{
}

BOOL CCouple::AddExperience( int nExperience )
{
	int nLevel	= GetLevel();
	if( nLevel == eMaxLevel )
		return FALSE;
	m_nExperience	+= nExperience;
	return nLevel != GetLevel( TRUE );
}

u_long CCouple::GetPartner( u_long idPlayer )
{
	FLASSERT( HasPlayer( idPlayer ) );
	return m_idFirst == idPlayer? m_idSecond: m_idFirst;
}

void CCouple::OnTimer()
{
	AddExperience( 1 );		//
}

void CCouple::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << m_nExperience << m_idFirst << m_idSecond;
	}
	else
	{
		ar >> m_nExperience >> m_idFirst >> m_idSecond;
		GetLevel( TRUE );
	}
}

int CCouple::GetLevel( BOOL bCalc )
{
	if( bCalc )
		m_nLevel	= CCoupleProperty::Instance()->GetLevel( GetExperience() );
	return m_nLevel;
}
////////////////////////////////////////////////////////////
CCoupleMgr::CCoupleMgr()
{
}

CCoupleMgr::~CCoupleMgr()
{
	Clear();
}

void CCoupleMgr::Clear()
{
	for( VCOUPLE::iterator i = m_vCouples.begin(); i != m_vCouples.end(); ++i )
		SAFE_DELETE( *i );
	m_mapPlayers.clear();
	m_vCouples.clear();
}

CCouple* CCoupleMgr::GetCouple( u_long idPlayer )
{
	MPC::iterator i	= m_mapPlayers.find( idPlayer );
	if( i != m_mapPlayers.end() )
		return i->second;
	return NULL;
}

void CCoupleMgr::Couple( u_long idFirst, u_long idSecond )
{
	CCouple* pCouple	= new CCouple( idFirst, idSecond );
	Couple( pCouple );
}

BOOL CCoupleMgr::Decouple( u_long idFirst )
{
	for( VCOUPLE::iterator i = m_vCouples.begin(); i != m_vCouples.end(); ++i )
	{
		if( (*i)->HasPlayer( idFirst ) )
		{
			m_mapPlayers.erase( idFirst );
			m_mapPlayers.erase( (*i)->GetPartner( idFirst ) );
			CCouple* pCouple	= *i;
			m_vCouples.erase( i );
			SAFE_DELETE( pCouple );
			return TRUE;
		}
	}
	return FALSE;
}

void CCoupleMgr::OnTimer()
{
	for( VCOUPLE::iterator i2 = m_vCouples.begin(); i2 != m_vCouples.end(); ++i2 )
		(*i2)->OnTimer();
}

void CCoupleMgr::Serialize( CAr & ar )
{
	if( ar.IsStoring() )
	{
		ar << m_vCouples.size();
		for( VCOUPLE::iterator i = m_vCouples.begin(); i != m_vCouples.end(); ++i )
			(*i)->Serialize( ar );
	}
	else
	{
		Clear();
		size_t nSize;
		ar >> nSize;
		for( size_t i = 0; i < nSize; i++ )
		{
			CCouple* pCouple	= new CCouple;
			pCouple->Serialize( ar );
			Couple( pCouple );
		}
	}
}

void CCoupleMgr::Couple( CCouple* pCouple )
{

	bool bResult	= m_mapPlayers.insert( MPC::value_type( pCouple->GetFirst(), pCouple ) ).second;
	if( bResult == false )
	{
		SAFE_DELETE( pCouple );
		return;
	}
	bResult	= m_mapPlayers.insert( MPC::value_type( pCouple->GetSecond(), pCouple ) ).second;
	if( bResult == false )
	{
		MPC::iterator kItr = m_mapPlayers.find( pCouple->GetFirst() );
		if( kItr != m_mapPlayers.end() )
		{
			m_mapPlayers.erase( kItr );
		}
		SAFE_DELETE( pCouple );
		return;
	}
	m_vCouples.push_back( pCouple );
}

//sun: 13, Couple rewards
CCoupleProperty::CCoupleProperty()
{
}

CCoupleProperty::~CCoupleProperty()
{
	m_vExp.clear();
	m_vItems.clear();
	m_vSkillKinds.clear();
	m_vSkills.clear();
}

BOOL CCoupleProperty::Initialize()
{
	FLLuaData kData;
	if( kData.Load( "couple.lua" ) == false )
		return FALSE;

	const FLLuaTable kRoot = kData.Root();
	LoadLevel( kRoot.Table( "Level" ) );
	LoadItem( kRoot.Table( "Item" ) );
	LoadSkillKind( kRoot.Table( "SkillKind" ) );
	LoadSkillLevel( kRoot.Table( "SkillLevel" ) );

	return TRUE;
}

void CCoupleProperty::LoadLevel( const FLLuaTable & kLevel )
{
	for( int i = 1; i <= kLevel.Size(); ++i )
	{
		int nExp	= kLevel.Int( i );
#ifndef __MAINSERVER
		nExp	/= 100;	// If not the official server, reduce the time to 1/100 for testing.
#endif	// __MAINSERVER
		m_vExp.push_back( nExp );
	}
	m_vItems.resize( m_vExp.size() );
	m_vSkills.resize( m_vExp.size() );
}

// [couple level] = { { item, sex, flags, life (minutes), count }, ... }
void CCoupleProperty::LoadItem( const FLLuaTable & kItems )
{
	FLASSERT( m_vItems.size() > 0 );
	const std::vector< int > anLevel	= kItems.IntKeys();
	for( size_t i = 0; i < anLevel.size(); ++i )
	{
		const int nLevel	= anLevel[ i ];
		FLASSERT( nLevel <= (int)( m_vItems.size() ) );
		const FLLuaTable kRows	= kItems.Table( nLevel );
		for( int j = 1; j <= kRows.Size(); ++j )
		{
			const FLLuaTable kRow	= kRows.Table( j );
			AddItem( nLevel, COUPLE_ITEM( kRow.Int( 1 ), kRow.Int( 2 ), kRow.Int( 3 ), kRow.Int( 4 ), kRow.Int( 5 ) ) );
		}
	}
}

VCI& CCoupleProperty::GetItems( int nLevel )
{
	FLASSERT( nLevel <= (int)( m_vItems.size() ) );
	return m_vItems.at( nLevel-1 );
}

void CCoupleProperty::AddItem( int nLevel, const COUPLE_ITEM & ci )
{
	VCI& vci	= GetItems( nLevel );
	vci.push_back( ci );
}

void CCoupleProperty::LoadSkillKind( const FLLuaTable & kKinds )
{
	const std::vector< int > anSkill	= kKinds.Ints();
	m_vSkillKinds.insert( m_vSkillKinds.end(), anSkill.begin(), anSkill.end() );
}

// { couple level, skill level of SkillKind[0], skill level of SkillKind[1], ... }
void CCoupleProperty::LoadSkillLevel( const FLLuaTable & kRows )
{
	FLASSERT( m_vSkillKinds.size() > 0 );
	FLASSERT( m_vSkills.size() > 0 );
	for( int r = 1; r <= kRows.Size(); ++r )
	{
		const FLLuaTable kRow	= kRows.Table( r );
		const int nLevel	= kRow.Int( 1 );
		for( int i = 0; i < (int)( m_vSkillKinds.size() ); i++ )
		{
			int nSkillLevel	= kRow.Int( 2 + i );
			int nSkill	= 0;
			if( nSkillLevel > 0 )
				nSkill	= m_vSkillKinds.at( i ) + nSkillLevel - 1;
			m_vSkills.at( nLevel-1 ).push_back( nSkill );
		}
	}
	for( int i = 1; i <(int)( m_vSkills.size() ); i++ )
	{
		if( m_vSkills.at( i ).empty() )
			m_vSkills.at( i ).assign( m_vSkills.at( i-1 ).begin(), m_vSkills.at( i-1 ).end() );
	}
}

int CCoupleProperty::GetLevel( int nExperience )
{
	for( int i = 0; i <(int)( m_vExp.size() ); i++ )
	{
		if( nExperience < m_vExp.at( i ) )
			return i;
	}
	return 1;
}

VS& CCoupleProperty::GetSkill( int nLevel )
{
	//Odd behavior here... fixed it for now.
	static VS kTemp;

	if( nLevel < 1 )
		return kTemp;

	if( m_vSkills.size() > 0 )
	{
		return m_vSkills.at( nLevel - 1 );
	}


	return kTemp;
}

CCoupleProperty* CCoupleProperty::Instance()
{
	static CCoupleProperty sCoupleProperty;
	return &sCoupleProperty;
}

int CCoupleProperty::GetTotalExperience( int nLevel )
{
	FLASSERT( nLevel <= (int)( m_vExp.size() ) );
	return m_vExp.at( nLevel-1 );
}

int CCoupleProperty::GetExperienceRequired( int nLevel )
{
	if ( nLevel == CCouple::eMaxLevel )
		return 0;
	return GetTotalExperience( nLevel + 1 ) - GetTotalExperience( nLevel );
}

float	CCoupleProperty::GetExperienceRate( int nLevel, int nExperience )
{
	int nTotal	= GetExperienceRequired( nLevel );
	if( nTotal == 0 )
		return 0.0F;

	return static_cast<float>( nExperience - GetTotalExperience( nLevel ) ) / static_cast<float>( nTotal );
}
