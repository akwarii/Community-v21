#include "stdafx.h"
#include "resdata.h"
#include "Party.h"

#ifdef __CLIENT			
#include "defineSound.h"
#include "Dialogmsg.h"
#endif

#include "eveschool.h"
#include "Mover.h"
#include "FLSkillSystem.h"

#ifdef __WORLDSERVER
#include "../WorldServer/user.h"
#include "../WorldServer/AttackArbiter.h"
#include "eveschool.h"
extern	CGuildCombat	g_GuildCombatMng;
#include "../WorldServer/FLCC_Reward.h"		//Cooperative donation
#include "../WorldServer/FLEventArenaGlobal.h"
#include "../AIInterface/FLFSM.h"
#include "../WorldServer/ItemUpgrade.h"
#include "../WorldServer/FLItemUpgradeManager.h"
#endif	// __WORLDSERVER

extern	CPartyMng				g_PartyMng;


static const int MIN_HIT_RATE	= 20;
static const int MAX_HIT_RATE	= 96;


//////////////////////////////////////////////////////////////////////////
// ENUM
//////////////////////////////////////////////////////////////////////////

/*
		cell input[2];
		cell result;

		amx_ctof( input[0] ) = (float)GetStr();
		amx_ctof( input[1] ) = (float)GetLevel();

		Call_AMX( SCRIPT_GETDAMAGEBASE, &result, 2, input );		
		nDamage = (int)amx_ctof( result );
*/
enum 
{
	SCRIPT_GETATTACKRESULT,
	SCRIPT_GETCRITICALPROBABILITY,
	SCRIPT_GETDAMAGEBASE,
	SCRIPT_ISBLOCKING,
	SCRIPT_CALCDEFENSE,
};

//////////////////////////////////////////////////////////////////////////
// GLOBAL FUNCTION
//////////////////////////////////////////////////////////////////////////

// Get the attack speed weight. n - intermediate calculation value for getting the weight
float GetAttackSpeedPlusValue( int n )
{
	const int MAX_ATTACK_SPEED_PLUSVALUE = 18;

	int nIndex = n / 10;
	nIndex = max( nIndex, 0 );
	nIndex = min( nIndex, (MAX_ATTACK_SPEED_PLUSVALUE-1) );

	float fPlusValue[MAX_ATTACK_SPEED_PLUSVALUE] = {
		0.08f, 0.16f, 0.24f, 0.32f,	0.40f,
		0.48f, 0.56f, 0.64f, 0.72f,	0.80f,
		0.88f, 0.96f, 1.04f, 1.12f,	1.20f,
		1.30f, 1.38f, 1.50f
	};

	return fPlusValue[nIndex];
}

// Get the attack power amplification value from the charge level.
float GetChargeMultiplier( int nLevel )
{
	//FLTRACE_LOG( PROGRAM_NAME, _T( "GetChargeMultiplier(%d)" ), nLevel );
	FLASSERT( nLevel <= 4 );

	static float factors[5] = { 1.0f, 1.2f, 1.5f, 1.8f, 2.2f };
	if( 0 <= nLevel && nLevel <= 4 )
		return factors[ nLevel ];

	return 1.0f;
}

// Get the wand attack power amplification value from the charge level ( nLevel ).
float GetWandATKMultiplier( int nLevel )
{
	switch( nLevel )  
	{
	case 0:	return 0.6f;	
	case 1:	return 0.8f;
	case 2: return 1.05f;
	case 3: return 1.1f;
	case 4: return 1.3f;
	}
	return 1.0f;
}

//////////////////////////////////////////////////////////////////////////
// CMover ATTACK RELATED MEMBER FUNCTIONS
//////////////////////////////////////////////////////////////////////////
int GetWeaponPlusDamage( int /*nDamage*/, BOOL /*bRandom*/, PT_ITEM_SPEC /*pItemProp*/ , int /*nOption*/ )
{
	return 0; // Changed to raise attack power rather than ignoring defense
}


// Get the additional damage from the options of the held weapon. ( bRandom = TRUE )
int CMover::GetWeaponPlusDamage( int nDamage, BOOL bRandom )
{
	int nPlus = 0;
	FLItemElem* pWeapon = GetWeaponItem();
	if( pWeapon )
	{
		int nOption = pWeapon->GetAbilityOption();	
		if( nOption > 10 )
			return nPlus;
		
		PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();
		return ::GetWeaponPlusDamage( nDamage, bRandom, pItemProp, nOption ); 
	}
	return nPlus;
}

// Can it be sent flying by the attack?
BOOL CMover::CanFlyByAttack()
{
	if( IsFlyingNPC() || m_pActMover->IsFly() )
		return FALSE;

	BOOL bFly = FALSE;
	if( (m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) == 0 )	// No additional knockback during damage flying.
	{
		MoverProp* pProp = GetProp();
		if( pProp->dwClass != RANK_SUPER && pProp->dwClass != RANK_MATERIAL && pProp->dwClass != RANK_MIDBOSS )	// Super/resource monsters are not knocked back.
			bFly = TRUE;
	}
	return bFly;
}
// Get the attack speed.
float CMover::GetAttackSpeed()
{
	float fSpeed = 1.0f;

	if( IsPlayer() == TRUE )
	{
		JobProp* pProperty = prj.GetJobProp( GetJob() ); 
		if( pProperty == NULL )
		{
			return fSpeed;
		}

		float fItem = 1.0f;

		PT_ITEM_SPEC pWeaponProp = GetActiveHandItemProp();
		if( pWeaponProp != NULL )
		{
			fItem = pWeaponProp->fAttackSpeed;
		}

		// A = int( character attack speed + ( weapon attack speed * ( 4 * dex + ( level / 8 ) ) ) - 3 )
		// Attack speed = ( ( 50 / 200 - A ) / 2 ) + weight
		int A = int( pProperty->fAttackSpeed + ( fItem * ( 4.0f * GetDex() + GetLevel() / 8.0f ) ) - 3.0f );
		//	FLTRACE_LOG( PROGRAM_NAME, _T( "A =%d" ), A );
		if( 187.5f <= A )
			A	= (int)( 187.5f );
		fSpeed = ( ( 50.0f / (200.f - A) ) / 2.0f ) + GetAttackSpeedPlusValue( A );
	}

	float fDstParam = GetParam( DST_ATTACKSPEED, 0 ) / 1000.0f;
	fSpeed += fDstParam;
	
	if( 0 < GetParam( DST_ATTACKSPEED_RATE, 0 ) )
	{
		fSpeed = fSpeed + ( fSpeed * GetParam( DST_ATTACKSPEED_RATE, 0 ) / 100 );
	}

	if( IsAbnormalState( CHS_ATTACKSPEED_DOWN ) == true )
	{
		const int nParam = GetParam( CHS_ATTACKSPEED_DOWN );
		fSpeed	-= static_cast<float>( nParam ) / 1000.0f;
	}

	if( fSpeed < 0.1f )
	{
		fSpeed = 0.1f;
	}
	else if( fSpeed > 2.0f )
	{
		fSpeed = 2.0f;
	}

	return fSpeed;
}

float CMover::GetCastingAniSpeed( void )
{
	float fSpeed	= 1.0F + GetParam( DST_SPELL_RATE, 0 ) / 100.0F;
	if( fSpeed < 0.1f )
	{
		fSpeed = 0.1f;
	}
	else if( fSpeed > 2.0f )
	{
		fSpeed = 2.0f;
	}

	return fSpeed;
}

int CMover::GetCastingTime( int nCastingTime )
{
	int nTime	= nCastingTime - nCastingTime * GetParam( DST_SPELL_RATE, 0 ) / 100;
	if( nTime < 0 )
		nTime	= 0;

	return nTime;
}

// Get defense from items
// bRandom: TRUE  - get as a random value
//                   FALSE - get the defense value as the average
int CMover::GetDefenseByItem( BOOL bRandom )
{
	int nValue = m_nDefenseMax - m_nDefenseMin;
	if( bRandom )
		return m_nDefenseMin + ( nValue > 0 ? xRandom( nValue ) : 0 );
	else
		return m_nDefenseMin + ( nValue / 2 );
}

int	CMover::GetShowDefense( BOOL /*bRandom*/ )
{
	ATTACK_INFO info = { 0 };
	//mem_set( &info, 0x00, sizeof(info) );
	info.dwAtkFlags = AF_GENERIC;
#ifdef ADD_CHARACTER_INFO_DISPLAY
	return CalcDefense( &info, FALSE, FALSE );   // FALSE - get the average of max/min defense.
#else
	return CalcDefense( &info, FALSE );   // FALSE - get the average of max/min defense.
#endif
}

// Hit rating
int CMover::GetHR()
{
	if( IsPlayer() )
		return GetDex();
	else
		return GetProp()->dwHR;
}

/************************************************************************/
/*
CMover::isUnconditionedHit()
this - attacker
Is this a situation where the attacker's attack must unconditionally hit..
*/
/************************************************************************/
bool CMover::isUnconditionedHit( CMover* pDefender ) const
{
	if( ::IsInvalidObj( pDefender ) ) {
		return false;
	}

	if( m_dwMode & ONEKILL_MODE ) {
		return true;
	}

#ifdef __WORLDSERVER
	if( pDefender->m_pFSM != NULL && pDefender->m_pFSM->GetOptionalFlags().bUnconditionalHit == TRUE ) {
		return true;
	}
#endif //__WORLDSERVER


#ifdef __EVENTLUA_SPAWN
	if( IsPlayer() && pDefender->IsNPC() && prj.m_EventLua.IsEventSpawnMonster( pDefender->GetIndex() ) ) {
		return true;
	}
#endif // __EVENTLUA_SPAWN

	return false;
}

int		CMover::calculateHitRate( CMover* pDefender )
{
	if( ::IsInvalidObj( pDefender ) ) {
		return MAX_HIT_RATE;
	}

	int nHitRate = 0;
	int nHR = GetHR();

	if( IsNPC() && pDefender->IsPlayer() )
	{
		nHitRate = (int)( ((nHR*1.5f) / (float)(nHR + pDefender->GetParrying())) * 2.0f *
			(GetLevel()*0.5f / (float)(GetLevel() + pDefender->GetLevel() * 0.3f )) * 100.0f );
	}
	else if( IsPlayer() && pDefender->IsNPC() )	// Player VS Monster
	{
		nHitRate = (int)(  ((nHR*1.6f) / (float)(nHR + pDefender->GetParrying())) * 1.5f * 
			(GetLevel()*1.2f / (float)(GetLevel() + pDefender->GetLevel())) * 100.0f );

	}
	else
	{
		nHitRate = (int)( ((nHR*1.6f) / (float)(nHR + pDefender->GetParrying())) * 1.2f * 0.6f * 100.0f );
	}
	nHitRate += GetAdjHitRate();

	return nHitRate;
}

BOOL CMover::GetAttackResult( CMover* pDefender )
{
	if( isUnconditionedHit( pDefender ) ) {
		return TRUE;
	}

	const int calculatedHitRate	= calculateHitRate( pDefender );

	const int correctedHitRate	= calculatedHitRate < MAX_HIT_RATE ? max( calculatedHitRate, MIN_HIT_RATE ) : MAX_HIT_RATE;

	return correctedHitRate > static_cast<int>( ::xRandom( 100 ) );

// 	if( nHitRate > MAX_HIT_RATE )
// 		nHitRate = MAX_HIT_RATE;
// 	else if( nHitRate < MIN_HIT_RATE )
// 		nHitRate = MIN_HIT_RATE;
// 
// 	return ( (int)( xRandom( 100 ) ) < nHitRate );
}

// Get the weapon's additional attack power.
int CMover::GetPlusWeaponATK( DWORD dwWeaponType )
{
	int nATK = 0;
	switch( dwWeaponType )
	{
	case WT_MELEE_SWD:	
		nATK = GetParam( DST_SWD_DMG, 0 );		
		break;
	case WT_MELEE_AXE:	
		nATK = GetParam( DST_AXE_DMG, 0 );		
		break;
	case WT_MELEE_KNUCKLE:
		nATK = GetParam( DST_KNUCKLE_DMG, 0 );		
		break;
	case WT_MELEE_YOYO:				// Yo-yo
		nATK = GetParam( DST_YOY_DMG, 0 );		
		break;
	case WT_RANGE_BOW:				// Bow
		nATK = GetParam( DST_BOW_DMG, 0 );		
		break;
	}
//sun: 10th succession system  Neuz, World, Trans
	if(IsDualWeapon() == TRUE )
		nATK += GetParam( DST_ONEHANDMASTER_DMG, 0 );
	else
	{
		switch( dwWeaponType )
		{
		case WT_MELEE_KNUCKLE:
			nATK += GetParam( DST_KNUCKLEMASTER_DMG, 0 );
			break;
		case WT_MELEE_YOYO:				// Yo-yo
			nATK += GetParam( DST_YOYOMASTER_DMG, 0 );
			break;
		case WT_RANGE_BOW:				// Bow
			nATK += GetParam( DST_BOWMASTER_DMG, 0 );
			break;
		case WT_MELEE_SWD:	
		case WT_MELEE_AXE:	
			nATK += GetParam( DST_TWOHANDMASTER_DMG, 0 );
			break;
		}
	}

	return nATK;
}



// Get the factor according to job.
float CMover::GetJobPropFactor( JOB_PROP_TYPE type )
{
	if( IsPlayer() == FALSE )
		return 1.0f;

	JobProp* pProperty = prj.GetJobProp( GetJob() ); 
	FLASSERT( pProperty );

	switch( type )
	{
	case JOB_PROP_SWD:
		return pProperty->fMeleeSWD;
	case JOB_PROP_AXE:	
		return pProperty->fMeleeAXE;
	case JOB_PROP_STAFF:
		return pProperty->fMeleeSTAFF;
	case JOB_PROP_STICK:
		return pProperty->fMeleeSTICK;
	case JOB_PROP_KNUCKLE:
		return pProperty->fMeleeKNUCKLE;
	case JOB_PROP_WAND:
		return pProperty->fMagicWAND;
	case JOB_PROP_YOYO:
		return pProperty->fMeleeYOYO;
	case JOB_PROP_BLOCKING:
		return pProperty->fBlocking;
	case JOB_PROP_CRITICAL:
		return pProperty->fCritical;	
	// TODO the rest
	default:
		FLASSERT( 0 );
		return 1.0f;
	}
}

// Get the weapon's attack power.
int CMover::GetWeaponATK( DWORD dwWeaponType )
{
	int nATK = 0;
	switch( dwWeaponType )
	{
	case WT_MELEE_SWD:
		nATK = (int)( float(( GetStr() - 12 ) * GetJobPropFactor(JOB_PROP_SWD)) + (float(GetLevel() * 1.1f)) );
		break;
	case WT_MELEE_AXE:
		nATK = (int)( float(( GetStr() - 12 ) * GetJobPropFactor(JOB_PROP_AXE)) + (float(GetLevel() * 1.2f)) );
		break;
	case WT_MELEE_STAFF:
		nATK = (int)( float(( GetStr() - 10 ) * GetJobPropFactor(JOB_PROP_STAFF)) + (float(GetLevel() * 1.1f)) );
		break;
	case WT_MELEE_STICK:
		nATK = (int)( float(( GetStr() - 10 ) * GetJobPropFactor(JOB_PROP_STICK)) + (float(GetLevel() * 1.3f)) );
		break;
	case WT_MELEE_KNUCKLE:
		nATK = (int)( float( (GetStr() - 10 ) * GetJobPropFactor(JOB_PROP_KNUCKLE)) + (float(GetLevel() * 1.2f)) );
		break;
	case WT_MAGIC_WAND:
		nATK = (int)( ( GetInt() - 10 ) * GetJobPropFactor(JOB_PROP_WAND) + GetLevel() * 1.2f );
		break;
	case WT_MELEE_YOYO:
		nATK = (int)( float(( GetStr() - 12 ) * GetJobPropFactor(JOB_PROP_YOYO)) + (float(GetLevel() * 1.1f)) );
		break;
	case WT_RANGE_BOW:
		nATK = (int)( (((GetDex()-14)*4.0f + (GetLevel()*1.3f) + (GetStr()*0.2f)) * 0.7f) );
		break;
	}

	nATK += GetPlusWeaponATK( dwWeaponType );	// Get the weapon's additional attack power.
	return nATK;
}


// Get the attack power Min, Max.
void CMover::GetHitMinMax( int* pnMin, int* pnMax, ATTACK_INFO *pInfo )
{
	int nParts = PARTS_RWEAPON;
	if( pInfo )
		nParts  = pInfo->nParts;

	*pnMin = 0;
	*pnMax = 0;

	if( IsInvalidObj(this) )	
		return;

	if( IsPlayer() )
	{
		PT_ITEM_SPEC pItemProp = GetActiveHandItemProp( nParts );
		if( pItemProp == NULL )
			return;

		*pnMin = pItemProp->dwAbilityMin * 2;
		*pnMax = pItemProp->dwAbilityMax * 2;

		*pnMin = GetParam( DST_ABILITY_MIN, *pnMin );
		*pnMax = GetParam( DST_ABILITY_MAX, *pnMax );

		int nPlus = GetWeaponATK( pItemProp->dwWeaponType ) + GetParam( DST_CHR_DMG, 0 );
		*pnMin += nPlus;
		*pnMax += nPlus;

		FLItemElem *pWeapon = GetWeaponItem( nParts );
		if( pWeapon && pWeapon->GetProp() )
		{
			float f = GetItemMultiplier( pWeapon );
			*pnMin = (int)( *pnMin * f );
			*pnMax = (int)( *pnMax * f );
		}

		if( pWeapon )
		{
			int nOption = pWeapon->GetAbilityOption();
			if( nOption > 0 )
			{
				int nValue = (int)( pow( (float)( nOption ), 1.5f ) );

				*pnMin += nValue;
				*pnMax += nValue;
			}
		}
	} 
	else
	{
		MoverProp* pMoverProp = GetProp();
		*pnMin = pMoverProp->dwAtkMin;
		*pnMax = pMoverProp->dwAtkMax;

		*pnMin = GetParam( DST_ABILITY_MIN, *pnMin );
		*pnMax = GetParam( DST_ABILITY_MAX, *pnMax );
		
		*pnMin = GetParam( DST_CHR_DMG, *pnMin );
		*pnMax = GetParam( DST_CHR_DMG, *pnMax );		
		
		DWORD dwAtk = pMoverProp->dwAtk1;
		if( pInfo )
		{
			DWORD dwValue = pInfo->nParam >> 16;
			if( dwValue != 0 && dwValue != NULL_ID )
				dwAtk = dwValue;
		}
	
		if( dwAtk != NULL_ID )		// When there is a weapon held, add that weapon's min, max values as well.
		{
			PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( dwAtk );
			if( pItemProp )
			{
				*pnMin += pItemProp->dwAbilityMin;
				*pnMax += pItemProp->dwAbilityMax;
			}
		}
	}
}

// Get the defense amplification value.    this is the defender
float CMover::GetDEFMultiplier( ATTACK_INFO* pInfo )
{
	float fFactor = 1.0f;
	if( IsNPC() )
	{
	#ifdef __S1108_BACK_END_SYSTEM
		 fFactor *= GetProp()->m_fDefence_Rate;
	#endif //	__S1108_BACK_END_SYSTEM
	}

	// Armor Penetrate calculates defense as 50% at the moment of the hit.
	if( pInfo->GetSkill() == SKILL_INDEX( 137, SI_BLD_DOUBLE_ARMORPENETRATE ) )
		fFactor *= 0.5f;

//	fFactor		*= (  ( 100.0f + (float)GetParam( DST_ADJDEF_RATE, 0 ) ) / 100.0f ) ;		// Multiply the final returned defense value by the defense increase rate..
	fFactor		*= (  1.0f + (float)GetParam( DST_ADJDEF_RATE, 0 ) / 100.0f ) ;		// Multiply the final returned defense value by the defense increase rate.

	return fFactor;
}

// Calculate defense.
#ifdef ADD_CHARACTER_INFO_DISPLAY
int CMover::CalcDefense( ATTACK_INFO* pInfo, BOOL bRandom, BOOL bItemDivision )
#else
int CMover::CalcDefense( ATTACK_INFO* pInfo, BOOL bRandom )
#endif
{
#ifdef ADD_CHARACTER_INFO_DISPLAY
	int nDefense = CalcDefenseCore( pInfo->pAttacker, pInfo->dwAtkFlags, bRandom, bItemDivision );
#else
	int nDefense = CalcDefenseCore( pInfo->pAttacker, pInfo->dwAtkFlags, bRandom );
#endif
	nDefense	= (int)( nDefense * GetDEFMultiplier( pInfo ) );
#if defined(__WORLDSERVER)
	if( IsPlayer() )
	{
		nDefense += prj.m_EventLua.GetDefensePower() + nsCooperativeContributions::GLOBAL_REWARD_ALARM_DEFENCE_POWER().GetRewardValue();
	}
#endif

	return nDefense;
}

// Calculate monster defense. ( generic and magicskill are calculated )
int CMover::CalcDefenseNPC( CMover* /*pAttacker*/, DWORD dwAtkFlags )
{
	float	fDefense = 0.0f;
	
	MoverProp* pProp = GetProp();
	if( dwAtkFlags & AF_MAGIC ) 
	{
		fDefense = pProp->dwResisMgic / 7.0f + 1;
	}
	else
	{
		FLASSERT( (dwAtkFlags & AF_MELEESKILL) == AF_MELEESKILL );
		fDefense = pProp->dwNaturalArmor / 7.0f + 1;
	}

	return (int)fDefense;
}

// Calculate player defense. ( generic and magicskill are calculated above )
int CMover::CalcDefensePlayer( CMover* pAttacker, DWORD dwAtkFlags )
{	
	int nDefense = 0;
	if( pAttacker->IsPlayer() )		// Player attack
	{			
		if( dwAtkFlags & AF_MAGIC )  
		{
			nDefense = (int)( float((GetInt() * 9.04f) + (GetLevel() * 35.98f) ) );
		}
		else
		{
			int nDEF = GetDefenseByItem() + GetParam( DST_ADJDEF, 0 );
			nDefense = (int)( (float(nDEF * 2.3f ) + (float(GetLevel()+(GetSta()/2)+GetDex()) / 2.8f ) - 4 + GetLevel() * 2 ) );
		}
	}
	else							// Mob attack
	{		
		nDefense =(int)(  ((GetDefenseByItem() / 4 + GetParam( DST_ADJDEF, 0 )) + 
			(float(GetLevel()+(GetSta()/2)+GetDex()) / 2.8f ) - 4 + GetLevel() * 2 ) );
	}
	if( nDefense < 0 )
		nDefense	= 0;

	return nDefense;
}

// Sub function called from CalcDefense
#ifdef ADD_CHARACTER_INFO_DISPLAY
int CMover::CalcDefenseCore( CMover* pAttacker, DWORD dwAtkFlags, BOOL bRandom, BOOL bItemDivision )
#else
int CMover::CalcDefenseCore( CMover* pAttacker, DWORD dwAtkFlags, BOOL bRandom )
#endif
{
	if( dwAtkFlags & AF_MAGICSKILL )		// Exception handling: get the defense of element magic skills.
		return GetResistMagic();

	BOOL bGeneric = (dwAtkFlags & AF_GENERIC);
	if( IsPlayer() && pAttacker && pAttacker->IsPlayer() )
		bGeneric = TRUE;

	if( bGeneric )		
	{
		float fFactor = 1.0f;
		if( IsPlayer() )
		{
			JobProp* pProperty = prj.GetJobProp( GetJob() ); 
			FLASSERT( pProperty );
			fFactor = pProperty->fFactorDef;
		}
		int nDefense = (int)( ((((GetLevel()*2) + (GetSta()/2)) / 2.8f ) - 4) + ((GetSta()-14) * fFactor) );
#ifdef ADD_CHARACTER_INFO_DISPLAY
		float fDivision = 0.25f;
		if ( !bItemDivision )
			fDivision = 1.0f;
		nDefense += (GetDefenseByItem( bRandom ) * fDivision);	// Defense from items
#else
	nDefense += (GetDefenseByItem( bRandom ) / 4);	// Defense from items
#endif
		nDefense += GetParam( DST_ADJDEF, 0 );	// If there is a defense adjustment value, add it.
		if( nDefense < 0 )
			nDefense	= 0;

		return nDefense;
	}

	if( IsNPC() )
		return CalcDefenseNPC( pAttacker, dwAtkFlags );
	else
		return CalcDefensePlayer( pAttacker, dwAtkFlags );
}

/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
int CMover::GetCriticalProb( void )
{
	int nBaseProb	= static_cast<int>( static_cast<float>( GetDex() ) / 10.0f * GetJobPropFactor( JOB_PROP_CRITICAL ) );

	int nAddProb	= GetParam( DST_CHR_CHANCECRITICAL );

	if( IsPlayer() == TRUE && m_idparty > 0 && (m_dwFlag & MVRF_CRITICAL) )
	{
#ifdef __WORLDSERVER
		CParty* pParty = g_PartyMng.GetParty( m_idparty );
		if( pParty && pParty->IsMember( m_idPlayer ) )
		{
			nAddProb	+= ( pParty->m_nSizeofMember / 2 );
		}
#else
		if( g_Party.IsMember( m_idPlayer ) )
		{
			nAddProb	+= ( g_Party.m_nSizeofMember / 2 );
		}
#endif
		m_dwFlag &= (~MVRF_CRITICAL);
	}

	if( IsAbnormalState( CHS_CRITICALRATE_DOWN ) == true )
	{
		nAddProb	-= GetParam( CHS_CRITICALRATE_DOWN );
	}

	const int nCriticalProb	= nBaseProb + nAddProb;

	return nCriticalProb > 0 ? nCriticalProb : 0;

// 	int nProb;
// 	nProb = (GetDex() / 10);
// 	nProb	= (int)( nProb *  GetJobPropFactor( JOB_PROP_CRITICAL ) );
// 	nProb = GetParam( DST_CHR_CHANCECRITICAL, nProb );	// related to skills that raise critical chance
// 	if( nProb < 0 )
// 		nProb	= 0;
// 	
// 	if( IsPlayer() )
// 	{
// 		if( m_idparty && (m_dwFlag & MVRF_CRITICAL) )	// Party && critical triggered once?
// 		{
// #ifdef __WORLDSERVER
// 			CParty* pParty = g_PartyMng.GetParty( m_idparty );
// 			if( pParty && pParty->IsMember( m_idPlayer ) )
// 				nProb += (pParty->m_nSizeofMember / 2);	
// #else // __WORLDSERVER
// 			if( g_Party.IsMember( m_idPlayer ) )
// 				nProb += (g_Party.m_nSizeofMember / 2);	
// #endif // __WORLDSERVER			
// 			m_dwFlag &= (~MVRF_CRITICAL);
// 		}
// 	}
// 	return nProb;
}

#ifdef __WORLDSERVER

int CMover::CalcLinkAttackDamage( int nDamage )
{
	int nAdd = 0;
	if( IsPlayer() && m_idparty && nDamage > 0 ) // Whether I am participating in a party
	{
		CParty* pParty = g_PartyMng.GetParty( m_idparty );
		if( pParty && pParty->IsMember( m_idPlayer ) )
		{
			// Only the leader of an Advanced Party during a link attack raises damage
			if( pParty->GetKind() == PARTY_KIND_EXTEND && pParty->m_dwModeTime[PARTY_LINKATTACK_MODE] && pParty->IsLeader( m_idPlayer ) )
			{
				int nJoinMember = 0; // Number of participating members
				FLWSUser* pLeader = (FLWSUser*)this;
				FLWSUser* pMemberUser;
				
				float fDist;
				D3DXVECTOR3	vDist;
//sun: 12, party skill item fix
//				if( pParty->m_nModeTime[PARTY_PARSKILL_MODE] )
				if( pParty->IsActivatedEffect( PARTY_EFFECT_PARSKILLFULL ) == true )
				{
					nJoinMember = pParty->m_nSizeofMember;
				}
				else
				{
					for( int i = 0 ; i < pParty->m_nSizeofMember ; i++ )
					{
						pMemberUser = g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
						if( IsValidObj( (CObj*)pMemberUser )/* && pLeader->IsNearPC( pMemberUser ) && pMemberUser->IsOrigin()*/ )
						{
							if( pLeader->m_idSetTarget == pMemberUser->m_idSetTarget
								&& ( pLeader->m_idSetTarget != NULL_ID && pMemberUser->m_idSetTarget != NULL_ID ) )
							{
								vDist = pMemberUser->GetPos() - GetPos();
								fDist = D3DXVec3LengthSq( &vDist );		// Distance between the item picker and the member.
								if( fDist < 255.0f * 255.0f )		// If less than xx meters
									nJoinMember++; // Number of participating members
							}
						}
					}
				}
//sun: 12, party skill item fix( < 12 )
				//////////////////////////////////////////////////////////////////////////
				// This is a duplicate-application bug, but it is a value that was applied before so it cannot be reverted.. TT Even if you dislike it, please do not fix it...
				for( int i = 0 ; i < pParty->m_nSizeofMember ; i++ )
				{
					pMemberUser = g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
					if( IsValidObj( (CObj*)pMemberUser )/* && pLeader->IsNearPC( pMemberUser ) && pMemberUser->IsOrigin()*/ )
					{
						if( pLeader->m_idSetTarget == pMemberUser->m_idSetTarget
							&& ( pLeader->m_idSetTarget != NULL_ID && pMemberUser->m_idSetTarget != NULL_ID ) )
						{
							if( pLeader->IsSMMode( SM_PARTYSKILL1 ) || pLeader->IsSMMode( SM_PARTYSKILL15 ) || pLeader->IsSMMode( SM_PARTYSKILL30 ) )	// Check here whether a paid item is in use
								nJoinMember++; // Number of participating members
							else
							{
								vDist = pMemberUser->GetPos() - GetPos();
								fDist = D3DXVec3LengthSq( &vDist );		// Distance between the item picker and the member.
								if( fDist < 255.0f * 255.0f )		// If less than xx meters
									nJoinMember++; // Number of participating members
							}
						}
					}
				}
				//////////////////////////////////////////////////////////////////////////

				nAdd = ( nDamage * nJoinMember / 10 ); 
			}
		}
	}
	return nAdd;
}

// Is it a critical attack?
BOOL CMover::IsCriticalAttack( CMover* /*pDefender*/, DWORD dwAtkFlags )
{
	if( IsSkillAttack( dwAtkFlags ) )	// No critical if it is a skill
		return FALSE;

	return ( (int)( xRandom(100) ) < GetCriticalProb() );		
}

float CMover::GetBlockFactor( CMover* pAttacker, ATTACK_INFO* pInfo )
{
	if( IsPlayer() )
	{
		int r = xRandom( 80 );
		if( r <= 5 )
			return 1.0f;	// Blocking failed
		if( r >= 75 )
			return 0.1f;	// Divide by 10.

		float fBlockA = GetLevel() / ( (GetLevel()+pAttacker->GetLevel())*15.0f );
		float fBlockB = (GetDex()+pAttacker->GetDex()+2) * ( (GetDex()-pAttacker->GetDex()) / 800.0f );
		if( fBlockB > 10.0f )
			fBlockB = 10.0f;
		float fAdd = fBlockA + fBlockB;
		if( fAdd < 0.0f )
			fAdd = 0.0f;
		
		if( pInfo->IsRangeAttack() )	// For a ranged basic attack
			fAdd += GetParam( DST_BLOCK_RANGE, 0 );		// Use the ranged block rate adjustment value
		else
			fAdd += GetParam( DST_BLOCK_MELEE, 0 );		// When not ranged, use the melee block rate adjustment value
		
		int nBR = (int)( ( GetDex() / 8.0f ) * GetJobPropFactor( JOB_PROP_BLOCKING ) + fAdd );
		if( nBR < 0 )
			nBR = 0; 

		if ( nBR > r )		// If R is a value between 6 ~ 74 ->  Blocking succeeds if BR > R
			return 0.0f;
	}
	else
	{
		int r = xRandom( 100 );
	
		if( r <= 5 )			// If R is a value of 0 ~ 5, Blocking fails
			return 1.0f;
		if( r >= 95 )			// If R is a value of 95 ~ 100, Blocking succeeds
			return 0.1f;

		int	nBR = (int)( ( GetParrying() - GetLevel() ) * 0.5f );  // GetParrying == ER
		if( nBR < 0 )
			nBR = 0; 

		if ( nBR > r )		// If R is a value between 6 ~ 94 ->  Blocking succeeds if BR > R
			return 0.2f;	// Divide by 5.
	}
	return 1.0f;
}

BOOL CMover::IsBlocking( CMover* /*pAttacker*/ )
{
	int r = xRandom( 100 );
	
	if( r <= 5 )			// If R is a value of 0 ~ 5, Blocking fails
		return FALSE;
	if( r >= 95 )			// If R is a value of 95 ~ 100, Blocking succeeds
		return TRUE;

	//Monster Br = (monster ER - monster LV)*0.5
	//Player BR = ((character Dex - 30) / (2 * Lv)) + ((1) + (2))
	int nBR = 0;

	if( IsPlayer() )
	{
		// (1): block value of the shield
		// (2): sum of item and skill additions (integer; the blocking value on an item is added as an integer.)
		FLItemElem* pShield = GetEquipItem( PARTS_SHIELD );	
		if( pShield )
		{
			nBR = ( GetDex() - 30 ) / ( 2 * GetLevel() );
			PT_ITEM_SPEC pProp = pShield->GetProp();
			nBR += pProp->dwblockRating;

			//Has a value between a minimum of 2 and a maximum of 65
			if( nBR < 2 )
				nBR = 2;
			else if( nBR > 65 )
				nBR = 65;
		}
		else
			nBR = 0;
	}
	else
	{
		nBR = (int)( ( GetParrying() - GetLevel() ) * 0.5f );  // GetParrying == ER
		if( nBR < 0 )
			nBR = 0; 
	}

	return ( nBR > r );		// If R is a value between 6 ~ 94 -> Blocking succeeds if BR > R
}

// this -> attacker
// Spirit Bomb (SI_PSY_PSY_SPRITBOMB)
// If own MP is 90% or more, 1.5x attack power
// If own MP is 50% or more, 1.2x attack power
// If own MP is under 50%, base damage
float CMover::GetDamageMultiplier( ATTACK_INFO* pInfo )
{
	float factor = 1.0f;
	int nSkill = pInfo->GetSkill(); 

	SkillProp* pSkillProp = NULL;
	AddSkillProp* pAddSkillProp = NULL;
	DWORD	dwProbability	= 0;

	if( nSkill )
	{
		pSkillProp	= prj.GetSkillProp( nSkill );		// Fetch the skill's property
		if( pSkillProp )
		{
			pAddSkillProp	= prj.GetAddSkillProp( pSkillProp->dwSubDefine, pInfo->GetSkillLevel() );
			if( pAddSkillProp )
			{
				dwProbability	= pAddSkillProp->dwProbability;
//sun: 9, add and apply AddSkillProp column for PvP
				if( pInfo->pAttacker->IsPlayer() && pInfo->pDefender->IsPlayer() )
					dwProbability	= pAddSkillProp->dwProbabilityPVP;

				if( pAddSkillProp->nSkillCount > 0 )	//  If there is a projectile count
					factor	/= (float)pAddSkillProp->nSkillCount;	// Damage is divided by the projectile count.
			}
		}
	}

	// If Silent Shot, damage doubles; if in Dark Illusion state, release it.
	if( HasBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) ) )
	{
		switch( nSkill )
		{
		case SKILL_INDEX( 211, SI_JST_YOYO_BACKSTAB ):   //Max 2x
		case SKILL_INDEX( 214, SI_JST_YOYO_VATALSTAB ):  //Max 4x
		case SKILL_INDEX( 198, SI_ACR_BOW_SILENTSHOT ):	
			{
				factor *= 1.4f;
				break;
			}
		}
	}

	switch( nSkill )
	{
	case SKILL_INDEX( 214, SI_JST_YOYO_VATALSTAB ):
		if( xRandom( 100 ) < dwProbability )
			factor *= 2.0f;
		break;		
	case SKILL_INDEX( 196, SI_ACR_BOW_AIMEDSHOT ):
		if( xRandom( 100 ) < dwProbability )
			factor = 2.0f;
		break;		
	case SKILL_INDEX( 194, SI_ACR_BOW_JUNKBOW ):		// Junk Arrow deals damage by probability.
		if( xRandom( 100 ) > dwProbability )
			factor = 0.0f;
		break;		
 	case SKILL_INDEX( 212, SI_JST_YOYO_HITOFPENYA ):
		factor	*= ( pAddSkillProp->arrAddSkillDestNumData1[0] / 100.0f );
		break;		
	}
	

	if( nSkill == SKILL_INDEX( 164, SI_PSY_PSY_SPRITBOMB ) )
	{
		int nPercent = GetManaPointPercent();
		if( nPercent >= 90 )
			factor *= 1.5f;
		else if( nPercent >= 50 )
			factor *= 1.2f;
	}

	if( IsNPC() )	// There is a Berserker AI.
	{
		int nBerserkHP = GetProp()->m_nBerserkHP;
		if( nBerserkHP > 0 && GetHitPointPercent( 100 ) <= nBerserkHP )
			factor *= GetProp()->m_fBerserkDmgMul;
	}
	else
	{
		if( pInfo->pDefender->IsPlayer() )		// Damage is reduced for attacks between players
			factor *= 0.60f;

		if( pInfo->nParts == PARTS_LWEAPON )	// Left hand attack power is 75%
			factor *= 0.75f;
	}

	if( pInfo->pAttacker->IsPlayer() )
		if( pInfo->pDefender->GetAdjParam( DST_CHRSTATE ) & CHS_DOUBLE )		// Double damage state applied
			factor *= 2.0f;

	int nDelta = pInfo->pDefender->GetLevel() - pInfo->pAttacker->GetLevel(); 	

	// Exception handling: Clockworks and guards skip the level difference penalty
	if( pInfo->pAttacker->IsNPC() )
	{
		DWORD dwClass = pInfo->pAttacker->GetProp()->dwClass;
		switch( dwClass )
		{
		case RANK_GUARD:
		case RANK_SUPER:
//		case RANK_MIDBOSS:		I think mid-bosses should have the level difference penalty, no?.
			nDelta = 0;
			break;
		}
	}

	if( nDelta > 0 )
	{
//sun: 9, //__PVPDEMAGE0608	//	9th PVP DEMAGE edit 
		if( pInfo->pAttacker->IsNPC() || pInfo->pDefender->IsNPC() )
		{
			const int MAX_OVER_ATK = 16;
			nDelta = min( nDelta, (MAX_OVER_ATK-1) ); 
			
			const double pi = 3.1415926535;
			double radian = ( pi * nDelta ) / (float)(MAX_OVER_ATK * 2);
			factor *= (float)cos( radian );
		}
	}

	return factor;
}





// Calculate normal (excluding AF_MAGICSKILL) element damage.
int CMover::CalcPropDamage( CMover* pDefender, DWORD /*dwAtkFlags*/ )
{
	int nAdd = 0;
	SAI79::ePropType type = SAI79::NO_PROP;
	int nATK = 0;

	if( IsNPC() )	// When the attacker is an NPC
	{			
		type = GetProp()->eElementType;
		nATK = GetProp()->wElementAtk; 
	}
	else		    // When the attacker is a player
	{		
		FLItemElem* pItemElem = GetWeaponItem();
		if( pItemElem && pItemElem->m_byItemResist != SAI79::NO_PROP )
		{
			type = (SAI79::ePropType)pItemElem->m_byItemResist;
			nATK = pItemElem->m_nResistAbilityOption;
		
			if( g_xFlyffConfig->GetMainLanguage() == LANG_THA )
			{
				float fResult = ((float)nATK+3.5f)*(0.5f+((float)nATK*0.01f));
				int nResult;
				nResult = (int)( fResult*fResult );
				nATK    = nResult;
			}
			else
				nATK *= 4;

			nATK += GetAdjParam( DST_CHR_WEAEATKCHANGE );
		}
		else
		{
			PT_ITEM_SPEC pProp = GetActiveHandItemProp();
			type = pProp->eItemType;
			nATK = pProp->wItemEatk; 
		}
	}

	if( type != SAI79::NO_PROP )	// Element attack?
	{
		nAdd = (int)( nATK  * (1.0f - pDefender->GetResist(type)) );
	}
	return nAdd;
}


// Calculate AF_MAGICSKILL element damage.
int CMover::GetMagicSkillPower( ATTACK_INFO* pInfo )
{
//	CMover* pDefender = pInfo->pDefender; 
	int nSkill = pInfo->GetSkill();
	int nATK = GetMeleeSkillPower( pInfo );
	nATK = GetParam( DST_ADDMAGIC, nATK );		// Additional magic power adjustment value.

	SkillProp* pSkillProp = prj.GetSkillProp( nSkill );		// Fetch the skill's property
	if( !pSkillProp )
		return nATK;

	if( pSkillProp->dwSkillSpellType == NULL_ID )
	{
		return nATK;
	}

// 	float fRatio = 0.0f;
// 	switch( pSkillProp->dwSkillSpellType )
// 	{
// 	case ST_FIRE:	
// 		fRatio	= GetParam( DST_MASTRY_FIRE, 0 ) / 100.0f;
// 		nATK	= (int)( nATK + (nATK * fRatio) );
// 		break;
// 	case ST_WATER:	
// 		fRatio	= GetParam( DST_MASTRY_WATER, 0 ) / 100.0f;
// 		nATK	= (int)( nATK + (nATK * fRatio) );
// 		break;
// 	case ST_ELECTRICITY:	
// 		fRatio	= GetParam( DST_MASTRY_ELECTRICITY, 0 ) / 100.0f;
// 		nATK	= (int)( nATK + (nATK * fRatio) );
// 		break;
// 	case ST_WIND:	
// 		fRatio	= GetParam( DST_MASTRY_WIND, 0 ) / 100.0f;
// 		nATK	= (int)( nATK + (nATK * fRatio) );
// 		break;
// 	case ST_EARTH:	
// 		fRatio	= GetParam( DST_MASTRY_EARTH, 0 ) / 100.0f;
// 		nATK	= (int)( nATK + (nATK * fRatio) );
// 		break;
// 	}

	//////////////////////////////////////////////////////////////////////////
	int nRate = 0;

	if( pSkillProp->dwSkillSpellType & ST_FIRE )
	{
		nRate += GetParam( DST_MASTRY_FIRE, 0 );
	}

	if( pSkillProp->dwSkillSpellType & ST_WATER )
	{
		nRate += GetParam( DST_MASTRY_WATER, 0 );
	}

	if( pSkillProp->dwSkillSpellType & ST_ELECTRICITY )
	{
		nRate += GetParam( DST_MASTRY_ELECTRICITY, 0 );
	}

	if( pSkillProp->dwSkillSpellType & ST_WIND )
	{
		nRate += GetParam( DST_MASTRY_WIND, 0 );
	}

	if( pSkillProp->dwSkillSpellType & ST_EARTH )
	{
		nRate += GetParam( DST_MASTRY_EARTH, 0 );
	}

	const float fRatio = static_cast<float>( nRate ) / 100.0f;

	nATK	= nATK + static_cast<int>( nATK * fRatio );
	//////////////////////////////////////////////////////////////////////////

	return nATK;
}


float CMover::GetMagicSkillFactor( CMover* /*pDefender*/, SAI79::ePropType skillType )
{
	SAI79::ePropType itemType;
	FLItemElem* pWeapon	= GetWeaponItem();
	if( pWeapon && pWeapon->m_byItemResist != SAI79::NO_PROP )
		itemType = (SAI79::ePropType)pWeapon->m_byItemResist;	// Refine element
	else
	{
		PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();
		if( pItemProp ) 
			itemType = pItemProp->eItemType;					// Item element
		else
			return 1.0f;
	}

	if( skillType == itemType )
	{
		return 1.1f;
	}
	else if( ( skillType == 1 && itemType == 2 ) || 
		     ( skillType == 2 && itemType == 3 ) ||
			 ( skillType == 3 && itemType == 5 ) || 
			 ( skillType == 5 && itemType == 4 ) ||
			 ( skillType == 4 && itemType == 1 ) )		
	{
		return 0.9f;
	}
	else
		return 1.0f;
}

int CMover::PostCalcMagicSkill( int nATK, ATTACK_INFO* pInfo )
{
	CMover*				pDefender = pInfo->pDefender;
	int					nSkill = pInfo->GetSkill();
	int					nDelta = pDefender->GetLevel() - GetLevel();
	SAI79::ePropType	skillType = SAI79::NO_PROP;
	SkillProp* pSkillProp = prj.GetSkillProp( nSkill );
	if( !pSkillProp )
		return 0;
	else
		skillType = pSkillProp->eSkillType;
	
	float a, b;
//sun: 9,    // 	__PVPDEMAGE0608	//	9th PVP DEMAGE edit 
	if( IsNPC() || pDefender->IsNPC() )
		b = 1.0f + (int)( nDelta / 0.05f );
	else
		b = 1.0f;

//!	b = 1.0f + (int)( nDelta / 0.05f );

	if( b <= 0.0f )							
		b = 0.0f;

	int nDEF = pDefender->CalcDefense( pInfo );
//sun: 10th succession system  Neuz, World, Trans
	if( pInfo->dwAtkFlags & AF_MAGICSKILL )		// Exception handling: get the defense of element magic skills.
		nATK = nATK - nATK * pDefender->GetParam( DST_RESIST_MAGIC_RATE, 0 ) / 100 ;

	a = ( nATK-nDEF ) * (1.0f - pDefender->GetResist(skillType) );

	return	( (int)( (int)a*GetMagicSkillFactor( pDefender, skillType ) ) );
}

// Amplify the pure attack power.
float CMover::GetATKMultiplier( CMover* pDefender, DWORD /*dwAtkFlags*/ )
{
	float fMultiplier = 1.0f;

	int nParam = GetParam( DST_ATKPOWER_RATE, 0 );		// Attack power increase adjustment value
	FLOAT fRate = 1.0f + (nParam / 100.0f);
	fMultiplier *= fRate;

	int nDstDmg = 0;
	if( IsPlayer() )
	{
		if( IsSMMode( SM_ATTACK_UP1 ) || IsSMMode( SM_ATTACK_UP ) )
			fMultiplier *= 1.2f;
//sun: 9,10th refining __ULTIMATE
		if( pDefender->IsPlayer() )
			nDstDmg = GetParam( DST_PVP_DMG, 0 );
		else
			nDstDmg = GetParam( DST_MONSTER_DMG, 0 );
	}
	else
	{
	#ifdef __S1108_BACK_END_SYSTEM
		fMultiplier *= ( prj.m_fMonsterHitRate * GetProp()->m_fAttackPower_Rate );
	#else 
		fMultiplier *= prj.m_fMonsterHitRate;
	#endif 
	}

//sun: 9,10th refining __ULTIMATE
	if( 0 < nDstDmg )
		fMultiplier += (fMultiplier * nDstDmg / 100.0f);

	return fMultiplier;
}

// Get the element's additional attack percent.
int CMover::GetPropATKPlus( int nParts )
{
	int nPlusATK = 0;
	
	switch( nParts )
	{
	case PARTS_RWEAPON:
		if( m_nAttackResistRight != 255 )
			nPlusATK = 20;
		break;
	case PARTS_LWEAPON:
		if( m_nAttackResistLeft != 255 )
			nPlusATK = 20;
		break;
	}
	return nPlusATK;
}

// Get the element's additional defense percent.
int CMover::GetPropDEFPlus()
{
	int nPlusDEF = 0;
	if( m_nDefenseResist != 255 )
		nPlusDEF = 20;
	return nPlusDEF;
}

// Get the ATK, DEF increase/decrease Factor to be used in the GetHitPower function.
void CMover::GetDamagePropertyFactor( CMover* pDefender, int* pnATKFactor, int* pnDEFFactor, int nParts )
{
	/************************************************************************/
	/* 
	2012.08.22 Modified.
	Rolled back the modified code for the attack/defense adjustment values based on element relations.
	The original code was correct.
	*/
	/************************************************************************/

// 	if( _GetContentState( CT_ATTR_SYSTEM_MODIFY ) == CS_VER1 )
// 	{
// 		*pnATKFactor = 10000;	// 14th onward changed to n/10000 factor
// 		*pnDEFFactor = 10000;	// 14th onward changed to n/10000 factor
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// Attacker weapon element
// 		FLItemElem kAtkItemElem;
// 
// 		if( IsPlayer() )
// 		{
// 			FLItemElem* pItemElem = GetWeaponItem( nParts );
// 			if( pItemElem != NULL && pItemElem->m_byItemResist > SAI79::NO_PROP && pItemElem->m_byItemResist < SAI79::END_PROP )
// 			{
// 				kAtkItemElem.m_dwItemId	= pItemElem->m_dwItemId;
// 				kAtkItemElem.SetItemResist( pItemElem->m_byItemResist );
// 
// 				const int nSetResistAbilityOption	= pItemElem->m_nResistAbilityOption + GetAdjParam( DST_CHR_WEAEATKCHANGE );
// 				
// 				kAtkItemElem.SetResistAbilityOption( nSetResistAbilityOption );
// 			}
// 		}
// 		else
// 		{
// 			kAtkItemElem.m_dwItemId	= GetProp()->dwVirtItem[0];
// 			kAtkItemElem.SetItemResist( static_cast<BYTE>( GetProp()->eElementType ) );
// 			kAtkItemElem.SetResistAbilityOption( GetProp()->wElementAtk );
// 		}
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// Defender armor element
// 		FLItemElem kDefItemElem;
// 
// 		if( pDefender->IsPlayer() )
// 		{
// 			FLItemElem* pItemElem = pDefender->GetEquipItem( PARTS_UPPER_BODY );	//Get the suit's element..
// 			if( pItemElem )
// 			{
// 				kDefItemElem.m_dwItemId		= pItemElem->m_dwItemId;
// 				kDefItemElem.SetItemResist( pItemElem->m_byItemResist );
// 				kDefItemElem.SetResistAbilityOption( pItemElem->m_nResistAbilityOption );
// 			}
// 		}
// 		else
// 		{
// 			kDefItemElem.m_dwItemId		= GetProp()->dwVirtItem[0];
// 			kDefItemElem.SetItemResist( static_cast<BYTE>( pDefender->GetProp()->eElementType ) );
// 			kDefItemElem.SetResistAbilityOption( pDefender->GetProp()->wElementAtk );
// 		}
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		const BYTE byAtkResistType			= kAtkItemElem.GetItemResist();
// 		const BYTE byDefResistType			= kDefItemElem.GetItemResist();
// 
// 		const int nAtkResistAbilityOption	= kAtkItemElem.GetResistAbilityOption();
// 		const int nDefResistAbilityOption	= kDefItemElem.GetResistAbilityOption();
// 
// 		const bool bAtkResistType			= ( byAtkResistType > SAI79::NO_PROP && byAtkResistType < SAI79::END_PROP );
// 		const bool bDefResistType			= ( byDefResistType > SAI79::NO_PROP && byDefResistType < SAI79::END_PROP );
// 
// 		if( bAtkResistType == false && bDefResistType == false )
// 		{
// 			// If neither attacker nor defender has an element, the adjustment is the default value..
// 			return;
// 		}
// 
// 		const BYTE byRelationType = SAI79::GetRelationType( byAtkResistType, byDefResistType );
// 
// 		switch( byRelationType )
// 		{
// 		case SAI79::RELATION_NONE:		// No affinity
// 		case SAI79::RELATION_EQUAL:		// Equal
// 			{
// 				if( bAtkResistType == true && bDefResistType == false )
// 				{
// 					*pnATKFactor += g_pItemUpgradeManager->GetAttributeDamageFactor( kAtkItemElem );
// 				}
// 				else if( bAtkResistType == false && bDefResistType == true )
// 				{
// 					kDefItemElem.SetResistAbilityOption( nDefResistAbilityOption - 3 );
// 
// 					*pnDEFFactor += g_pItemUpgradeManager->GetAttributeDefenseFactor( kDefItemElem );
// 				}
// 				else
// 				{
// 					if( nAtkResistAbilityOption > nDefResistAbilityOption )
// 					{
// 						kAtkItemElem.SetResistAbilityOption( nAtkResistAbilityOption - nDefResistAbilityOption );
// 
// 						*pnATKFactor += g_pItemUpgradeManager->GetAttributeDamageFactor( kAtkItemElem );
// 					}
// 					else if( nDefResistAbilityOption > nAtkResistAbilityOption )
// 					{
// 						kDefItemElem.SetResistAbilityOption( nDefResistAbilityOption - nAtkResistAbilityOption );
// 
// 						*pnDEFFactor += g_pItemUpgradeManager->GetAttributeDefenseFactor( kDefItemElem );
// 					}
// 				}
// 			}
// 			break;
// 
// 		case SAI79::RELATION_ATK_DOMINANT:		// Attacker dominant
// 			{
// 				const int nATK_Level	= nAtkResistAbilityOption;
// 				const int nDEF_Level	= nDefResistAbilityOption - 5;
// 
// 				if( nATK_Level > nDEF_Level )
// 				{
// 					kAtkItemElem.SetResistAbilityOption( nATK_Level - nDEF_Level );
// 
// 					*pnATKFactor += g_pItemUpgradeManager->GetAttributeDamageFactor( kAtkItemElem );
// 
// 					*pnATKFactor += g_pItemUpgradeManager->GetAttributeAddAtkDmgFactor( kAtkItemElem );
// 				}
// 				else if( nATK_Level < nDEF_Level )
// 				{
// 					kDefItemElem.SetResistAbilityOption( nDEF_Level - nATK_Level );
// 
// 					*pnDEFFactor += g_pItemUpgradeManager->GetAttributeDefenseFactor( kDefItemElem );
// 				}
// 			}
// 			break;
// 
// 		case SAI79::RELATION_DEF_DOMINANT:		// Defender dominant
// 			{
// 				const int nDEF_Level	= nDefResistAbilityOption;
// 				const int nATK_Level	= nAtkResistAbilityOption - 5;
// 
// 				if( nDEF_Level > nATK_Level )
// 				{
// 					kDefItemElem.SetResistAbilityOption( nDEF_Level - nATK_Level );
// 
// 					*pnDEFFactor += g_pItemUpgradeManager->GetAttributeDefenseFactor( kDefItemElem );
// 				}
// 				else if( nDEF_Level < nATK_Level )
// 				{
// 					kAtkItemElem.SetResistAbilityOption( nATK_Level - nDEF_Level );
// 
// 					*pnATKFactor += g_pItemUpgradeManager->GetAttributeDamageFactor( kAtkItemElem );
// 				}
// 			}
// 			break;
// 
// 		default:
// 			break;
// 		}
// 	}
// 	else
	{
		*pnATKFactor = 10000;	// Changed to n/10000 factor from the 14th onward
		*pnDEFFactor = 10000;	// Changed to n/10000 factor from the 14th onward

		SAI79::ePropType atkType, defType; 
		int atkLevel, defLevel, nPlusATK, nPlusDEF;
		atkType = defType = SAI79::NO_PROP;
		atkLevel = defLevel = 0;
		nPlusATK = nPlusDEF = 0;

		if( IsPlayer() )
		{
			FLItemElem* pItemElem = GetWeaponItem( nParts );
			if( pItemElem && pItemElem->m_byItemResist != SAI79::NO_PROP )
			{
				atkType = (SAI79::ePropType)pItemElem->m_byItemResist;
				atkLevel = pItemElem->m_nResistAbilityOption + GetAdjParam( DST_CHR_WEAEATKCHANGE );
			}

			nPlusATK = GetPropATKPlus( nParts );
		}
		else
		{
			atkType = GetProp()->eElementType;
			atkLevel = GetProp()->wElementAtk;
		}

		if( atkType == SAI79::NO_PROP )
			return;

		if( pDefender->IsPlayer() )
		{
			FLItemElem* pItemElem = pDefender->GetEquipItem( PARTS_UPPER_BODY );	//Get the suit's element.
			if( pItemElem )
			{
				defType = (SAI79::ePropType)pItemElem->m_byItemResist;
				defLevel = pItemElem->m_nResistAbilityOption;
			}

			nPlusDEF = GetPropDEFPlus();
		}
		else
		{
			defType = pDefender->GetProp()->eElementType;
			defLevel = pDefender->GetProp()->wElementAtk;
		}

		if( defType == SAI79::NO_PROP )
			return;

		// Table indexed by the element ENUM
		static int table[SAI79::END_PROP][SAI79::END_PROP] = {
			{0, 0, 0, 0, 0, 0}, // No element
			{0, 1, 2, 0, 3, 0},	// Fire element
			{0, 3, 1, 2, 0, 0},	// Water element
			{0, 0, 3, 1, 0, 2},	// Electric element
			{0, 2, 0, 0, 1, 3},	// Wind element
			{0, 0, 0, 3, 2, 1}	// Earth element
		};

		int result = table[ atkType ][ defType ];
		int nFactor = 0, nLevel = 0;
		switch( result )
		{
		case 0 : // No affinity
		case 1 : // Equal
			{
				if( atkLevel > 0 && defLevel == 0 )
					nFactor += CItemUpgrade::GetInstance()->GetAttributeDamageFactor( atkLevel );
				else if( atkLevel == 0 && defLevel > 0 )
					nFactor -= CItemUpgrade::GetInstance()->GetAttributeDefenseFactor( defLevel - 3 );	// Defense
				else if( atkLevel > 0 && defLevel > 0 )
					nLevel = atkLevel - defLevel;
				break;
			}

		case 2 : // Defender dominant
			nLevel = ( atkLevel - 5 ) - defLevel;
			break;

		case 3 : // Attacker dominant
			nLevel = atkLevel - ( defLevel > 5 ? defLevel - 5 : 0 );
			if( nLevel > 0 )
				nFactor += CItemUpgrade::GetInstance()->GetAttributeAddAtkDmgFactor( nLevel ); // Element relation adjustment value
			break;
		}

		if( nLevel != 0 )
			nFactor += ( nLevel > 0 )	?	CItemUpgrade::GetInstance()->GetAttributeDamageFactor( nLevel )
			:	-( CItemUpgrade::GetInstance()->GetAttributeDefenseFactor( -nLevel ) );	// Defense
		*pnATKFactor += nFactor;
		*pnDEFFactor += nFactor;
	}
}

// Get normal attack damage.
int CMover::GetHitPower( ATTACK_INFO* pInfo  )
{
	int nMin = 0;
	int nMax = 0;
	int nATKFactor = 0;
	int nATK = 0;

	GetDamagePropertyFactor( pInfo->pDefender, &nATKFactor, &pInfo->nDEFFactor, pInfo->nParts );

	GetHitMinMax( &nMin, &nMax, pInfo );

	if( IsCriticalAttack( pInfo->pDefender, pInfo->dwAtkFlags ) )
	{
		pInfo->dwAtkFlags |= AF_CRITICAL;

		float fMin = 1.1f;
		float fMax = 1.4f;
		if( GetLevel() > pInfo->pDefender->GetLevel() )  
		{
//sun: 9,    // 	__PVPDEMAGE0608	//	9th PVP DEMAGE edit 
			if( pInfo->pDefender->IsNPC() )
			{
				fMin = 1.2f;
				fMax = 2.0f;
			}
			if( IsNPC() )
			{
				fMin = 1.4f;
				fMax = 1.8f;
			}
		}

//		float fCriticalBonus	= 1 + (float)GetParam( DST_CRITICAL_BONUS, 0  ) / 100.0F;

		float fCriticalBonus	= 1.0f + ( static_cast<float>( GetParam( DST_CRITICAL_BONUS ) ) / 100.0f );

		if( IsAbnormalState( CHS_CRITICALDMG_DOWN ) == true )
		{
			fCriticalBonus	-= static_cast<float>( GetParam( CHS_CRITICALDMG_DOWN ) ) / 100.0f;
		}

		if( fCriticalBonus < 0.1f )
		{
			fCriticalBonus	= 0.1f;
		}

		nMin	= (int)( nMin * fMin * fCriticalBonus );
		nMax	= (int)( nMax * fMax * fCriticalBonus );

//sun: 9,		// 	__FLYBYATTACK0608	//	9th FlyByAttack edit
		BOOL bFlyByAttack = xRandom(100) < 15;
		PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();			//Yo-yo attacks and reflect types do not knock back
		if( pItemProp && pItemProp->dwWeaponType == WT_MELEE_YOYO || (pInfo->dwAtkFlags & AF_FORCE) )
			bFlyByAttack = FALSE;
		if(pInfo->pDefender->IsPlayer() )
			bFlyByAttack = FALSE;

		if( pInfo->pDefender->CanFlyByAttack() && bFlyByAttack )
			pInfo->dwAtkFlags |= AF_FLYING;
	}		

	nATK = xRandom( nMin, nMax );						// Apply randomness to attack power
	nATK = MulDiv( nATK, nATKFactor, 10000 );				// Changed to n/10000 value from the 14th onward
	if( pInfo->IsRangeAttack() )						// For a player's ranged attack
		nATK	= (int)( nATK * GetChargeMultiplier( pInfo->GetChargeLevel() ) );		// Amplification handling by charge level

//	FLTRACE_LOG( PROGRAM_NAME, _T( "nMin:%d nMax:%d nATK:%d nATKFactor:%d" ), nMin, nMax, nATK, nATKFactor ); 
	return nATK;
}

int CMover::PostCalcGeneric( int nATK, ATTACK_INFO* pInfo )
{
	int nDEF = pInfo->pDefender->CalcDefense( pInfo );  
	nDEF = MulDiv( nDEF, pInfo->nDEFFactor, 10000 );	// Changed to n/10000 from the 14th onward

	int nDamage = nATK - nDEF;
	if( nDamage > 0 )
	{
		float fBlock = pInfo->pDefender->GetBlockFactor( this, pInfo );
		if( fBlock < 1.0f )
		{
			pInfo->dwAtkFlags |= AF_BLOCKING;
			nDamage	= (int)( nDamage * fBlock );
		}
	}
	else
	{
		nDamage = 0;
	}

	// For NPCs, make the minimum damage go in.
	if( pInfo->pAttacker->IsNPC() && pInfo->pDefender->IsPlayer() )	
	{
		int nMin = (int)( max( 0, nATK * 0.1f ) );	// Guarantee that 10% of the monster's attack power is dealt as damage.
		nDamage = max( nDamage, nMin );
	}

	nDamage += GetWeaponPlusDamage( nDamage );	// Enchant option damage ( independent of defense )
	if( nDamage == 0 )
	{
		pInfo->dwAtkFlags &= ~AF_CRITICAL;
		pInfo->dwAtkFlags &= ~AF_FLYING;
	}
	return nDamage;
}

int	CMover::GetMeleeSkillPower( ATTACK_INFO* pInfo )
{
	int nSkill = pInfo->GetSkill();
	int nSkillLv = pInfo->GetSkillLevel();
	//int(weapon_AbilityMinMax * (skill_AbilityMinMax + 10) / 6 + weapon_AbilityMinMax)
	PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();			// Fetch the held weapon's property
	SkillProp* pSkillProp = prj.GetSkillProp( nSkill );		// Fetch the skill's property
	if( !pItemProp || !pSkillProp )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "nSkill : %d, Name : %s, Item : %d" ),
			nSkill, pInfo->pAttacker ? pInfo->pAttacker->GetName() : "xxx", pItemProp ? pItemProp->dwID : 0 );
		return 1;
	}
	AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pSkillProp->dwSubDefine, nSkillLv );
	if( !pAddSkillProp )
		return 1;

	FLItemElem *pWeapon = GetWeaponItem();		// Pointer to the item in hand.
	int nMin, nMax;
	GetItemATKPower( &nMin, &nMax, pItemProp, pWeapon ); 

	int   nReferStat = 0, nReferStat1 = 0, nReferStat2 = 0;
	switch(pSkillProp->dwReferStat1)
	{
	case DST_STR:		nReferStat1 = GetStr();		break;
	case DST_DEX:		nReferStat1 = GetDex();		break;
	case DST_INT:		nReferStat1 = GetInt();		break;
	case DST_STA:		nReferStat1 = GetSta();		break;
	}
	switch(pSkillProp->dwReferStat2)
	{
	case DST_STR:		nReferStat2 = GetStr();		break;
	case DST_DEX:		nReferStat2 = GetDex();		break;
	case DST_INT:		nReferStat2 = GetInt();		break;
	case DST_STA:		nReferStat2 = GetSta();		break;
	}
	
	if( pSkillProp->dwReferTarget1 == RT_ATTACK )
		if( pSkillProp->dwReferValue1 != NULL_ID )
			nReferStat1 = (int)( ((pSkillProp->dwReferValue1/10.0f)*nReferStat1) + (pAddSkillProp->dwSkillLvl * FLOAT(nReferStat1/50.0f)) );

	if( pSkillProp->dwReferTarget2 == RT_ATTACK )
		if( pSkillProp->dwReferValue2 != NULL_ID )
			nReferStat2 = (int)( ((pSkillProp->dwReferValue2/10.0f)*nReferStat2) + (pAddSkillProp->dwSkillLvl * FLOAT(nReferStat2/50.0f)) );

	nReferStat = nReferStat1 + nReferStat2;
	float fPowerMin, fPowerMax;

	DWORD dwSkillAbilityMin	= pAddSkillProp->dwAbilityMin;
	DWORD dwSkillAbilityMax	= pAddSkillProp->dwAbilityMax;
//sun: 9, add and apply AddSkillProp column for PvP
	if( pInfo->pAttacker->IsPlayer() && pInfo->pDefender->IsPlayer() )
	{
		dwSkillAbilityMin	= pAddSkillProp->dwAbilityMinPVP;
		dwSkillAbilityMax	= pAddSkillProp->dwAbilityMaxPVP;
	}	

	if( pWeapon )
	{
		fPowerMin = (float)( ( ( nMin + ( (int)dwSkillAbilityMin + pWeapon->GetProp()->nAddSkillMin ) * 5 + nReferStat - 20 ) * ( 16 + nSkillLv ) / 13 ) );
		fPowerMax = (float)( ( ( nMax + ( (int)dwSkillAbilityMax + pWeapon->GetProp()->nAddSkillMax ) * 5 + nReferStat - 20 ) * ( 16 + nSkillLv) / 13 ) );
	}
	else
	{
		fPowerMin = (float)( ( ( nMin + (int)dwSkillAbilityMin * 5 + nReferStat - 20 ) * ( 16 + nSkillLv ) / 13 ) );
		fPowerMax = (float)( ( ( nMax + (int)dwSkillAbilityMax * 5 + nReferStat - 20 ) * ( 16 + nSkillLv ) / 13 ) );
	}

	int nWeaponDamage = GetPlusWeaponATK( pItemProp->dwWeaponType );

	fPowerMin = (float)( GetParam( DST_CHR_DMG, (int)( fPowerMin ) ) + nWeaponDamage );
	fPowerMax = (float)( GetParam( DST_CHR_DMG, (int)( fPowerMax ) ) + nWeaponDamage );

	float fMinMax = (fPowerMax - fPowerMin) + 1;
	if( fMinMax <= 0 )
		fMinMax = 1;
	float fPower = (float)( fPowerMin + xRandom( (DWORD)( fMinMax ) ) );

	return (int)fPower;
}

//
// Wand (magic) attack damage calculation.
//
int CMover::GetMagicHitPower( int nChargeLevel )
{
	PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();			// Fetch the held weapon's property
	FLItemElem *pWeapon = GetWeaponItem();		// Pointer to the item in hand.

	int nMin, nMax;
	GetItemATKPower( &nMin, &nMax, pItemProp, pWeapon ); 

	int nATK = GetWeaponATK( WT_MAGIC_WAND );
	nMin += nATK;
	nMax += nATK;

	int nDamage = xRandom( nMin, nMax );
	nDamage += GetParam( DST_CHR_DMG, 0 );
	nDamage	= (int)( nDamage * GetWandATKMultiplier( nChargeLevel ) );
	return nDamage;
}





// Apply defense, Peri, critical.
// nATK: attacker's attack power
// nDamage: final damage = attack power - defense
int CMover::ApplyDPC( int nATK, ATTACK_INFO* pInfo )
{	
	int nDamage;
	if( pInfo->CanIgnoreDEF() )
		nDamage = nATK;
	else
	{
		int nDefense = CalcDefense( pInfo );
		nDamage = nATK - nDefense;
	}

	if( nDamage < 0 )	
		nDamage = 0;

	// Critical handling.
	if( pInfo->pAttacker->IsCriticalAttack( this, pInfo->dwAtkFlags ) )		
	{
		pInfo->dwAtkFlags |= AF_CRITICAL;

		int nChargeLevel = pInfo->GetChargeLevel();		// Wand charge amount
		if( (pInfo->pAttacker->m_pActMover->GetState() & OBJSTA_ATK4) || 
			nChargeLevel == MAX_CHARGE_LEVEL )	// Critical that occurred on the 4-pattern attack.
		{
			nDamage = (int)(nDamage * 2.6f);
			if( CanFlyByAttack() && xRandom(100) < 50 )
				pInfo->dwAtkFlags |= AF_FLYING;
		}
		else
		{
			nDamage = (int)(nDamage * 2.3f);
			if( CanFlyByAttack() && xRandom(100) < 30 )
				pInfo->dwAtkFlags |= AF_FLYING;
		}
		float fCriticalBonus	= 1 + (float)pInfo->pAttacker->GetParam( DST_CRITICAL_BONUS, 0  ) / 100.0F;
		if( fCriticalBonus < 0.1F )
			fCriticalBonus	= 0.1F;

		nDamage		= (int)( nDamage * fCriticalBonus );
	}
	return nDamage;
}


void CMover::ReSetDuelTime( CMover* pAttacker, CMover* pDefender )
{
	if( pDefender->m_nDuel == 1 && pAttacker->m_nDuel == 1 
		&& pDefender->m_idDuelOther == pAttacker->GetId() && pAttacker->m_idDuelOther == pDefender->GetId() )
	{
		pDefender->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
		pAttacker->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
	}
	else if( pDefender->m_nDuel == 2 && pAttacker->m_nDuel == 2 
		&& pDefender->m_idDuelParty == pAttacker->m_idparty && pAttacker->m_idDuelParty == pDefender->m_idparty )
	{
		CMover* pLeader;
		CParty* pParty	= g_PartyMng.GetParty( pDefender->m_idparty );
		
		if( pParty )
		{
			pLeader = pParty->GetLeader();
			if( IsValidObj( pLeader ) )
				pLeader->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
		}
		
		CParty* pParty2		= g_PartyMng.GetParty( pAttacker->m_idDuelParty );
		if( pParty2 )
		{
			pLeader = pParty2->GetLeader();
			if( IsValidObj( pLeader ) )
				pLeader->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
		}
	}
}

// Change the exp reward rate when the attacker changes
void CMover::ChangeExpRatio( CMover* pAttacker, CMover* pDefender )
{
	BOOL bDiffer = FALSE;
	if( pDefender->m_idAttacker != pAttacker->GetId() )	// If the attacker changed?
	{
		if( pAttacker->m_idparty )	// Does the one who hit me have a party.
		{
			CMover *pLastAttacker = prj.GetMover( pDefender->m_idAttacker );
			if( IsValidObj( (CObj*)pLastAttacker ) && pLastAttacker->m_idparty != pAttacker->m_idparty )	// If a different party hit, change the reward rate.
				bDiffer = TRUE;
		} else
			bDiffer = TRUE;			// If the one who last hit me has no party, change the reward rate.
	}
	
	if( bDiffer )	// If a different opponent (different party too) hit, change the reward rate
	{
		if( pDefender->GetProp()->dwClass != RANK_SUPER )		// Boss mobs are not subject to this.
			pDefender->m_fExpRatio = (float)pDefender->GetHitPoint() / pDefender->GetMaxHitPoint();
	}
}

// When hit by a skill or physical attack
void CMover::OnAttacked( CMover* pAttacker, int nDamage, BOOL bTarget, int nReflect )
{
	CMover* pDefender = this;
	if( pDefender == pAttacker )
	{
//		FLASSERT( FALSE );	// For now, in the current design there is no case of attacking oneself..
		return;
	}

	BOOL bAddEnemy = TRUE;
	DWORD dwLast = 0;

	HITTYPE type = pAttacker->GetHitType( pDefender, bTarget, nReflect );
	if( type == HITTYPE_PVP || type == HITTYPE_WAR || type == HITTYPE_SCHOOL || type == HITTYPE_ARENA || type == HITTYPE_EVENTARENA )
		bAddEnemy = FALSE;

	if( bAddEnemy )		// TODO_raiders: Needs to be changed to the HITTYPE_PK and HITTYPE_GENERIC cases
	{
		dwLast = pDefender->AddEnemy( pAttacker->GetId(), nDamage );
		pAttacker->AddEnemy( pDefender->GetId(), 0 );
	}

	switch( type )
	{
	case HITTYPE_PK:
		{
			if( nReflect )
				break;
			
			if( pAttacker->IsChaotic() || pDefender->IsChaotic() )
				break;

			CWorld* pWorld	= pDefender->GetWorld();
			if( pWorld && pWorld->IsArena() )
				break;

			if( pDefender->IsPKPink() )
				pAttacker->SetPKPink( GetTickCount() + SEC(prj.m_PKSetting.nReadyAttack) );
			else
				pAttacker->SetPKPink( GetTickCount() + SEC(prj.m_PKSetting.nGeneralAttack) );

			g_xWSUserManager->AddPKPink( pAttacker, 1 );
		}
		break;

	case HITTYPE_PVP:
		pAttacker->ReSetDuelTime( pAttacker, pDefender );
		break;
	}

	if( pAttacker->IsPlayer() && pDefender->IsNPC() )		
	{
		if( pDefender->m_idAttacker != NULL_ID )			// Did someone hit it once?
		{
			if( nDamage > 0 )
				ChangeExpRatio( pAttacker, pDefender );		 
		}
		else
		{
			((FLWSUser *)pAttacker)->AddCorrReq( pDefender );	// Correct the mob coordinates once for the attacker user.
		}
		pDefender->m_idAttacker = pAttacker->GetId();		// The victim remembers the attacker
	}
	pAttacker->m_idLastHitMover = pDefender->GetId();		// Remembered for item rights handling on PK ( not used in NPP )
}



// Only enters here for good buffs
// If return is HITTYPE_GENERIC, it does not go in
HITTYPE	CMover::GetHitType2( CMover* pMover, BOOL /*bTarget*/, BOOL bGood )
{
	if( !IsValidObj( (CObj*)this ) || !IsValidObj( (CObj*)pMover ) )
		return HITTYPE_GENERIC;
	if( IsDie() || pMover->IsDie() )					// Dead state
		return HITTYPE_FAIL;
	if( m_nDead || pMover->m_nDead )					// Invincible state after death
		return HITTYPE_GENERIC;

	if( IsPlayer() && pMover->IsPlayer() )
	{
		if( m_pActMover->IsFly() || pMover->m_pActMover->IsFly() )	// Not possible while in the air
			return HITTYPE_FAIL;
		if( IsPVPTarget( pMover ) )
			return HITTYPE_PVP;
		if( IsWarTarget( pMover ) )
			return HITTYPE_WAR;
		if( IsSchoolTarget( pMover ) )
			return HITTYPE_SCHOOL;
		if( IsGuildCombatTarget( pMover ) )
			return HITTYPE_GUILDCOMBAT;
		if( IsArenaTarget( pMover ) )
			return HITTYPE_ARENA;
		if( IsEventArenaTarget( pMover ) )
			return HITTYPE_EVENTARENA;

		if( g_eLocal.GetState( EVE_PK ) )
		{
			if( bGood )		// Let all benevolent magic go in
				return HITTYPE_FAIL;
			else if( GetLevel() <= prj.m_PKSetting.nLimitLevel || pMover->GetLevel() <= prj.m_PKSetting.nLimitLevel )
				return HITTYPE_FAIL;
			return HITTYPE_PK;
		}
		else
		{
			return HITTYPE_FAIL;
		}
	}
	else
	{
		return HITTYPE_GENERIC;		// Good buffs cannot be given to NPCs.
	}
}

// this - attacker, pMover - defender
HITTYPE	CMover::GetHitType( CMover* pMover, BOOL /*bTarget*/, int /*nReflect*/ )
{
	if( !IsValidObj( (CObj*)this ) || !IsValidObj( (CObj*)pMover ) )
		return HITTYPE_FAIL;
	if( IsDie() || pMover->IsDie() )					// Dead state
		return HITTYPE_FAIL;
	if( m_nDead || pMover->m_nDead )					// Invincible state after death
		return HITTYPE_FAIL;

	// Not a case of attacking oneself
	// If you log in again while debuffed, you yourself are set as the attacker instead of the original attacker.
	if( this == pMover )	
		return HITTYPE_GENERIC;

	if( IsPlayer() && pMover->IsPlayer() )
	{
		if( IsGuildCombatTarget( pMover ) )
			return HITTYPE_GUILDCOMBAT;

		if( m_pActMover->IsFly() || pMover->m_pActMover->IsFly() )	// Not possible while in the air
			return HITTYPE_FAIL;
		if( IsPVPTarget( pMover ) )
			return HITTYPE_PVP;
		if( IsWarTarget( pMover ) )
			return HITTYPE_WAR;
		if( IsSchoolTarget( pMover ) )
			return HITTYPE_SCHOOL;

		if( IsArenaTarget( pMover ) )
			return HITTYPE_ARENA;

		if( IsEventArenaTarget( pMover ) )
			return HITTYPE_EVENTARENA;

		DWORD dwAttr	= GetPKPVPRegionAttr();		
		if( dwAttr == RA_SAFETY || dwAttr != pMover->GetPKPVPRegionAttr() )
			return HITTYPE_FAIL;


		if( IsBaseJob() || pMover->IsBaseJob() )
			return HITTYPE_FAIL;
		if( g_eLocal.GetState( EVE_GUILDWAR ) )			// No PK during guild battle
		{
			if( m_idWar > 0 || pMover->m_idWar > 0 )	
				return HITTYPE_FAIL;
		}
		
		if( g_eLocal.GetState( EVE_PK ) )
		{
			if( GetLevel() <= prj.m_PKSetting.nLimitLevel || pMover->GetLevel() <= prj.m_PKSetting.nLimitLevel )
				return HITTYPE_FAIL;
			return HITTYPE_PK;
		}
		else
		{
			return HITTYPE_FAIL;
		}
	}
	else
	{
		if( IsNPC() && GetProp()->dwClass == RANK_GUARD )			// Exception handling: guards can also attack those in the air
			return HITTYPE_GENERIC;
	
		if( pMover->IsNPC() && IsAttackAbleNPC( pMover ) == FALSE )	// Check bKillable, IsPeaceful, RANK_GUARD
			return HITTYPE_FAIL;

		//TODO: Integrate into IsFly()
		bool bAttackerFly = ( IsNPC() && IsFlyingNPC() ) || ( IsPlayer() && IsFly() );
		bool bDefenderFly = ( pMover->IsNPC() && pMover->IsFlyingNPC() ) || ( pMover->IsPlayer() && pMover->IsFly() );

		if( bAttackerFly != bDefenderFly )
			return HITTYPE_FAIL;

		return HITTYPE_GENERIC;
	}
}


#endif // __WORLDSERVER

BOOL CMover::IsPVPTarget( CMover* pMover )
{	
	BOOL bResult = FALSE;
	if( m_idDuelOther != NULL_ID && m_idDuelOther == pMover->GetId() )
		bResult = TRUE;

	if( 0 < m_idDuelParty && m_idDuelParty == pMover->m_idparty )
		bResult = TRUE;

	if( bResult && ( m_nDuelState == 1 || pMover->m_nDuelState == 1 ) )
		return TRUE;

	return FALSE;
}

BOOL	CMover::IsArenaTarget( CMover* pMover )
{
	CWorld* pWorld	= GetWorld();
	if( pWorld && pWorld->IsArena() )
	{
		int dx	= (int)( pMover->GetPos().x - 490 );
		int dy	= (int)( pMover->GetPos().z - 507 );
		int d	= dx * dx + dy * dy;
		if( d > 1246 )
			return FALSE;
		dx	= (int)( GetPos().x - 490 );
		dy	= (int)( GetPos().z - 507 );
		d	= dx * dx + dy * dy;
		if( d > 1246 )
			return FALSE;
		return TRUE;
	}
	return FALSE;
}

BOOL	CMover::IsEventArenaTarget( CMover* pMover )
{
#ifdef	__WORLDSERVER
	if( g_pEventArenaGlobal->IsArenaChannel() )
	{
		if( g_pEventArena->IsEnemy( this, pMover ) )
		{
			return TRUE;
		}
	}
#endif

#ifdef __CLIENT
	//EVENT ARENA
	if( EAPlayers::EA_NOTEAM != m_nEATeam )
	{
		if( g_EAPlayersPTR()->IsEnemy( m_nEATeam, pMover ) )
			return TRUE;
	}
#endif 
	return FALSE;
}

BOOL CMover::IsWarTarget( CMover* pMover )
{
	if( g_eLocal.GetState( EVE_GUILDWAR ) == 1 )
	{
		if( m_idWar > 0 && m_idWar == pMover->m_idWar && m_idGuild != pMover->m_idGuild )
			return TRUE;
	}
	return FALSE;
}

BOOL CMover::IsSchoolTarget( CMover* /*pMover*/ )
{
	return( g_eLocal.GetState( EVE_SCHOOL_BATTLE ) == SBS_START2 );		// '/sbstart2'
}

BOOL CMover::IsGuildCombatTarget( CMover* pMover )
{
#ifdef __WORLDSERVER
	if( g_GuildCombatMng.m_nGCState != CGuildCombat::WAR_WAR_STATE
//sun: 11, one-on-one guild battle
		&& g_GuildCombat1to1Mng.m_nState != g_GuildCombat1to1Mng.GC1TO1_WAR
		)
		return FALSE;
#endif // __WORLDSERVER
	
	if( m_nGuildCombatState != 1 || pMover->m_nGuildCombatState != 1 )
		return FALSE;

	if( m_idGuild == pMover->m_idGuild )
		return FALSE;

	return TRUE;
}

// Take the hit motion.
void CMover::SetDamagedMotion( CMover* pAttacker, DWORD dwAtkFlags )
{
	if( (m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )			// Handle below only when not damage flying.
		return;

	m_pActMover->ResetState( OBJSTA_JUMP_ALL );
	if( dwAtkFlags & AF_FLYING )									// Should it be knocked back when hit?
	{
		if( (m_pActMover->GetState() != OBJSTA_STUN) )
		{			
			m_pActMover->SetState( OBJSTA_DMG_ALL, OBJSTA_DMG_FLY );
			SetMotion( MTI_DMGFLY, ANILOOP_CONT );
			if( pAttacker )
			{ 
				pAttacker->SendActMsg( OBJMSG_STOP );					// When flying down occurs, let the attacker stand for now.
				m_pActMover->DoDamageFly( pAttacker->GetAngle(), 145.0f, 0.18f );	// Knock back in the direction the attacker is facing.
			}
		}
	} 
	else
		m_pActMover->SetState( OBJSTA_DMG_ALL, OBJSTA_DMG );
	
//sun: 10th succession system  Neuz, World, Trans
	DWORD	dwTmpTick = GetTickCount();
	int	nTmpSkillID = m_pActMover->GetCastingSKillID();
	if( m_pActMover->GetCastingEndTick() > dwTmpTick && ( nTmpSkillID == SKILL_INDEX( 238, SI_KNT_HERO_DRAWING ) || nTmpSkillID == SKILL_INDEX( 244, SI_RIG_HERO_RETURN ) ) )
	{
		m_pActMover->SetCastingEndTick(0);
		m_pActMover->ClearState();				// Clear the state and set it again.
	}

	if( m_pActMover->IsActJump() || m_pActMover->IsActAttack() )	// No damage motion while jumping or attacking.
		return;
	if( m_pActMover->IsAction() )		// No damage motion during a normal action.
		return;

	// No damage motion handling while moving.
// 	if( m_pActMover->IsMove() == TRUE )
// 	{
// 		return;
// 	}

	m_dwMotion = static_cast< DWORD >( -1 );

	if( pAttacker->IsPlayer() == TRUE && IsPlayer() == TRUE )
	{
		if( GetAdjParam( DST_IGNORE_DMG_PVP ) > 0 )
		{
			return;
		}
	}

	if( m_pActMover->IsFly() )
	{
		PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( m_dwRideItemIdx );
		if( pItemProp )
			SetMotion( pItemProp->dwUseMotion + MTA_FDMG1, ANILOOP_1PLAY, MOP_FIXED | MOP_NO_TRANS );
	}
	else
	{
		SetMotion( MTI_DMG1 + random( 2 ), ANILOOP_1PLAY );
	}
}


// Get the item's efficacy multiplication factor.
float CMover::GetItemMultiplier( FLItemElem* pItemElem )
{
	if( pItemElem->IsFlag( FLItemElem::expired ) )
		return 0.0f;

	PT_ITEM_SPEC pItemProp = pItemElem->GetProp();
	FLASSERT( pItemProp );

// Removed the item durability concept
	float fValue = 1.0f;
	
	// Ë¬ - 2007-08-27
	int nOption		= pItemElem->GetAbilityOption();
	if( pItemProp->dwReferStat1 == WEAPON_ULTIMATE )
		nOption	= 10;

	if( nOption )
	{
		int nValue = prj.GetExpUpItem( pItemElem, nOption );
#ifdef ADD_CHARACTER_INFO_DISPLAY
		if ( !pItemProp->IsCostumeParts() ) 
#endif
			nValue += 100;
		fValue = fValue * nValue / 100.0f;		// The refine value is multiplied.
	}
	return fValue;
}

void CMover::GetItemATKPower( int *pnMin, int *pnMax, PT_ITEM_SPEC pItemProp, FLItemElem *pWeapon ) 
{
	float f	= 1.0f;
	int nOption, nAdd;
	nAdd = nOption = 0;

	if( pWeapon )
		nOption = pWeapon->GetAbilityOption();	// Refine value

	if( nOption > 0 )
		nAdd = static_cast<int>( pow( (float)( nOption ), 1.5f ) );

	if( pWeapon )
	{
		f = GetItemMultiplier( pWeapon );
	}
	*pnMin	= static_cast<int>( ( static_cast<float>( GetItemAbilityMin( pItemProp->dwID ) ) * f ) + nAdd );
	*pnMax	= static_cast<int>( ( static_cast<float>( GetItemAbilityMax( pItemProp->dwID ) ) * f ) + nAdd );
}


int CMover::GetReqMp( int nReqMp )
{
	if( nReqMp == 9999999 )
		return nReqMp;

	return nReqMp - nReqMp * GetParam( DST_MP_DEC_RATE, 0 ) / 100;
}

int CMover::GetReqFp( int nReqFp )
{
	if( nReqFp == 9999999 )
		return nReqFp;

	return nReqFp - nReqFp * GetParam( DST_FP_DEC_RATE, 0 ) / 100;
}

float CMover::GetResist( SAI79::ePropType type )	
{ 
	if( SAI79::NO_PROP == type )
		return 0.0f;

	int n		= DST_NONE;
	switch( type )
	{
	case SAI79::FIRE:
		n = DST_RESIST_FIRE;
		break;
	case SAI79::WATER:
		n = DST_RESIST_WATER;
		break;
	case SAI79::ELECTRICITY:
		n = DST_RESIST_ELECTRICITY;
		break;
	case SAI79::WIND:
		n = DST_RESIST_WIND;
		break;
	case SAI79::EARTH:
		n = DST_RESIST_EARTH;
		break;
	}

	return GetResistSpell( n ) / 100.0f;
}

void CMover::OnAttackSFX( OBJID	idTarget, int nMagicPower, DWORD dwSkill, int nDmgCnt, float	fDmgAngle, float fDmgPower,  DWORD dwAtkFlags, BOOL bControl )
{
#ifdef __WORLDSERVER
//	if( dwSkill == SI_MAG_FIRE_HOTAIR )		// Ë¬	// 06-10-23
//		return;

//sun: 8, // __S8_PK
	SFXHIT_INFO si	= 
		{ idTarget, nMagicPower, dwSkill, nDmgCnt, fDmgAngle, fDmgPower, dwAtkFlags, bControl };
	AddSFXInfo( idTarget, si );
#endif
}

#ifdef __WORLDSERVER
int CMover::GetSFXCount( OBJID idTarget )
{ 
	std::map<OBJID, queue<SFXHIT_COUNT> >::iterator it = m_mapSFXCount.find( idTarget );
	if( it != m_mapSFXCount.end() )
		return it->second.size();
	return 0;
}

void CMover::IncSFXCount( OBJID idTarget, DWORD dwSkill )
{
	std::map<OBJID, queue<SFXHIT_COUNT> >::iterator it = m_mapSFXCount.find( idTarget );
	if( it != m_mapSFXCount.end() )
	{
		queue<SFXHIT_COUNT> &q	= it->second;
		SFXHIT_COUNT c	= {	dwSkill, GetTickCount()	};
		q.push( c );
	}
	else
	{
		queue<SFXHIT_COUNT> q;
		SFXHIT_COUNT c	= {	dwSkill, GetTickCount()	};
		q.push( c );
		m_mapSFXCount.insert( std::map<OBJID, queue<SFXHIT_COUNT> >::value_type( idTarget, q ) );
	}
}

void CMover::AddSFXInfo( OBJID idTarget, SFXHIT_INFO& info )
{
	info.dwTickCount	= GetTickCount();

	std::map<OBJID, queue<SFXHIT_INFO> >::iterator it = m_mapSFXInfo.find( idTarget );
	if( it != m_mapSFXInfo.end() )
	{		
		queue<SFXHIT_INFO> &q = it->second;
		q.push( info );
	}
	else
	{
		queue<SFXHIT_INFO> q;
		q.push( info );
		m_mapSFXInfo.insert( std::map<OBJID, queue<SFXHIT_INFO> >::value_type( idTarget, q ) );
	}
}

void CMover::ClearSFX( OBJID idTarget )
{
	m_mapSFXInfo.erase( idTarget );
	m_mapSFXCount.erase( idTarget );
}

void CMover::RemoveSFX( OBJID idTarget, int /*id*/, BOOL /*bForce*/, DWORD dwSkill )
{
	if( idTarget != NULL_ID )
	{
		CMover* pTarget	= prj.GetMover( idTarget );
		if( IsValidObj( pTarget	) )
			IncSFXCount( idTarget, dwSkill ); 
		else
			ClearSFX( idTarget );
	}
}


BOOL AttackBySFX( CMover* pAttacker, SFXHIT_INFO & info )
{
	CMover* pTarget	= prj.GetMover( info.idTarget );
	if( IsInvalidObj( pTarget ) )
		return FALSE;

	int	nParam = pTarget->m_pActMover->MakeParamDamage( info.nMagicPower, (int)info.dwSkill, info.nDmgCnt );
	if( pTarget->IsLive() == FALSE )
		return FALSE;

	//Also apply attack success rate in the calculation when a monster fires a ranged projectile.
	if( info.dwAtkFlags & AF_GENERIC )
	{						
		if( pAttacker->GetAttackResult( pTarget ) == FALSE )
			info.dwAtkFlags = AF_MISS;
	}

	if( !g_eLocal.GetState( EVE_STEAL ) && pAttacker->IsSteal( pTarget ) )
			return TRUE;

	if( IsSkillAttack( info.dwAtkFlags ) )
	{
		// Apply skill effects. (damage is also included inside)
		LPSKILL pSkill = pAttacker->GetSkill( info.dwSkill );		// To know the attacker's skill level...
		if( pSkill )
		{
			SkillProp *pSkillProp;
			AddSkillProp *pAddSkillProp;
		#ifdef __SKILL0517
			BOOL bSuccess	= pAttacker->GetSkillProp( &pSkillProp, &pAddSkillProp, info.dwSkill, pAttacker->GetSkillLevel( pSkill ), "OnSfxHit" );
		#else	// __SKILL0517
			BOOL bSuccess	= pAttacker->GetSkillProp( &pSkillProp, &pAddSkillProp, info.dwSkill, pSkill->dwLevel, "OnSfxHit" );
		#endif	// __SKILL0517
			if( bSuccess )
				g_cSkillSystem->DoApplySkill( pAttacker, pTarget, pSkillProp, pAddSkillProp, false, nParam, FALSE, info.bControl );

		} 
		else
			FLERROR_LOG( PROGRAM_NAME, _T( "OnSfxHit : skill=%d¸¦ °¡ÁöÁö ¾ÊÀ½" ), info.dwSkill );
	} 
	else
		pTarget->m_pActMover->SendDamage( info.dwAtkFlags, pAttacker->GetId(), nParam );

	if( info.fDmgPower )	// If it has a knockback property.
		AngleToVectorXZ( &pTarget->m_pActMover->m_vDeltaE, info.fDmgAngle, info.fDmgPower );   

	if( pTarget->IsLive() == FALSE )	// The target died as a result of the above attack.
		return FALSE;

	return TRUE;
}
#endif
