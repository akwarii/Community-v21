#include "stdafx.h"
#include "dpsrvr.h"
#include "user.h"
#include <worldmng.h>
#include <misc.h>

#include <guild.h>
extern	CGuildMng	g_GuildMng;


#include "..\Common\Ship.h"


#include "..\AIInterface\AIPet.h"

#include <Party.h>
extern	CPartyMng			g_PartyMng;
extern	CWorldMng			g_WorldMng;

#include "..\Network\ErrorCode.h"


void CDPSrvr::OnUseSkill( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE /*lpBuf*/, u_long /*uBufSize*/ )
{
	WORD wType		= 0;			// Variable distinguishing job skill vs license skill - 2005.10.04 meaningless
	WORD wId		= 0;
	OBJID objid		= 0;
	int	 nUseType	= 0;
	BOOL bControl	= FALSE;

	ar >> wType >> wId >> objid >> nUseType >> bControl;
	wType = 0;


	FLWSUser* pUser	= g_xWSUserManager->GetUser( dpidCache, dpidUser );
	if( IsValidObj( (CObj*)pUser ) == FALSE )
	{
		return;
	}

	if( pUser->m_vtInfo.VendorIsVendor() )
	{
		pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
		return;
	}

	if( pUser->m_bAllAction == FALSE )
	{
		pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
		return;
	}

	const int nIdx = wId;
	if( nIdx < 0 || nIdx >= MAX_SKILL_JOB )
	{
		pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
		return;
	}

	if( _GetContentState( CT_NEWUI_19 ) == CS_VER1 )	// 18th or lower..
	{
		const DWORD dwResult	= pUser->DoUseSkill( wType, nIdx, objid, (SKILLUSETYPE)nUseType, bControl );
		if( dwResult == FSC_SKILLUSE_SUCCESS )	// Skill use succeeded, and
		{
			if( nUseType == SUT_QUEUESTART )	// it was told to execute via the skill queue.
			{
				pUser->m_playTaskBar.m_nUsedSkillQueue = SKILL_QUEUE_USE;		// Leave a mark that the skill queue is running.
			}
		}
		else
		{
			pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
			return;
		}
	}
	else		// 19th or higher..
	{
		/*
		If the first skill fails when using skills via an action slot, the action slot cannot be used at all, so
		when the first skill is unusable due to cooldown, treat the action slot as used and skip skills still on cooldown.
		If all skills are still on cooldown, it cannot be used..
		*/
		if( nUseType == SUT_QUEUESTART ) {
			if( pUser->m_playTaskBar.CanUseSkillQueue( pUser ) == false || pUser->m_playTaskBar.ExistCanUseSkillByActionSlot( pUser ) == false ) {
				pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
				return;
			}

			const DWORD dwResult = pUser->DoUseSkill( wType, nIdx, objid, (SKILLUSETYPE)nUseType, bControl );

			if( dwResult == FSC_SKILLUSE_SUCCESS ) {
				pUser->m_playTaskBar.m_nUsedSkillQueue = SKILL_QUEUE_USE;		// Leave a mark that the skill queue is running.
				pUser->m_playTaskBar.SetUseSkillQueue();
			}
			else if( dwResult == FSC_SKILLUSE_SKIP ) {
				pUser->m_playTaskBar.m_nUsedSkillQueue = SKILL_QUEUE_USE;		// Leave a mark that the skill queue is running.
				pUser->AddActionSlotSkillSkip_HardCording( SUT_QUEUESTART );
				if( pUser->m_playTaskBar.SetNextSkill( pUser ) == true ) {
					pUser->m_playTaskBar.SetUseSkillQueue();
				}
				else {
					pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_USE_ACTION_SLOT_NOTI );
				}
			}
			else {
				pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
				return;
			}
		}
		else {
			const DWORD dwResult	= pUser->DoUseSkill( wType, nIdx, objid, (SKILLUSETYPE)nUseType, bControl );
			if( dwResult != FSC_SKILLUSE_SUCCESS ) {
				pUser->AddHdr( GETID( pUser ), SNAPSHOTTYPE_CLEAR_USESKILL );
				return;
			}
		}
	}
}
/*
void CDPSrvr::OnDoCollect( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
}
*/
// Log the error code received from the client.
void CDPSrvr::OnError( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE /*lpBuf*/, u_long /*uBufSize*/)
{
	FLWSUser* pUser	= g_xWSUserManager->GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int		nCode, nData;
		ar >> nCode >> nData;
		switch( nCode )
		{
		case FE_GENERAL:
			break;
		case FE_INVALIDATTACKER:	// When the attacker is invalid on the client (ghost mob bug)
			{
#ifndef _DEBUG
				OBJID idAttacker = (OBJID)nData;
				CMover *pAttacker = prj.GetMover( idAttacker );
				if( IsValidObj(pAttacker) )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "FE_INVALIDATTACKER Victim:%s(%f,%f,%f), Attacker:%s(%f,%f,%f)" ), pUser->GetName(), pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z,
						pAttacker->GetName(), pAttacker->GetPos().x, pAttacker->GetPos().y, pAttacker->GetPos().z );
					pUser->AddCorrReq( pAttacker );	// Send the invalid attacker back to the requesting client.
				}
				else
					FLERROR_LOG( PROGRAM_NAME, _T( "FE_INVALIDATTACKER Victim:%s(%f,%f,%f) Damn, pAttacker is Invalid on the server too. 0x%08x" ),
					pUser->GetName(), pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z,
					nData );
				
#endif // not debug
				//		case NEXT:
				
			}
			break;
		}
	} else
		FLERROR_LOG( PROGRAM_NAME, _T( "pUser - Invalid %d %d" ), dpidCache, dpidUser );
}

void CDPSrvr::OnShipActMsg( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE /*lpBuf*/, u_long /*uBufSize*/ )
{
	DWORD dwMsg;
	OBJID idShip;
	int nParam1, nParam2;
	ar >> dwMsg >> nParam1 >> nParam2 >> idShip;
	
	FLWSUser* pUser	= g_xWSUserManager->GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( IsInvalidObj( pUser->GetIAObjLink() ) )		return;
		if( idShip != pUser->GetIAObjLink()->GetId() )
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "ID sent from client (%d) differs from ID on server (%d)" ), idShip, pUser->GetIAObjLink()->GetId() );
			return;
		}
		
		CShip *pShip = prj.GetShip( idShip );
		if( IsValidObj( pShip ) )
		{
			pShip->SendActMsg( (OBJMSG)dwMsg, nParam1, nParam2, 0 );
			//			g_DPCoreClient.SendShipActMsg( pUser, dwMsg, nParam1, nParam2 );
			g_xWSUserManager->AddShipActMsg( pUser, pShip, dwMsg, nParam1, nParam2 );
		}
	}
}

void CDPSrvr::OnLocalPosFromIA( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE /*lpBuf*/, u_long /*uBufSize*/ )
{
	D3DXVECTOR3 vLocal;
	OBJID		idIA;
	ar >> vLocal >> idIA;
	
	FLWSUser* pUser	= g_xWSUserManager->GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		// Received the relative coordinates of the landing point from the client.
		// Synchronize these coordinates on the server
		CShip *pIA = prj.GetShip( idIA );
		if( IsInvalidObj( pIA ) )	return;

		
		D3DXVECTOR3 vPos = pIA->GetPos() + vLocal;		// Create new coordinates by combining the IA object on the server with the local coordinates received from the client
		pUser->SetPos( vPos );
		pUser->SetIAObjLink( pIA );
	}
}