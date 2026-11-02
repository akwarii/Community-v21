#include "stdafx.h"
#include "defineText.h"
#ifdef __CLIENT
#include "AppDefine.h"
#endif

#include "ModelObject.h"

#ifdef __CLIENT
#include "../Neuz/DPClient.h"
extern	CDPClient	g_DPlay;
#else	// __CLIENT
#ifdef __WORLDSERVER
#include "../WorldServer/User.h"
#include "WorldMng.h"
extern	CWorldMng	g_WorldMng;
#endif	// __WORLDSERVER
#endif	// __CLIENT

#include "ship.h"


/*--------------------------------------------------------------------------------------------------------


											Mover act command


----------------------------------------------------------------------------------------------------------*/

void	CMover::SetCmd( OBJACT cmd, int nParam1, int nParam2, int nParam3 )
{
	m_oaCmd = cmd;
	m_nCParam[0] = nParam1;		// Command parameter.
	m_nCParam[1] = nParam2;
	m_nCParam[2] = nParam3;
}

//
// fRange = reach range.  Default 0.0f means get as close as the other party radius.
void CMover::SetDestObj( OBJID objid, float fRange, BOOL bSend )
{
#ifndef __WORLDSERVER
	if( bSend && IsActiveMover() && m_idDest != objid )
	{
		CMover* pTarget = prj.GetMover( m_idDest );
		if( pTarget )
		{
			if( pTarget->IsPlayer( ) )
				g_DPlay.SendPlayerBehavior();	// When moving to a new Obj, sync once....
		}
		g_DPlay.SendPlayerDestObj( objid, fRange );
	}
#endif	// not __WORLDSERVER

#ifdef __WORLDSERVER
	// Added this because nothing is sent to clients when the server runs SetDestObj.
	if( bSend )
	{
		if( m_idDest != objid || m_fArrivalRange != fRange )
			g_xWSUserManager->AddMoverSetDestObj( this, objid, fRange, FALSE );
	}
#endif	// __WORLDSERVER

	if( m_idDest != objid )
		m_idDest	    = objid;
	m_fArrivalRange = fRange;
	ClearDestPos();



#ifdef __CLIENT
	m_oaCmd = OBJACT_NONE;		// If only this is called without going through the CMD_ series, release the Cmd.
#endif // Client

//	if( IsPlayer() )
//		FLTRACE_LOG( PROGRAM_NAME, _T( "SetDestObj %08x" ), objid );
}

//
//
void CMover::SetDestPos( const D3DXVECTOR3 & vDestPos, bool bForward, BOOL fTransfer )
{
#ifndef __CLIENT
	UNREFERENCED_PARAMETER( fTransfer );
#endif

	m_vDestPos	= vDestPos;

#ifdef __CLIENT	//improved sync between movers
	m_bForward	= true;				//sun
#else //__CLIENT
	m_bForward	= bForward;
#endif //__CLIENT

	D3DXVECTOR3	vDir = GetPos() - m_vDestPos;

	m_bPositiveX = ( vDir.x > 0.0f );
	m_bPositiveZ = ( vDir.z > 0.0f );

	ClearDestObj();

#ifdef __CLIENT
	if( IsActiveMover() && fTransfer ) 
	{
		g_DPlay.PutPlayerDestPos( vDestPos, bForward );
	}
#endif
}

// When a move click is made on an IA object....
#ifdef __IAOBJ0622
void CMover::SetDestPos( CShip *pIAObj, const D3DXVECTOR3 &vDestPos )
{
	if( NULL == GetIAObjLink() )
		return;

	m_pIADestPos = pIAObj;
	
	D3DXMATRIX mTrans, mInvIA, mLocal;
	D3DXMatrixTranslation( &mTrans, vDestPos.x, vDestPos.y, vDestPos.z );		// Convert world coordinates to a matrix
	D3DXMatrixInverse( &mInvIA, NULL, pIAObj->GetMatrixWorldPtr() );			// Inverse matrix of IAObj.
	D3DXMatrixMultiply( &mLocal, &mTrans, GetIAObjLink()->GetInvTM() );	// Local matrix from the IA object.

	D3DXVECTOR3 vLocal;
	vLocal.x = mLocal._41;
	vLocal.y = mLocal._42;
	vLocal.z = mLocal._43;
	
	SetDestPos( vLocal, true, FALSE );	// do not transfer

#ifdef __CLIENT
	if( IsActiveMover() )
	{
		g_DPlay.PutPlayerDestPos( vLocal, true, 0, pIAObj->GetId() );
	}
#endif	// __CLIENT
}
#endif	// __IAOBJ0622

FLOAT	CMover::GetAttackRange( DWORD dwAttackRange )
{
	float fAttRange = 0.0f;
	switch( dwAttackRange )
	{
	case AR_SHORT:	fAttRange = 2.0f;	break;
	case AR_LONG:	fAttRange = 3.0f;		break;
	case AR_FAR:	fAttRange = 4.0f;		break;
	case AR_RANGE:	fAttRange = 10.0f;		break;
	case AR_WAND:	fAttRange = 15.0f;		break;
	case AR_HRANGE: fAttRange = 6.0f;	break;
	case AR_HWAND:	fAttRange = 18.0f;		break;	//sun: 10th succession system	Neuz, World, Trans
	default:		fAttRange = 0.0f;		break;
	}
//sun: 10th succession system	Neuz, World, Trans
	int  nTmpATR = GetParam( DST_HAWKEYE_RATE, 0 );
	if( nTmpATR > 0 )
	{
		nTmpATR += 100;
		fAttRange =  fAttRange * nTmpATR / 100;
	}

	return fAttRange;
}

//
// When commanding UseSkill from outside, call it through this.
// sutType : whether the skill was used in rapid succession from the skill queue or used normally.c
//
int	CMover::CMD_SetUseSkill( OBJID idTarget, int nSkillIdx, SKILLUSETYPE sutType )
{
	m_oaCmd = OBJACT_NONE;
	//FLTRACE_LOG( PROGRAM_NAME, _T( "CMD_SetUseSkill( " ) );
	if( m_pActMover->IsFly() )	return 0;				// Skill use prohibited while flying.
	if( m_pActMover->IsActAttack() )	return 0;
	if( m_pActMover->IsActJump() )	return 0;			// Prohibited while jumping.
	if( m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL )		return 0;	// Skill use prohibited during damage fly.
	if( IsDie() )	return 0;		// Prohibited when dead.

	LPSKILL pSkill	= GetSkill( 0, nSkillIdx );		// Get the skill matching nIdx from the skills this has.
	if( pSkill == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s skill(%d) not found" ), m_szName, nSkillIdx );
		return 0;	// 
	}

	SkillProp* pSkillProp = pSkill->GetProp();
	if( pSkillProp == NULL )		// Get the property of the skill taken from the JobSkill list.
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s. skill(%d) property not found" ), m_szName, pSkill->dwSkill );
		return 0;	// 
	}
	
	if( IsPlayer() && IsStateMode( STATE_BASEMOTION_MODE ) )	// Prohibited while casting (preparation time).
	{
	#ifdef __CLIENT
		g_DPlay.SendStateModeCancel( STATE_BASEMOTION_MODE, STATEMODE_BASEMOTION_CANCEL );
	#endif 
		return 0;		
	}

	// Reach range - how close one must get. In meters
	float	fArrivalRange = 0.0f;		
	fArrivalRange = GetAttackRange( pSkillProp->dwAttackRange );
	
	switch( pSkillProp->dwUseChance )
	{
	case WUI_NOW:	// Used on oneself regardless of targeting.
		idTarget = GetId();
		break;
	case WUI_TARGETINGOBJ:	// Use on the selected target.
		{
#ifdef __CLIENT
		CObj *pFocusObj = GetWorld()->GetObjFocus();
		if( pFocusObj && pFocusObj->GetType() == OT_MOVER )
			idTarget = ((CMover*)pFocusObj)->GetId();
#else
		if( IsPlayer() )
			idTarget = ((FLWSUser *)this)->m_idSetTarget;
#endif // __CLIENT
		}

		break;
#ifdef __CLIENT
	case WUI_TARGETCURSORPTZ:
		{
			idTarget = GetId();
			
			CRect rect;
			D3DXVECTOR3 vPos;
			CWndWorld* pWndWorld;
			
			pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );

			rect = pWndWorld->GetClientRect();

			if( GetWorld()->ClientPointToVector( NULL, rect, pWndWorld->GetMousePoint(), &GetWorld()->m_matProj, &GetWorld()->GetCamera()->m_matView, &vPos, TRUE ) )
			{
#ifdef __SKILL0517
				AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pSkillProp->dwSubDefine, GetSkillLevel( pSkill ) );		// Get the property of the skill used in UseSkill
#else	// __SKILL0517
				AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pSkillProp->dwSubDefine, pSkill->dwLevel );		// Get the property of the skill used in UseSkill
#endif	// __SKILL0517
				if( pAddSkillProp == NULL )
				{
					FLERROR_LOG( PROGRAM_NAME, _T( "%s. No property for add skill (%d)." ), m_szName, nSkillIdx );
					return 0;	// property not found
				}
				
				FLOAT	fDist;
				FLOAT	fMaxDistSq;
				D3DXVECTOR3	vDist;
				fMaxDistSq  = (float)pAddSkillProp->dwSkillRange;
				fMaxDistSq *= fMaxDistSq;
				vDist = vPos - GetPos();
				fDist = D3DXVec3LengthSq( &vDist );	

				SetAngle( GetDegree(vPos, GetPos()) );		// Turn toward the target.
				
				// If the teleport destination is far, change it to the distance for the current skill
				if( fDist > fMaxDistSq )
				{
					FLOAT fLength;
					D3DXVECTOR3 vDirNor;
					D3DXVec3Normalize( &vDirNor, &vDist );
					fLength = (float)pAddSkillProp->dwSkillRange;
					float y = vPos.y;
					vPos = GetPos() + (vDirNor * fLength);
					vPos.y	= y;

					// If the spot changed to the skill distance is unreachable, look for a reachable area.
					int nAttr = GetWorld()->GetHeightAttribute( vPos.x, vPos.z );

					if( nAttr != HATTR_NONE ) 
					{
						while( nAttr != HATTR_NONE )
						{
							if( nAttr == HATTR_NOFLY )
								break;
							
							fLength -= 1.0f; // Calculate while shrinking by 1 meter at a time.
							vPos  = GetPos() + (vDirNor * fLength);
							nAttr = GetWorld()->GetHeightAttribute( vPos.x, vPos.z );

							// If movement is blocked both in front of and behind the character, keep calculating and moving until the rear is no longer blocked
							// Therefore, if it exceeds the teleport skill range, teleport back to the original position
							D3DXVECTOR3 vTemp = vPos - GetPos();
							float fTemp = D3DXVec3LengthSq( &vTemp );
							if(fTemp > fMaxDistSq)
							{
								vPos = GetPos();
								break;
							}
						}
						
						// Shrink once more
						fLength -= 1.0f; 
						vPos = GetPos() + (vDirNor * fLength);

						// The shrunk spot may be an unreachable area.
						nAttr = GetWorld()->GetHeightAttribute( vPos.x, vPos.z );
						if( nAttr != HATTR_NONE )
						{
							vPos = GetPos();
						}
					}
				}
				else // If the teleport destination is shorter than the skill distance
				{
					int nAttr = GetWorld()->GetHeightAttribute( vPos.x, vPos.z );

					FLOAT fLength;
					D3DXVECTOR3 vDirNor;
					D3DXVec3Normalize( &vDirNor, &vDist );
					fLength = 0.0f;

					while( nAttr != HATTR_NONE )
					{
						if( nAttr == HATTR_NOFLY )
							break;

						fLength -= 1.0f;
						vPos = GetPos() + (vDirNor * fLength);
						
						nAttr = GetWorld()->GetHeightAttribute( vPos.x, vPos.z );

						// If movement is blocked both in front of and behind the character, keep calculating and moving until the rear is no longer blocked
						// Therefore, if it exceeds the teleport skill range, teleport back to the original position
						D3DXVECTOR3 vTemp = vPos - GetPos();
						float fTemp = D3DXVec3LengthSq( &vTemp );
						if(fTemp > fMaxDistSq)
						{
							vPos = GetPos();
							break;
						}
					}
				}

				if( IsActiveMover() && g_eLocal.GetState( EVE_SCHOOL ) )	// If it is the school event server.
				{
					D3DXVECTOR3 v1, v2;
					v1 = GetPos();	v1.y += 0.1f;
					v2 = vPos;		v2.y += 0.1f;
					if( GetWorld()->IntersectObjLine( NULL, v1, v2, FALSE, FALSE ) )	// Teleport does a line check.
					{
						g_WndMng.PutString( prj.GetText(TID_GAME_NOMOVING), NULL, prj.GetTextColor(TID_GAME_NOMOVING) );
						g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
						return 0;
					}
				}

				pWndWorld->m_vTelePos = vPos;
			}
			else
			{
				g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
				g_WndMng.PutString( prj.GetText(TID_GAME_NOMOVING), NULL, prj.GetTextColor(TID_GAME_NOMOVING) );
				return 0;
			}
		}
		break;
#endif // __CLIENT
	}

	// Check only when used on others...
	if( idTarget != GetId() )		
	{
		CMover *pTarget = prj.GetMover( idTarget );
		if( IsValidObj(pTarget) )
		{
			if( pSkillProp->IsDebuff() == TRUE )	// A harmful skill 
				if( IsAttackAble(pTarget) == FALSE )	// Cannot be used if attacking is not allowed.
					return 0;
				
			if( pSkill->dwSkill == SKILL_INDEX( 45, SI_ASS_HEAL_RESURRECTION ) )	// When resurrection is used
			{
				if( pTarget->IsNPC() || pTarget->IsDie() == FALSE )		// Cancel if the target is an NPC or is not dead
					return 0;
			} else
			{
				if( pTarget->IsDie() )		// When a non-resurrection skill is used, it cannot be used if the target is dead.
					return 0;
			}
		}
	}

	// Close in on target.
	bool bSetDestObj = false;
	switch( pSkillProp->dwExeTarget )
	{
	case EXT_SELFCHGPARAMET:	// Type used on the caster itself
		idTarget = GetId();		// Set the target to oneself.
		//SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target. << why is this needed? -.-?
		bSetDestObj = true;
		break;
	case EXT_MAGICATKSHOT:
	case EXT_MAGICATK:			// Attack the target with magic from a distance
	case EXT_MAGICSHOT:
		if( idTarget == NULL_ID )	return 0;			// Fail if there is no target or it is invalid.
		//SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target. The approach range is the fArrivalRange value..
		bSetDestObj = true;
		break;
	case EXT_ANOTHERWITH:		// Cast on myself or another person
		if( idTarget == NULL_ID )	// If no target is selected
			idTarget = GetId();		// Target oneself
		//SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target.
		bSetDestObj = true;
		break;
	case EXT_AROUNDATK:			// Target the enemies around me.
		idTarget = GetId();		// Set the target to oneself.
		//SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target.
		bSetDestObj = true;
		break;
	case EXT_OBJCHGPARAMET:		// Use on others
	default:	// Otherwise, close in on all.
		if( idTarget == NULL_ID )	return 0;			// Fail if there is no target or it is invalid.
		//SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target.
		bSetDestObj = true;
		break;
	}

	if( bSetDestObj ) {
#ifdef __WORLDSERVER
		SetDestObj( idTarget, fArrivalRange, FALSE );		// Set idTarget as the move target.
		g_xWSUserManager->AddMoverSetDestObj( this, idTarget, fArrivalRange, TRUE );
#else // __WORLDSERVER
		SetDestObj( idTarget, fArrivalRange, TRUE );		// Set idTarget as the move target.
#endif // __WORLDSERVER
	}
	
	ClearActParam();
	SetCmd( OBJACT_USESKILL, nSkillIdx, idTarget, sutType );		// Set the command to run when in range.
	FLTRACE_LOG( PROGRAM_NAME, _T( ") CMD_SetUseSkill" ) );

	return 1;
}

class CWndWorld;

void	CMover::CMD_SetMeleeAttack( OBJID idTarget, FLOAT fRange )
{
	PT_ITEM_SPEC pProp = GetActiveHandItemProp();
	if( pProp->dwItemKind2 == IK2_TOOLS )			// Cannot attack while holding a tool.
		return;

	if( m_pActMover->IsActAttack() )	
		return;
	if( IsDie() )	
		return;										// Prohibited when dead.

	// The yoyo is a melee attack but attacks from a slight distance. ( refers to property )
	if( pProp->dwItemKind3 == IK3_YOYO )
		fRange = GetAttackRange( pProp->dwAttackRange );
	
#ifdef __CLIENT
	ClearActParam();
	SetDestObj( idTarget, fRange );		// Set idTarget as the move target.
	SetCmd( OBJACT_MELEE_ATTACK, idTarget );		// Set the command to run when in range.
#elif defined(__WORLDSERVER)
	if( GetDestId() == idTarget )	// Prevent duplicate packet transmission
		return;

	SetDestObj( idTarget, fRange, TRUE );		// Set idTarget as the move target.
//	g_xWSUserManager->AddMoverSetDestObj( this, idTarget, fRange );
#endif // WORLDSERVER
}

/*
void	CMover::CMD_SetCollect( CObj *pObj )
{
	if( IsInvalidObj( pObj ) )	return;
	if( pObj->GetType() != OT_MOVER )	return;
	if( m_pActMover->IsActAttack() )	return;
	if( m_pActMover->IsActJump() )		return;
	if( m_pActMover->IsActDamage() )		return;
	if( IsDie() )	return;		// Prohibited when dead.
	
	CMover *pTarget = (CMover *)pObj;
	ClearActParam();
	SetDestObj( pTarget->GetId(), 3.0f );		// Set idTarget as the move target.
	SetCmd( OBJACT_COLLECT, pTarget->GetId() );		// Set the command to run when in range.
}
*/
//
//
//
void	CMover::CMD_SetRangeAttack( OBJID idTarget, int nPower )
{
	FLTRACE_LOG( PROGRAM_NAME, _T( "CMD_SetRangeAttack(%d, %d)" ), idTarget, nPower );

	if( m_pActMover->IsActAttack() )		// Cancel if already attacking.
		return;

	if( IsDie() )	
		return;								// Prohibited when dead.
	
	PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();
	if( pItemProp == NULL )		
		return;
	
	if( pItemProp->dwItemKind3 != IK3_BOW )	// Error if the held weapon is not a bow
#ifdef __ADDWEAPON_CROSSBOW16
		if( pItemProp->dwItemKind3 != IK3_CROSSBOW )	// Error if it is not a crossbow either 
#endif //__ADDWEAPON_CROSSBOW16
		return;
	
	if( IsBullet( pItemProp ) == FALSE )
		return;
	
	ClearActParam();
	SetDestObj( idTarget, GetAttackRange( pItemProp->dwAttackRange ), TRUE );		// Set the move target (idTarget) and its distance 
	SetCmd( OBJACT_RANGE_ATTACK, idTarget, nPower, 0 );		// Set the command to run when in range.
}

void	CMover::CMD_SetMagicAttack( OBJID idTarget, int nMagicPower )
{
	FLTRACE_LOG( PROGRAM_NAME, _T( "CMD_SetMagicAttack(%d, %d)" ), idTarget, nMagicPower );

	if( m_pActMover->IsActAttack() )		// Cancel if already attacking.
		return;
	if( IsDie() )	return;		// Prohibited when dead.
	
	// Get the property of the wand in hand
	// Calculate range
	PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();
	if( pItemProp == NULL )		return;

	if( pItemProp->dwItemKind3 != IK3_WAND /*&& pItemProp->dwItemKind3 != IK3_STAFF*/ )	//Staff->ata2k	// Cancel if the held weapon is not a wand
		return;
	
	// Reach range - how close one must get. In meters
	float	fArrivalRange = GetAttackRange( AR_WAND );
	
	ClearActParam();
	SetDestObj( idTarget, fArrivalRange );		// Set idTarget as the move target.
	SetCmd( OBJACT_MAGIC_ATTACK, idTarget, nMagicPower );		// Set the command to run when in range.
}

// Move command to position vPos
void	CMover::CMD_SetMoveToPos( const D3DXVECTOR3 &vPos )
{
	SetDestPos( vPos );
}

// Move to position of idObj
void	CMover::CMD_SetMoveToObj( OBJID idObj )
{
	SetDestObj( idObj );
}

void	CMover::CMD_SetUseItem( CCtrl *pCtrl )
{
	if( m_pActMover->IsFly() ) {
		return;
	}
	
	ClearActParam();
	SetDestObj( pCtrl );
	SetCmd( OBJACT_USEITEM );		// Set the command to run when in range.
}



/*--------------------------------------------------------------------------------------------------------


											Mover act parameter
											

----------------------------------------------------------------------------------------------------------*/

void	CMover::SetActParam( OBJACT act, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5 )
{
	m_oaAct = act;				
	m_nAParam[0] = nParam1;		// Command parameter.
	m_nAParam[1] = nParam2;
	m_nAParam[2] = nParam3;
	m_nAParam[3] = nParam4;		// Attack determination when not a skill( dwAtkFlag(AF_GENERIC, AF_MAGIC, AF_MISS, ... ) : replaces CActionMover::m_dwAtkFlags
	m_nAParam[4] = nParam5;
}


