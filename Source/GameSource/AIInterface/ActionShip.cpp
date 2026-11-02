#include "StdAfx.h"
#include "ActionShip.h"
#include "..\Common\Ship.h"

#ifdef __CLIENT
#include "../Neuz/DPClient.h"
extern	CDPClient	g_DPlay;
#endif


CActionShip::CActionShip()
{
	Init();
}

CActionShip::~CActionShip()
{
	Destroy();
}

void CActionShip::Init( void )
{
	m_pShip = NULL;
}

void CActionShip::Destroy( void )
{
	// Destruction code.

	Init();
}

//
//
//
int	CActionShip::Process( void )
{
	CShip *pShip = m_pShip;
	
	if( GetState() == 0 )
	{
		SendActMsg( OBJMSG_STAND );
	}

	if( GetState() & OBJSTA_MOVE_ALL )
		ProcessState( GetState() & OBJSTA_MOVE_ALL );

	if( GetState() & OBJSTA_TURN_ALL )	// Left/right turn
		ProcessState( GetState() & OBJSTA_TURN_ALL );
	
	if( GetState() & OBJSTA_LOOK_ALL )	// Altitude up/down
		ProcessState( GetState() & OBJSTA_LOOK_ALL );

	if( GetState() & OBJSTA_ATK_ALL )	// Fire
		ProcessState( GetState() & OBJSTA_ATK_ALL );

	if( GetState() & OBJSTA_DMG_ALL )	// Hit.
		ProcessState( GetState() & OBJSTA_DMG_ALL );

	if( GetTurnState() == 0 )		// Gradually stopping when the turn stops.
	{
		if( pShip->m_fAccAng > 0 )		// Was turning left.
		{
			pShip->m_fAccAng -= 0.002f;
			if( m_pShip->m_fAccAng < 0 )
				m_pShip->m_fAccAng = 0;
		} else
		if( pShip->m_fAccAng < 0 )
		{
			pShip->m_fAccAng += 0.002f;
			if( m_pShip->m_fAccAng > 0 )
				m_pShip->m_fAccAng = 0;
		}
		if( m_pShip->m_fAccAng )
			m_pShip->SetAngle( m_pShip->GetAngle() + m_pShip->m_fAccAng );
	}

	return TRUE;
}

#define AE_SUCCESS	 1		// The command was executed successfully.
#define AE_ALREADY	 0		// Already running, so do not run again.
#define AE_FAIL		-1		// Not a suitable situation to execute the command, so just return.

//
// Execute the first moment a command is given to the object and switch the state.
// return : #define AE_xxxx reference.
int	CActionShip::SendActMsg( OBJMSG dwMsg, int nParam1, int nParam2, int /*nParam3*/ )
{
#ifndef __CLIENT
	UNREFERENCED_PARAMETER( nParam1 );
	UNREFERENCED_PARAMETER( nParam2 );
#endif //__CLIENT

	switch( dwMsg )
	{
	case OBJMSG_STAND:	// Stay in idle state.
		if( GetMoveState() == OBJSTA_STAND )	return AE_ALREADY;		// Already running, so return.
		SetMoveState( OBJSTA_STAND );		// Switch to idle state.
		break;
	case OBJMSG_STOP:	// Stop.
		if( GetMoveState() == 0 )	return AE_ALREADY;		// Already stopped, so return.
		ResetState( OBJSTA_MOVE_ALL );		// Release the movement state
		SetMoveState( OBJSTA_STAND );
		break;
	case OBJMSG_FORWARD:	// Start moving forward.
		if( GetMoveState() == OBJSTA_FMOVE )	return AE_ALREADY;	// Return if already moving forward.
		SetMoveState( OBJSTA_FMOVE );	// Switch to forward state.
		break;
	
	case OBJMSG_LTURN:	// Start turning left.
		if( GetTurnState() == OBJSTA_LTURN )	return AE_ALREADY;	// Already turning left.
		SetTurnState( OBJSTA_LTURN );
		break;
	case OBJMSG_RTURN:	// Start turning right.
		if( GetTurnState() == OBJSTA_RTURN )	return AE_ALREADY;	// Already turning right.
		SetTurnState( OBJSTA_RTURN );
		break;
	case OBJMSG_STOP_TURN:	// Stop turning.
		if( GetTurnState() == 0 )	return AE_ALREADY;	// Already stopped.
		ResetState( OBJSTA_TURN_ALL );	// Release turn state.
		break;

	case OBJMSG_LOOKUP:		// Ascend in altitude.
		if( GetLookState() == OBJSTA_LOOKUP )	return AE_ALREADY;	// Already ascending.
		SetLookState( OBJSTA_LOOKUP );
		break;
	case OBJMSG_LOOKDOWN:	// Descend in altitude.
		if( GetLookState() == OBJSTA_LOOKDOWN )	return AE_ALREADY;	// Already descending
		SetLookState( OBJSTA_LOOKDOWN );
		break;
	case OBJMSG_STOP_LOOK:	// Stop ascending/descending.
		if( GetLookState() == 0 )	return AE_ALREADY;	// Already stopped.
		ResetState( OBJSTA_LOOK_ALL );	// Release ascend/descend state
		break;
	}
#ifdef __CLIENT
	if( m_pShip->GetMover()->IsActiveMover() )
		g_DPlay.SendShipActMsg( m_pShip, dwMsg, nParam1, nParam2 );
#endif // CLIENT	
	return 1;
}

//
// Execute the object's current state
//
void CActionShip::ProcessState( DWORD dwState, float /*fSpeed*/ )
{
	CShip *pShip = m_pShip;
	FLOAT fAng = pShip->GetAngle();
	
	switch( dwState )
	{
	case OBJSTA_STAND:	// Idle
		pShip->m_vAcc = D3DXVECTOR3( 0, 0, 0 );		// No thrust in idle state.
		break;
	case OBJSTA_FMOVE:	// Moving forward
		AngleToVectorXZ( &pShip->m_vAcc, fAng, 0.001f );		// Generate thrust in the fAng direction.
		break;
	case OBJSTA_LTURN:	// Turning left
		pShip->m_fAccAng += 0.01f;
		if( pShip->m_fAccAng > 0.1f )
			pShip->m_fAccAng = 0.1f;
		fAng += pShip->m_fAccAng;
		pShip->SetAngle( fAng );
		break;
	case OBJSTA_RTURN:	// Turning right.
		pShip->m_fAccAng -= 0.01f;
		if( pShip->m_fAccAng < -0.1f )
			pShip->m_fAccAng = -0.1f;
		fAng += pShip->m_fAccAng;
		pShip->SetAngle( fAng );
		break;
	case OBJSTA_LOOKUP:		// Ascending in altitude
		pShip->m_vAcc.y += 0.0001f;
		break;
	case OBJSTA_LOOKDOWN:	// Descending in altitude
		pShip->m_vAcc.y -= 0.0001f;
		break;

	}
}

