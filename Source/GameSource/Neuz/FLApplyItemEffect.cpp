#include "StdAfx.h"



FLApplyItemEffect::FLApplyItemEffect()
{

}

FLApplyItemEffect::~FLApplyItemEffect()
{

}

FLApplyItemEffect*	FLApplyItemEffect::GetInstance()
{
	static FLApplyItemEffect xApplyItemEffect;
	
	return & xApplyItemEffect;
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

BOOL	FLApplyItemEffect::ApplyParameter( CMover* pSrc, CMover* pDest, PT_ITEM_SPEC pItemProp, BOOL bSend, int nDamage )
{
	if( pSrc == NULL )		return FALSE;

	int		i;

	DWORD	dwDestParam, dwSkillTime, dwPainTime;
	int		nAdjParam, nChgParam;
	int		nDestData[3];	// TODO : ????????????

	//sun: 9, Add and apply AddSkillProp column for PvP
	BOOL bPVP	= pSrc->GetType() == OT_MOVER && pSrc->IsPlayer() && pDest->IsPlayer();

	for( i = 0; i < MAX_ITEM_PARAM; i ++ )
	{
		dwDestParam = pItemProp->dwDestParam[i];
		dwSkillTime = pItemProp->dwSkillTime;
		dwPainTime  = pItemProp->tmContinuousPain;
		nAdjParam	= pItemProp->nAdjParamVal[i];
		nChgParam	= (int)pItemProp->dwChgParamVal[i];
		nDestData[0] = pItemProp->nDestData1[0];
		nDestData[1] = pItemProp->nDestData1[1];
		nDestData[2] = pItemProp->nDestData1[2];

		// destParam 1
		switch( dwDestParam )
		{
		case NULL_ID:
			break;

		case DST_CHRSTATE:		// State change
			if( nAdjParam & CHS_INVISIBILITY )	// To Dark Illusion state...
			{
				if( pDest->SetDarkCover( TRUE, dwSkillTime ) == FALSE )
				{
					return FALSE;
				}
				pDest->m_wDarkCover = 0;		
			}
			else if( nAdjParam & CHS_STUN )	// To stun state...
			{
				if( pDest->SetStun( TRUE, dwSkillTime ) == FALSE )
				{
					return FALSE;
				}
				pDest->m_wStunCnt = 0;		
			}
			else if( nAdjParam & CHS_POISON )	// To poison state..
			{
				if( pDest->SetPoison( TRUE, pSrc->GetId(), dwSkillTime, dwPainTime, nDestData[0] ) == FALSE )	// nDestData[0] damage per tick
				{
					return FALSE;
				}
				pDest->m_wPoisonCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_DARK )	// Darkness state
			{
				if( pDest->SetDark( TRUE, dwSkillTime, nDestData[1] ) == FALSE )		// nDestData1[1] : accuracy modifier.
				{
					return FALSE;
				}
				pDest->m_wDarkCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_BLEEDING )	// To bleeding state..
			{
				if( nDestData[0] < 0 )
				{
					nDestData[0]	= nDamage / 10;
				}
				if( pDest->SetBleeding( TRUE, pSrc->GetId(), dwSkillTime, dwPainTime, nDestData[0] ) == FALSE )
				{
					return FALSE;
				}
				pDest->m_wBleedingCnt = 0;		// Same reason as stun
			}
			else if( nAdjParam & CHS_SLEEPING )	// To sleeping state...
			{
				if( pDest->SetSleeping( true, dwSkillTime ) == false )
				{
					return FALSE;
				}
				pDest->SetSleepingDuration( 0 );
			}
			else
			{
				pDest->SetDestParam( dwDestParam, nAdjParam, NULL_CHGPARAM, TRUE );
			}
			break;

		case DST_CHR_STEALHP: 			// HP absorption.  Vampiric drain is not a good fit for DST_.
			{
				int nStealHP = (int)( nDamage * (nAdjParam / 100.0f) );	// Determine the amount to absorb from the actual damage dealt.
				if( pSrc->GetType() == OT_MOVER )
				{
					pSrc->SetDestParam( DST_HP, nStealHP, NULL_CHGPARAM );		// Absorb into the caster's HP.
				}
			}
			break;

		case DST_CHR_STEALHP_IMM: 			// Absorb a specified amount of HP.  
			{
				if( pDest->GetType() == OT_MOVER )
				{
					int nHP = pDest->GetHitPoint();		// Defender's hp
					int nStealHP = nAdjParam;	// HP to absorb
					if( nHP < nStealHP )	// If the blood to be drawn is more than what remains.
					{
						nStealHP = nHP;		// Draw only as much as remains
					}

					if( pSrc->GetType() == OT_MOVER )
					{
						pDest->m_pActMover->SendDamage( AF_FORCE,	((CMover*)pSrc)->GetId(), nStealHP );
						pSrc->SetDestParam( DST_HP, nStealHP, NULL_CHGPARAM, TRUE  );		// Absorb into the attacker's HP.
					}
				}
			}
			break;

		case DST_CURECHR:		// Status removal
			pDest->RemoveDebuff( nAdjParam );
			break;

		case DST_CLEARBUFF:		// Destroy the target's buffs.
			if( nAdjParam == NULL_ID )
			{
				pDest->RemoveBuffAll();
			}
			else
			{
				for( int i = 0; i < nAdjParam; i ++ )
					pDest->RemoveBuffOne();
			}
			break;

		case DST_CHR_CHANCESTUN:	// adj:probability		data1:skill
		case DST_CHR_CHANCEPOISON:	// adj:probability		data1:skill
		case DST_CHR_CHANCEDARK:	// adj:probability		data1:skill
		case DST_CHR_CHANCEBLEEDING:// adj:probability		data1:skill
		case DST_CHR_CHANCESTEALHP:	// adj:probability		data1:skill
			pDest->SetDestParam( dwDestParam, nAdjParam, nChgParam, TRUE );
			break;

		default: // Other DST_ go through the normal routine.
			// Normal DST_ handling
			pDest->SetDestParam( dwDestParam, nAdjParam, nChgParam, bSend );
			break;
		}
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

