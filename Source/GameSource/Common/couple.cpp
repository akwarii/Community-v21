#include "StdAfx.h"
#include "couple.h"
#include "FLTable.h"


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

// Couple/*.csv: CoupleLevel (experience per couple level), CoupleItem (items given at a level), CoupleSkillKind (buff skills), CoupleSkillLevel (their levels per couple level)
BOOL CCoupleProperty::Initialize()
{
	if( LoadLevel() == false || LoadItem() == false || LoadSkillKind() == false || LoadSkillLevel() == false )
		return FALSE;

	return TRUE;
}

bool CCoupleProperty::LoadLevel()
{
	FLTable kTable;
	if( kTable.Load( "Couple/CoupleLevel.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "experience", FLColumn::INT } } ) == false )
		return false;
	if( kTable.ToSeries( "level", "experience", 1, m_vExp ) == false )
		return false;

#ifndef __MAINSERVER
	for( size_t i = 0; i < m_vExp.size(); ++i )
		m_vExp[ i ]	/= 100;	// If not the official server, reduce the time to 1/100 for testing.
#endif	// __MAINSERVER
	m_vItems.resize( m_vExp.size() );
	m_vSkills.resize( m_vExp.size() );
	return true;
}

bool CCoupleProperty::LoadItem()
{
	FLASSERT( m_vItems.size() > 0 );
	FLTable kTable;
	if( kTable.Load( "Couple/CoupleItem.csv", { { "level", FLColumn::INT }, { "item", FLColumn::SYMBOL, FLColumn::REQUIRED, "II_" }, { "sex", FLColumn::SYMBOL, FLColumn::REQUIRED, "SEX_" },
		{ "flags", FLColumn::INT }, { "minutes", FLColumn::INT }, { "count", FLColumn::INT } } ) == false )
		return false;

	for( const FLRow& kRow : kTable )
	{
		const int nLevel	= kRow.Int( "level" );
		if( nLevel < 1 || nLevel > (int)( m_vItems.size() ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Couple/CoupleItem.csv row %d: level %d is outside the couple levels ]" ), (int)kRow.Index() + 1, nLevel );
			return false;
		}
		AddItem( nLevel, COUPLE_ITEM( kRow.Symbol( "item" ), kRow.Symbol( "sex" ), kRow.Int( "flags" ), kRow.Int( "minutes" ), kRow.Int( "count" ) ) );
	}
	return true;
}

bool CCoupleProperty::LoadSkillKind()
{
	FLTable kTable;
	if( kTable.Load( "Couple/CoupleSkillKind.csv", { { "index", FLColumn::INT, FLColumn::UNIQUE }, { "skill", FLColumn::SYMBOL } } ) == false )
		return false;
	return kTable.ToSeries( "index", "skill", 0, m_vSkillKinds );
}

// one row per couple level that changes a buff: skill_N is the level of the skill CoupleSkillKind[N]
bool CCoupleProperty::LoadSkillLevel()
{
	FLASSERT( m_vSkillKinds.size() > 0 );
	FLASSERT( m_vSkills.size() > 0 );
	static const char* const COLUMNS[] = { "skill_0", "skill_1", "skill_2", "skill_3" };
	if( m_vSkillKinds.size() > _countof( COLUMNS ) )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Couple/CoupleSkillLevel.csv: %d buff skills but only %d columns ]" ), (int)m_vSkillKinds.size(), (int)_countof( COLUMNS ) );
		return false;
	}

	FLTable kTable;
	if( kTable.Load( "Couple/CoupleSkillLevel.csv", { { "level", FLColumn::INT, FLColumn::UNIQUE }, { "skill_0", FLColumn::INT }, { "skill_1", FLColumn::INT, FLColumn::NOT_REQUIRED },
		{ "skill_2", FLColumn::INT, FLColumn::NOT_REQUIRED }, { "skill_3", FLColumn::INT, FLColumn::NOT_REQUIRED } } ) == false )
		return false;

	for( const FLRow& kRow : kTable )
	{
		const int nLevel	= kRow.Int( "level" );
		if( nLevel < 1 || nLevel > (int)( m_vSkills.size() ) )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "[ TABLE Couple/CoupleSkillLevel.csv row %d: level %d is outside the couple levels ]" ), (int)kRow.Index() + 1, nLevel );
			return false;
		}
		for( int i = 0; i < (int)( m_vSkillKinds.size() ); i++ )
		{
			const int nSkillLevel	= kRow.Int( COLUMNS[ i ] );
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
	return true;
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
