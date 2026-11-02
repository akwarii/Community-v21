#include "StdAfx.h"
#include "Ship.h"

#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#endif



#define		FRIC_AIR	0.011f		// Friction coefficient during flight

CShip::CShip()
{
	m_dwType	= OT_SHIP;
	m_Act.SetShip( this );
	Init();
}

CShip::~CShip()
{
	Destroy();
}

void CShip::Init( void )
{
	m_pMover = NULL;
	m_vDelta.x = m_vDelta.y = m_vDelta.z = 0;
	m_vDeltaUnit.x = m_vDeltaUnit.y = m_vDeltaUnit.z = 0;
	m_vAcc.x = m_vAcc.y = m_vAcc.z = 0;
	m_fAccAng = 0;
	m_nCount = 0;
	m_fDeltaAng = 0;
	memset( m_LinkCtrl, 0, sizeof(m_LinkCtrl) );
	
}

void CShip::Destroy( void )
{
	Init();
}

OBJID *CShip::FindCtrl( OBJID idCtrl )
{
	int		i;
	OBJID *pList = m_LinkCtrl;
	OBJID *pNode;
	
	for( i = 0; i < MAX_LINKCTRL; i ++ )
	{
		pNode = pList++;
		if( *pNode == 0 ) continue;		// No need to check empty nodes.
		if( *pNode == idCtrl )
			return pNode;
	}

	return NULL;
}

void CShip::AddCtrl( OBJID idCtrl )	
{	
	int		i;
	OBJID *pList = m_LinkCtrl;
	OBJID *pNode;
	BOOL	bSuccess = FALSE;
	
	for( i = 0; i < MAX_LINKCTRL; i ++ )
	{
		pNode = pList++;
		if( *pNode ) continue;		// If not an empty node, look for another node.
		*pNode = idCtrl;			// Fill the empty node.
		bSuccess = TRUE;
		break;
	}

	if( bSuccess == FALSE )
		FLERROR_LOG( PROGRAM_NAME, _T( "Add failed." ) );
}

// Find and delete idCtrl.
void CShip::RemoveCtrl( OBJID idCtrl )
{
	int		i;
	OBJID *pList = m_LinkCtrl;
	OBJID *pNode;
	
	for( i = 0; i < MAX_LINKCTRL; i ++ )
	{
		pNode = pList++;
		if( *pNode == 0 ) continue;
		if( *pNode == idCtrl )
			*pNode = 0;			// Delete the node.
		return;
	}
}


void CShip::Control( void )
{
#ifdef __CLIENT
	static BOOL	s_bAcced = 0;
	static BOOL	s_bLefted = 0;
	static BOOL	s_bRighted = 0;
	static BOOL s_bBoarded = 0;

	const PFLSHORTCUTKEY_CONTROL pShortcutKey_Control = g_xKeyManager->GetShortcutKey_Control();

	BOOL bAcc	= g_bKeyTable[ pShortcutKey_Control->KeyJump	];
	BOOL bLeft	= g_bKeyTable[ pShortcutKey_Control->KeyLeft	];
	BOOL bDown	= g_bKeyTable[ pShortcutKey_Control->KeyUp		];
	BOOL bRight = g_bKeyTable[ pShortcutKey_Control->KeyRight	];
	BOOL bUp	= g_bKeyTable[ pShortcutKey_Control->KeyDown	];
	BOOL bBoard = g_bKeyTable[ 'B' ];
	
	if( bAcc && !s_bAcced )		// Accelerate/stop toggle.
	{
		if( m_Act.GetMoveState() == OBJSTA_FMOVE )		// If moving forward
			SendActMsg( OBJMSG_STOP );		// stop, and
		else
			SendActMsg( OBJMSG_FORWARD );	// otherwise start moving forward.
	}
	s_bAcced = bAcc;

	if( bLeft )
	{
		SendActMsg( OBJMSG_LTURN );		// Turn left
	} else
	if( bRight )
	{
		SendActMsg( OBJMSG_RTURN );		// Turn right.
	} else
	{
		SendActMsg( OBJMSG_STOP_TURN );	// If the left/right keys are not pressed, stop rotation.
	}

	if( bUp )
	{
		SendActMsg( OBJMSG_LOOKUP );
	} else
	if( bDown )
	{
		SendActMsg( OBJMSG_LOOKDOWN );
	} else
	{
		SendActMsg( OBJMSG_STOP_LOOK );	// If the up/down keys are not pressed, stop ascending/descending.
	}

	if( bBoard && !s_bBoarded )			// Release ship control.
	{
		g_pShip = NULL;
		SetMover( NULL );
	}
	s_bBoarded = bBoard;

	
#endif // CLIENT
}

void CShip::Process()
{
	D3DXMatrixInverse( GetInvTM(), NULL, &m_matWorld );		// The inverse matrix must be obtained from the matrix before the coordinate transform takes place.
	
	D3DXVECTOR3	vPos = GetPos();
	D3DXVECTOR3 vDeltaAccu;

	vDeltaAccu = D3DXVECTOR3(0, 0, 0);		// The accumulated vector must always be reset.

#ifdef __X15
	int		i;
	for( i = 0; i < 4; i ++ )
#endif	
	{
		m_Act.Process();			// Perform the object's current movement state.
		
		m_vDeltaUnit += m_vAcc;			// Add the new force to the current speed.
		m_vDeltaUnit *= (1.0f - FRIC_AIR);
		vDeltaAccu += m_vDeltaUnit;		// Used only at server 15 frames; accumulates 4 times.
	}
#ifdef __CLIENT
	FLOAT fLenSq = D3DXVec3Length( &m_vDelta );		// 1/60 sec speed
	extern int g_nFlySpeed;
	if( m_pMover->IsActiveMover() )
	{
		g_nFlySpeed = (int)( (fLenSq * 60.0f) * 60.0f * 60.0f );
		g_nFlySpeed	= (int)( g_nFlySpeed / 200.0f );
	}
	
#endif	

	m_vDelta = vDeltaAccu;		// This becomes this frame's movement amount for this.  Always make the final movement amount go into m_vDelta.
	vPos += m_vDelta;
	SetPos( vPos );
	m_fDeltaAng = m_fAccAng;
	
	// An IA object must carry other objects,
	// so the matrix must be updated in real time.
	UpdateLocalMatrix();		


	
}

//////////////////////////////////////////////////////////////////////////
CShipLoop::CShipLoop()
{
	Init();
}

CShipLoop::~CShipLoop()
{
	Destroy();
}

void CShipLoop::Init( void )
{
}

void CShipLoop::Destroy( void )
{
	Init();
}

//
//
//
void CShipLoop::Process()
{
	D3DXMatrixInverse( GetInvTM(), NULL, &m_matWorld );		// The inverse matrix must be obtained from the matrix before the coordinate transform takes place.
	
	D3DXVECTOR3	vPos = GetPos();
	D3DXVECTOR3 vDeltaAccu;
	FLOAT fAng = GetAngle();
	
	vDeltaAccu = D3DXVECTOR3(0, 0, 0);		// The accumulated vector must always be reset.
	m_fDeltaAng = 0.07f;
#ifdef __X15
	for( int i = 0; i < 4; i ++ )
#endif	
	{
		fAng += m_fDeltaAng;		// Keep rotating left
		AngleToVectorXZ( &m_vAcc, fAng, 0.05f );		// Generate thrust in the fAng direction.
		vDeltaAccu += m_vAcc;		// Used only at server 15 frames; accumulates 4 times.
	}
	
	m_vDelta = vDeltaAccu;
	vPos += m_vDelta;
	SetPos( vPos );
	SetAngle( fAng );
	
#ifdef __WORLDSERVER
	if( (m_nCount & 127) == 0 )
	{
		OBJID idCtrl = NULL_ID;

		g_xWSUserManager->AddSetPosAngle( this, GetPos(), GetAngle() );		// First sync the position of this (Ship).
		// Re-sync the positions of all linked ctrls.
		for( int i = 0; i < MAX_LINKCTRL; i ++ )		
		{
			if( m_LinkCtrl[i] == 0 )	continue;
			idCtrl = m_LinkCtrl[i];
			CCtrl *pCtrl = prj.GetCtrl( idCtrl );
			if( IsValidObj( pCtrl ) )
			{
				if( pCtrl->GetIAObjLink() == this )
					g_xWSUserManager->AddSetPosAngle( pCtrl, pCtrl->GetPos(), pCtrl->GetAngle() );		// Sync the position of this (Ship).
				else
					RemoveCtrl( pCtrl->GetId() );
			}
		}
	}
#endif
	
	// An IA object must carry other objects,
	// so the matrix must be updated in real time.
	UpdateLocalMatrix();		

	m_nCount ++;
}
