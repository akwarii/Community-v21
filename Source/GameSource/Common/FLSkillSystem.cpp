
#include "stdafx.h"
#include "FLSkillSystem.h"

//////////////////////////////////////////////////////////////////////////
#include "Mover.h"
#include "RainbowRace.h"
#include "eveschool.h"

#ifdef	__WORLDSERVER
#include "party.h"
#include "worldmng.h"
#include "CtrlObjs.h"
#include "../worldserver/FLMapGrid.h"
#include "../worldserver/LinkMap.h"
#endif

#ifdef	__CLIENT
#include <defineText.h>
#include <ResData.h>
#include "../Neuz/DPClient.h"
#endif
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
extern	CGuildCombat	g_GuildCombatMng;

#ifdef	__WORLDSERVER
extern	CPartyMng		g_PartyMng;
extern	CWorldMng		g_WorldMng;
#endif

#ifdef	__CLIENT
extern	CDPClient		g_DPlay;
#endif
//////////////////////////////////////////////////////////////////////////


FLSkillSystem*	FLSkillSystem::GetInstance()
{
	static FLSkillSystem cSkillSystem;
	return &cSkillSystem;
}

FLSkillSystem::FLSkillSystem()
{
}

FLSkillSystem::~FLSkillSystem()
{
}

bool	FLSkillSystem::CanUseSkill( CMover* pUseMover, const DWORD dwSkillID, const DWORD dwSkillLevel, const OBJID idFocusObj, const SKILLUSETYPE sutType )
{
	//////////////////////////////////////////////////////////////////////////
	// Find spec
	SkillProp *pSkillProp = NULL;
	AddSkillProp *pAddSkillProp = NULL;
	if( pUseMover->GetSkillProp( &pSkillProp, &pAddSkillProp, dwSkillID, dwSkillLevel, "DoUseSkill" ) == FALSE )
	{
		return false;
	}
	//////////////////////////////////////////////////////////////////////////

	// imParkth - Fails if a skill targeting others ends up targeting oneself
	if( NULL == pSkillProp || EXT_ANOTHER == pSkillProp->dwExeTarget && pUseMover->GetId() == idFocusObj )
	{
		return false;
	}

	//////////////////////////////////////////////////////////////////////////
	// Check state
	if( pUseMover->IsDie() || pUseMover->m_pActMover->IsFly() )
	{
		return false;
	}

	// Skills cannot be used while attacks are prohibited.
	if( pUseMover->m_dwFlag & MVRF_NOATTACK )
	{
#ifdef __WORLDSERVER	
		((FLWSUser*) pUseMover)->AddText( prj.GetText( TID_GAME_STILLNOTUSE ) );	
#endif
		return false;
	}
	if( pUseMover->IsMode( NO_ATTACK_MODE ) )
	{
		return false;
	}

	// For a skill used via an action slot, check whether it can be registered in the action slot
	if( _GetContentState( CT_NEWUI_19 ) != CS_VER1 && ( sutType == SUT_QUEUESTART || sutType == SUT_QUEUEING ) )
	{
		if( pSkillProp->bCanUseActionSlot == false )
		{
			return false;
		}
	}

#ifdef __WORLDSERVER
	// Skill use is prohibited while Berserk is active.
	if( pUseMover->HasBuff( BUFF_SKILL, SKILL_INDEX( 143, SI_BLD_SUP_BERSERK ) ) )
	{
		return false;
	}

	// Rainbow Race
	if( pSkillProp->dwID == SKILL_INDEX( 244, SI_RIG_HERO_RETURN ) && pUseMover->IsPlayer() &&
		CRainbowRaceMng::GetInstance()->IsEntry( pUseMover->m_idPlayer ) )
	{
		((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_RAINBOWRACE_NOTELEPORT );
		return false;
	}
#endif
	//////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////
	// Check place (World)
	CWorld* pWorld	= pUseMover->GetWorld();
	if( pWorld == NULL )
	{
		return false;
	}

	DWORD dwWorldID = pWorld->GetID();
	if( dwWorldID == WI_WORLD_QUIZ )
	{
		return false;
	}
	// Resurrection skills are prohibited during Guild Combat
	if( dwWorldID == WI_WORLD_GUILDWAR )
	{
		// Succession system\tNeuz, World, Trans
		if( pSkillProp->dwID == SKILL_INDEX( 107, SI_MAG_MAG_BLINKPOOL ) || pSkillProp->dwID == SKILL_INDEX( 244, SI_RIG_HERO_RETURN ) )
		{
			return false;
		}

		if( g_GuildCombatMng.m_nState != CGuildCombat::WAR_STATE )
		{
			if( pSkillProp->dwID == SKILL_INDEX( 45, SI_ASS_HEAL_RESURRECTION ) )
			{
				return false;
			}
		}
	}
#ifdef __WORLDSERVER	
	// Used only by players in the guild battle map
	if( dwWorldID == WI_WORLD_GUILDWAR )
	{
		// Skills cannot be used in the spectator stands
		if( pUseMover->m_nGuildCombatState == 0 )
		{
			if( pUseMover->IsPlayer() )
			{
				((FLWSUser*) pUseMover)->AddText( prj.GetText( TID_GAME_GUILDCOMBAT_STANDS_NOTUSESKILL ) );
			}

			return false;
		}
	}
#endif //__WORLDSERVER

	// Blinkpool is prohibited during one-on-one guild battles // Why is it not checked on the server?
	if( WI_WORLD_GUILDWAR1TO1_0 <= dwWorldID && dwWorldID <= WI_WORLD_GUILDWAR1TO1_L )
	{
		if( pSkillProp->dwID == SKILL_INDEX( 107, SI_MAG_MAG_BLINKPOOL ) )
		{
#ifdef __WORLDSERVER
			((FLWSUser*) pUseMover)->AddText( prj.GetText( TID_GAME_NEVERKILLSTOP ) );
#else
			g_WndMng.PutString( prj.GetText( TID_GAME_NEVERKILLSTOP ), NULL, prj.GetTextColor( TID_GAME_NEVERKILLSTOP ) );
#endif // __WORLDSERVER
			
			return false;
		}
	}
	//////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////
	// Check target
	CMover* pTarget = prj.GetMover( idFocusObj );	// Get the target's pointer.
	if( IsInvalidObj( pTarget ) )
	{
		return false;
	}

	if( pSkillProp->dwID == SKILL_INDEX( 44, SI_ASS_HEAL_HEALING ) )	// Cancel if the heal target is dead
	{
		if( pTarget->IsDie() )
		{
			return false;
		}
	}

	if( pSkillProp->dwID == SKILL_INDEX( 412, SI_WIN_YOYO_BACKSTEP ) )
	{
		if( pTarget->GetWorld() == pWorld )
		{
			D3DXVECTOR3 vStart = pUseMover->GetPos();
			vStart.y += 1.0f;
			D3DXVECTOR3 vEnd   = pTarget->GetPos();
			if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) == TRUE )
			{
#ifdef __CLIENT
				g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
#endif // __CLIENT
				return false;
			}
		}
		else
		{
			return false;
		}
	}

#ifdef __WORLDSERVER
	if( pSkillProp->IsDebuff() == TRUE )	//In PK-prohibited zones, malicious-type skills may only be used on PVP opponents..
	{
		int nAttackerPK = 0, nDefenderPK = 0;
		if( pUseMover->IsPlayer() && pTarget->IsPlayer() && (pUseMover != pTarget) ) //(this!=pTarget) - for skills that do not select a target, the target is the caster.
		{
			DWORD dwRegionAttr	= pUseMover->GetPKPVPRegionAttr();
			nAttackerPK = pUseMover->IsPKPVPInspectionBase( dwRegionAttr, FALSE );
			nDefenderPK = pTarget->IsPKPVPInspectionBase( dwRegionAttr, FALSE );
			if( (nAttackerPK == 1 || nDefenderPK == 1) &&
				!(	pUseMover->IsPVPTarget( pTarget )
				|| pUseMover->IsWarTarget( pTarget )
				|| pUseMover->IsGuildCombatTarget( pTarget ) 
				|| pUseMover->IsArenaTarget( pTarget )
				|| pUseMover->IsEventArenaTarget( pTarget )
				) )
			{
				((FLWSUser*)pUseMover)->AddDefinedText( TID_GMAE_PK_NOT_AREA, "" );
				return false;
			}
		}
	}

	// Hmm...
	if( ( pSkillProp->dwID == SKILL_INDEX( 114, SI_ASS_CHEER_QUICKSTEP )	&& pTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 317, SI_GEN_EVE_QUICKSTEP ) ) ) ||
		( pSkillProp->dwID == SKILL_INDEX( 20, SI_ASS_CHEER_HASTE )			&& pTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 318, SI_GEN_EVE_HASTE ) ) ) ||
		( pSkillProp->dwID == SKILL_INDEX( 49, SI_ASS_CHEER_HEAPUP )		&& pTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 319, SI_GEN_EVE_HEAPUP ) ) ) ||
		( pSkillProp->dwID == SKILL_INDEX( 116, SI_ASS_CHEER_ACCURACY )		&& pTarget->HasBuff( BUFF_SKILL, SKILL_INDEX( 320, SI_GEN_EVE_ACCURACY ) ) ) )
	{
		if( pTarget->IsPlayer() )
		{
			((FLWSUser*)pTarget)->AddDefinedText( TID_GAME_NPCBUFF_FAILED, "\"%s\"", pSkillProp->szName );
		}

		return false;
	}
	// If it is a Steal or Mortal Blow skill, check whether Dark Illusion is active.
	if( pSkillProp->dwID == SKILL_INDEX( 203, SI_ACR_YOYO_SNITCH ) || pSkillProp->dwID == SKILL_INDEX( 214, SI_JST_YOYO_VATALSTAB ) )
	{
		// Cannot be used unless in Dark Illusion state
		if( !pUseMover->HasBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) )
		{
			if( pUseMover->IsPlayer() )
			{
				((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_REQ_DARK, "" );		// Possible in Dark Illusion state.
			}

			return false;
		}
	}

	// Cooltime check.
	if( _GetContentState( CT_NEWUI_19 ) == CS_VER1
		|| ( _GetContentState( CT_NEWUI_19 ) != CS_VER1 && sutType == SUT_NORMAL ) )
	{
		int nSkillIdx = pUseMover->GetSkillIdx( dwSkillID );		// Find the skill list index.
		if( nSkillIdx >= 0 )
		{
			if( pUseMover->GetReuseDelay( nSkillIdx ) )		// If the skill to be used still has cooltime remaining, it does not execute.
			{
				if( pUseMover->IsPlayer() )
				{
					((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_SKILLWAITTIME, "" );	// Cannot be used yet.
				}
				return false;
			}
		}
	}

	if( pUseMover->CheckAttackDistance( pTarget, pSkillProp->dwAttackRange ) == false )
	{
		return false;
	}
#endif //__WORLDSERVER

	return true;
}

bool	FLSkillSystem::IsRemainSkillDelayTime( CMover* pUseMover, const DWORD dwSkillID ) const
{
	// Cooltime check.
#ifdef __CLIENT
	/*
	The client runs this same logic for skills used by other users as well.
	Other users' skill info is not available, so the skill index cannot be fetched.
	So the check is impossible.. for other users, just treat it as having no cooldown..
	*/
	if( pUseMover->IsActiveMover() == FALSE )
	{
		return false;
	}
#endif // __CLIENT

	const int nSkillIdx = pUseMover->GetSkillIdx( dwSkillID );		// Find the skill list index.
	if( nSkillIdx >= 0 && nSkillIdx <= MAX_SKILL_JOB )
	{
		if( pUseMover->GetReuseDelay( nSkillIdx ) <= 0 )		// There is no cooltime or it has passed, so it can be used..
		{
			return false;
		}
		else
		{
			return true;
		}
	}
	else
	{
		/************************************************************************/
		/*
		Some hardcoded skills remain that are not in the caster's skill table.( ex. Acrobat's Counterattack )
		Those skills cannot fetch the user's job skill index, so just assume there is no delay.
		*/
		/************************************************************************/

		return false;
	}
}

// Version usable anywhere with only dwSkill and nLevel\t
// Usable up to monsters
DWORD	FLSkillSystem::DoUseSkill( CMover* pUseMover, const DWORD dwSkill, const int nLevel, const OBJID idFocusObj, const SKILLUSETYPE sutType, const BOOL bControl, const int nCastingTime )
{
	if( CanUseSkill( pUseMover, dwSkill, nLevel, idFocusObj, sutType ) == false )
	{
		return FSC_SKILLUSE_FAIL;
	}

	if( IsRemainSkillDelayTime( pUseMover, dwSkill ) == true )
	{
		return FSC_SKILLUSE_SKIP;
	}

	SkillProp *pSkillProp = NULL;
	AddSkillProp *pAddSkillProp = NULL;
	if( pUseMover->GetSkillProp( &pSkillProp, &pAddSkillProp, dwSkill, nLevel, "DoUseSkill" ) == FALSE )
	{
		return FSC_SKILLUSE_FAIL;
	}

	CMover* pTarget = prj.GetMover( idFocusObj );	// Get the target's pointer.
	if( IsValidObj( pTarget ) == FALSE )
	{
		return FSC_SKILLUSE_FAIL;
	}

	CWorld* pWorld	= pUseMover->GetWorld();
	if( pWorld == NULL )
	{
		return FSC_SKILLUSE_FAIL;
	}

	if( pTarget != pUseMover )	// Perform the checks below only for kinds used on others.
	{
#ifdef __WORLDSERVER
		// Is there no instant cast for skills used on others?
		// (Instant use : used on the designated target. A method of using it on oneself regardless of targeting.)
		// There are two descriptions, which one is right.
		// Filter out skills used on oneself.
		if( pSkillProp->dwUseChance == WUI_NOW )	// Kang - resource hacking
			return FSC_SKILLUSE_FAIL;
		if( pSkillProp->dwExeTarget == EXT_SELFCHGPARAMET )
			return FSC_SKILLUSE_FAIL;

		if( pTarget->IsNPC() && pTarget->IsPeaceful() )
		{
			return FSC_SKILLUSE_FAIL;	// It is an NPC, but skills must not be used on a friendly? NPC
		}

		if( !g_eLocal.GetState( EVE_STEAL ) )
		{
			if( pSkillProp->IsDebuff() == TRUE )	// When trying to cast bad magic
			{
				if( pUseMover->IsSteal( pTarget ) )		// When trying to steal pTarget
				{
					return FSC_SKILLUSE_FAIL;
				}
			}
		}
		if( pWorld->IsArena() == FALSE )		// If not an arena,
		{
			if( pSkillProp->IsDebuff() == FALSE )	// Good magic
			{
				HITTYPE hy = HITTYPE_FAIL;
				if( (hy = pUseMover->GetHitType2( pTarget, TRUE, TRUE )) != HITTYPE_FAIL )  	// When trying to use it on a hostile target
				{
					if( pUseMover->IsPlayer() )
					{
						((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_NEVERKILLSTOP, "" );		// The skill cannot be used.
					}

					return FSC_SKILLUSE_FAIL;		// Cancel skill
				}
			}
		}
		
#endif
		pUseMover->SetAngle( GetDegree( pTarget->GetPos(), pUseMover->GetPos() ) );		// Turn the body toward the target.
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Item check
#ifdef __WORLDSERVER

	// Check whether the appropriate weapon is held when using the skill
	PT_ITEM_SPEC pItemProp = NULL;
	DWORD	dwItemKind3 = 0;

	if( pSkillProp->dwNeedItemKind3 == IK3_SHIELD )	// When the required item is a shield
	{
		FLItemElem *pItemElem = pUseMover->GetEquipItem( PARTS_SHIELD );
		if( pItemElem )
		{
			pItemProp = pItemElem->GetProp();
			dwItemKind3 = pItemProp->dwItemKind3;
		}
		else
		{
			dwItemKind3 = NULL_ID;
		}
	}
	else if( pSkillProp->dwNeedItemKind3 == IK3_ZEMBARUNA || pSkillProp->dwNeedItemKind3 == IK3_MAGICBARUNA || pSkillProp->dwNeedItemKind3 == IK3_SHILDBARUNA )
	{
		FLItemElem *pItemElem = pUseMover->GetEquipItem( PARTS_SHIELD );
		if( pItemElem )
		{
			pItemProp = pItemElem->GetProp();
			dwItemKind3 = pItemProp->dwItemKind3;
		}
		else
		{
			dwItemKind3 = NULL_ID;
		}
	}
	else	// When the required item is not a shield, an active item...
	{
		pItemProp = pUseMover->GetActiveHandItemProp();
		dwItemKind3 = pItemProp->dwItemKind3;
	}
	
	switch( pSkillProp->dwNeedItemKind3 )	// Weapon required by the skill.
	{
	case IK3_ENCHANTWEAPON:
		{
			if( pUseMover->IsPlayer() )
			{
				bool bSuccess = true;

				FLItemElem *pItemElemR = pUseMover->GetWeaponItem();
				FLItemElem *pItemElemL = pUseMover->GetLWeaponItem();

				if( pItemElemR && pItemElemL )	// When holding with both hands.
				{
					// When neither hand has an element
					if( (pItemElemR && pItemElemR->m_byItemResist == SAI79::NO_PROP) &&
						(pItemElemL && pItemElemL->m_byItemResist == SAI79::NO_PROP) )
						bSuccess = false;		// Use prohibited
				} 
				else if( pItemElemR && pItemElemL == NULL )	// When holding only in the right hand.
				{
					if( pItemElemR && pItemElemR->m_byItemResist == SAI79::NO_PROP )		// When the right hand has no element
						bSuccess = false;		// Use prohibited
				} 
				else if( pItemElemR == NULL && pItemElemL == NULL )	// When neither hand has one
				{
					bSuccess = false;		// In this case use is always prohibited
				}

				if( bSuccess == false )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_SKILL_NOTELEWEAPON, "" );	// Cannot be used because there is no element weapon.
					return FSC_SKILLUSE_FAIL;
				}
			}
		}
		break;
	case IK3_MAGICBOTH:
		{
			if( dwItemKind3 != IK3_WAND && dwItemKind3 != IK3_STAFF )	// If the weapon in hand is neither a wand nor a staff
			{
				if( pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_WRONGITEM, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
		break;
	case IK3_YOBO:
		{
			if( dwItemKind3 != IK3_YOYO && dwItemKind3 != IK3_BOW )	
			{
				if( pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_WRONGITEM, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
		break;
	default:
		{
			if( pSkillProp->dwNeedItemKind3 != NULL_ID && pSkillProp->dwNeedItemKind3 != dwItemKind3 )	// Otherwise compare IK3 and error if different.
			{
				if( pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_WRONGITEM, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
		break;
	}

	// sun 8th update buff window applied, prevents casting if the buff already on the target has a higher level.
	if( pSkillProp->dwSkillType == BUFF_SKILL )
	{
		IBuff* pBuff	= pTarget->m_buffs.GetBuff( BUFF_SKILL, (WORD)( pSkillProp->dwID ) );
		if( pBuff )
		{
			if( pBuff->GetLevel() > (DWORD)( nLevel ) )
			{
				if( pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_DONOTUSEBUFF, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
	}

	// Condition check for two-hand use or one-hand use.
	if( pSkillProp->dwNeedItemHanded != NULL_ID )
	{
		// What if pItemProp is NULL?
		if( pItemProp )
		{
			if( pUseMover->IsPlayer() )
			{
				if( pSkillProp->dwNeedItemHanded == HD_DUAL )		// It is a dual skill, but
				{
					if( pUseMover->IsDualWeapon() == FALSE )			// not equipped as dual.
					{
						((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_WRONGITEM, "" );
						return FSC_SKILLUSE_FAIL;
					}
				}
				else if( pItemProp->dwHanded != pSkillProp->dwNeedItemHanded )	// Error if the skill's Handed kind differs from that of the held item
				{
					((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_WRONGITEM, "" );
					return FSC_SKILLUSE_FAIL;
				}
			}
		}
	}

	// If a required bullet kind is specified
	if( pUseMover->IsBullet( pSkillProp ) == FALSE )
	{
		return FSC_SKILLUSE_FAIL;
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Skill check?
	if( pUseMover->IsPlayer() )
	{
//sun: 10th update Succession system\tNeuz, World, Trans

		//////////////////////////////////////////////////////////////////////////
		// mirchang_100908 For a party skill, check first whether in a party...
		if( pSkillProp->dwExeTarget == EXT_TROUPE )
		{
			CParty* pParty = g_PartyMng.GetParty( pUseMover->m_idparty );
			if( pParty == NULL )
			{
				((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_NEVERKILLSTOP );
				return FSC_SKILLUSE_FAIL;
			}
		}
		//////////////////////////////////////////////////////////////////////////
	}

	if( pSkillProp->dwID == SKILL_INDEX( 159, SI_BIL_PST_ASALRAALAIKUM ) )	// Exception handling for Assalet.
	{
		if( pUseMover->IsPlayer() && pUseMover->GetFatiguePoint() < pUseMover->GetReqFp( pAddSkillProp->nReqFp )  )	// chipi_090917 Check required FP
		{
			((FLWSUser*)pUseMover)->AddDefinedText( TID_GAME_REQFP ); // chipi_00917
			return FSC_SKILLUSE_FAIL;
		}
	}

	
#endif // __WORLDSERVER
	//////////////////////////////////////////////////////////////////////////

	OBJMSG dwMsg = OBJMSG_NONE;
	int nMotion = (int)pSkillProp->dwUseMotion;

	//////////////////////////////////////////////////////////////////////////
	//--- Check whether there is enough mana, set the message type(?) and set the motion
	if( pSkillProp->dwSkillType == KT_SKILL )
	{
#ifdef __WORLDSERVER
			// Succession system\tNeuz, World, Trans
			if( pUseMover->GetReqFp( pAddSkillProp->nReqFp ) == 9999999 )
			{
				if( pUseMover->GetManaPoint() != pUseMover->GetMaxManaPoint() )
				{
					if( TRUE == pUseMover->IsPlayer() )
					{
						( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQMP, "" );
					}
					return FSC_SKILLUSE_FAIL;
				}
				if( pUseMover->GetFatiguePoint() != pUseMover->GetMaxFatiguePoint() )
				{
					if( TRUE == pUseMover->IsPlayer() )
					{
						( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQFP, "" );
					}
					return FSC_SKILLUSE_FAIL;
				}
			}
			else
			{
				if( pUseMover->GetFatiguePoint() - pUseMover->GetReqFp( pAddSkillProp->nReqFp ) < 0 )	// Cancel because FP is insufficient
				{
					if( TRUE == pUseMover->IsPlayer() )
					{
						( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQFP, "" );
					}
					return FSC_SKILLUSE_FAIL;
				}

				// If a KT_SKILL consumes MP, it is consumed together with FP.
				if( (int)pAddSkillProp->nReqMp > 0 )
				{
					if( pUseMover->GetManaPoint() - pUseMover->GetReqMp( pAddSkillProp->nReqMp ) < 0 )		// Cancel because mana is insufficient
					{
						if( TRUE == pUseMover->IsPlayer() )
						{
							( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQMP, "" );
						}
						return FSC_SKILLUSE_FAIL;
					}
				}
			}

#endif
		dwMsg = OBJMSG_MELEESKILL;	// Must also be executed on the client
	} 
	else if( pSkillProp->dwSkillType == KT_MAGIC )
	{
#ifdef __WORLDSERVER
		if( pUseMover->GetAdjParam( DST_CHRSTATE ) & CHS_SILENT )		// Magic skills cannot be used while silenced.
		{
			((FLWSUser*) pUseMover)->AddText( prj.GetText( TID_GAME_NEVERKILLSTOP ) );	
			return FSC_SKILLUSE_FAIL;
		}

		//sun: 10th update Succession system\tNeuz, World, Trans
		if( pUseMover->GetReqMp( pAddSkillProp->nReqMp ) == 9999999 )
		{
			if( pUseMover->GetManaPoint() != pUseMover->GetMaxManaPoint() )
			{
				if( TRUE == pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQMP, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
			if( pUseMover->GetFatiguePoint() != pUseMover->GetMaxFatiguePoint() )
			{
				if( TRUE == pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQFP, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
		else
		{
			if( pUseMover->GetManaPoint() - pUseMover->GetReqMp( pAddSkillProp->nReqMp ) < 0 )		// Cancel because mana is insufficient
			{
				if( TRUE == pUseMover->IsPlayer() )
				{
					( (FLWSUser*)pUseMover )->AddDefinedText( TID_GAME_REQMP, "" );
				}
				return FSC_SKILLUSE_FAIL;
			}
		}
#endif // worldserver

		if( sutType == SUT_QUEUESTART )		// Skill queue start skill. - Casts all skills in the queue together.
		{
			if( pUseMover->IsPlayer() )
			{
				dwMsg = OBJMSG_MAGICCASTING;
			}
		} 
		else if( sutType == SUT_QUEUEING )	// Skill queue in-progress skill. - Cast without a casting motion.
		{
			nMotion += 2;
			dwMsg = OBJMSG_MAGICSKILL;
		} 
		else
		{									// Normal magic skill use - has a casting motion.
			dwMsg = OBJMSG_MAGICCASTING;
		}
	}
	else
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s dwSkillType = %d" ), pUseMover->GetName(), pSkillProp->dwSkillType );	// Property value is strange.
	}

	//////////////////////////////////////////////////////////////////////////
	// ????????????
	if( sutType != SUT_QUEUEING && nCastingTime == 0 && pSkillProp->dwID != SKILL_INDEX( 223, SI_GEN_ATK_COUNTER ) )
		nMotion += 2;
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// Skill application preparation
	pUseMover->SendActMsg( OBJMSG_STOP );
	pUseMover->ClearDest();
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	//--- Motion start -----------------------------------------------------------------
	// Succession system\tNeuz, World, Trans
	int nRet = pUseMover->m_pActMover->SendActMsg( dwMsg, nMotion, idFocusObj, nCastingTime, dwSkill );
	if( nRet == 1 )	// Skill motion start.
	{
		// Set the parameters needed while executing the command.
		pUseMover->SetActParam( OBJACT_USESKILL, dwSkill, idFocusObj, 0, nLevel, bControl );

#ifdef __WORLDSERVER
		if( pSkillProp->dwSkillType == KT_SKILL )
		{
			// Melee skills reduce fp immediately on use.
			if( (int)pAddSkillProp->nReqFp > 0 )
			{
				pUseMover->IncFatiguePoint( -(pUseMover->GetReqFp( pAddSkillProp->nReqFp )) );	// FP reduction
			}

			int nReqMp	= pUseMover->GetReqMp( pAddSkillProp->nReqMp );
			if( nReqMp > 0 )
			{
				pUseMover->IncManaPoint( -nReqMp );
			}
		}
		// Succession system\tNeuz, World, Trans
		if( pSkillProp->dwSkillType == KT_MAGIC )
		{
			if( pUseMover->GetReqMp( pAddSkillProp->nReqMp ) == 9999999 )
			{
				pUseMover->IncFatiguePoint( -(pUseMover->GetFatiguePoint()) );	// FP reduction
				pUseMover->IncManaPoint( -(pUseMover->GetManaPoint()) );
			}
		}

		if( pSkillProp->dwNeedItemBulletKind2 != NULL_ID )	// If it requires bullets(?)
		{
			FLItemElem *pItemElem = pUseMover->GetEquipItem( PARTS_BULLET );
			if( pItemElem )
			{
				pUseMover->ArrowDown( 1 );
			}
		}

		if( pSkillProp->IsDebuff() == TRUE )		// Monsters or players can be marked as chosen only with bad magic.
		{
			pTarget->SetJJim( pUseMover );			// Mark that pTarget was chosen.
			pUseMover->m_nAtkCnt = 1;						// Start the attack counter for the broom delay.
		}

		// Skills to which a DST param applies are applied here.
		g_xWSUserManager->AddUseSkill( pUseMover, dwSkill, nLevel, idFocusObj, sutType, nCastingTime );
#endif	// __WORLDSERVER
	} 
	else if( nRet == -2 )	// 0: stack in the queue -1: unknown  -2: completely failed, cancel  -3: unknown
	{
		return FSC_SKILLUSE_FAIL;
	}
	
	pUseMover->m_dwFlag |= MVRF_SKILL;		// A skill use command has started.


#if defined __WORLDSERVER && defined __AGGRO16
	if( pSkillProp->dwID == SKILL_INDEX( 403, SI_LOD_SUP_ANGER ) )
	{
		if( pTarget->GetAggroMng() != NULL )
			pTarget->GetAggroMng()->SumLodSupAnger( *pTarget, *pUseMover );
	}

	if( pSkillProp->dwID == SKILL_INDEX( 400, SI_LOD_SUP_PULLING ) )
	{
		if( pTarget->GetAggroMng() != NULL )
			pTarget->GetAggroMng()->SumLodSupPulling( *pTarget, *pUseMover );
	}
#endif //__AGGRO16


#ifdef __WORLDSERVER
	if( g_eLocal.GetState( EVE_PK ) )
	{
		if( !pUseMover->IsChaotic() && ( pTarget->IsPKPink() || ( pTarget->IsChaotic() && pSkillProp->IsDebuff() == FALSE ) ) )
		{
			pUseMover->SetPKPink( GetTickCount() + SEC(prj.m_PKSetting.nReadyAttack) );
			g_xWSUserManager->AddPKPink( pUseMover, 1 );	
		}
	}
#endif // __WORLDSERVER


#ifdef __CLIENT
	if( pUseMover->IsActiveMover() )		// If it is g_pPlayer
	{
		CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
		if( pTaskBar->m_nExecute == 1 )		// If it was in the skill bar use waiting state
			pTaskBar->m_nExecute = 2;		// Switch to the actual skill bar in-use state.
	}

	{
		DWORD dwLinkSfxDouble = NULL_ID;
		switch( dwSkill )
		{	// If you add XI_ here, you must also add it to CSfxPartsLink() of CreateSfx/
		case SKILL_INDEX( 140, SI_BLD_DOUBLEAX_SPRINGATTACK ):	dwLinkSfxDouble = XI_INDEX( 333, XI_SKILL_BLD_DOUBLEAX_SPRINGATTACK01 );	break;
		case SKILL_INDEX( 142, SI_BLD_DOUBLE_SONICBLADE ):		dwLinkSfxDouble = XI_INDEX( 336, XI_SKILL_BLD_DOUBLE_SONICBLADE01 );	break;
		case SKILL_INDEX( 133, SI_KNT_TWOSW_CHARGE ):			dwLinkSfxDouble = XI_INDEX( 315, XI_SKILL_KNT_TWOSW_CHARGE01 );	break;
		case SKILL_INDEX( 139, SI_BLD_DOUBLESW_BLADEDANCE ):	dwLinkSfxDouble = XI_INDEX( 334, XI_SKILL_BLD_DOUBLESW_BLADEDANCE01 );      break;

		// Jester both-hand effect : disappears when the sfx frames end
		case SKILL_INDEX( 214, SI_JST_YOYO_VATALSTAB ):	dwLinkSfxDouble = XI_INDEX( 527, XI_SKILL_JST_YOYO_VATALSTAB01 );	break;
		case SKILL_INDEX( 212, SI_JST_YOYO_HITOFPENYA ):	dwLinkSfxDouble = XI_INDEX( 525, XI_SKILL_JST_YOYO_HITOFPENYA01 );	break;

		case SKILL_INDEX( 207, SI_JST_YOYO_CRITICALSWING ):	dwLinkSfxDouble = XI_INDEX( 520, XI_SKILL_JST_SUP_CRITICALSWING01 );	break;
		case SKILL_INDEX( 197, SI_ACR_SUP_SLOWSTEP ):	dwLinkSfxDouble = XI_INDEX( 510, XI_SKILL_ACR_YOYO_SLOWSTEP01 );	break;
		case SKILL_INDEX( 208, SI_JST_SUP_POISON ):		dwLinkSfxDouble = XI_INDEX( 521, XI_SKILL_JST_SUP_POISON01 );	break;
		case SKILL_INDEX( 209, SI_JST_SUP_BLEEDING ):	dwLinkSfxDouble = XI_INDEX( 522, XI_SKILL_JST_SUP_BLEEDING01 );	break;
		case SKILL_INDEX( 211, SI_JST_YOYO_BACKSTAB ):	dwLinkSfxDouble = XI_INDEX( 524, XI_SKILL_JST_YOYO_BACKSTAB01 );	break;
		case SKILL_INDEX( 210, SI_JST_SUP_ABSORB ):	dwLinkSfxDouble = XI_INDEX( 523, XI_SKILL_JST_SUP_ABSORB01 );	break;
			break;
		}
		if( dwLinkSfxDouble != NULL_ID )
		{
			CSfx *pSfx = CreateSfx( g_Neuz.m_pd3dDevice, dwLinkSfxDouble, pUseMover->GetPos(), pUseMover->GetId() );  // Since this is a cast motion, it always appears on the caster.
			if( pSfx )
			{
				pSfx->SetPartLink( 0 );		// Link to the right hand.
				pSfx = CreateSfx( g_Neuz.m_pd3dDevice, dwLinkSfxDouble, pUseMover->GetPos(), pUseMover->GetId() );  // Create one more link effect.
				if( pSfx )
					pSfx->SetPartLink( 1 );		// Link to the hand.
			}
		}
	}

	// Left-hand link effect
	DWORD dwLinkSfxLeft = NULL_ID;
	switch( dwSkill )
	{	// If it is an Acrobat skill, link the bow cast effect to the left hand
	case SKILL_INDEX( 216, SI_RAG_BOW_ICEARROW ):	dwLinkSfxLeft = XI_INDEX( 529, XI_SKILL_RAG_BOW_ICEARROW01 );	break;
	case SKILL_INDEX( 194, SI_ACR_BOW_JUNKBOW ):	dwLinkSfxLeft = XI_INDEX( 507, XI_SKILL_ACR_BOW_JUNKBOW01 );	break;
	case SKILL_INDEX( 196, SI_ACR_BOW_AIMEDSHOT ):	dwLinkSfxLeft = XI_INDEX( 509, XI_SKILL_ACR_BOW_AIMEDSHOT01 );	break;
	case SKILL_INDEX( 198, SI_ACR_BOW_SILENTSHOT ):	dwLinkSfxLeft = XI_INDEX( 511, XI_SKILL_ACR_BOW_SILENTSHOT01 );	break;
	case SKILL_INDEX( 200, SI_ACR_BOW_ARROWRAIN ):	dwLinkSfxLeft = XI_INDEX( 513, XI_SKILL_ACR_BOW_ARROWRAIN01 );      break;
	case SKILL_INDEX( 202, SI_ACR_BOW_AUTOSHOT ):	dwLinkSfxLeft = XI_INDEX( 515, XI_SKILL_ACR_BOW_AUTOSHOT01 );      break;
		
	case SKILL_INDEX( 215, SI_RAG_SUP_FASTATTACK ):	  dwLinkSfxLeft = XI_INDEX( 528, XI_SKILL_RAG_SUP_FASTATTACK01 );break;
	case SKILL_INDEX( 217, SI_RAG_BOW_FLAMEARROW ):	  dwLinkSfxLeft = XI_INDEX( 530, XI_SKILL_RAG_BOW_FLAMEARROW01 );break;
	case SKILL_INDEX( 218, SI_RAG_BOW_PIRCINGARROW ): dwLinkSfxLeft = XI_INDEX( 531, XI_SKILL_RAG_BOW_PIRCINGARROW01 );break;
	case SKILL_INDEX( 219, SI_RAG_BOW_POISONARROW ):  dwLinkSfxLeft = XI_INDEX( 532, XI_SKILL_RAG_BOW_POISONARROW01 );break;
	case SKILL_INDEX( 220, SI_RAG_BOW_SILENTARROW ):  dwLinkSfxLeft = XI_INDEX( 533, XI_SKILL_RAG_BOW_SILENTARROW01 );break;
	case SKILL_INDEX( 222, SI_RAG_BOW_TRIPLESHOT ):   dwLinkSfxLeft = XI_INDEX( 535, XI_SKILL_RAG_BOW_TRIPLESHOT01 );break;
		
		break;
	}
	
	if( dwLinkSfxLeft != NULL_ID )
	{
		CSfx *pSfx = CreateSfx( g_Neuz.m_pd3dDevice, dwLinkSfxLeft, pUseMover->GetPos(), pUseMover->GetId() );  // Since this is a cast motion, it always appears on the caster.
		if( pSfx )
			pSfx->SetPartLink( 1 );		// Link to the left hand.
	}

	// Right-hand link effect
	DWORD dwLinkSfxRight = NULL_ID;
	switch( dwSkill )
	{
	case SKILL_INDEX( 4, SI_MER_ONE_SPLMASH ): dwLinkSfxRight = XI_INDEX( 1731, XI_SKILL_MER_ONE_SUPPORT04 ); break;
	case SKILL_INDEX( 12, SI_MER_ONE_GUILOTINE ): dwLinkSfxRight = XI_INDEX( 1729, XI_SKILL_MER_ONE_SUPPORT02 ); break;
	case SKILL_INDEX( 14, SI_MER_ONE_REFLEXHIT ): dwLinkSfxRight = XI_INDEX( 1728, XI_SKILL_MER_ONE_SUPPORT01 ); break;
	case SKILL_INDEX( 11, SI_MER_ONE_SPECIALHIT ): dwLinkSfxRight = XI_INDEX( 1730, XI_SKILL_MER_ONE_SUPPORT03 ); break;
	case SKILL_INDEX( 117, SI_ASS_KNU_POWERFIST ):	dwLinkSfxRight = XI_INDEX( 1734, XI_SKILL_ASS_KNU_SUPPORT03 );	break;
	case SKILL_INDEX( 104, SI_ASS_KNU_TAMPINGHOLE ):	dwLinkSfxRight = XI_INDEX( 1733, XI_SKILL_ASS_KNU_SUPPORT02 );	break;
	case SKILL_INDEX( 105, SI_ASS_KNU_BURSTCRACK ):	dwLinkSfxRight = XI_INDEX( 1732, XI_SKILL_ASS_KNU_SUPPORT01 );	break;
	case SKILL_INDEX( 223, SI_GEN_ATK_COUNTER ):	dwLinkSfxRight = XI_INDEX( 524, XI_SKILL_JST_YOYO_BACKSTAB01 );	break;
		break;
	}
	
	if( dwLinkSfxRight != NULL_ID )
	{
		CSfx *pSfx = CreateSfx( g_Neuz.m_pd3dDevice, dwLinkSfxRight, pUseMover->GetPos(), pUseMover->GetId() );  // Since this is a cast motion, it always appears on the caster.
		if( pSfx )
			pSfx->SetPartLink( 0 );		// Link to the right hand.
	}

	// Generate the activation start effect of a magic or combat skill
	// own id GetId()
	// target id idFocusObj
	if( pSkillProp->dwSfxObj != NULL_ID )
	{
		CreateSfx( g_Neuz.m_pd3dDevice, pSkillProp->dwSfxObj, pUseMover->GetPos(), pUseMover->GetId() );  // Since this is a cast motion, it always appears on the caster.
	}	
	// Do not show on screen if it is an attack skill and the target is a monster
	if( pSkillProp->dwExeTarget != EXT_MELEEATK && 
		pSkillProp->dwExeTarget != EXT_MAGICATK && 
		pSkillProp->dwExeTarget != EXT_AROUNDATK &&  
		pSkillProp->dwExeTarget != EXT_MAGICATKSHOT && 
		pTarget->IsPlayer() )
	{
		CString str;
		if( pUseMover == g_pPlayer ) // Used by me
		{
			str.Format( prj.GetText( TID_GAME_SKILL_SELF ), pSkillProp->szName );
			g_WndMng.PutString( (LPCTSTR)str, NULL, prj.GetTextColor( TID_GAME_SKILL_SELF ) );	
		}
		else if( pTarget == g_pPlayer && ( pUseMover != pTarget || pSkillProp->dwID == SKILL_INDEX( 51, SI_ASS_CHEER_CIRCLEHEALING ) ) ) // If not used by me
		{
			str.Format( prj.GetText( TID_GAME_SKILL_MATE ), pUseMover->GetName(), pSkillProp->szName );
			g_WndMng.PutString( (LPCTSTR)str, NULL, prj.GetTextColor( TID_GAME_SKILL_MATE ) );	
		}
	}

	if( g_xFlyffConfig->GetMainLanguage() == LANG_JAP )
	{
		if( g_pPlayer )
		{
			if( g_Option.m_bVoice )
			{
				if( pUseMover->IsActiveMover() )
				{
					int nindex = 0;
					
					if( NULL == pSkillProp )
						return TRUE;

					if( pSkillProp->dwID != NULL_ID )
					{
						if( pUseMover->GetSex() == 0 )
							nindex = pSkillProp->dwID+3000;
						else
							nindex = pSkillProp->dwID+3500;

						PLAYSND( nindex );
					}
				}
			}
		}
	}
#endif	// __CLIENT

	return FSC_SKILLUSE_SUCCESS;
}

// The dwSkill of nLevel is triggered toward pTarget.  The attacker is this
// If bIgnoreProp is TRUE, probability calculation is ignored internally and it always executes at 100%.
void	FLSkillSystem::DoActiveSkill( CCtrl* pUseCtrl, DWORD dwSkill, int nLevel, CCtrl *pTarget, bool bIgnoreProp, BOOL bControl )
{
	SkillProp *pSkillProp;
	AddSkillProp *pAddSkillProp;
	if( pUseCtrl->GetSkillProp( &pSkillProp, &pAddSkillProp, dwSkill, nLevel, "DoActiveSkill" ) == FALSE )
	{
		return;
	}

	if( pSkillProp == NULL || pAddSkillProp == NULL )
	{
		if( pUseCtrl->GetType() == OT_MOVER && ( static_cast<CMover*>(pUseCtrl) )->IsPlayer() == TRUE )
		{
			PT_ITEM_SPEC pItemProp = ( static_cast<CMover*>(pUseCtrl) )->GetActiveHandItemProp();
			if( pItemProp != NULL )
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "GetActiveHandItemProp : ItemId:[%d]" ), pItemProp->dwID );
			}

			FLERROR_LOG( PROGRAM_NAME, _T( "ActiveSkill Invalid. PlayerId:[%07d], SkillId:[%d]" ), ( static_cast<CMover*>(pUseCtrl) )->m_idPlayer, dwSkill );
		}

		return;
	}

	if( pSkillProp->dwExeTarget == EXT_MAGICATKSHOT || pSkillProp->dwExeTarget == EXT_MAGICSHOT )		// If it is a shooting type, only generate the sfx
	{
		ShootSkill( pUseCtrl, pTarget, pSkillProp, pAddSkillProp );
	}
	else
	{
		DoApplySkill( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, bIgnoreProp, 0, FALSE, bControl );

#ifdef __WORLDSERVER		
		g_xWSUserManager->AddDoApplySkill( pUseCtrl, pTarget->GetId(), dwSkill, nLevel );
#endif
	}
}

//
// Called when the skill motion reaches the hit frame
// Melee skill.
//
BOOL	FLSkillSystem::OnMeleeSkill( CMover* pUseMover, int /*nType*/, int nCount )
{
	if( pUseMover->GetAct() != OBJACT_USESKILL )	
		return FALSE;	// If it changed to another command after skill use before the hit point. This situation must not happen.

	int		nSkill = pUseMover->GetActParam( 0 );
	OBJID	idTarget = pUseMover->GetActParam( 1 );
	DWORD	dwLevel	= pUseMover->GetActParam( 3 );
	BOOL	bControl = pUseMover->GetActParam( 4 );

	SkillProp* pSkillProp;
	AddSkillProp* pAddSkillProp;
	// Get the skill property.
	if( pUseMover->GetSkillProp( &pSkillProp, &pAddSkillProp, nSkill, dwLevel, "OnMeleeSkill" ) == FALSE )
	{
		return FALSE;
	}

	// . Apply the skill effect (such as damage) to the target.
	CMover* pFocusObj = prj.GetMover( idTarget );		// Get the target mover pointer.
	if( IsInvalidObj( pFocusObj ) )	
		return FALSE;

#if defined(__CLIENT)
	CModelObject* pModel =(CModelObject*)pUseMover->GetModel();
	if( pModel )
	{
		pModel->m_SparkInfo.m_bUsed  = TRUE;
		pModel->m_SparkInfo.m_v3Color.x = 2.0f;
		pModel->m_SparkInfo.m_v3Color.y = 2.0f;
		pModel->m_SparkInfo.m_v3Color.z = 2.0f;
		pModel->m_SparkInfo.m_nCnt = 0;
		pModel->m_SparkInfo.m_fLerp= 1.0f;

		D3DXVECTOR3 vDir;
		if( pFocusObj == pUseMover )
			vDir = D3DXVECTOR3( 0.0f, 1.0f, 0.0f );
		else
			vDir = pUseMover->GetPos() - pFocusObj->GetPos();

		D3DXVec3Normalize( &pModel->m_SparkInfo.m_v3SparkDir, &vDir );
	}
#endif //defined(__CLIENT) 

	int nDamage = 1;

	// Generate sfx only for the shooting type.
	if( pSkillProp->dwExeTarget == EXT_MAGICATKSHOT || pSkillProp->dwExeTarget == EXT_MAGICSHOT	)
	{
#ifdef __WORLDSERVER
		int nMaxDmgCnt	= 1;
		if( pSkillProp->tmContinuousPain != NULL_ID )
			nMaxDmgCnt	= ( pAddSkillProp->dwSkillTime / pAddSkillProp->dwPainTime ) + 1;

		float fDmgPower = 0;
		if( pSkillProp->dwDmgShift != NULL_ID )
			fDmgPower	= (int)pSkillProp->dwDmgShift * 0.2f;

		pUseMover->OnAttackSFX( pFocusObj->GetId(),
								pAddSkillProp->dwSkillLvl,
								pSkillProp->dwID,
								0,
								pUseMover->GetAngle(),
								fDmgPower,
								( pSkillProp->dwSkillType == KT_SKILL? AF_MELEESKILL: AF_MAGICSKILL ),
								bControl );

#endif	// __WORLDSERVER
		ShootSkill( pUseMover, pFocusObj, pSkillProp, pAddSkillProp );		// This part is not executed on the server.
	}
	else
	{
		// Area-of-effect processing. Calls ApplySkill() internally.
		nDamage = DoApplySkill( pUseMover, pFocusObj, pSkillProp, pAddSkillProp, false, 0, FALSE, bControl );

	}
	FLTRACE_LOG( PROGRAM_NAME, _T( "OnMeleeSkill%s, " ), pSkillProp->szName );

	if( nDamage && nCount == 0 )		// For consecutive hit points, applied only to the first hit point
	{
		// Apply cooltime time - runs on both client and server
#ifdef __CLIENT
		if( pUseMover->IsActiveMover() )
#endif
		{
			//sun: 9, Added and applied the AddSkillProp column for PvP
			if( pAddSkillProp->dwCooldown != NULL_ID )	// For skills with a cooltime
			{
				pUseMover->SetCoolTime( pAddSkillProp, "OnMeleeSkill" );
			}

		}
	}

	return TRUE;
}


//
//\tCalled at the hit point of a magic skill.
//  nCount: Waterball is called multiple times, so experience goes up only when nCount==0.
//
BOOL	FLSkillSystem::OnMagicSkill( CMover* pUseMover, int /*nType*/, int nCount )
{
#ifdef __WORLDSERVER
	UNREFERENCED_PARAMETER( nCount );
#endif	//__WORLDSERVER


	if( pUseMover->GetAct() != OBJACT_USESKILL )	
		return FALSE;	// If it changed to another command after skill use before the hit point. This situation must not happen.

	int		nSkill = pUseMover->GetActParam( 0 );
	OBJID	idTarget = pUseMover->GetActParam( 1 );
	DWORD	dwLevel = pUseMover->GetActParam( 3 );
	BOOL	bControl = pUseMover->GetActParam( 4 );

	SkillProp*	pSkillProp = NULL;
	AddSkillProp* pAddSkillProp = NULL;
//	LPSKILL		pSkill	= NULL;

	BOOL bRet = pUseMover->GetSkillProp( &pSkillProp, &pAddSkillProp, nSkill, dwLevel, "FLSkillSystem::OnMagicSkill" );
	if( bRet == FALSE )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "Failed to read skill prop. Current Motion=%d %d" ), pUseMover->m_dwMotion, dwLevel );
		return FALSE;
	}

	CMover* pFocusObj = prj.GetMover( idTarget );		// Get the target mover pointer.
	if( IsInvalidObj( pFocusObj ) )		
		return FALSE;

	if( pSkillProp->dwID == SKILL_INDEX( 44, SI_ASS_HEAL_HEALING ) )	// Cancel if the heal target is dead
	{
		if( pFocusObj->IsDie() )
			return FALSE;
	}

	BOOL bSuccess = TRUE;
	// Generate sfx only for the shooting type.
	if( pSkillProp->dwExeTarget == EXT_MAGICATKSHOT || pSkillProp->dwExeTarget == EXT_MAGICSHOT	)
	{
#ifdef __WORLDSERVER
		int nMaxDmgCnt	= 1;
		if( pSkillProp->tmContinuousPain != NULL_ID )
			nMaxDmgCnt	= ( pAddSkillProp->dwSkillTime / pAddSkillProp->dwPainTime ) + 1;

		float fDmgPower = 0;
		if( pSkillProp->dwDmgShift != NULL_ID )
			fDmgPower	= (int)pSkillProp->dwDmgShift * 0.2f;

		pUseMover->OnAttackSFX( pFocusObj->GetId(),
								pAddSkillProp->dwSkillLvl,
								pSkillProp->dwID,
								0,
								pUseMover->GetAngle(),
								fDmgPower,
								( pSkillProp->dwSkillType == KT_SKILL? AF_MELEESKILL: AF_MAGICSKILL ),
								bControl );

#endif	// __WORLDSERVER
		ShootSkill( pUseMover, pFocusObj, pSkillProp, pAddSkillProp );		// This part is not executed on the server.
	}
	else
	{
		// Area-of-effect processing. Calls ApplySkill() internally.
		int nDamage = DoApplySkill( pUseMover, pFocusObj, pSkillProp, pAddSkillProp, false, 0, FALSE, bControl );
		if( nDamage == 0 )
			return FALSE;

#ifdef __CLIENT	
		if( pSkillProp->dwID == SKILL_INDEX( 107, SI_MAG_MAG_BLINKPOOL ) )
		{
			CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );

			if( pUseMover->IsActiveMover() )
			{
				D3DXVECTOR3 vStart;
				D3DXVECTOR3 vEnd;

				vStart = pUseMover->GetPos();		vStart.y += 1.0f;
				vEnd = pWndWorld->m_vTelePos;

				CWorld *pWorld = pUseMover->GetWorld();

				if( pWorld->IntersectObjLine( NULL, vStart, vEnd, FALSE, FALSE ) )
				{
					g_WndMng.m_pWndWorld->SetNextSkill( NEXTSKILL_NONE );
					g_WndMng.PutString( prj.GetText( TID_GAME_BLOCKTARGETING ), NULL, prj.GetTextColor( TID_GAME_BLOCKTARGETING ) );
					return FALSE;
				}

				g_DPlay.SendTeleSkill( pUseMover->GetId(), pWndWorld->m_vTelePos );
			}
		}
#endif // Client		
	}

	if( bSuccess )	// If skill use fails, mana is not deducted. / experience does not go up.
	{
#ifdef __WORLDSERVER
		// Mana and so on are deducted at the moment of firing.
		int nReqMp = pUseMover->GetReqMp( pAddSkillProp->nReqMp );

		//sun: 10th update Succession system\tNeuz, World, Trans
		if( nReqMp != 9999999 )
		{
			if( pAddSkillProp->nSkillCount > 1 )
				nReqMp /= pAddSkillProp->nSkillCount;

			pUseMover->IncManaPoint( -nReqMp );
			if( pAddSkillProp->nReqFp != NULL_ID )
				pUseMover->IncFatiguePoint( -(pUseMover->GetReqFp( pAddSkillProp->nReqFp )) );
		}

		//sun: 10th update Succession system\tNeuz, World, Trans
		if( pSkillProp->dwID == SKILL_INDEX( 244, SI_RIG_HERO_RETURN ) )
		{
			REPLACE_TYPE type = REPLACE_NORMAL;

			PRegionElem pRgnElem	= NULL;
			CWorld* pWorld	= pUseMover->GetWorld();
			if( !pWorld )
				return FALSE;

			if( pUseMover->IsChaotic() )
			{
				if( pWorld->GetID() != pWorld->m_dwIdWorldRevival && pWorld->m_dwIdWorldRevival != 0 )
				{
					pRgnElem	= g_WorldMng.GetRevivalPosChao( pWorld->m_dwIdWorldRevival, pWorld->m_szKeyRevival );
				}
				if( NULL == pRgnElem )	// Find near revival pos
				{
					pRgnElem	= g_WorldMng.GetNearRevivalPosChao( pWorld->GetID(), pUseMover->GetPos() );		
				}
			}
			else
			{
				if( pWorld->GetID() != pWorld->m_dwIdWorldRevival && pWorld->m_dwIdWorldRevival != 0 )
				{
					pRgnElem	= g_WorldMng.GetRevivalPos( pWorld->m_dwIdWorldRevival, pWorld->m_szKeyRevival );
				}
				if( NULL == pRgnElem )	// Find near revival pos
				{
					pRgnElem	= g_WorldMng.GetNearRevivalPos( pWorld->GetID(), pUseMover->GetPos() );
				}
			}

			if( NULL != pRgnElem )
			{
				pUseMover->REPLACE( g_uIdofMulti, pRgnElem->m_dwWorldId, pRgnElem->m_vPos, type, nRevivalLayer );
			}
			else
			{
				pUseMover->REPLACE( g_uIdofMulti, pWorld->GetID(), pUseMover->GetPos(), type, nDefaultLayer );
			}
		}
		else if( pSkillProp->dwID == SKILL_INDEX( 238, SI_KNT_HERO_DRAWING ) )
		{
			D3DXVECTOR3 vSrc	= pUseMover->GetPos();
			FLOAT		fAngle	= GetDegree( pFocusObj->GetPos(), pUseMover->GetPos() );	// Get the angle between the caster and the target
			//vSrc.x -= 1.0f;
			//vSrc.z -= 1.0f;

			CWorld* pFocusObjWorld = pFocusObj->GetWorld();
			if( NULL == pFocusObjWorld )
				return FALSE;

			CWorld* pUseMoverWorld = pUseMover->GetWorld();
			if( NULL == pUseMoverWorld )
				return FALSE;

			if( pFocusObjWorld->GetID() != pUseMoverWorld->GetID() || pFocusObj->GetLayer() != pUseMover->GetLayer() )
			{
				FLWARNING_LOG( PROGRAM_NAME, _T("SI_KNT_HERO_DRAWING Focus[%d][%d] UseMover[%d][%d]"), 
					pFocusObjWorld->GetID(), pFocusObj->GetLayer(), pUseMoverWorld->GetID(), pUseMover->GetLayer() );
				return FALSE;
			}

// 			pFocusObj->SetPos(vSrc);
// 			g_xWSUserManager->AddSetPos( pFocusObj, vSrc );
// 			g_xWSUserManager->AddPushPower( pFocusObj, pFocusObj->GetPos(), pFocusObj->GetAngle(), fAngle, 0.2f );
// 			pFocusObj->ClearDestObj();

			D3DXVECTOR3 pos = pFocusObj->GetPos() - pUseMover->GetPos();
			const float distance = ::sqrt( D3DXVec3LengthSq( &pos ) ) * -0.1f;
			if( !pFocusObj->pushedByAnotherPower( fAngle, distance ) ) {
				return FALSE;
			}
		}

#endif // WORLDSERVER

		// Apply cooltime time - runs on both client and server
#ifdef __CLIENT
		if( pUseMover->IsActiveMover() && nCount == 0 )		// For consecutive hit points, applied only to the first hit point
#endif // __CLIENT
			//sun: 9, Added and applied the AddSkillProp column for PvP
			if( pAddSkillProp->dwCooldown != NULL_ID )
				pUseMover->SetCoolTime( pAddSkillProp, "OnMagicSkill" );

	} // bSuccess

#if defined(__CLIENT)
	CModelObject* pModel = (CModelObject*)pUseMover->GetModel();
	if( pModel )
	{
		pModel->m_SparkInfo.m_bUsed  = TRUE;
		pModel->m_SparkInfo.m_v3Color.x = 2.0f;
		pModel->m_SparkInfo.m_v3Color.y = 2.0f;
		pModel->m_SparkInfo.m_v3Color.z = 2.0f;
		pModel->m_SparkInfo.m_nCnt = 0;
		pModel->m_SparkInfo.m_fLerp= 1.0f;

		AngleToVectorXZ( &pModel->m_SparkInfo.m_v3SparkDir, pUseMover->GetAngle(), -1.0f );
	}
#endif //defined(__CLIENT)

	return TRUE;
}

//
//\tCalled when a skill with duration ends because its time ran out.
//
void	FLSkillSystem::OnEndSkillState( CMover* pTarget, DWORD dwSkill, DWORD dwLevel )
{
	SkillProp* pSkillProp = NULL;
	AddSkillProp *pAddSkillProp = NULL;
	if( pTarget->GetSkillProp( &pSkillProp, &pAddSkillProp, dwSkill, dwLevel, "OnEndSkillState" ) == FALSE )
	{
		return;
	}

	if( dwSkill == SKILL_INDEX( 204, SI_ACR_YOYO_COUNTER ) )	// For a counter attack skill
	{
		pTarget->m_pActMover->ResetState( OBJSTA_ATK_ALL );		// Interrupt the attack motion.  (Let us generalize skills of this pattern from now on)
	}

	//#if defined( __CLIENT ) 
	//
	//\tswitch( dwSkill )\t// 091022 mirchang - delete sfx when Protection and Pen Barrier skill buffs are removed
	//	{
	//		case SKILL_INDEX( 65, SI_MAG_FIRE_HOTAIR ):
	//			SetRemoveSfxObj( pSkillProp->dwSfxObj2 );
	//			break;
	//		case SKILL_INDEX( 242, SI_PSY_HERO_STONE ):
	//		case SKILL_INDEX( 10, SI_MER_SHIELD_PANBARRIER ):
	//		case SKILL_INDEX( 9, SI_MER_SHIELD_PROTECTION ):
	//			SetRemoveSfxObj( pSkillProp->dwSfxObj4 );
	//			break;
	//
	//\t\t\t//gmpbigsun( 20100823 ) Hmm .. this should be changed to be removed automatically. For now do it and...
	//		default:
	//			SetRemoveSfxObj( pSkillProp->dwSfxObj4 );
	//			break;
	//	}
	//  #endif	// 

#ifdef __WORLDSERVER
	// If server, send to the users.
	for( size_t Nth = 0; Nth < MAX_SKILL_PARAM; ++Nth )
	{
		pTarget->ResetDestParam( pAddSkillProp->dwDestParam[ Nth ], pAddSkillProp->dwAdjParamVal[ Nth ], TRUE );
	}
// 	pTarget->ResetDestParam( pAddSkillProp->dwDestParam1, pAddSkillProp->dwAdjParamVal[0], TRUE );
// 	pTarget->ResetDestParam( pAddSkillProp->dwDestParam2, pAddSkillProp->dwAdjParamVal[1], TRUE );
#endif
}

// Part that creates the projectile of a shot-type skill
// When this projectile hits the target, DoApplySkill() is triggered.
#ifdef __CLIENT
void	FLSkillSystem::ShootSkill( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp* pSkillProp, AddSkillProp* pAddSkillProp )
{
	DWORD dwShootObj = pSkillProp->dwSfxObj2;
	if( dwShootObj != NULL_ID )
	{
		D3DXVECTOR3 vPos = pUseCtrl->GetPos();

		if( ((CMover*)pUseCtrl)->IsPlayer() )
		{
			// Set a few things for the arrow leaving the bow
			if( pSkillProp->dwNeedItemKind3 == IK3_BOW )
			{
				// The arrow is attached to the left hand...
				CModelObject *pModel = (CModelObject *)pUseCtrl->GetModel();
				pModel->GetHandPos( &vPos, PARTS_LWEAPON, pUseCtrl->GetMatrixWorld() );		// Get the fist world coordinates\t\t
				vPos.y -=	1.0f;
			}

#ifdef __ADDWEAPON_CROSSBOW16
			if( pSkillProp->dwNeedItemKind3 == IK3_CROSSBOW )
			{
				// The arrow is attached to the left hand...
				CModelObject *pModel = (CModelObject *)pUseCtrl->GetModel();
				pModel->GetHandPos( &vPos, PARTS_LWEAPON, pUseCtrl->GetMatrixWorld() );		// Get the fist world coordinates\t\t
				vPos.y -=	1.0f;
			}
#endif //__ADDWEAPON_CROSSBOW16
		}

		CSfxShoot *pShootSfx = CreateShootSfx( D3DDEVICE, dwShootObj, vPos, pUseCtrl->GetId(), D3DXVECTOR3(0,0,0), pTarget->GetId() );
		if( pShootSfx )
		{		
			D3DXVECTOR3 vPos = pUseCtrl->GetPos();
			PLAYSND( pSkillProp->dwSndAttack1, &vPos );		// Firing sound effect.

			if( pUseCtrl->GetType() == OT_MOVER )
			{
				if( ((CMover*)pUseCtrl)->IsActiveMover() )		// Create and send only when g_pPlayer shoots.
				{
					int idSfxHit = ++(((CMover*)pUseCtrl)->m_idSfxHit);	// The client creates the ID as soon as the projectile is created and sends it to the server.
					int		nMaxDmgCnt = 1;
					if( pSkillProp->tmContinuousPain != NULL_ID )		// If it is a damage type with a sustained skill
						nMaxDmgCnt = (pAddSkillProp->dwSkillTime / pAddSkillProp->dwPainTime) + 1;		// How many times does it take damage.

					if( pSkillProp->dwSkillType == KT_SKILL )
						g_DPlay.SendSfxID( pTarget->GetId(), idSfxHit, AF_MELEESKILL, NULL_ID, nMaxDmgCnt );
					else
						g_DPlay.SendSfxID( pTarget->GetId(), idSfxHit, AF_MAGICSKILL, NULL_ID, nMaxDmgCnt );
					pShootSfx->m_idSfxHit	= idSfxHit;
				}
			}

			pShootSfx->SetSkill( pSkillProp->dwID );
			pShootSfx->m_nMagicPower	= pAddSkillProp->dwSkillLvl;	// The skill level seems usable together as the MagicPower variable.
			pShootSfx->m_dwSfxHit = pSkillProp->dwSfxObj3;	// Register explosion effect.

		}
		// Maintaining the effect for the duration is handled in CSkillInfluence::Process().
	}
	else
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s dwSfxObj2 is not specified" ), pSkillProp->szName );
	}
}
#else
void	FLSkillSystem::ShootSkill( CCtrl* /*pUseCtrl*/, CCtrl* /*pTarget*/, SkillProp* /*pSkillProp*/, AddSkillProp* /*pAddSkillProp*/ )	{}
#endif // CLIENT

int		FLSkillSystem::DoApplySkill( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, int nParam, BOOL bOnlyDmg, BOOL bControl )
{
	int nResult = DoApplySkillEx( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, bIgnoreProp, nParam, bOnlyDmg, bControl );
	if( nResult == 1 )
	{
#ifdef	__WORLDSERVER
		if( pUseCtrl != pTarget && pUseCtrl->GetType() == OT_MOVER && pTarget->GetType() == OT_MOVER )
		{
			if( pSkillProp->IsDebuff() == TRUE )	// Using bad magic is considered the same as attacking.
			{
				((CMover*)pTarget)->OnAttacked( (CMover*)pUseCtrl, 0, TRUE, 0 );	// TRUE is the target.
			}
		}
#endif 
	}

	return nResult;
}

// 
// Applies the effect of the specified skill to pTarget.
// Depending on the specified range, it is also applied to other targets centered on pTarget.
// The subject using this may not be a person
// Here targets are only classified according to SpellRegion and the actual effect application
// is handled in ApplySkill.
// bOnlyDmg : only applies damage.  Used by area sustained-damage objects.
int		FLSkillSystem::DoApplySkillEx( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, int nParam, BOOL bOnlyDmg, BOOL bControl )
{
	int		nRet = 1;
	switch( pSkillProp->dwSpellRegion )
	{
	case SRO_AROUND:	// Target 0% surroundings 100%
	case SRO_REGION:	// Target 100% surroundings 100%
		{
			if( pSkillProp->dwExeTarget != EXT_TROUPE && pSkillProp->dwExeTarget != EXT_TROUPEWITH )	// When not a party target.
			{
				int nApplyType = 0;
				nApplyType = pUseCtrl->TargetSelecter( pTarget );
				ApplySkillAround( pUseCtrl, pTarget, nApplyType, pSkillProp, pAddSkillProp, bIgnoreProp, bOnlyDmg, 0.0f, bControl );
			}
			else if( pSkillProp->dwExeTarget == EXT_TROUPE || pSkillProp->dwExeTarget == EXT_TROUPEWITH )	// Party targets (including oneself)
			{
				if( pUseCtrl->GetType() == OT_MOVER && ((CMover *)pUseCtrl)->IsPlayer() )
				{
					ApplySkillAroundTroupe( pUseCtrl, ((CMover *)pUseCtrl)->m_idparty, pSkillProp, pAddSkillProp, bIgnoreProp );
				}
			}

#ifdef __WORLDSERVER
			// chipi - Fixed the issue of becoming chaotic after a duel ends due to the area ctrl creation skill
			if( pSkillProp->tmContinuousPain != NULL_ID && !(((CMover*)pTarget)->IsPlayer() && ((CMover*)pTarget)->m_nDead) )	// Is it a damage-over-time type?
			{
				CContDamageCtrl *pDmgCtrl = new CContDamageCtrl;	// Create a virtual object that deals damage over time - memory pooling must be handled
				if( pDmgCtrl )
				{
					pDmgCtrl->m_pSkillProp = pSkillProp;
					pDmgCtrl->m_pAddSkillProp = pAddSkillProp;
					pDmgCtrl->m_idSrc = pUseCtrl->GetId();
					pDmgCtrl->m_idTarget = pTarget->GetId();
					pDmgCtrl->SetPos( pTarget->GetPos() );		// To the coordinates of the central target...
					pDmgCtrl->m_bControl = bControl;

					// chipi - Fixed the issue of becoming chaotic after a duel ends due to the area ctrl creation skill
					if( ((CMover*)pUseCtrl)->IsPVPTarget( ((CMover*)pTarget) ) )
						pDmgCtrl->m_bDuelTarget = TRUE;

					if( pUseCtrl->GetWorld()->ADDOBJ( pDmgCtrl, FALSE, pUseCtrl->GetLayer() ) == FALSE )
					{
						SAFE_DELETE( pDmgCtrl );
					}
				}
			}
#endif
		}
		break;
	case SRO_LINE:		// m_fAngle line centered on this.
		{
			int nApplyType = 0;
			nApplyType = pUseCtrl->TargetSelecter( pTarget );
			ApplySkillLine( pUseCtrl, nApplyType, pSkillProp, pAddSkillProp, 2.5f, 2.5f, (float)pAddSkillProp->dwSkillRange, bIgnoreProp, bControl );
		}
		break;
	case SRO_DIRECT:	// Apply to only one target
	default:
		if( pSkillProp->dwID != SKILL_INDEX( 163, SI_PSY_PSY_PSYCHICWALL ) )		// Psychic Wall is not processed.
		{
			ApplySkill( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, bIgnoreProp, nParam );
		}
		break;
	} 

#ifdef __WORLDSERVER		
	// Creates the wall of the Psychic Wall.
	if( pSkillProp->dwID == SKILL_INDEX( 163, SI_PSY_PSY_PSYCHICWALL ) )
	{
		BOOL bCreate = FALSE;
		int i = 0;
		if( pUseCtrl->GetType() == OT_MOVER )
		{
			if( ((CMover *)pUseCtrl)->IsPlayer() )
			{
				FLWSUser *pUser = (FLWSUser *)pUseCtrl;
				for( i = 0; i < 2; i ++ )		// Prevent creating 2 or more at once.
				{
					if( pUser->m_pWall[i] == NULL )
					{
						CObj *pObj = CreateObj( D3DDEVICE, OT_CTRL, CTRL_INDEX( 29, CI_PSYCHICWALL ) );		// Create wall control.
						if( pObj )
						{
							pObj->SetPos( pUseCtrl->GetPos() );
							pObj->SetAngle( -(pUseCtrl->GetAngle()) );
							((CCommonCtrl *)pObj)->m_pSkillProp = pSkillProp;
							((CCommonCtrl *)pObj)->m_pAddSkillProp = pAddSkillProp;
							((CCommonCtrl *)pObj)->m_idAttacker = pUseCtrl->GetId();
							((CCommonCtrl *)pObj)->m_bControl = bControl;

							if( pUseCtrl->GetWorld()->ADDOBJ( pObj, TRUE, pUseCtrl->GetLayer() ) == TRUE )
							{
								pUser->m_pWall[i] = pObj;
								bCreate = TRUE;
							}
							else
							{
								SAFE_DELETE( pObj );
								bCreate = FALSE;
							}
							break;
						}
					}
				}
			}
		}
		if( bCreate == FALSE )	// If it could not be created
			nRet = 0;			// Return failure

	}


	if( pUseCtrl->GetType() == OT_MOVER )
	{
		// When any skill is used, Dark Illusion is removed if active!!~
		if( pSkillProp->dwID != SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) )
		{
			if( ((CMover *)pUseCtrl)->HasBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) )
			{
				((CMover *)pUseCtrl)->SetDarkCover( FALSE );
				((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) );		// Remove.
			}
		}

		// Jester buffs must be removed if a certain buff exists before being applied
		if( pSkillProp->dwID == SKILL_INDEX( 208, SI_JST_SUP_POISON ) )
		{
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 209, SI_JST_SUP_BLEEDING ) );
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 210, SI_JST_SUP_ABSORB ) );
		}
		else if( pSkillProp->dwID == SKILL_INDEX( 209, SI_JST_SUP_BLEEDING ) )
		{
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 208, SI_JST_SUP_POISON ) );
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 210, SI_JST_SUP_ABSORB ) );
		}
		else if( pSkillProp->dwID == SKILL_INDEX( 210, SI_JST_SUP_ABSORB ) )
		{
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 209, SI_JST_SUP_BLEEDING ) );
			((CMover *)pUseCtrl)->RemoveBuff( BUFF_SKILL, SKILL_INDEX( 208, SI_JST_SUP_POISON ) );
		}

	}	
#endif // WorldServer

#ifdef __CLIENT
	// Create the sfx needed for the skill.
	CreateSkillSfx( pUseCtrl, pTarget, pSkillProp, pAddSkillProp );
#endif

	// Secondary skill activation. ActiveSkill
	if( pSkillProp->dwActiveSkill != NULL_ID )
	{
		if( pSkillProp->dwActiveSkillRate == NULL_ID || xRandom(100) <= pSkillProp->dwActiveSkillRate )	// Was the activation probability hit?
			DoActiveSkill( pUseCtrl, pSkillProp->dwActiveSkill, MIN_SKILL_USE_LEVEL, pTarget, false, bControl );		// dwActiveSkill Lv1 is triggered.

	}

	return nRet;
}


// Applies the effect to the surroundings centered on pTarget.
// ------------------------------------------
// A trap may use it, a monster may use it (Bang), and the protagonist may use it as a skill.
// For the effect, you must always create a SkillProp and pass its ID.
//
// Depending on the case, pAddSkillProp may be NULL.  Because it may be used by an item. Items have no AddSkillProp.
// If fRangeCustom has a value, the property nRange value is ignored and replaced with fRangeCustom.
void	FLSkillSystem::ApplySkillAround( CCtrl* pUseCtrl, CCtrl* pTarget, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, BOOL bOnlyDmg, FLOAT fRangeCustom, BOOL bControl )
{
#ifdef __WORLDSERVER
	int nRange	= 4;	// 4m
	CObj* pObj;
	D3DXVECTOR3 vPos = pTarget->GetPos();
	D3DXVECTOR3 vDist;

	if( pSkillProp == NULL )
		FLERROR_LOG( PROGRAM_NAME, _T( "pSkillProp == NULL D:%d A:%d-%d" ), pTarget->GetIndex(), pUseCtrl->GetType(), pUseCtrl->GetIndex() );

	FLOAT fRange = 4.0f;
	if( pAddSkillProp )										// If there is an AddSkill, take it from there
		fRange = (float)pAddSkillProp->dwSkillRange;
	else
		fRange = (float)pSkillProp->dwSkillRange;			// Otherwise take it from the skill property.

	if( fRange <= 4.0f )		nRange = 4;
	else if( fRange <= 8.0f )	nRange = 8;
	else if( fRange <= 16.0f )	nRange = 16;
	else						nRange = 32;

	if( fRangeCustom != 0.0f )
	{
		fRange = fRangeCustom;
	}

	if( fRange <= 0 )	// The range cannot be 0 or negative.
		FLERROR_LOG( PROGRAM_NAME, _T( "D:%d A:%d-%d %d %f" ), pTarget->GetIndex(), pUseCtrl->GetType(), pUseCtrl->GetIndex(), pSkillProp->dwID, fRange );

	FLOAT fTargetRatio = 0.0f;
	if( pSkillProp->dwSpellRegion == SRO_REGION )	// With the REGION attribute, the target also takes damage.
		fTargetRatio = 1.0f;

	BOOL	bApply = FALSE;
	BOOL	bTarget = FALSE;

	//------------ Is the application target a player
	if( nApplyType & OBJTYPE_PLAYER )	
	{
		FOR_LINKMAP( pTarget->GetWorld(), vPos, pObj, nRange, CObj::linkPlayer, pTarget->GetLayer() )
		{
			bApply = FALSE;	// Initialize to FALSE for now

			if( pObj->GetType() != OT_MOVER )
				FLERROR_LOG( PROGRAM_NAME, _T( "pObj is not a MOVER %d" ), pObj->GetType() );

			if( pUseCtrl->GetType() == OT_MOVER )		// Is the attacker a mover.
			{
				CMover *pAttacker = (CMover *)pUseCtrl;
				if( pAttacker->IsPlayer() )			// Is the attacker a player
				{
					bApply	= TRUE;
					CMover *pDefender = (CMover *)pObj;
					if( pDefender->IsPlayer() )
					{
						bTarget = (pTarget == pDefender);

						if( bControl == FALSE && pAttacker->GetHitType( pDefender, bTarget, FALSE ) == HITTYPE_PK )
						{
							bApply = FALSE;
						}
						else if( pAttacker->m_nDuel == 1 && pDefender->m_nDuel == 1 && pAttacker->GetHitType( pDefender, bTarget, FALSE ) != HITTYPE_PVP )
						{
							bApply = FALSE;
						}
					}
				}
				else
				{	// If the attacker is a monster
					bApply = TRUE;		// 
				}
			}
			else
			{	// The attacker is not a mover.
				bApply = TRUE;
			}

			if( bApply )
			{
				if( pObj->IsRangeObj( pTarget, fRange ) )	// Did the sphere of pTarget(Center) and the sphere of pObj collide
				{
					if( pObj == pTarget && fTargetRatio == 0.0f )	// If the target damage ratio is 0, oneself (the target) is not damaged.
					{
					}
					else
					{
						if( pObj != pUseCtrl )		// The attacker is excluded from the search targets.
						{
							CMover *pTargetObj = (CMover *)pObj;		// <- Here pObj is always a player, so it is fine.
							bTarget = (pTarget == pTargetObj);
							if( IsValidObj( pTargetObj ) && pTargetObj->IsLive() )
								ApplySkill( pUseCtrl, pTargetObj, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg, bTarget );		// Apply the effect to the target.
						}
					}
				}

				bApply = FALSE;	// Initialize for the next loop.
			} // bApply
		}
		END_LINKMAP
	} // OBJTYPE_PLAYER

	// Is the application target a monster/control.
	if( nApplyType & (OBJTYPE_MONSTER | OBJTYPE_CTRL) )
	{
		FOR_LINKMAP( pTarget->GetWorld(), vPos, pObj, nRange, CObj::linkDynamic, pTarget->GetLayer() )	// Use linkDynamic
		{
			bApply = FALSE;
			if( pObj->GetType() == OT_MOVER )				// If the target is a mover.
			{
				CMover *pTargetObj = (CMover *)pObj;
				if( pTargetObj->IsPeaceful() == FALSE )		// Applies only if not an NPC
					bApply = TRUE;

				//sun: 8, 8.5th: Changed so guard area skills cannot apply attack effects World
				CMover *pAttacker = (CMover *)pUseCtrl;
				if( pAttacker->IsPlayer() && pAttacker->IsChaotic() == FALSE && pTargetObj->GetProp()->dwClass == RANK_GUARD )
					bApply = FALSE;

			}
			else
			{
				// If the target is a control.
				if( pObj->GetType() == OT_CTRL )
				{
					if( pUseCtrl->GetType() == OT_MOVER )			// Applied only when the attacker is a mover. A control cannot affect a control.
						bApply = TRUE;							
				}
			}

			if( bApply )
			{
				if( pObj->IsRangeObj( pTarget, fRange ) )	// Did the sphere of this(Center) and the sphere of pObj collide
				{
					if( pObj == pTarget && fTargetRatio == 0.0f )	// If the target damage ratio is 0, oneself (the target) is not damaged.
					{
					}
					else
					{
						if( pObj != pUseCtrl )		// The attacker is excluded from the check targets.
						{
							if( pObj->GetType() == OT_MOVER )	// Is the target a mover?
							{
								if( IsValidObj( pObj ) && ((CMover *)pObj)->IsLive() )		// If the target is a mover, check whether it is alive.
									ApplySkill( pUseCtrl, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg );		// Apply the effect to the target.
							}
							else
							{
								// Is the target not a mover?
								ApplySkill( pUseCtrl, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg );		// Apply the effect to the target.
							}
						}
					}
				}
			} // bApply
		}
		END_LINKMAP
	}

#endif // WORLDSERVER		
}

//
// idParty party-target area effect.
//
void	FLSkillSystem::ApplySkillAroundTroupe( CCtrl* pUseCtrl, u_long idParty, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp )
{
#ifdef __WORLDSERVER
	if( pUseCtrl->GetType() != OT_MOVER || ((CMover *)pUseCtrl)->IsPlayer() == FALSE )
	{
		return;
	}

	CParty *pParty	= g_PartyMng.GetParty( idParty );
	if( pParty != NULL )
	{
		D3DXVECTOR3	vDist;
		float		fDist;
		float		fMaxDistSq = (float)pAddSkillProp->dwSkillRange;
		fMaxDistSq *= fMaxDistSq;
		FLOAT fTargetRatio = 0.0f;

		if( pSkillProp->dwSpellRegion == SRO_REGION )
		{
			fTargetRatio = 1.0f;
		}

		for( int i = 0; i < pParty->m_nSizeofMember; i++ )
		{
			FLWSUser* pMember	= g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
			if( IsValidObj( pMember ) && !pMember->IsDie()
				&& pUseCtrl->GetWorld() && pMember->GetWorld() && pUseCtrl->GetLayer() == pMember->GetLayer() )	// mirchang_100217 Fixed range check error
			{
				if( pMember == pUseCtrl && fTargetRatio == 0.0f )	// If the target damage ratio is 0, oneself (the target) is not damaged.
				{
				}
				else
				{
					vDist = pMember->GetPos() - pUseCtrl->GetPos();
					fDist = D3DXVec3LengthSq( &vDist );			// Distance between the party member and the caster.
					if( fDist < fMaxDistSq )					// If less than xx meters
					{
						ApplySkill( pUseCtrl, pMember, pSkillProp, pAddSkillProp, bIgnoreProp );	// Apply the effect to each member.
					}
				}
			}
		}
	}
	else
	{
		if( pSkillProp->dwExeTarget == EXT_TROUPEWITH )
		{
			ApplySkill( pUseCtrl, pUseCtrl, pSkillProp, pAddSkillProp, bIgnoreProp );	
		}
	}
#endif // WorldServer
} // ApplySkillAroundTroupe

// 
// Creates a box-shaped damage area by setting width, height, and length.
// nDmgType : AF_???
// nApplyType : OBJTYPE_PLAYER , MONSTER
// nAttackID : skill or item ID
// fWidth, fHeight, fDepth : width, height, length.
// this == Attacker
void	FLSkillSystem::ApplySkillLine( CCtrl* pUseCtrl, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, float fWidth, float fHeight, float fDepth, bool bIgnoreProp, BOOL bControl )
{
#ifdef __WORLDSERVER
	int nRange	= 4;	// 4m
	CObj* pObj;
	D3DXVECTOR3 vPos = pUseCtrl->GetPos();
	D3DXVECTOR3 vDist;

	if( pSkillProp == NULL )
		FLERROR_LOG( PROGRAM_NAME, _T( "pSkillProp == NULL %d" ), pUseCtrl->GetIndex() );

	// Damage area Local AABB.
	D3DXVECTOR3 vMin1 = D3DXVECTOR3( -fWidth / 2.0f, -fHeight / 2.0f, -fDepth );
	D3DXVECTOR3 vMax1 = D3DXVECTOR3(  fWidth / 2.0f,  fHeight / 2.0f, 0 );

	D3DXMATRIX mInv;		// Attacker-side world inverse matrix
	D3DXMATRIX m1, m2, m3;
	D3DXMatrixRotationY( &m1, D3DXToRadian( -(pUseCtrl->GetAngle()) ) );
	D3DXMatrixTranslation( &m2, pUseCtrl->GetPos().x, pUseCtrl->GetPos().y, pUseCtrl->GetPos().z );
	D3DXMatrixMultiply( &m3, &m1, &m2 );	// world = rot * trans

	D3DXMatrixInverse( &mInv, NULL, &m3 );		// Build the attacker's inverse matrix.

	// The target's coordinates inversely transformed to the attacker's frame.
	D3DXVECTOR3 vDestLocal;

	// Since fDepth is generally the longest, the check area uses fDepth.
	if( fDepth <= 0 )	// The range cannot be 0 or negative.
		FLERROR_LOG( PROGRAM_NAME, _T( "%d %d" ), pUseCtrl->GetIndex(), fDepth );

	if( fDepth <= 4.0f )		nRange = 4;
	else if( fDepth <= 8.0f )	nRange = 8;
	else if( fDepth <= 16.0f )	nRange = 16;
	else						nRange = 32;

	BOOL	bApply = FALSE;
	BOOL	bTarget = FALSE;
	if( nApplyType & OBJTYPE_PLAYER )	// Is the application target a player
	{
		FOR_LINKMAP( pUseCtrl->GetWorld(), vPos, pObj, nRange, CObj::linkPlayer, pUseCtrl->GetLayer() )
		{
			bApply = FALSE;	// Starts as FALSE

			if( pObj->GetType() != OT_MOVER )
				FLERROR_LOG( PROGRAM_NAME, _T( "pObj is not a MOVER %d" ), pObj->GetType() );

			if( pUseCtrl->GetType() == OT_MOVER )		// Is the attacker a mover.
			{
				CMover *pAttacker = (CMover *)pUseCtrl;
				if( pAttacker->IsPlayer() )			// Is the attacker a player
				{
					bApply = TRUE;

					CMover *pDefender = (CMover *)pObj;
					if( pDefender->IsPlayer() )
					{
						if( bControl == FALSE && pAttacker->GetHitType( pDefender, bTarget, FALSE ) == HITTYPE_PK )
						{
							bApply = FALSE;
						}
						else if( pAttacker->m_nDuel == 1 && pDefender->m_nDuel == 1 && pAttacker->GetHitType( pDefender, bTarget, FALSE ) != HITTYPE_PVP )
						{
							bApply = FALSE;
						}
					}
				}
				else
				{
					// If the attacker is a monster
					bApply = TRUE;		// 
				}
			}
			else
			{
				// The attacker is not a mover.
				bApply = TRUE;
			}

			if( bApply && pObj != pUseCtrl )		// this is excluded from the attack targets.
			{
				CMover *pTarget = (CMover *)pObj;
				if( IsValidObj( pTarget ) && pTarget->IsLive() )
				{
					// Inversely transform the target-side coordinates.
					D3DXVec3TransformCoord( &vDestLocal, &pTarget->GetPos(), &mInv );
					// Target-side AABB
					D3DXVECTOR3 vMin2 = vDestLocal + pTarget->m_pModel->m_vMin;
					D3DXVECTOR3 vMax2 = vDestLocal + pTarget->m_pModel->m_vMax;
					if( ::IsTouchAABB( vMin1, vMax1, vMin2, vMax2 ) )		// AABB collision check.
					{
						ApplySkill( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, bIgnoreProp, 0, FALSE, bTarget );		// bTarget: there is no target so FALSE is passed. Cannot land the first hit in PK
					}
				}
			} // bApply
		}
		END_LINKMAP
	}

	// Is the application target a monster.
	if( nApplyType & (OBJTYPE_MONSTER | OBJTYPE_CTRL) )
	{
		FOR_LINKMAP( pUseCtrl->GetWorld(), vPos, pObj, nRange, CObj::linkDynamic, pUseCtrl->GetLayer() )
		{
			bApply = FALSE;
			if( pObj->GetType() == OT_MOVER )				// If the target is a mover.
			{
				CMover *pTarget = (CMover *)pObj;
				if( pTarget->IsPeaceful() == FALSE )		// Applies only if not an NPC
					bApply = TRUE;

				//sun: 8, 8.5th: Changed so guard area skills cannot apply attack effects World
				CMover *pAttacker = (CMover *)pUseCtrl;
				if( pAttacker->IsPlayer() && pAttacker->IsChaotic() == FALSE && pTarget->GetProp()->dwClass == RANK_GUARD )
					bApply = FALSE;

			}
			else
			{
				// If the target is a control
				if( pObj->GetType() == OT_CTRL )
				{
					if( pUseCtrl->GetType() == OT_MOVER )			// Applied only when the attacker is a mover. A control cannot affect a control.
						bApply = TRUE;							
				}
			}


			if( bApply )
			{
				if( pObj->GetType() == OT_MOVER )
				{
					CMover *pTarget = (CMover *)pObj;

					if( IsValidObj( pTarget ) && pTarget->IsLive() )
					{
						// Inversely transform the target-side coordinates.
						D3DXVec3TransformCoord( &vDestLocal, &pTarget->GetPos(), &mInv );
						// Target-side AABB
						D3DXVECTOR3 vMin2 = vDestLocal + pTarget->m_pModel->m_vMin;
						D3DXVECTOR3 vMax2 = vDestLocal + pTarget->m_pModel->m_vMax;
						if( ::IsTouchAABB( vMin1, vMax1, vMin2, vMax2 ) )		// AABB collision check.
						{
							ApplySkill( pUseCtrl, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp );		// Apply the effect to the target.
						}
					}
				}
				else
				{
					ApplySkill( pUseCtrl, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp );		// Apply the effect to the target.
				}
			}
		}
		END_LINKMAP
	}

#endif // WORLDSERVER		
}

// Applies the effect to the surroundings centered on vPos.
// ------------------------------------------
// A trap may use it, a monster may use it (Bang), and the protagonist may use it as a skill.
// For the effect, you must always create a SkillProp and pass its ID.
//
// Depending on the case, pAddSkillProp may be NULL.  Because it may be used by an item. Items have no AddSkillProp.
// pCenter : target of the area sustained skill. May be NULL
void	FLSkillSystem::ApplySkillRegion( CCtrl* pUseCtrl, const D3DXVECTOR3 &vPos, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, BOOL bOnlyDmg, CCtrl* pCenter, BOOL bControl )
{
#ifdef __WORLDSERVER
	int nRange	= 4;	// 4m
	CObj* pObj;
	CCtrl *pSrc = pUseCtrl;
	D3DXVECTOR3 vDist;

	if( pSkillProp == NULL )
		FLERROR_LOG( PROGRAM_NAME, _T( "pSkillProp == NULL A:%d-%d" ), pSrc->GetType(), pSrc->GetIndex() );

	FLOAT fRange = 4.0f;
	if( pAddSkillProp )										// If there is an AddSkill, take it from there
	{
		fRange = (float)pAddSkillProp->dwSkillRange;
		if( pAddSkillProp->dwSkillRange == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "dwSkillRange of skill %d is not specified" ), pAddSkillProp->dwID );
	}
	else
	{
		fRange = (float)pSkillProp->dwSkillRange;			// Otherwise take it from the skill property.
		if( pSkillProp->dwSkillRange == NULL_ID )
			FLERROR_LOG( PROGRAM_NAME, _T( "dwSkillRange of skill %d is not specified" ), pSkillProp->dwID );
	}

	if( fRange <= 4.0f )		nRange = 4;
	else if( fRange <= 8.0f )	nRange = 8;
	else if( fRange <= 16.0f )	nRange = 16;
	else						nRange = 32;

	if( fRange <= 0 )	// The range cannot be 0 or negative.
		FLERROR_LOG( PROGRAM_NAME, _T( "D:%d A:%d-%d %d %f" ), pUseCtrl->GetIndex(), pSrc->GetType(), pSrc->GetIndex(), pSkillProp->dwID, fRange );

	BOOL	bApply = FALSE;
	BOOL	bTarget = TRUE;

	//------------ Is the application target a player
	if( nApplyType & OBJTYPE_PLAYER )	
	{
		FOR_LINKMAP( pUseCtrl->GetWorld(), vPos, pObj, nRange, CObj::linkPlayer, pUseCtrl->GetLayer() )
		{
			bApply = FALSE;	// Initialize to FALSE for now

			if( pObj->GetType() != OT_MOVER )
				FLERROR_LOG( PROGRAM_NAME, _T( "pObj is not a MOVER %d" ), pObj->GetType() );

			if( pSrc->GetType() == OT_MOVER )		// Is the attacker a mover.
			{
				CMover *pAttacker = (CMover *)pSrc;
				if( pAttacker->IsPlayer() )			// Is the attacker a player
				{
					bApply = TRUE;
					//sun: 8, // __S8_PK
					CMover *pDefender = (CMover *)pObj;
					if( pDefender->IsPlayer() )
					{
						if( pCenter )
							bTarget = (pCenter == pDefender);
						else
							bTarget = FALSE;

						if( bControl == FALSE && pAttacker->GetHitType( pDefender, bTarget, FALSE ) == HITTYPE_PK )
							bApply = FALSE;
						else if( pAttacker->m_nDuel == 1 && pDefender->m_nDuel == 1 && pAttacker->GetHitType( pDefender, bTarget, FALSE ) != HITTYPE_PVP )
							bApply = FALSE;
					}

				}
				else
				{	// If the attacker is a monster
					bApply = TRUE;		// 
				}
			}
			else
			{	// The attacker is not a mover.
				bApply = TRUE;
			}

			if( bApply )
			{
				if( pObj != pSrc )		// The attacker is excluded from the search targets.
				{
					if( pObj->IsRangeObj( vPos, fRange ) )	// Did the sphere of vCenter + fRange and the sphere of pObj collide
					{
						CMover *pTarget = (CMover *)pObj;		// <- Here pObj is always a player, so it is fine.

						if( pCenter )
							bTarget = (pCenter == pTarget);
						else
							bTarget = FALSE;

						if( IsValidObj( pTarget ) && pTarget->IsLive() )
						{
							ApplySkill( pSrc, pTarget, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg, bTarget );		// Apply the effect to the target.
						}
					}
				}

				bApply = FALSE;	// Initialize for the next loop.
			} // bApply
		}
		END_LINKMAP
	} // OBJTYPE_PLAYER

	// Is the application target a monster/control.
	if( nApplyType & (OBJTYPE_MONSTER | OBJTYPE_CTRL) )
	{
		FOR_LINKMAP( pUseCtrl->GetWorld(), vPos, pObj, nRange, CObj::linkDynamic, pUseCtrl->GetLayer() )	// Use linkDynamic
		{
			bApply = FALSE;
			if( pObj->GetType() == OT_MOVER )				// If the target is a mover.
			{
				CMover *pTarget = (CMover *)pObj;
				if( pTarget->IsPeaceful() == FALSE )		// Applies only if not an NPC
					bApply = TRUE;
				//sun: 8, 8.5th: Changed so guard area skills cannot apply attack effects World
				CMover *pAttacker = (CMover *)pSrc;
				if( pAttacker->IsPlayer() && pAttacker->IsChaotic() == FALSE && pTarget->GetProp()->dwClass == RANK_GUARD )
					bApply = FALSE;

			}
			else
			{
				// If the target is a control.
				if( pObj->GetType() == OT_CTRL )
				{
					if( pSrc->GetType() == OT_MOVER )			// Applied only when the attacker is a mover. A control cannot affect a control.
						bApply = TRUE;							
				}
			}

			if( bApply )
			{
				if( pObj != pSrc )		// The attacker is excluded from the check targets.
				{
					if( pObj->IsRangeObj( vPos, fRange ) )	// Did the sphere of vCenter + fRange and the sphere of pObj collide
					{
						if( pObj->GetType() == OT_MOVER )	// Is the target a mover?
						{
							if( IsValidObj( pObj ) && ((CMover *)pObj)->IsLive() )		// If the target is a mover, check whether it is alive.
								ApplySkill( pSrc, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg );		// Apply the effect to the target.
						}
						else
						{
							// Is the target not a mover?
							ApplySkill( pSrc, (CCtrl*)pObj, pSkillProp, pAddSkillProp, bIgnoreProp, 0, bOnlyDmg );		// Apply the effect to the target.
						}
					}
				}
			} // bApply
		}
		END_LINKMAP
	}

#endif // WORLDSERVER		
} // ApplySkillRegion()


// Applies pSkillProp to this.  It may be damage, or it may be a state change.
// pUseCtrl is the caster (or attacker)
// Note that pAddSkillProp may be NULL.
void	FLSkillSystem::ApplySkill( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, int nParam, BOOL bOnlyDmg, BOOL bTarget )
{
	if( pUseCtrl->GetType() == OT_MOVER && pTarget->GetType() == OT_MOVER )
	{
		if( ((CMover *)pUseCtrl)->IsPlayer() && ((CMover *)pTarget)->IsPlayer() && pSkillProp->dwSkillType != NULL_ID )
		{
			DWORD dwPKRegionAttr = ((CMover *)pTarget)->GetPKPVPRegionAttr();
			int nAttackerPK = ((CMover *)pUseCtrl)->IsPKPVPInspectionBase( dwPKRegionAttr, FALSE );
			int nDefenDerPK = ((CMover *)pTarget)->IsPKPVPInspectionBase( dwPKRegionAttr, FALSE );
			if( nAttackerPK == 1 || nDefenDerPK == 1 )
			{
				if( pSkillProp->IsDebuff() == TRUE )
				{
					CMover* pAttacker = (CMover*)pUseCtrl;
					CMover* pDefender = (CMover*)pTarget;
					if( !(pAttacker->IsPVPTarget( pDefender ) || pAttacker->IsWarTarget( pDefender ) ||
						pAttacker->IsGuildCombatTarget( pDefender ) || pAttacker->IsArenaTarget( pDefender ) || pAttacker->IsEventArenaTarget( pDefender ))
						)
					{
						return;
					}

					//if( !((CMover *)pSrc)->IsPVPTarget((CMover *)this) )
					//	return;
				}
			}
		}
	}

	// If there is a damage attribute, process it.
	int nDamage = ApplyDamage( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, nParam, bTarget );
	if( bOnlyDmg == TRUE )		
	{
		return;
	}

	if( CanApplyBuff( static_cast<CMover*>( pUseCtrl ), static_cast<CMover*>( pTarget ), pSkillProp ) == false )
	{
		return;
	}

#if defined(__WORLDSERVER)
	if( pTarget != pUseCtrl && pUseCtrl->GetType() == OT_MOVER && pTarget->GetType() == OT_MOVER )		// Skip if it is an area debuff and not the target
	{
		if( ((CMover *)pTarget)->IsDie() == FALSE )
		{
			if( pSkillProp->IsDebuff() == TRUE )													// Bad magic
			{
				if( ((CMover *)pUseCtrl)->GetHitType2(((CMover *)pTarget), bTarget, FALSE ) == HITTYPE_FAIL )  	// on a peaceful opponent
					return;																			// is not applied
			}

			CWorld* pWorld	= pUseCtrl->GetWorld();
			if(  pWorld && pWorld->IsArena() == FALSE )		// If not an arena,
			{
				if( pSkillProp->IsDebuff() == FALSE )													// Good magic
				{
					if( ((CMover *)pUseCtrl)->GetHitType2(((CMover *)pTarget), bTarget, TRUE ) != HITTYPE_FAIL )  	// on a hostile opponent
						return;																			// is not applied
				}
			}
		}
		else
		{
			if( pSkillProp->dwExeTarget != EXT_MAGICATKSHOT )
			{
				if( pSkillProp->dwSfxObj2 != NULL_ID )
					g_xWSUserManager->AddCreateSfxObj( pTarget, pSkillProp->dwSfxObj2 );
			}

			if( pSkillProp->IsDebuff() == TRUE )
				return;
		}
	}
#endif //defined(__WORLDSERVER)

	int nProb	= pSkillProp->nProbability;
	if( pAddSkillProp )
	{
		nProb	= pAddSkillProp->dwProbability;
		//sun: 9, Added and applied the AddSkillProp column for PvP
		BOOL bPVP	= ( pUseCtrl->GetType() == OT_MOVER && ( (CMover *)pUseCtrl )->IsPlayer() && pTarget->GetType() == OT_MOVER && ( (CMover *)pTarget )->IsPlayer() );
		if( bPVP )
			nProb	= pAddSkillProp->dwProbabilityPVP;
	}

	if( bIgnoreProp )	// If there is an ignore-probability option, always 100%
		nProb = NULL_ID;

	if( nProb == NULL_ID || (int)( xRandom( 100 ) ) < nProb  )		// Application probability; if set with =, 100% applied
	{
		if( pTarget->GetType() == OT_MOVER )		// Duration processing only when the target is a mover
		{
			DWORD dwSkillTime = 0;
			DWORD dwPainTime = 0;
			if( pAddSkillProp )
			{
				dwSkillTime = pAddSkillProp->dwSkillTime;
				dwPainTime = pAddSkillProp->dwPainTime;
			}
			else
			{
				dwSkillTime = pSkillProp->dwSkillTime;
				dwPainTime = pSkillProp->tmContinuousPain;
			}

			BOOL bNew = TRUE;	// Was the skill applied for the first time.
			//sun: Pet, transformation item toggle buff applied... Neuz, World
			if( dwSkillTime != NULL_ID )	// Skills with a duration (Protection, etc.)
			{
				DWORD dwTime1 = 0, dwTime2 = 0;
				if( pSkillProp->dwReferTarget1 == RT_TIME || pSkillProp->dwReferTarget2 == RT_TIME )
				{
					if( pUseCtrl->GetType() == OT_MOVER )		// Only when the caster is a mover.
						((CMover *)pUseCtrl)->SubReferTime( &dwTime1, &dwTime2, pSkillProp, pAddSkillProp );
				}

				WORD wType;
				if( pSkillProp->dwSkillType == NULL_ID )	
					wType = BUFF_ITEM;
				else										
					wType = BUFF_SKILL;

				// pTarget can be this or another person.
#if defined(__WORLDSERVER)
				int nLevel = 0;
				if( pAddSkillProp )		
					nLevel = pAddSkillProp->dwSkillLvl;
				else					
					nLevel = 0;

				// dwSkillTime is used both as the skill's own duration and as the duration of the additional effect, so this structure is not right
				// As it stands, Burning Field would also be applied like a buff.
				if( pSkillProp->dwID == SKILL_INDEX( 170, SI_ELE_FIRE_BURINGFIELD ) )
				{
					bNew = FALSE;	//  Burning Field is handled as an exception
				}
				else
				{
					CMover * pThisMover = static_cast<CMover*>( pTarget );
					CMover * pSrcMover = static_cast< CMover * >( pUseCtrl );

					//#if defined __WORLDSERVER && defined __AGGRO16
					//\t\t\t\t\tconst BOOL bCanNotUseBuffInAttackMode\t= ( pSrcMover->IsAttackMode() == TRUE && ( wType == BUFF_SKILL && pSkillProp->dwID == SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) );\t\t//Buff that cannot be used in combat. Hardcode it here.
					//					if( bCanNotUseBuffInAttackMode == FALSE )
					//					{
					//#endif		//__AGGRO16
					bNew	= pThisMover->AddBuff( wType, (WORD)( pSkillProp->dwID ), nLevel, dwSkillTime + (int)dwTime1 + (int)dwTime2, dwPainTime, pSkillProp->byBuffTickType, pUseCtrl->GetId() );
#if defined __WORLDSERVER && defined __AGGRO16
					if( bNew == TRUE )
					{
						if(  pSkillProp->IsDebuff() == TRUE )	//Bad skill
						{
							if( pThisMover->GetAggroMng() != NULL )
								pThisMover->GetAggroMng()->SumDebuffAggro( *pSrcMover, *pThisMover );
						}
						else
						{
							FLAggro::SumBuffAggro( *pSrcMover, *pThisMover );
						}
					}
					//}
					//else if( pSrcMover->IsPlayer() == TRUE )
					//{
					//	static_cast< FLWSUser * >( pSrcMover )->AddDefinedText( TID_MMI_GHOUSE_UNSKILL );
					//	bNew					= FALSE;
					//}

#endif //__WORLDSERVER __AGGRO16
				}


#elif defined(__CLIENT)
				bNew = ((CMover *)pTarget)->HasBuff( wType, (WORD)( pSkillProp->dwID ) ) ? FALSE : TRUE;
#endif // Client
			}

			// Only for the skill applied first
			if( bNew )	// If used again while already applied, bNew becomes FALSE.
			{
#ifdef __WORLDSERVER
				// Handles the skill exceptions that must be handled.
				if( ApplySkillHardCoding( pUseCtrl, pTarget, pSkillProp, pAddSkillProp ) == FALSE )
					return;

				// If resurrection skill is set, ignore the ones below
				if( ((CMover *)pTarget)->m_Resurrection_Data.bUseing )
					return;

				// Some skills deal damage and also change parameters, so it is processed separately from damage.
				switch( pSkillProp->dwExeTarget )
				{
				case EXT_SELFCHGPARAMET:		// The caster himself.
					if( pUseCtrl->GetType() == OT_MOVER )	// Only when the target (here the target is the caster) is a mover...
						ApplyParam( (CMover *)pUseCtrl, pUseCtrl, pSkillProp, pAddSkillProp, TRUE, nDamage );
					break;

				case EXT_OBJCHGPARAMET:
				case EXT_MAGIC:
				case EXT_ANOTHER:
				case EXT_ANOTHERWITH:
				default:
					if( pTarget->GetType() == OT_MOVER )	// Only when the target is a mover.
						ApplyParam( (CMover *)pUseCtrl, pTarget, pSkillProp, pAddSkillProp, TRUE , nDamage );
					break;
				}

				if( pTarget->GetType() == OT_MOVER )
				{
					// Is there a knockback amount?
					CMover *pTargetMover = (CMover *)pTarget;
					DWORD dwDmgShift;
					if( pAddSkillProp )
						dwDmgShift = pAddSkillProp->dwDmgShift;
					else
						dwDmgShift = pSkillProp->dwDmgShift;

					if( dwDmgShift != NULL_ID && pTargetMover->GetProp()->dwClass != RANK_SUPER && pTargetMover->GetProp()->dwClass != RANK_MIDBOSS )
					{
						pTargetMover->pushedByAnotherPower( GetDegree( pTargetMover->GetPos(), pUseCtrl->GetPos() ), 0.85f );
					}

					// Pull the opponent toward you
					if( pSkillProp->dwID == SKILL_INDEX( 206, SI_ACR_YOYO_PULLING )	|| pSkillProp->dwID == SKILL_INDEX( 400, SI_LOD_SUP_PULLING ) )
					{
						if( pAddSkillProp && pAddSkillProp->arrAddSkillDestNumData1[2] != NULL_ID )
						{
							// Distance to be pulled
							FLOAT fPullingLen = (FLOAT)pAddSkillProp->arrAddSkillDestNumData1[2] * 0.001f; 

							// Distance to the target
							D3DXVECTOR3 v3Len = pTargetMover->GetPos() - pUseCtrl->GetPos();
							FLOAT fTotalLen = D3DXVec3LengthSq( &v3Len ) * 0.1f;
							{
								if( fTotalLen > pTargetMover->GetAttackRange( AR_HRANGE ) )
									fTotalLen = pTargetMover->GetAttackRange( AR_HRANGE );

								// The pulling force is applied differently depending on distance
								FLOAT fDest = fTotalLen / pTargetMover->GetAttackRange( AR_HRANGE );
								{
									pTargetMover->pushedByAnotherPower( GetDegree( pTargetMover->GetPos(), pUseCtrl->GetPos() ), fPullingLen * -fDest );
								}
							}
						}
					}
				}
#endif // __WORLDSERVER
			} // if( bNew )

#ifdef __WORLDSERVER
			if( pSkillProp->dwID == SKILL_INDEX( 187, SI_GEN_FLASH ) && pTarget->GetType() == OT_MOVER && ((CMover *)pTarget)->IsPlayer() )
			{
				((FLWSUser *)pTarget)->AddCommonSkill( pSkillProp->dwID, pAddSkillProp->dwSkillLvl );
			}
#endif // __WORLDSERVER

		}	// this == OT_MOVER
	}	// if( nProb == NULL_ID || xRandom(100) < nProb  )
#ifdef __WORLDSERVER
	//sun, 11, Probability skill effect fix world,neuz
	else
	{
		if(pSkillProp->dwID == SKILL_INDEX( 242, SI_PSY_HERO_STONE ) )
			g_xWSUserManager->AddRemoveSfxObj( pTarget, pSkillProp->dwSfxObj4 );
	}
#endif	//__WORLDSERVER

#ifdef __WORLDSERVER
	switch( pSkillProp->dwSpellRegion )
	{
	case SRO_AROUND:
	case SRO_REGION:	// For area attacks, sfxobj3 is spread here onto each target.
		if( pSkillProp->dwExeTarget != EXT_MAGICATKSHOT )
			if( pSkillProp->dwSfxObj3 != NULL_ID )
				g_xWSUserManager->AddCreateSfxObj( pTarget, pSkillProp->dwSfxObj3 );
		break;
	}

	// Exception handling: Steal skill - deals damage while stealing Penya
	if( pSkillProp->dwID == SKILL_INDEX( 203, SI_ACR_YOYO_SNITCH ) )
	{
		// pSrc - attacker player, this - defender monster
		// If the defender's balance is not 0, steal.
		FLWSUser* pUser = (FLWSUser*)pUseCtrl;
		FLWSUser* pDest = (FLWSUser*)pTarget;
		if( pDest->GetType() == OT_MOVER && pDest->GetGold() > 0 )
		{
			int nPlus = (pDest->GetLevel()*20) - (pUser->GetLevel()*10);

			if( pUser->GetLevel() <= 20 )
			{
			}
			else
			{
				if( pUser->GetLevel() <= 30 )
				{
					nPlus	= (int)( nPlus * 0.7f );
				}
				else
				{
					if( pUser->GetLevel() <= 40 )
					{
						nPlus	= (int)( nPlus * 0.5f );
					}
					else
					{
						nPlus	= (int)( nPlus * 0.3f );
					}
				}
			}

			if( nPlus > 0 )
			{				
				nPlus = min( nPlus, pDest->GetGold() );		// Not more than the defender's money
				pUser->AddGold( nPlus );
				pDest->AddGold( -nPlus );

				pUser->AddGoldText( nPlus );
			}
		}		
	}
#endif	//__WORLDSERVER
}


// Only the damage-dealing part is excluded inside ApplySkill.
int		FLSkillSystem::ApplyDamage( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, int nParam, BOOL bTarget ) 
{
	int nDamage = 0;
	// Damage delivery of damage-type skills.
	switch( pSkillProp->dwExeTarget )
	{
	case EXT_MELEEATK:		// Melee skill damage attack
	case EXT_MAGICATK:		// Instant magic damage attack
	case EXT_MAGICATKSHOT:
		{
			if( pSkillProp->dwID == SKILL_INDEX( 65, SI_MAG_FIRE_HOTAIR ) )	// Hot Air quick hack handling.
			{
				nDamage = pTarget->SendDamage( AF_MAGICSKILL, pUseCtrl->GetId(), nParam, bTarget );
			}
			else
			{
				int nAtkFlag = 0;
				if( pSkillProp->dwSkillType == KT_MAGIC )
					nAtkFlag = AF_MAGICSKILL;
				else
					nAtkFlag = AF_MELEESKILL;

				if( pSkillProp->dwComboStyle == CT_FINISH )
					nDamage = pTarget->SendDamageForce( nAtkFlag, pUseCtrl->GetId(), (pSkillProp->dwID << 16) | pAddSkillProp->dwSkillLvl, bTarget );
				else
					nDamage = pTarget->SendDamage( nAtkFlag, pUseCtrl->GetId(), (pSkillProp->dwID << 16) | pAddSkillProp->dwSkillLvl, bTarget );
			}
		}
		break;
	}

	return nDamage;
}

//
// Hardcoded skill handling part inside ApplySkill.
// this : Target
// pSrc : caster.
//
BOOL	FLSkillSystem::ApplySkillHardCoding( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp )
{
#ifdef __WORLDSERVER
	switch( pSkillProp->dwID )
	{
	case SKILL_INDEX( 45, SI_ASS_HEAL_RESURRECTION ):		// Resurrection\t
		if( pTarget->GetType() == OT_MOVER )
		{
			CMover *pTargetMover = (CMover *)pTarget;
			if( pTargetMover->IsPlayer() && pTargetMover->IsDie() )	// When it is a player and the target is dead
			{
				if( pTargetMover->m_pActMover->GetDmgState() == OBJSTA_RESURRECTION )
				{
					return FALSE;		// Cancel if used on someone who is already being resurrected.
				}
				else
				{
					g_dpDBClient.SendLogLevelUp( pTargetMover, 10 );	// Resurrection skill log

					if( ((FLWSUser *)pTarget)->m_Resurrection_Data.bUseing != TRUE )
					{
						((FLWSUser *)pTarget)->AddRevivalBySkillMessage();

						((FLWSUser *)pTarget)->m_Resurrection_Data.bUseing        = TRUE;
						((FLWSUser *)pTarget)->m_Resurrection_Data.dwPlayerID     = ((CMover*)pUseCtrl)->m_idPlayer;
						((FLWSUser *)pTarget)->m_Resurrection_Data.pSkillProp     = pSkillProp;
						((FLWSUser *)pTarget)->m_Resurrection_Data.pAddSkillProp  = pAddSkillProp;
					}
				}
			}
		}
		break;
	}
#endif // WorldServer
	return TRUE;
}

//
// Applies the parameter to this.
// Part that does SetDestParam in bulk.
// pSrc is the caster.
BOOL	FLSkillSystem::ApplyParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, BOOL bSend, int nDamage )
{
	if( pUseCtrl == NULL )		return FALSE;

	int		i;
	CMover *pTargetMover = (CMover *)pTarget;

	DWORD	dwDestParam, dwSkillTime, dwPainTime;
	int		nAdjParam, nChgParam;
	int		nDestData[3];

	for( i = 0; i < MAX_SKILL_PARAM; i ++ )
	{
		if( DoActiveParam( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, i, bSend, nDamage ) == TRUE )
		{
			continue;
		}

		if( pAddSkillProp )
		{
			dwDestParam = pAddSkillProp->dwDestParam[i];
			dwSkillTime = pAddSkillProp->dwSkillTime;
			dwPainTime = pAddSkillProp->dwPainTime;

			nAdjParam	= pAddSkillProp->dwAdjParamVal[i];
			nChgParam	= (int)pAddSkillProp->dwChgParamVal[i];
			nDestData[0] = pAddSkillProp->arrAddSkillDestNumData1[0];
			nDestData[1] = pAddSkillProp->arrAddSkillDestNumData1[1];
			nDestData[2] = pAddSkillProp->arrAddSkillDestNumData1[2];
		}
		else
		{	
			dwDestParam = pSkillProp->dwDestParam[i];
			dwSkillTime = pSkillProp->dwSkillTime;
			dwPainTime  = pSkillProp->tmContinuousPain;
			nAdjParam	= pSkillProp->nAdjParamVal[i];
			nChgParam	= (int)pSkillProp->dwChgParamVal[i];
			nDestData[0] = pSkillProp->nDestData1[0];
			nDestData[1] = pSkillProp->nDestData1[1];
			nDestData[2] = pSkillProp->nDestData1[2];
		}
		// destParam 1
		switch( dwDestParam )
		{
		case NULL_ID:
			break;
		case DST_CHRSTATE:		// State change
			if( nAdjParam & CHS_INVISIBILITY )	// To the Dark Illusion state...
			{
				if( pTargetMover->SetDarkCover( TRUE, dwSkillTime ) == FALSE )
					return FALSE;
				pTargetMover->m_wDarkCover = 0;		
			}
			else if( nAdjParam & CHS_STUN )	// To the stun state...
			{
				if( pTargetMover->SetStun( TRUE, dwSkillTime ) == FALSE )
					return FALSE;

				// Quick hack for now.
				// There are two routes by which stun is applied
				// 1. When hit by a skill.
				// 2. When hit by a stun item
				// 3. Other situations (such as traps..)
				// A stun applied by using a skill is handled in SkillInflu, which also
				// releases it, so if a value goes into m_wStunCnt it would be released in two places.
				// A stun applied by an item is not handled in SkillInflu, so m_wStunCnt is needed.
				// Because this is the entry point for those coming in via skills.
				// The structure was badly designed.  It should have been handled around states, not around skills.
				pTargetMover->m_wStunCnt = 0;		
			}
			else if( nAdjParam & CHS_POISON )	// To the poison state..
			{
				if( pTargetMover->SetPoison( TRUE, pUseCtrl->GetId(), dwSkillTime, dwPainTime, static_cast< short >( nDestData[0] ) ) == FALSE )	// nDestData[0] damage per tick
					return FALSE;
				pTargetMover->m_wPoisonCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_DARK )	// Darkness state
			{
				if( pTargetMover->SetDark( TRUE, dwSkillTime, nDestData[1] ) == FALSE )		// nDestData1[1] : accuracy modifier.
					return FALSE;
				pTargetMover->m_wDarkCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_BLEEDING )	// To the bleeding state..
			{
				if( nDestData[0] < 0 )
					nDestData[0]	= nDamage / 10;
				if( pTargetMover->SetBleeding( TRUE, pUseCtrl->GetId(), dwSkillTime, dwPainTime, static_cast< short >( nDestData[0] ) ) == FALSE )
					return FALSE;
				pTargetMover->m_wBleedingCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_SLEEPING )	// To the sleeping state...
			{
				if( pTargetMover->SetSleeping( true, dwSkillTime ) == false )
				{
					return FALSE;
				}
				pTargetMover->SetSleepingDuration( 0 );
			}
			else
			{
				pTargetMover->SetDestParam( dwDestParam, nAdjParam, NULL_CHGPARAM, TRUE );
			}
			break;

		case DST_CURECHR:		// State release
			pTargetMover->RemoveDebuff( nAdjParam );
			break;

		case DST_CLEARBUFF:		// Destroys the target's buffs.
			if( nAdjParam == NULL_ID )
			{
				pTargetMover->RemoveBuffAll();
			}
			else
			{
				for( int i = 0; i < nAdjParam; i ++ )
					pTargetMover->RemoveBuffOne();
			}
			break;
		case DST_CHR_CHANCESTUN:	// adj:probability\t\tdata1:skill
		case DST_CHR_CHANCEPOISON:	// adj:probability\t\tdata1:skill
		case DST_CHR_CHANCEDARK:	// adj:probability\t\tdata1:skill
		case DST_CHR_CHANCEBLEEDING:// adj:probability\t\tdata1:skill
		case DST_CHR_CHANCESTEALHP:	// adj:probability\t\tdata1:skill
			pTargetMover->SetDestParam( dwDestParam, nAdjParam, nChgParam, TRUE );
			break;

		//////////////////////////////////////////////////////////////////////////
		case DST_DEBUFF_ALL_CLEAR:
			pTargetMover->RemoveDebufBuffs();
			break;
		//////////////////////////////////////////////////////////////////////////

		default: // Other DST_ go through the general routine.
			// General DST_ processing
			pTargetMover->SetDestParam( dwDestParam, nAdjParam, nChgParam, bSend );
			break;
		}
	}

	return TRUE;
}

BOOL	FLSkillSystem::ApplyActiveParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, BOOL bSend, int nDamage )
{
	if( pUseCtrl == NULL )		return FALSE;

	for( int i = 0; i < MAX_SKILL_PARAM; i ++ )
	{
		DoActiveParam( pUseCtrl, pTarget, pSkillProp, pAddSkillProp, i, bSend, nDamage );
	}

	return TRUE;
}

BOOL	FLSkillSystem::DoActiveParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, int nIndex, BOOL /*bSend*/, int nDamage )
{
	CMover *pTargetMover = (CMover *)pTarget;

	DWORD	dwDestParam, dwSkillTime, dwPainTime;
	int		nAdjParam, nChgParam;
	int		nDestData[3];

	if( pAddSkillProp )
	{
		dwDestParam = pAddSkillProp->dwDestParam[nIndex];
		dwSkillTime = pAddSkillProp->dwSkillTime;
		dwPainTime = pAddSkillProp->dwPainTime;

		nAdjParam	= pAddSkillProp->dwAdjParamVal[nIndex];
		nChgParam	= (int)pAddSkillProp->dwChgParamVal[nIndex];
		nDestData[0] = pAddSkillProp->arrAddSkillDestNumData1[0];
		nDestData[1] = pAddSkillProp->arrAddSkillDestNumData1[1];
		nDestData[2] = pAddSkillProp->arrAddSkillDestNumData1[2];
	}
	else
	{	
		dwDestParam = pSkillProp->dwDestParam[nIndex];
		dwSkillTime = pSkillProp->dwSkillTime;
		dwPainTime  = pSkillProp->tmContinuousPain;
		nAdjParam	= pSkillProp->nAdjParamVal[nIndex];
		nChgParam	= (int)pSkillProp->dwChgParamVal[nIndex];
		nDestData[0] = pSkillProp->nDestData1[0];
		nDestData[1] = pSkillProp->nDestData1[1];
		nDestData[2] = pSkillProp->nDestData1[2];
	}
	// destParam 1
	switch( dwDestParam )
	{
	case NULL_ID:
		break;
	case DST_CHR_STEALHP: 			// HP absorption.  Blood sucking is not well suited to DST_.
		{
			int nStealHP = (int)( nDamage * (nAdjParam / 100.0f) );	// Determine the amount to absorb from the damage actually dealt.
			if( pUseCtrl->GetType() == OT_MOVER )
				((CMover *)pUseCtrl)->SetDestParam( DST_HP, nStealHP, NULL_CHGPARAM );		// Absorb into the caster's HP.
		}
		break;
	case DST_CHR_STEALHP_IMM: 			// Absorb a specified amount of HP.
		{
			if( pTargetMover->GetType() == OT_MOVER )
			{
				int nHP = pTargetMover->GetHitPoint();		// Defender's hp
				int nStealHP = nAdjParam;	// hp to be absorbed
				if( nHP < nStealHP )	// If the blood to be drawn is more than the remaining blood.
					nStealHP = nHP;		// Draw only the remaining blood
				//SetDestParam( DST_HP, -nStealHP, 0 );\t\t// Blood is taken.
				if( pUseCtrl->GetType() == OT_MOVER )
				{
					//   \t\t\t\t\t\t((CMover*)this)->m_pActMover->SendDamage( AF_FORCE,\t\t// The target takes damage
					//   													      GetId(), 
					//  														  nStealHP );
					// chipi_080303 Bug fix - issue of a monster setting itself as its own target
					pTargetMover->m_pActMover->SendDamage( AF_FORCE,		// The target takes damage
						((CMover*)pUseCtrl)->GetId(), 
						nStealHP );


					((CMover *)pUseCtrl)->SetDestParam( DST_HP, nStealHP, NULL_CHGPARAM, TRUE  );		// Absorb into the attacker's HP.
				}
			}
		}
		break;

#ifdef __WORLDSERVER
	case DST_HP:	// Healing.
		if( pAddSkillProp )
		{
			if( pSkillProp->dwReferTarget1 == RT_HEAL || pSkillProp->dwReferTarget2 == RT_HEAL )
			{
				DWORD dwHp1 = 0, dwHp2 = 0;

				if( pUseCtrl->GetType() == OT_MOVER )	// Stat influence only when the caster is a person
				{
					if( pSkillProp->dwReferTarget1 == RT_HEAL )
					{
						switch( pSkillProp->dwReferStat1 )
						{
						case DST_STA:		dwHp1 = ((CMover *)pUseCtrl)->GetSta();			break;
						case DST_DEX:		dwHp1 = ((CMover *)pUseCtrl)->GetDex();			break;
						case DST_INT:		dwHp1 = ((CMover *)pUseCtrl)->GetInt();			break;
						}
						dwHp1 = (DWORD)( ((pSkillProp->dwReferValue1 / 10.0f) * dwHp1) + (pAddSkillProp->dwSkillLvl * FLOAT(dwHp1 / 50.0f)) );
					}

					if( pSkillProp->dwReferTarget2 == RT_HEAL )
					{
						switch( pSkillProp->dwReferStat2 )
						{
						case DST_STA:		dwHp2 = ((CMover *)pUseCtrl)->GetSta();			break;
						case DST_DEX:		dwHp2 = ((CMover *)pUseCtrl)->GetDex();			break;
						case DST_INT:		dwHp2 = ((CMover *)pUseCtrl)->GetInt();			break;
						}
						dwHp2 = (DWORD)( ((pSkillProp->dwReferValue2 / 10.0f) * dwHp2) + (pAddSkillProp->dwSkillLvl * FLOAT(dwHp2 / 50.0f)) );
					}
				}

				// HP amount to be increased.
				int nIncHP = pAddSkillProp->dwAdjParamVal[0] + dwHp1 + dwHp2;
				ApplyHeal( (CMover *)pUseCtrl, pTargetMover, nIncHP, pAddSkillProp->dwChgParamVal[0], pSkillProp->dwExeTarget );
			}
		}
		break;

	case DST_FORCE_DAMAGE_MAX_HP_RATE:	// Deals damage of x% of max HP. AdjParam ratio (max 10000%)
		{
			int nNeedDamage = static_cast< int >( pTargetMover->GetMaxHitPoint() * (nAdjParam/10000.) );
			if( nNeedDamage > 0 )
			{
				pTargetMover->m_pActMover->SendDamage( AF_FORCE, pUseCtrl->GetId(), nNeedDamage );
			}
		}
		break;

	case DST_FORCE_DAMAGE_SAFE_HP_RATE:	// Deals damage so that x% of max HP remains. AdjParam ratio (max 10000%)
		{
			int nRemainHP = static_cast< int >( pTargetMover->GetMaxHitPoint() * (nAdjParam/10000.) );
			int nNeedDamage = pTargetMover->GetHitPoint() - nRemainHP;
			if( nNeedDamage > 0 )
			{
				pTargetMover->m_pActMover->SendDamage( AF_FORCE, pUseCtrl->GetId(), nNeedDamage );
			}
		}
		break;

	case DST_FORCE_DAMAGE_VALUE:	// Give absolute damage AdjParam(damage)
		{
			pTargetMover->m_pActMover->SendDamage( AF_FORCE, pUseCtrl->GetId(), nAdjParam );
		}
		break;

	case DST_HEAL_HP_RATE:	// HP ratio recovery AdjParam(max 10000%)
		{
			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxHitPoint() > pTargetMover->GetHitPoint() )
				{
					int nIncHP = static_cast< int >( pTargetMover->GetMaxHitPoint() * (nAdjParam/10000.) );
					if( nIncHP <= 0 )
					{
						nIncHP = 1;
					}

					ApplyHeal( pSrcMover, pTargetMover, nIncHP, NULL_CHGPARAM, pSkillProp->dwExeTarget );
				}
			}
		}
		break;

	case DST_HEAL_MP_RATE:	// MP ratio recovery AdjParam(max 10000%)
		{
//			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxManaPoint() > pTargetMover->GetManaPoint() )
				{
					int nIncMP = static_cast< int >( pTargetMover->GetMaxManaPoint() * (nAdjParam/10000.) );
					if( nIncMP <= 0 )
					{
						nIncMP = 1;
					}

					pTargetMover->SetDestParam( DST_MP, nIncMP, NULL_CHGPARAM, TRUE );
				}
			}
		}
		break;

	case DST_HEAL_FP_RATE:	// FP ratio recovery AdjParam(max 10000%)
		{
//			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxFatiguePoint() > pTargetMover->GetFatiguePoint() )
				{
					int nIncFP = static_cast< int >( pTargetMover->GetMaxFatiguePoint() * (nAdjParam/10000.) );
					if( nIncFP <= 0 )
					{
						nIncFP = 1;
					}

					pTargetMover->SetDestParam( DST_FP, nIncFP, NULL_CHGPARAM, TRUE );
				}
			}
		}
		break;
	case DST_HEAL_HP_VALUE:		// HP absolute recovery AdjParam
		{
			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxHitPoint() > pTargetMover->GetHitPoint() )
				{
					ApplyHeal( pSrcMover, pTargetMover, nAdjParam, NULL_CHGPARAM, pSkillProp->dwExeTarget );
				}
			}
		}
		break;
	case DST_HEAL_MP_VALUE:		// MP absolute recovery AdjParam
		{
//			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxManaPoint() > pTargetMover->GetManaPoint() )
				{
					pTargetMover->SetDestParam( DST_MP, nAdjParam, NULL_CHGPARAM, TRUE );
				}
			}
		}
		break;
	case DST_HEAL_FP_VALUE:		// FP absolute recovery AdjParam
		{
//			CMover* pSrcMover = (CMover*) pUseCtrl;
			if( pAddSkillProp )
			{
				if( pTargetMover->GetMaxFatiguePoint() > pTargetMover->GetFatiguePoint() )
				{
					pTargetMover->SetDestParam( DST_FP, nAdjParam, NULL_CHGPARAM, TRUE );
				}
			}
		}
		break;
#endif
	default:
		{
			return FALSE;
		}
		break;
	}

	return TRUE;
}

bool	FLSkillSystem::CanApplyBuff( CMover* pSrcMover, CMover* pTargetMover, SkillProp* pSkillProp )
{
	if( pSrcMover == NULL || pTargetMover == NULL || pSkillProp == NULL )
	{
		return false;
	}

	if( pSrcMover->GetType() != OT_MOVER || pTargetMover->GetType() != OT_MOVER )
	{
		return false;
	}

	MoverProp* pTargetProp	= pTargetMover->GetProp();
	if( pTargetProp == NULL )
	{
		return false;
	}

	if( pSkillProp->IsDebuff() == TRUE )
	{
		// If invincible, no debuffs are applied.
		if( pTargetMover->m_dwMode & MATCHLESS_MODE )
		{
			return false;
		}

		// When applying a debuff to a monster, check the grade.
		if( pTargetMover->IsPlayer() == FALSE && pTargetProp->dwClass > pSkillProp->dwAdjMonsterGrade )
		{
			return false;
		}
	}
	else
	{
		// Good buffs are not applied to monsters.
		if( pSrcMover->IsPlayer() == TRUE && pTargetMover->IsPlayer() == FALSE )
		{
			return false;
		}
	}

	return true;
}

#ifdef __WORLDSERVER
void	FLSkillSystem::ApplyHeal( CMover* pHealer, CMover* pTarget, int nHealValue, DWORD dwChgParamVal, DWORD dwExeTarget )
{
	if( nHealValue > 0 )
	{
		if( pHealer->GetType() == OT_MOVER )
		{
			if( pHealer->IsPlayer() )	// When the caster is a player
			{
				if( pTarget->GetMaxHitPoint() < pTarget->GetHitPoint() + nHealValue )		// Was the target overhealed?
					((FLWSUser *)pHealer)->m_nOverHeal = PROCESS_COUNT * 30;				// The caster is in the overheal state for 30 seconds.
			}
		}
	}

#ifdef __AGGRO16
	FLAggro::SumHealAggro( *static_cast< CMover * >( pHealer ), *pTarget, ( pTarget->GetHitPoint() + nHealValue ) - pTarget->GetMaxHitPoint(), dwExeTarget );
#endif //__AGGRO16

	// Heal start.
	pTarget->SetDestParam( DST_HP, nHealValue, dwChgParamVal, TRUE );
}
#endif


#ifdef __CLIENT
//
// Handling of the sfx the client must create when a skill is used
//
void	FLSkillSystem::CreateSkillSfx( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp )
{
	//sun skill here
	{
		// Not a projectile type.
		CSfx *pSfx = NULL;
		if( (int)pAddSkillProp->dwSkillTime > 0 )	// For skills with a duration
		{
			if( pSkillProp->dwSfxObj4 == NULL_ID )		// Only when it is not a skill whose effect is maintained.
			{
				if( pSkillProp->dwExeTarget == EXT_MELEEATK )
				{
					D3DXVECTOR3 vLocal;

					if( pSkillProp->dwNeedItemKind3 == IK3_YOYO )
					{
						vLocal = pTarget->GetPos();
						vLocal.y += 1.0f;
					}
					else
					{
						AngleToVectorXZ( &vLocal, pUseCtrl->GetAngle(), 1.3f );	// 1 meter in front of the hitting direction.
						vLocal += pUseCtrl->GetPos();
						vLocal.y += 1.0f;
					}

					pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj3, pUseCtrl->GetPos(), pUseCtrl->GetId(), vLocal, pTarget->GetId(), 0 );

					if( pSkillProp->dwSfxObj5 != NULL_ID )		// Generated on the caster
						pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj5, pUseCtrl->GetPos(), pUseCtrl->GetId(), pUseCtrl->GetPos(), pUseCtrl->GetId(), 0 );  // Renders effect number 5.
				} else
				{
					if( pSkillProp->dwSfxObj3 != NULL_ID )		// Generated on the target
						pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj3, pUseCtrl->GetPos(), pUseCtrl->GetId(), pTarget->GetPos(), pTarget->GetId(), 0 );  // Renders effect number 3.
					if( pSkillProp->dwSfxObj5 != NULL_ID )		// Generated on the caster
						pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj5, pUseCtrl->GetPos(), pUseCtrl->GetId(), pUseCtrl->GetPos(), pUseCtrl->GetId(), 0 );  // Renders effect number 5.
				}

				if( pSkillProp->dwNeedItemKind3 == IK3_YOYO )  //Yo-yo creates the effect by referencing the item property (exception handling)
					CreateYoyoSkill( pUseCtrl, pSfx, pTarget, pSkillProp, pAddSkillProp );

			} else
			{
				if( pUseCtrl->GetType() == OT_MOVER )
				{
					//gmpbigsun( 20100824 ) : Receives the Return value of CreateSfx so that sound output is possible.
					if( pSkillProp->dwSkillType == NULL_ID )	// If NULL_ID, items
					{
						if( ((CMover *)this)->HasBuff( BUFF_ITEM, (WORD)( pSkillProp->dwID ) ) == FALSE )	// Output the effect only when it is not already running
							pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj4, pUseCtrl->GetPos(), pUseCtrl->GetId(), pTarget->GetPos(), pTarget->GetId(), (int)(pAddSkillProp->dwSkillTime / 1000.0f) );
					} else
					{
						// Output the effect only when it is not already running
						//						BOOL bRst = ((CMover *)this)->HasBuff( BUFF_SKILL, (WORD)( pSkillProp->dwID ) );

						//gmpbigsun(20100826) : Buff types create their sfx separately in IBuff::Process, so there is no need to create the sfx here.
						//if( ((CMover *)this)->HasBuff( BUFF_SKILL, (WORD)( pSkillProp->dwID ) ) == FALSE
						//\t&& pSkillProp->dwID != SI_MER_SHIELD_PROTECTION && pSkillProp->dwID != SI_MER_SHIELD_PANBARRIER )\t// 091022 mirchang - A problem occurred where it is created first here and then the sfx is created again in IBuff.Process. Quick hack.
						//	pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj4, this->GetPos(), this->GetId(), pTarget->GetPos(), pTarget->GetId(), (int)(pAddSkillProp->dwSkillTime / 1000.0f) );

						//gmpbigsun(20100920, #0010102) : Issue where the sustain effect of some skills does not appear
						//Is there no way to tell whether this is a buff or just sustain??
						//For now, hardly
						if( pSkillProp->dwID == 170 || pSkillProp->dwID == 151 || pSkillProp->dwID == 225 )
							pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj4, pUseCtrl->GetPos(), pUseCtrl->GetId(), pTarget->GetPos(), pTarget->GetId(), (int)(pAddSkillProp->dwSkillTime / 1000.0f) );

						D3DXVECTOR3 vPos = pUseCtrl->GetPos();
						PLAYSND( pSkillProp->dwSndAttack1, &vPos );		// Firing sound effect.
					}
				}
			}
		} else
		{	// Skill without duration
			if( pSkillProp->dwExeTarget == EXT_MELEEATK )	// Hit effect of a melee attack skill.
			{
				if( pSkillProp->dwSfxObj3 != NULL_ID )	
				{
					D3DXVECTOR3 vLocal;

					if( pSkillProp->dwNeedItemKind3 == IK3_YOYO )
					{
						vLocal = pTarget->GetPos();
						vLocal.y += 1.0f;
					}
					else
					{
						AngleToVectorXZ( &vLocal, pUseCtrl->GetAngle(), 1.3f );	// 1 meter in front of the hitting direction.
						vLocal += pUseCtrl->GetPos();		// Changed GetPos() from this to pTarget. 2006/6/20 xuzhu.
						vLocal.y += 1.0f;
					}

					pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj3, vLocal, pUseCtrl->GetId(), vLocal, pTarget->GetId(), 0 );	// Changed by 2006/6/20 xuzhu.
				}
			} else
			{
				if( pSkillProp->dwSfxObj3 != NULL_ID )
				{
					D3DXVECTOR3 vPos = pTarget->GetPos();
					vPos.y += 1.0f;
					pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj3, pUseCtrl->GetPos(), pUseCtrl->GetId(), vPos, pTarget->GetId(), 0 );
				}
			}

			if( pSkillProp->dwNeedItemKind3 == IK3_YOYO )  //Yo-yo creates the effect by referencing the item property (exception handling)
			{
				CreateYoyoSkill( pUseCtrl, pSfx, pTarget, pSkillProp, pAddSkillProp );
			}
			else
				if( pSkillProp->dwSfxObj5 != NULL_ID )		// Generated on the caster
					pSfx = CreateSfx( D3DDEVICE, pSkillProp->dwSfxObj5, pUseCtrl->GetPos(), pUseCtrl->GetId(), pUseCtrl->GetPos(), pUseCtrl->GetId(), 0 );  // Effect number 5 is rendered on the caster himself
		}
		if( pSfx )
		{
			D3DXVECTOR3 vPos = pUseCtrl->GetPos();
			PLAYSND( pSkillProp->dwSndAttack1, &vPos );		// Firing sound effect.
		}

		//dwSkillRange
		if( pSkillProp->dwID == SKILL_INDEX( 187, SI_GEN_FLASH ) && pSfx )
		{
			FLOAT fRange = 1.5f;
			pSfx->SetScale(  D3DXVECTOR3(fRange, fRange, fRange) );
		}
	}
} // CreateSkillSfx


void	FLSkillSystem::CreateYoyoSkill( CCtrl* pUseCtrl, CSfx* pSfx, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp )
{
	PT_ITEM_SPEC pItemProp = ((CMover *)pUseCtrl)->GetActiveHandItemProp();

	if(pItemProp)
	{
		D3DXVECTOR3 vPos;
		D3DXVECTOR3 vLocal;
		D3DXVECTOR3 vPosSrc   = pUseCtrl->GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // The firing point is raised arbitrarily. Quick hack
		D3DXVECTOR3 vPosDest  = pTarget->GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // The target point is raised arbitrarily. Quick hack

		CModelObject *pModel = (CModelObject *)pUseCtrl->GetModel();

		int nSkill = pSkillProp->dwID;

		switch( nSkill )
		{
		case SKILL_INDEX( 197, SI_ACR_SUP_SLOWSTEP ):
		case SKILL_INDEX( 212, SI_JST_YOYO_HITOFPENYA ):
		case SKILL_INDEX( 214, SI_JST_YOYO_VATALSTAB ):
			{
				pModel->GetHandPos( &vPos, PARTS_RWEAPON, pUseCtrl->GetMatrixWorld() );
				pSfx = CreateSfxYoYo( D3DDEVICE, pItemProp->dwSfxObj2, vPos, pUseCtrl->GetId(), vPosDest );	
				((CSfxItemYoyoAtk*)pSfx)->MakePath(PARTS_RWEAPON);
			}
			break;
		case SKILL_INDEX( 205, SI_ACR_YOYO_DEADLYSWING ):
		case SKILL_INDEX( 201, SI_ACR_YOYO_CROSSLINE ):
			{
				pModel->GetHandPos( &vPos, PARTS_RWEAPON, pUseCtrl->GetMatrixWorld() );
				pSfx = CreateSfxYoYo( D3DDEVICE, pItemProp->dwSfxObj2, vPos, pUseCtrl->GetId(), vPosDest );	
				((CSfxItemYoyoAtk*)pSfx)->MakePath(PARTS_RWEAPON);

				pModel->GetHandPos( &vPos, PARTS_LWEAPON, pUseCtrl->GetMatrixWorld() );
				pSfx = CreateSfxYoYo( D3DDEVICE, pItemProp->dwSfxObj2, vPos, pUseCtrl->GetId(), vPosDest );	
				((CSfxItemYoyoAtk*)pSfx)->MakePath(PARTS_LWEAPON);
			}
			break;							
		}
	}

}

#endif // Client