#include "stdafx.h"
#include "party.h"
 
#ifdef __CLIENT
	#include "Sfx.h"
	#include "../Neuz/DPClient.h"
	#include "DialogMsg.h"
	extern	CDPClient	g_DPlay;
	#include "defineText.h"
	#include "defineSound.h"
#endif	// __CLIENT

#ifdef	__WORLDSERVER
  #include "../WorldServer/User.h"
  #include "WorldMng.h"
  extern	CWorldMng	g_WorldMng;
#endif	// __WORLDSERVER

extern	CPartyMng	g_PartyMng;


#ifdef __CLIENT

void CMover::PlayCombatMusic()
{
	//gmpbigsun: battle music on off

	if( g_Option.m_bBattleBGM == FALSE )
		return;

	if( GetWorld()->GetID() == WI_WORLD_GUILDWAR )
		return;

	if( GetWorld()->GetID() == WI_DUNGEON_MUSCLE || GetWorld()->GetID() == WI_DUNGEON_KRRR || GetWorld()->GetID() == WI_DUNGEON_BEAR )
		return;
		
	if( GetWorld()->m_bIsIndoor == FALSE )
	{
		FLOAT x = GetPos().x;
		FLOAT z = GetPos().z;
		CRect rectSaintmorning( 7535, 1846, 9283, 3134 );

		if( rectSaintmorning.PtInRect( CPoint( (int)( x ), (int)( z ) ) ) )
			PlayMusic( BGM_BA_SAINTMORNING );
		else
		if( x < 4609 )
			PlayMusic( BGM_BA_DARKON );
		else
		if( x < 6309 )
			PlayMusic( BGM_BA_CRISIS );
		else
		if( x < 8138 )
			PlayMusic( BGM_BA_FLARIS );
		else
			PlayMusic( BGM_BA_SAINTMORNING );
	}
}
//
//
// For client
void CMover::ProcessMoveArrival( CCtrl *pObj )
{
	// Client handling
	if( IsActiveMover() )
	{
		BOOL bSendUseSkill = FALSE;
		switch( m_oaCmd )	// Handle the command after arriving at the target.
		{
		case OBJACT_USESKILL:
			if( pObj->GetType() == OT_MOVER && ( m_SkillTimerStop || m_SkillTimer.TimeOut() ) )
			{
				CWorld *pWorld = GetWorld();
				D3DXVECTOR3 vStart = GetPos();			vStart.y += 0.5f;
				D3DXVECTOR3 vEnd   = pObj->GetPos();	vEnd.y += 0.5f;

				if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
					g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
					break;
				}

				PlayCombatMusic();

				int nSkillIdx = GetCmdParam(0);
				OBJID idTarget = (OBJID)GetCmdParam(1);
				SKILLUSETYPE sutType = (SKILLUSETYPE)GetCmdParam(2);
				if( (m_dwReqFlag & REQ_USESKILL) == 0 )	// Must not send again while waiting for a response.
				{
					LPSKILL pSkill	= GetSkill( 0, nSkillIdx );		// Get the skill matching nIdx from the skills this has.
					if( pSkill == NULL )
					{
						FLERROR_LOG( PROGRAM_NAME, _T( "%s skill(%d) not found" ), m_szName, nSkillIdx );
						return;	// skill not found
					}

					if( pSkill->dwSkill == SKILL_INDEX( 107, SI_MAG_MAG_BLINKPOOL ) )
					{
						CWndWorld* pWndWorld;
						pWndWorld = (CWndWorld*)g_WndMng.m_pWndWorld;		
						{
							vStart = GetPos();		vStart.y += 1.0f;
							vEnd = pWndWorld->m_vTelePos;
							if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) )
							{
								g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
								g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
								break;
							}
						}
						
						//if(g_pMoveMark!=NULL) g_pMoveMark->m_pSfxObj->m_nCurFrame=180;
						g_pMoveMark = NULL;

						CreateSfx(g_Neuz.m_pd3dDevice,XI_INDEX( 63, XI_GEN_MOVEMARK01 ),pWndWorld->m_vTelePos);
					}

					else if( pSkill->dwSkill == SKILL_INDEX( 412, SI_WIN_YOYO_BACKSTEP ) )
					{
						if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) == TRUE )
						{
							g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
							g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
							break;
						}
					}

					// Determine whether it is a skill that can attack from behind
					// The plunder skill can be used from behind (let us decide it on the client for now~)
					if( pSkill->GetProp() && pSkill->GetProp()->dwAtkStyle == AS_BACK )
					{						
						D3DXVECTOR3 v3Pos;
						D3DXVECTOR3 v3PosSrc;
						D3DXVECTOR3 v3PosDest;
						
						// Direction vector 1
						v3PosSrc = pObj->GetPos() - GetPos();
						D3DXVec3Normalize( &v3PosSrc, &v3PosSrc );
						
						// Direction vector 2
						AngleToVectorXZ( &v3Pos, pObj->GetAngle(), 3.0f );
						v3PosDest = (pObj->GetPos()+v3Pos) - pObj->GetPos();
						D3DXVec3Normalize( &v3PosDest, &v3PosDest );
						
						FLOAT fDir = D3DXVec3Dot( &v3PosSrc, &v3PosDest );

						// Cannot use the skill unless behind!
						if( fDir < 0.3f )
						{
							g_WndMng.PutString( prj.GetText(TID_GAME_NEVERKILLSTOP) );
							break;
						}
					}
					
					// Must hold the Control key when using a beneficial skill on a chao
					if( g_eLocal.GetState( EVE_PK ) )
					{
						CMover * pMover;
						pMover = prj.GetMover( idTarget );
						if( IsValidObj(pMover) && pMover != g_pPlayer && pMover->IsPlayer() && pMover->IsChaotic() )
							if( pSkill->GetProp()->IsDebuff() == FALSE ) // Beneficial skill
								if( !(GetAsyncKeyState(VK_CONTROL) & 0x8000) )
									break;
					}
					
					FLTRACE_LOG( PROGRAM_NAME, _T( "OBJACT_USESKILL %d" ), nSkillIdx );
					
					ClearDestObj();
					g_DPlay.SendPlayerBehavior();
					SendActMsg( OBJMSG_STOP );		// Stop in place.
					
					BOOL bControl = ((GetAsyncKeyState(VK_CONTROL) & 0x8000)? TRUE:FALSE);
					g_DPlay.SendUseSkill( 0, nSkillIdx, idTarget, sutType, bControl );	// Notify that the skill will be used once the destination is reached.
					bSendUseSkill = TRUE;

					m_dwReqFlag |= REQ_USESKILL;	// Waiting for response
					
				}
				if( !m_SkillTimerStop )
					m_SkillTimer.Reset();
			}
			break;
		//------------------------------------------
		case OBJACT_MELEE_ATTACK:
			if( pObj->GetType() == OT_MOVER )
			{
				PT_ITEM_SPEC pItemProp = GetActiveHandItemProp(); 
				if( pItemProp && pItemProp->dwItemKind3 == IK3_YOYO )
				{
					CWorld *pWorld = GetWorld();
					D3DXVECTOR3 vStart = GetPos();			vStart.y += 0.5f;
					D3DXVECTOR3 vEnd   = pObj->GetPos();	vEnd.y += 0.5f;
					
					if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) )
					{
						g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
						break;
					}
				}
				
				ClearDestObj();
				g_DPlay.SendPlayerBehavior();
				DoAttackMelee( (CMover *)pObj );		// Normal attack on pObj.
			}
			break;
		//---------------------------------------------
		case OBJACT_MAGIC_ATTACK:
			if( pObj->GetType() == OT_MOVER )
			{
				PlayCombatMusic();

				OBJID	idTarget = GetCmdParam(0);
				int		nMagicPower = GetCmdParam(1);
				CMover *pTarget = prj.GetMover( idTarget );		// Read the target ID as a pointer.
				if( IsInvalidObj(pTarget) )		break;			// Cancel if the target is a bogus pointer.
				
				ClearDestObj();
				g_DPlay.SendPlayerBehavior();
				DoAttackMagic( pTarget, nMagicPower );
			}
			break;
		case OBJACT_RANGE_ATTACK:
			{
				if( pObj->GetType() == OT_MOVER )
				{
					PlayCombatMusic();

					OBJID	idTarget = GetCmdParam(0);
					int		nPower = GetCmdParam(1);
					CMover *pTarget = prj.GetMover( idTarget );		// Read the target ID as a pointer.
					if( IsInvalidObj(pTarget) )		break;			// Cancel if the target is a bogus pointer.
					
					ClearDestObj();
					g_DPlay.SendPlayerBehavior();
					DoAttackRange( pTarget, nPower, 0 );			// Put nPower into dwItemID.
				}				
			}
			break;
		//---------------------------------------------
		case OBJACT_USEITEM:
			ClearDestObj();	// Otherwise stop when the target is reached.
			SendActMsg( OBJMSG_STOP );
			SetAngle( GetDegree(pObj->GetPos(), GetPos()) );		// Turn toward the target.
			break;
		//---------------------------------------------
		case OBJACT_COLLECT:
//			ClearDestObj();	// Otherwise stop when the target is reached.
//			SendActMsg( OBJMSG_STOP );
//			SetAngle( GetDegree(pObj->GetPos(), GetPos()) );		// Turn toward the target.
//			g_DPlay.SendDoCollect( pObj );						// Send to the server.
			break;
		//---------------------------------------------
		default:
			ClearDestObj();	// Otherwise stop when the target is reached.
			SendActMsg( OBJMSG_STOP );
			g_DPlay.SendPlayerBehavior();
			break;
			
		}

		//gmpbigsun( 20110417, #23623 ActionSlot bug ) : client set Actionslot to the waiting state by itself, but restore it if Send fails
		if( OBJACT_USESKILL == m_oaCmd && FALSE == bSendUseSkill )
		{
			if( g_WndMng.m_pWndTaskBar )
				g_WndMng.m_pWndTaskBar->m_nExecute = 0;
		}

		SetCmd( OBJACT_NONE );
	}
	else
	{
		if( IsPlayer() )
			SendActMsg( OBJMSG_STOP );
	}
}
#else // Client
//
//
// For world server
void CMover::ProcessMoveArrivalBySynchronizer()
{
	CCtrl* pObj = GetDestObj();
	if( ::IsValidObj( pObj ) == TRUE )
		ProcessMoveArrival( pObj );
}

void CMover::ProcessMoveArrival( CCtrl *pObj )
{
	switch( m_oaCmd )	// Handle the command after arriving at the target.
	{
	case OBJACT_USESKILL:
		if( pObj->GetType() == OT_MOVER )	// Handle only when the target is a mover.
		{
			int nSkillIdx = GetCmdParam(0);
			OBJID idTarget = (OBJID)GetCmdParam(1);
			SKILLUSETYPE sutType = (SKILLUSETYPE)GetCmdParam(2);

			LPSKILL pSkill	= GetSkill( 0, nSkillIdx );		// Get the skill matching nIdx from the skills this has.
			if( pSkill == NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "mover:%s skill(%d) not found." ), m_szName, nSkillIdx );
				return;	// skill not found
			}

			if( pSkill->dwSkill == SKILL_INDEX( 107, SI_MAG_MAG_BLINKPOOL ) || pSkill->dwSkill == SKILL_INDEX( 244, SI_RIG_HERO_RETURN ) )
				return;		// Blinkpool cannot be used via server command yet.

			if( pSkill->dwSkill == SKILL_INDEX( 412, SI_WIN_YOYO_BACKSTEP ) )
			{
				return;
			}

			CWorld *pWorld = GetWorld();
			D3DXVECTOR3 vStart = GetPos();			vStart.y += 0.5f;
			D3DXVECTOR3 vEnd   = pObj->GetPos();	vEnd.y += 0.5f;
 
			if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) )	// Check for obstacles between caster and target.
			{
				if( IsPlayer() )
					((FLWSUser *)this)->AddDefinedText( TID_GAME_BLOCKTARGETING, "" );
				break;
			}

// 			BOOL bSuccess = DoUseSkill( 0, nSkillIdx, idTarget, sutType, FALSE );		// Start using the skill once the destination is reached.
// 
// 			if( bSuccess == FALSE )
// 				if( IsPlayer() )
// 					((FLWSUser *)this)->m_playTaskBar.OnEndSkillQueue( (FLWSUser *)this );

			const DWORD dwResult = DoUseSkill( 0, nSkillIdx, idTarget, sutType, FALSE );		// Start using the skill once the destination is reached.

			if( IsPlayer() == TRUE && dwResult != FSC_SKILLUSE_SUCCESS )
			{
				static_cast<FLWSUser*>( this )->m_playTaskBar.OnEndSkillQueue( static_cast<FLWSUser*>( this ) );
			}

			//ClearDestObj();		// Stop chasing when the target is reached.
			//SendActMsg( OBJMSG_STOP );
			//g_xWSUserManager->AddMoverBehavior( this, TRUE );
		}
		break;

	default:
		SendActMsg( OBJMSG_STOP );
		OnArrive( pObj->GetId(), 0 );
		break;
	} // switch

	SetCmd( OBJACT_NONE );
	
	//if( IsPlayer() )
	//	((FLWSUser*)this)->AddQueryGetDestObj( NULL_ID );
}
#endif // not CLIENT

// This function.. to be split into an object subclass.. 
void CMover::ProcessMove()
{
	if( m_pActMover->IsSit() )//|| m_pActMover->GetMoveState() == OBJSTA_STAND )	
		return;

	if( IsEmptyDest() )
		return;
	if( m_pActMover->IsActAttack() )
		return;
	
	D3DXVECTOR3 vPos     = GetPos(); 
	D3DXVECTOR3 vDestPos = m_vDestPos; 

	if( !IsEmptyDestPos() )	// Coordinates
	{
		bool bPositiveX = ( (vPos.x - vDestPos.x) > 0.0f );
		bool bPositiveZ = ( (vPos.z - vDestPos.z) > 0.0f );

#ifdef __CLIENT		// When moving to a mouse destination coordinate, it stopped midway if aligned with an absolute axis.
		if( ( bPositiveX != m_bPositiveX || bPositiveZ != m_bPositiveZ ) ) 
		{
			if( IsActiveMover( ) )
			{
				D3DXVECTOR3 kDir = vPos - vDestPos ;
				D3DXVec3Normalize( &kDir, &kDir );

				D3DXVECTOR3 kMyDir;
				AngleToVectorXZ( &kMyDir, GetAngle(), 1.0f );
				D3DXVec3Normalize( &kMyDir, &kMyDir );

				float fAngle = D3DXVec3Dot( &kDir, &kMyDir );
				if( fAngle > 0.0f )
				{
					OnArriveAtPos( );
					g_DPlay.SendPlayerBehavior();	// Sync when the destination is reached. // chipi_2012-09-14
					return;
				}
			}
			else
			{
				OnArriveAtPos( );
				return;
			}
		}
#else //__CLIENT
		if( ( bPositiveX != m_bPositiveX || bPositiveZ != m_bPositiveZ ) ) 
		{
			OnArriveAtPos();									// Handling on arriving at the coordinates
			return;
		}
#endif //__CLIENT
	}
	else					// Object
	{
		CCtrl* pObj = prj.GetCtrl( m_idDest );
		if( IsValidObj( pObj ) == FALSE )
		{
			SendActMsg( OBJMSG_STAND );
			return;
		}

		vDestPos = pObj->GetPos(); 
		BOOL bRangeObj = pObj->IsRangeObj( this, m_fArrivalRange );
		if( m_pActMover->IsFly() )
		{
			
			if( bRangeObj == TRUE )
			{
				ClearDestObj();									// Otherwise stop when the target is reached.
			#ifdef __WORLDSERVER
				OnArrive( pObj->GetId(), 0 );
			#endif	// __WORLDSERVER
			}
		}
		else 
		{			
			if( bRangeObj == TRUE )		// 3D collision failed, but
			{
				ProcessMoveArrival( pObj );
				return;		
			}
		}
	}

	// Aerial chase 
	if( m_pActMover->IsFly() )
	{
		D3DXVECTOR3 v	= vDestPos - vPos;
		m_pActMover->m_fDistance	= D3DXVec3Length( &v );
		SendActMsg( OBJMSG_TURNMOVE, (int)GetDegree( vDestPos, vPos ), (int)GetDegreeX( vDestPos, vPos ), 0 );
	}
	else
	{
		if( m_bForward ) 
			SendActMsg( OBJMSG_TURNMOVE, (int)GetDegree( vDestPos, vPos ), (int)GetDegreeX( vDestPos, vPos ) );
		else 
			SendActMsg( OBJMSG_TURNMOVE2, (int)GetDegree( vPos, vDestPos ),  (int)GetDegreeX( vPos, vDestPos ) );
	}
} 

// Moving in pattern.
void	CMover::ProcessMovePattern( void )
{
	if( m_nMovePattern == 1 )	// Figure-eight movement pattern.
	{
		switch( m_nMoveEvent )
		{
		case 0:			
			m_nMoveEvent ++;
			m_nMoveEventCnt = 0;
			// break;		// do not add break.
		case 1:		// Section S - 1: turning left for n seconds.
			SendActMsg( OBJMSG_FORWARD );
			if( (m_nMoveEventCnt & 3) == 0 )
				SendActMsg( OBJMSG_LTURN );
			else
				SendActMsg( OBJMSG_STOP_TURN );
			
			if( ++m_nMoveEventCnt > SEC1 * 2 )
			{
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
//				SendActMsg( OBJMSG_STOP );
			}
			break;
		case 2:		// Section 1 - 2: turning right for n seconds, rising then descending.
			SendActMsg( OBJMSG_FORWARD );
			if( (m_nMoveEventCnt & 3) == 0 )
				SendActMsg( OBJMSG_RTURN );
			else
				SendActMsg( OBJMSG_STOP_TURN );
			if( m_nMoveEventCnt < (SEC1 * 5) / 2 )
			{
				SendActMsg( OBJMSG_LOOKUP );
			} else
			if( m_nMoveEventCnt == (SEC1 * 5) / 2 )
			{
				SendActMsg( OBJMSG_STOP_LOOK );
				SetAngleX( 0 );		// Level out.
			} else
			{
				SendActMsg( OBJMSG_LOOKDOWN );
			}

			if( ++m_nMoveEventCnt > SEC1 * 5 )
			{
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SendActMsg( OBJMSG_STOP );
				SetAngleX( 0 );		// Level out.
			}
			break;
		case 3:		// Section 2 - 3: turn right, then turn left.
			SendActMsg( OBJMSG_FORWARD );
			if( m_nMoveEventCnt < (SEC1 * 5) / 2 )		// 
			{
				if( (m_nMoveEventCnt & 3) == 0 )
					SendActMsg( OBJMSG_RTURN );
				else
					SendActMsg( OBJMSG_STOP_TURN );
			} else
			{
				if( (m_nMoveEventCnt & 3) == 0 )
					SendActMsg( OBJMSG_LTURN );
				else
					SendActMsg( OBJMSG_STOP_TURN );
			}
				
			if( ++m_nMoveEventCnt > SEC1 * 5 )
			{
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SetAngleX( 0 );		// Level out.
			}
			break;
		case 4:	// Section 3 - S: turning left, descending then rising
			SendActMsg( OBJMSG_FORWARD );
			if( (m_nMoveEventCnt & 3) == 0 )
				SendActMsg( OBJMSG_LTURN );
			else
				SendActMsg( OBJMSG_STOP_TURN );
			if( m_nMoveEventCnt < (SEC1 * 5) / 2 )
			{
				SendActMsg( OBJMSG_LOOKDOWN );
			} else
			if( m_nMoveEventCnt == (SEC1 * 5) / 2 )
			{
				SendActMsg( OBJMSG_STOP_LOOK );
				SetAngleX( 0 );		// Level out.
			} else
			{
				SendActMsg( OBJMSG_LOOKUP );
			}
				
			if( ++m_nMoveEventCnt > SEC1 * 5 )
			{
				m_nMoveEventCnt = 0;
				m_nMoveEvent = 99;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SendActMsg( OBJMSG_STOP );
				SetAngleX( 0 );		// Level out.
			}
			break;
				
		case 99:
			break;
		}
	} else	// movePattern 1
	if( m_nMovePattern == 2 )		// Flight pattern 2
	{
		switch( m_nMoveEvent )
		{
		case 0:			
			m_nMoveEvent ++;
			m_nMoveEventCnt = 0;
			// break;		// do not add break.
		case 1:		// Straight course within section S - 1
			SendActMsg( OBJMSG_FORWARD );
			
			if( ++m_nMoveEventCnt > SEC1 )		// After 1 second, sharp right turn.
			{
				FLOAT fAngle = GetAngle();
				SetAngle( fAngle + 135.0f );
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
			}
			break;
		case 2:		// Move right/down within section 1
			SendActMsg( OBJMSG_FORWARD );

			if( ++m_nMoveEventCnt > SEC1 * 2 )		// Go straight for 2 seconds, then turn left 90 degrees again.
			{
				FLOAT fAngle = GetAngle();
				SetAngle( fAngle - 90.0f );
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SendActMsg( OBJMSG_STOP );
				SetAngleX( 0 );		// Level out.
			}
			break;
		case 3:		// Third segment within section 1
			SendActMsg( OBJMSG_FORWARD );
				
			if( ++m_nMoveEventCnt > SEC1 * 2 )
			{
				FLOAT fAngle = GetAngle();
				SetAngle( fAngle - 45.0f );
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SetAngleX( 0 );		// Level out.
			}
			break;
		case 4:	// Section 2-1
			SendActMsg( OBJMSG_FORWARD );
				
			if( ++m_nMoveEventCnt > SEC1 * 1 )
			{
				FLOAT fAngle = GetAngle();
				SetAngle( fAngle - 45.0f );
				m_nMoveEventCnt = 0;
				m_nMoveEvent ++;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SendActMsg( OBJMSG_STOP );
				SetAngleX( 0 );		// Level out.
			}
			break;
		case 5:	// Section 2-2
			SendActMsg( OBJMSG_FORWARD );
			
			if( ++m_nMoveEventCnt > SEC1 * 3 )
			{
				FLOAT fAngle = GetAngle();
				SetAngle( fAngle + 45.0f );
				m_nMoveEventCnt = 0;
				m_nMoveEvent = 99;
				SendActMsg( OBJMSG_STOP_LOOK );
				SendActMsg( OBJMSG_STOP_TURN );
				SendActMsg( OBJMSG_STOP );
				SetAngleX( 0 );		// Level out.
			}
			break;
			
		case 99:
			break;
		}
	} // MovePattern 2
}
