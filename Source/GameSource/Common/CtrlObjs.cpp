#include "stdafx.h"
#include "CtrlObjs.h"
#include "../WorldServer/user.h"
#include "Party.h"
#include "FLSkillSystem.h"
 
extern	CPartyMng	g_PartyMng;


void CContDamageCtrl::Init( void )
{
	m_tmStart = m_tmUpdate = timeGetTime();
	m_pSkillProp = NULL;
	m_pAddSkillProp = NULL;
	m_idTarget = m_idSrc = NULL_ID;
	m_bControl = FALSE;
	// chipi - Fixed the issue of becoming chaotic after a duel ends due to the area ctrl creation skill
	m_bDuelTarget = FALSE;
}
 
void CContDamageCtrl::Destroy( void )
{
	Init();
}
 
void CContDamageCtrl::ApplyDamage( void )
{
	SkillProp *pSkillProp = m_pSkillProp;
	AddSkillProp *pAddSkillProp = m_pAddSkillProp;
	
	CCtrl *pSrc = prj.GetCtrl( m_idSrc );			// Caster.  May disappear midway.
	if( IsInvalidObj(pSrc) )
	{
		// Must be handled at this point.
		Delete();
		return;
	}

	// chipi - Fixed the issue of becoming chaotic after a duel ends due to the area ctrl creation skill
	if( pSrc->GetType() == OT_MOVER && !((CMover*)pSrc)->m_nDuel && m_bDuelTarget )
		return;
	
	CCtrl *pCenter = prj.GetCtrl( m_idTarget );		// Central object.  May disappear midway.
	D3DXVECTOR3 vPos = GetPos();					// Center coordinates
	int nApplyType;
	nApplyType = OBJTYPE_PLAYER | OBJTYPE_MONSTER;
	g_cSkillSystem->ApplySkillRegion( pSrc, vPos, nApplyType, pSkillProp, pAddSkillProp, false, TRUE, pCenter, m_bControl );
}

 // Deals damage over time.
void CContDamageCtrl::Process()
{
	SkillProp *pSkillProp = m_pSkillProp;
//	AddSkillProp *pAddSkillProp = m_pAddSkillProp;
	
	if( pSkillProp->tmContinuousPain == NULL_ID )
		FLERROR_LOG( PROGRAM_NAME, _T( "SkillProp tmContinuousPain of %s is -1" ), pSkillProp->dwID );

	if( (int)(g_tmCurrent - m_tmUpdate) > (int)pSkillProp->tmContinuousPain )		// When the unit time has passed
	{
		m_tmUpdate = g_tmCurrent;		// Update the time and
		// Put the damage-over-time processing here.
		ApplyDamage();
	}

	if( (int)(g_tmCurrent - m_tmStart) > (int)m_pAddSkillProp->dwSkillTime )		// Ends when the total time has passed.
		Delete();
}
 
	

