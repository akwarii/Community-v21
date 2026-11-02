// Billboard.cpp : implementation of the CBeastView class
//

#include "stdafx.h"
#include "Action.h"


CAction::CAction()
{
	Init();
}
CAction::CAction( CMover* pMover ) 
{ 
	Init();
	m_pMover = pMover;
}

CAction::~CAction()
{
}

void CAction::Init( void )
{
	m_pMover		= NULL;
	m_dwState		= 0;
	m_dwStateFlag	= 0;
}

void	CAction::AddStateFlag( DWORD dwFlag ) 
{
#ifdef __BS_EFFECT_LUA
	//When a state is added, trigger the effect the first time.
	if( dwFlag & OBJSTAF_COMBAT && !IsStateFlag( OBJSTAF_COMBAT ) )	
	{
		// If entering combat state for the first time, call per-state effects. Only NPC types for now
		if( m_pMover->IsNPC( ) )
			run_lua_sfx( OBJSTAF_COMBAT, m_pMover->GetId(), m_pMover->GetNameO3D() );
	}
#endif //__BS_EFFECT_LUA
	m_dwStateFlag |= dwFlag; 
}

void	CAction::RemoveStateFlag( DWORD dwFlag )
{
#ifdef __BS_EFFECT_LUA
	// When the state is released, release all state effects called from lua.
	if( dwFlag & OBJSTAF_COMBAT )
	{
		//Release combat state effects
		CSfxModelMng::GetThis()->SubData( m_pMover->GetId(), OBJSTAF_COMBAT );
	}
#endif //__BS_EFFECT_LUA
	m_dwStateFlag &= (~dwFlag);
}

void CAction::ProcessAtkMsg( void )
{
	if( !m_qMeleeAtkMsg.Process( this ) )
		m_qMagicAtkMsg.Process( GetMover() );
}


CWorld* CAction::GetWorld( ) 
{ 
	return m_pMover->GetWorld(); 
}

// Occurs the moment the OBJSTA_MOVE_ALL state is cleared.
void	CAction::OnEndMoveState( void )
{
	// Put any other needed code here.
	switch( m_dwState & OBJSTA_MOVE_ALL )
	{
	case OBJSTA_SIT:		// During landing motion.
		m_dwStateFlag &= (~OBJSTAF_SIT);
		break;
	}	
}

void	CAction::OnEndTurnState( void )
{
	// Put any other needed code here.
}

void	CAction::OnEndLookState( void )
{
	// Put any other needed code here.
}

void	CAction::OnEndJumpState( DWORD dwState )
{
	// Put any other needed code here.
	switch( dwState & OBJSTA_JUMP_ALL )
	{
	case OBJSTA_SJUMP4:		// During landing motion.
		m_pMover->OnActEndJump4();
		break;
	}
}

void	CAction::OnEndAttackState( DWORD dwState )
{
	// Put any other needed code here.
	switch( dwState & OBJSTA_ATK_ALL )
	{
	case OBJSTA_ATK1:
	case OBJSTA_ATK2:
	case OBJSTA_ATK3:
	case OBJSTA_ATK4:
	case OBJSTA_ATK5:
	case OBJSTA_ATK_MAGIC1:
	case OBJSTA_ATK_RANGE1:
	case OBJSTA_RANGE3:
	case OBJSTA_RANGE4:
#ifdef __WORLDSERVER
		if( m_pMover->IsPlayer() && m_pMover->IsFly() )	
			return;

		if( !IsAtkMsgEmpty() )
			ProcessAtkMsg();
#else // worldserver
		if( m_pMover->IsActiveMover() == FALSE )
		{
			if( !IsAtkMsgEmpty() )
				ProcessAtkMsg();
		}
#endif // not worldserver
		break;
	case OBJSTA_ATK_MELEESKILL:
		m_pMover->OnActEndMeleeSkill();		// Melee skill motion ended.
		break;
	case OBJSTA_ATK_MAGICSKILL:
		m_pMover->OnActEndMagicSkill();		// Magic skill motion ended.
		break;
	}
}

void	CAction::OnEndDamageState( void )
{
	// Put any other needed code here.
}

void	CAction::OnEndActionState( void )
{
	// Put any other needed code here.
}

void	CAction::ClearState( void )
{
	DWORD dwState = m_dwState;
	// Do not reset everything at once with 0xFFFFFFFF.
//	ResetState( OBJSTA_MOVE_ALL | OBJSTA_TURN_ALL | OBJSTA_LOOK_ALL | OBJSTA_JUMP_ALL | OBJSTA_ATK_ALL | OBJSTA_DMG_ALL );
	ResetState( OBJSTA_ALL );
	
	if( m_dwState )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "There is still a value that has not been cleared. %08x, %08x" ), dwState, m_dwState );
		m_dwState = 0; 
	}
}

// dwState may contain a mix of OBJSTAs.
// Clears only the states to be reset while calling the corresponding handler.
void	CAction::ResetState( DWORD dwState )
{ 
	DWORD dw	= m_dwState;
	if( dwState & OBJSTA_MOVE_ALL )
	{
		OnEndMoveState();				// Call handler
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
	}
	
	if( dwState & OBJSTA_TURN_ALL )
	{
		OnEndTurnState();
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
	}
	
	if( dwState & OBJSTA_LOOK_ALL )
	{
		OnEndLookState();
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
	}
	
	if( dwState & OBJSTA_JUMP_ALL )
	{
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
		OnEndJumpState( dw );
	}
	
	if( dwState &	OBJSTA_ATK_ALL )
	{
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
		OnEndAttackState(dw);
	}
	
	if( dwState &	OBJSTA_DMG_ALL )
	{
		OnEndDamageState();
		m_dwState &= (~dwState);		// Clear the corresponding bit value.
	}
	
	if( dwState & OBJSTA_ACTION_ALL )
	{
		OnEndActionState();
		m_dwState &= (~dwState);
	}
}

void CAction::SetState( DWORD dwType, DWORD dwState )
{
	ResetState(dwType);	m_dwState |= dwState;
}

void CAction::__ForceSetState( DWORD dwState )
{
	m_dwState = dwState;
}

void CAction::SetMoveState( DWORD dwState )
{
	ResetState(OBJSTA_MOVE_ALL);	m_dwState |= dwState;
}

