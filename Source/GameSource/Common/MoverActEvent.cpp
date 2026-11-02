#include "stdafx.h"
#include "Ship.h"
#include "ModelObject.h"
#include "CreateObj.h"
//#include "ModelGlobal.h"


#ifdef __CLIENT
	#include "AppDefine.h"
	#include "defineSound.h"
	#include "Sfx.h"
	#include "../Neuz/DPClient.h"
	#include "..\Common\ParticleMng.h"
#endif	// __CLIENT
#ifdef	__WORLDSERVER
	#include "../WorldServer/User.h"
	#include "WorldMng.h"
	#include "..\AIInterface\AIInterface.h"
	#include "Party.h"
#endif	// __WORLDSERVER

#ifdef __EVENT_MONSTER
	#include "EventMonster.h"
#endif // __EVENT_MONSTER

#include "FLSkillSystem.h"


#ifdef __CLIENT
	extern	CDPClient			g_DPlay;
#else	// __CLIENT
	extern	CWorldMng			g_WorldMng;
	extern	CPartyMng			g_PartyMng;
#endif	// not __CLIENT

BOOL IsLootSendText( PT_ITEM_SPEC pItemProp )
{
	if( pItemProp == NULL )
		return FALSE;

	if( pItemProp->dwItemKind1 == IK1_GOLD    ||
		pItemProp->dwItemKind1 == IK1_GENERAL ||
		pItemProp->dwItemKind1 == IK1_SYSTEM  ||
		pItemProp->dwItemKind1 == IK1_RIDE        )
		return FALSE;

	return TRUE;
}

/*--------------------------------------------------------------------------------------------------------


											Action Event Handler
										   ----------------------
						Group of functions called when an action-related event occurs in CActionMover


----------------------------------------------------------------------------------------------------------*/


// Calculate the skill time for skills that use RT_TIME.
void	CMover::SubReferTime( DWORD *pTime1, DWORD *pTime2, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp )
{
	DWORD dwTime1 = 0, dwTime2 = 0;

	if( pSkillProp->dwReferTarget1 == RT_TIME )
	{
		switch( pSkillProp->dwReferStat1 )
		{
		case DST_STA:	dwTime1 = GetSta();		break;
		case DST_DEX:	dwTime1 = GetDex();		break;
		case DST_INT:	dwTime1 = GetInt();		break;
		}
		
		dwTime1 = (DWORD)( ((pSkillProp->dwReferValue1/10.0f)*dwTime1) + (pAddSkillProp->dwSkillLvl * FLOAT(dwTime1/50.0f)) );
	}
	
	if( pSkillProp->dwReferTarget2 == RT_TIME )
	{
		switch( pSkillProp->dwReferStat2 )
		{
		case DST_STA:	dwTime2 = GetSta();		break;
		case DST_DEX:	dwTime2 = GetDex();		break;
		case DST_INT:	dwTime2 = GetInt();		break;
		}
		
		dwTime2 = (DWORD)( ((pSkillProp->dwReferValue2/10.0f)*dwTime2) + (pAddSkillProp->dwSkillLvl * FLOAT(dwTime2/50.0f)) );
	}

	*pTime1 = dwTime1;
	*pTime2 = dwTime2;
}

BOOL	CMover::GetSkillProp( SkillProp **ppSkillProp, AddSkillProp **ppAddSkillProp, int nSkill, DWORD dwLevel, LPCTSTR szErr )
{
	char szStr[256] = {0, };
	FLSPrintf( szStr, _countof( szStr ), "%s-%s", m_szName, szErr );

	return CCtrl::GetSkillProp( ppSkillProp, ppAddSkillProp, nSkill, dwLevel, szStr );
}


// Cooldown start!
//sun: 9, add and apply AddSkillProp column for PvP
void	CMover::SetCoolTime( AddSkillProp* pAddSkillProp, LPCTSTR /*szCall*/ )
{
	int nIdx	= GetSkillIdx( pAddSkillProp->dwSkillPropID );		// Find the skill list index.
	
	if( nIdx < 0 || nIdx >= MAX_SKILL_JOB )
		FLERROR_LOG( PROGRAM_NAME, _T( "szCall SetCoolTime : %d skill %d not found %s" ), nIdx, pAddSkillProp->dwSkillPropID, GetName() );
	else
		m_tmReUseDelay[ nIdx ] = pAddSkillProp->dwCooldown + timeGetTime();		// In 1/1000 units
}


//
//	Event that occurs when a ranged weapon is fired
//
BOOL	CMover::OnAttackRange()
{
//  	if( GetAct() != OBJACT_RANGE_ATTACK ) {
//  		return FALSE;
//  	}

	int		idTarget = GetActParam( 0 );
	DWORD	dwItemID = GetActParam( 1 );		// Item id to use (charge level if player)
	int		idSfxHit = GetActParam( 2 );		// If used by a monster, the value received from the server is stored here.
	UNREFERENCED_PARAMETER( idSfxHit );

	BOOL	bControl = FALSE;					//sun: 8, // __S8_PK

	CMover* pHit = prj.GetMover( idTarget );	// Get the target's pointer.
	if( IsInvalidObj(pHit) )	
		return FALSE;							// It existed when clicked but was deleted before firing.
	
	PT_ITEM_SPEC pItemProp = NULL;
	if( IsPlayer() )
		pItemProp = GetActiveHandItemProp();		// In this case, just the weapon in hand (or the default item)
	else 
	{
		if( dwItemID == NULL_ID || dwItemID == 0 )	
			pItemProp = GetActiveHandItemProp();		// In this case, just the weapon in hand (or the default item)
		else
			pItemProp = g_xSpecManager->GetSpecItem( dwItemID );	// If an item was specified directly, attack with that (mainly used by monsters)
	}

	if( pItemProp == NULL )
		return FALSE;

#ifdef __WORLDSERVER
//sun: 12, // __MONSTER_SKILL
	if( IsNPC() )
		CMonsterSkill::GetInstance()->ApplySkill( this, pHit, ATK_RANGE );
#endif // __WORLDSERVER

	DWORD dwSfxObj = pItemProp->dwSfxObj2;
	
	D3DXVECTOR3 vPosDest = pHit->GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // Arbitrarily raise the firing point. A stopgap hack
	D3DXVECTOR3 vPosSrc  = GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // Arbitrarily raise the firing point. A stopgap hack

#ifdef __CLIENT		
	CSfx* pSfx = NULL;
#endif
	// Acrobat's effect is always output at the left hand...
	if( IsPlayer() )		
	{
		PT_ITEM_SPEC pItemElem = GetActiveHandItemProp( PARTS_BULLET );  // Create an arrow effect by referencing the arrow item
		if( pItemElem && pItemElem->dwSfxObj2 != NULL_ID )
		{
		#ifdef __CLIENT
			if( IsActiveMover() )
				pSfx = CreateSfxArrow( pItemElem->dwSfxObj2, pItemProp->dwSfxObj3, vPosDest, idTarget );
		#endif //__CLIENT

		#ifdef __WORLDSERVER
			g_xWSUserManager->AddCreateSfxAllow( this, pItemElem->dwSfxObj2, pItemProp->dwSfxObj3, vPosDest, idTarget );
		#endif //__WORLDSERVER
		}
	}
	else
	{
		if( dwSfxObj == NULL_ID )	
			return FALSE;
	#ifdef __CLIENT		
		pSfx = CreateSfx( D3DDEVICE, dwSfxObj, vPosSrc,GetId(), vPosDest ,idTarget );
	#endif
	}

	DWORD dwAtkFlags = GetAct() == OBJACT_RANGE_ATTACK ? GetActParam( 3 ) : AF_MISS;
	if( IsPlayer() )
		dwAtkFlags |= AF_RANGE;

#ifdef __WORLDSERVER
	OnAttackSFX( pHit->GetId(), ( IsPlayer()? dwItemID: 0 ), NULL_ID, 0, 0, 0, dwAtkFlags, bControl );

#endif	// __WORLDSERVER

#ifdef __CLIENT
	if( pSfx )
	{
		if( IsActiveMover() )		
		{
			idSfxHit = ++m_idSfxHit; 	// As soon as the projectile is created on the client, make an ID and send it to the server.
			g_DPlay.SendSfxID( idTarget, idSfxHit, dwAtkFlags );
			pSfx->m_idSfxHit	= idSfxHit;
			pSfx->m_nMagicPower = IsPlayer() ? dwItemID : 0;		// Also set the charge level.
		}
		// If the shooter is g_pPlayer / or the shooter is a mob and the one hit is g_pPlayer
		if( IsActiveMover() || (IsNPC() && pHit->IsActiveMover()) )
			pSfx->m_idSfxHit	= idSfxHit;		// Register the id
	}
#endif //__CLIENT
	return TRUE;
}


//
//	Event that occurs when a wand (magic) attack is fired.
//	
BOOL	CMover::OnAttackMagic()
{
//  	if( GetAct() != OBJACT_MAGIC_ATTACK ) {
//  		return FALSE;
//  	}

	int		idTarget = GetActParam( 0 );
	int		nMagicPower = GetActParam( 1 );

	BOOL	bControl = GetActParam( 4 );		//sun: 8, // __S8_PK

	CMover* pHit = prj.GetMover( idTarget );	// Get the target's pointer.

	if( IsInvalidObj(pHit) )	
		return FALSE;		// It existed when clicked but was deleted before firing.

#ifdef __WORLDSERVER
	const DWORD attackFlag = GetAct() == OBJACT_MAGIC_ATTACK ? GetActParam( 3 ) : AF_MISS;
	OnAttackSFX( pHit->GetId(), nMagicPower, NULL_ID, 0, 0, 0, attackFlag, bControl );

#else	// __WORLDSERVER
	DWORD dwWeaponId;

	if( IsActiveMover() ) 
	{
		FLItemElem* pWeapon = GetWeaponItem();
		if( pWeapon == NULL )	return FALSE;
		dwWeaponId	= pWeapon->m_dwItemId;
	}
	else 
	{
		dwWeaponId	= m_aEquipInfo[PARTS_RWEAPON].dwItemID;
		if( dwWeaponId == 0 )	return FALSE;
	}

	D3DXVECTOR3 vPosDest = pHit->GetPos(); 
	// The firing target point is the center of the opponent.
	float fHeight = fabs(pHit->m_pModel->m_vMax.y) / 2.0f;	// Things like Aibatt float in the air, so only the Max value, which is the pure height, is taken.
	fHeight *= pHit->GetScale().x;
	vPosDest.y += fHeight;	

	D3DXVECTOR3 vPosSrc = GetPos() + D3DXVECTOR3( 0.0f, 1.0f, 0.0f ); // Arbitrarily raise the firing point. A stopgap hack

	PT_ITEM_SPEC pHandItemProp = GetActiveHandItemProp( PARTS_RWEAPON );
	CSfx* pSfx = NULL;
	if( m_pActMover->IsFly() )
	{
		pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 28, XI_FIR_WAND02 ), vPosSrc, GetId(), vPosDest, idTarget );
		if( pSfx )
			pSfx->ShootSfx( GetAngle(), -GetAngleX(), 0.75f );		 
	} 
	else
	{
		DWORD dwSfxObj2 = XI_INDEX( 27, XI_FIR_WAND01 );
		if( pHandItemProp )
			dwSfxObj2 = pHandItemProp->dwSfxObj2;

		pSfx = CreateSfx( D3DDEVICE, dwSfxObj2, vPosSrc,GetId(), vPosDest ,idTarget );
		if( pSfx )
		{
			switch(nMagicPower) 
			{
			case 1:		pSfx->SetScale( D3DXVECTOR3( 1.2f, 1.2f, 1.2f ) );	break;
			case 2:		pSfx->SetScale( D3DXVECTOR3( 1.7f, 1.7f, 1.7f ) );	break;
			case 3:
			case 4:		pSfx->SetScale( D3DXVECTOR3( 2.5f, 2.5f, 2.5f ) );	break;
			}
			((CSfxItemWandAtk1 *)pSfx)->m_fCenter = fHeight;		
		}
	}

	if( pSfx )
	{
		if( IsActiveMover() )		// Only g_pPlayer does the following.
		{
			int idSfxHit = ++m_idSfxHit;			// As soon as the projectile is created on the client, make an ID and send it to the server.
			g_DPlay.SendSfxID( idTarget, idSfxHit, AF_MAGIC );
			pSfx->m_idSfxHit	= idSfxHit;
			pSfx->m_nMagicPower = nMagicPower;		// Also set the charge level.
		}
	}


	CModelObject* pModel = (CModelObject*)m_pModel;
	if( pModel )
	{
		pModel->m_SparkInfo.m_bUsed  = TRUE;
		pModel->m_SparkInfo.m_v3Color.x = 2.0f;
		pModel->m_SparkInfo.m_v3Color.y = 2.0f;
		pModel->m_SparkInfo.m_v3Color.z = 2.0f;
		pModel->m_SparkInfo.m_nCnt = 0;
		pModel->m_SparkInfo.m_fLerp= 1.0f;
		
		AngleToVectorXZ( &pModel->m_SparkInfo.m_v3SparkDir, GetAngle(), -1.0f );
	}
#endif // __WORLDSERVER
	return TRUE;
}

void	CMover::OnAttackMelee_ClockWorks( DWORD dwState, CMover *pHitObj )
{
	int		nItemID = GetActParam( 1 );	// Item id to use

#ifdef __WORLDSERVER
	UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
	CModelObject *pModel = (CModelObject *)m_pModel;
	pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
#endif // WorldServer
	
	switch( dwState )
	{
	case OBJSTA_ATK1:		// Strike down with a sword
		{
			D3DXVECTOR3 vPos;
			CModelObject *pModel = (CModelObject *)m_pModel;
			pModel->GetEventPos( &vPos, 0 );
			D3DXVec3TransformCoord( &vPos, &vPos, GetMatrixWorldPtr() );

			OnDamage( nItemID, dwState, NULL, &vPos );		// Deal damage at the position where the effect occurs, and
#ifdef __CLIENT
			GetWorld()->m_pCamera->SetQuake( 15, 0.5f );
			CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1615, XI_NPCSP1DIRFIRESP ), vPos );	// Generate the effect - not created on the server.
			if( pSfx )
				pSfx->SetAngle( -GetAngle() );
#endif 
		}
		break;
	case OBJSTA_ATK2:		// Fire the cannon
		{
			D3DXVECTOR3 vPos;
			CModelObject *pModel = (CModelObject *)m_pModel;
			pModel->GetEventPos( &vPos, 1 );	// Left hand claw position.
			D3DXVec3TransformCoord( &vPos, &vPos, GetMatrixWorldPtr() );
#ifdef __CLIENT
			CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1613, XI_NPCSP1DIRCANNON ), vPos, GetId() );	// Firing effect.
			if( pSfx )
			{
				pSfx->SetAngle( -GetAngle() );
				pSfx->SetScale( D3DXVECTOR3(4.0f, 4.0f, 4.0f) );
			}
#endif
			CMover *pTarget = pHitObj;
			if( IsValidObj(pTarget) )
			{
				OnDamage( nItemID, dwState, NULL, &pTarget->GetPos() );		// Deal damage centered on the target's coordinates.
#ifdef __CLIENT
				pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1616, XI_NPCSP1RANBALL ), vPos, GetId(), pTarget->GetPos(), pTarget->GetId(), -1 );		// Cannonball
				if( pSfx )
				{
					pSfx->SetScale( D3DXVECTOR3(4.0f, 4.0f, 4.0f) );
					{
						FLOAT fAngXZ, fAngH;
						D3DXVECTOR3 vDist = pTarget->GetPos() - vPos;
						xGetDegree( &fAngXZ, &fAngH, vDist );		// Calculate the angle to the target.
						((CSfxAtkStraight *)pSfx)->ShootSfx( fAngXZ, -fAngH, 2.0f, XI_INDEX( 1617, XI_NPCSP1RANBOOM ) );		// Set the flight direction.
					}
				}
#endif
			}
		}
		break;
	case OBJSTA_ATK3:
#ifdef __CLIENT
		GetWorld()->m_pCamera->SetQuake( 30, 0.7f );
#endif
		break;
	case OBJSTA_ATK4:	// Stomp with the foot.
		{
			D3DXVECTOR3 vPos;

			vPos = GetPos();
			DWORD dwFlag = AF_GENERIC;
			if( xRandom(100) < 15 )
				dwFlag |= AF_FLYING;
			OnDamage( nItemID, dwState, NULL, &vPos, dwFlag );		// Damage is based on the body center.

			CModelObject *pModel = (CModelObject *)m_pModel;
			pModel->GetEventPos( &vPos, 3 );
			D3DXVec3TransformCoord( &vPos, &vPos, GetMatrixWorldPtr() );

#ifdef __CLIENT
			GetWorld()->m_pCamera->SetQuake( 60, 1.5f );

			CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1614, XI_NPCSP1DIRCIRCLE ), vPos );
			if( pSfx )
				pSfx->SetScale( D3DXVECTOR3(2.0f, 2.0f, 2.0f) );
			pModel->GetEventPos( &vPos, 4 );
			D3DXVec3TransformCoord( &vPos, &vPos, GetMatrixWorldPtr() );

			pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1614, XI_NPCSP1DIRCIRCLE ), vPos );
			if( pSfx )
				pSfx->SetScale( D3DXVECTOR3(2.0f, 2.0f, 2.0f) );
#endif
		}
		break;
	}
}

void	CMover::OnAttackMelee_BigMuscle( DWORD dwState, CMover *pHitObj )
{
	int		nItemID = GetActParam( 1 );	// Item id to use
	CModelObject *pModel = (CModelObject *)m_pModel;
	
#ifdef __WORLDSERVER
	UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
	pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
#endif // WorldServer
	
	switch( dwState )
	{
	case OBJSTA_ATK1:	
	case OBJSTA_ATK2:
		{
			if( IsValidObj(pHitObj) )
			{
				OnDamage( nItemID, dwState, pHitObj );		
			}
		}
		break;
	case OBJSTA_ATK3:		// Ground-pound skill - two hands
		{
			D3DXMATRIX mMatrix;
			
			const D3DXMATRIX mWorld1 = GetMatrixWorld();
			D3DXMatrixMultiply( &mMatrix, (pModel->GetMatrixBone(12)), &mWorld1/*&(GetMatrixWorld())*/ );
			
			D3DXVECTOR3 v2;
			v2.x = mMatrix._41;
			v2.y = mMatrix._42;
			v2.z = mMatrix._43;
			v2.y -= 5.0f;
			
		#ifdef __CLIENT
			// Effect at the end of the ground pound, left hand
			CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1743, XI_SKILL_CIRCLE_DUST ), v2 );			
			if( pSfx )
				pSfx->SetScale( D3DXVECTOR3( 12.0f, 12.0f, 12.0f ) );

			PLAYSND( SND_PC_SKILLD_HITOFPENYA );//, &v2 );
		#endif //__CLIENT 			
			
			const D3DXMATRIX mWorld2 = GetMatrixWorld();
			D3DXMatrixMultiply( &mMatrix, (pModel->GetMatrixBone(16)), &mWorld2/*&(GetMatrixWorld())*/ );
			D3DXVECTOR3 v3;
			v3.x = mMatrix._41;
			v3.y = mMatrix._42;
			v3.z = mMatrix._43;						
			v3.y -= 5.0f;
			
		#ifdef __CLIENT
			// Effect at the end of the ground pound, right hand
			pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1743, XI_INDEX( 1743, XI_SKILL_CIRCLE_DUST ) ), v3 );			
			if( pSfx )
				pSfx->SetScale( D3DXVECTOR3( 12.0f, 12.0f, 12.0f ) );
		#endif //__CLIENT 			
		
			if( m_pActMover->m_nMotionHitCount == 1 )
			{				
	#ifdef __WORLDSERVER
				g_xApplyItemEffect->SendDamageAroundPos( &GetPos(), (AF_GENERIC | AF_CRITICAL) , this, OBJTYPE_PLAYER, ITEM_INDEX( 9262, II_WEA_MOB_MONSTER4_ATK2 ), 16.0f );					

				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 228, SI_GEN_BLEEDING ), 10, "OnAttackMelee_BigMuscle" );
				if( bSuccess )
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );							
	#endif //__WORLDSERVER
				
			}
			else
			{
	#ifdef __CLIENT
				PLAYSND( SND_PC_BOSS_STUN );
	#endif //__CLIENT
	#ifdef __WORLDSERVER				
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 300, SI_BIGMUSCLE_STUNGROUP ), 1, "OnAttackMelee_BigMuscle" );
				if( bSuccess )
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );							
	#endif //__WORLDSERVER
			}
		}
		break;
	case OBJSTA_ATK4:   // Ground-pound skill - one hand
		{
			static D3DXVECTOR3 v3OldPos;

			if( m_pActMover->m_nMotionHitCount == 0 )
			{
				v3OldPos = pHitObj->GetPos();			
			}
			else
			if( m_pActMover->m_nMotionHitCount == 1 )
			{
				D3DXMATRIX mMatrix;
				const D3DXMATRIX mWorld = GetMatrixWorld();
				
				D3DXMatrixMultiply( &mMatrix, (pModel->GetMatrixBone(12)), &mWorld/*&(GetMatrixWorld())*/ );
				
				D3DXVECTOR3 v2;
				v2.x = mMatrix._41;
				v2.y = mMatrix._42;
				v2.z = mMatrix._43;
				v2.y -= 5.0f;
				
			#ifdef __CLIENT
				// Effect at the end of the ground pound, left hand
				CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1743, XI_SKILL_CIRCLE_DUST ), v2 );
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 9.0f, 9.0f, 9.0f ) );
				
				pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 246, XI_SKILL_MAG_EARTH_ROCKCRASH01 ), v3OldPos );
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
				
				PLAYSND( SND_PC_SKILLD_HITOFPENYA );
			#endif //__CLIENT

			#ifdef __WORLDSERVER
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 228, SI_GEN_BLEEDING ), 10, "OnAttackMelee_BigMuscle" );
				if( bSuccess )
					g_cSkillSystem->DoApplySkill( this, pHitObj, pSkillProp, pAddSkillProp );	
				
				g_xApplyItemEffect->SendDamageAroundPos( &(v3OldPos), AF_GENERIC | AF_CRITICAL , this, OBJTYPE_PLAYER, ITEM_INDEX( 9262, II_WEA_MOB_MONSTER4_ATK2 ), 4.0f );	
			#endif //__WORLDSERVER
				
					
			}
		}
		
		break;
	}
}

void	CMover::OnAttackMelee_Krrr( DWORD dwState, CMover *pHitObj )
{
	int		nItemID = GetActParam( 1 );	// Item id to use

	CModelObject *pModel = (CModelObject *)m_pModel;
	
#ifdef __WORLDSERVER
	UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
	pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
#endif // WorldServer
	
	switch( dwState )
	{
	case OBJSTA_ATK1:	
		{
	#ifdef __WORLDSERVER			
			OnDamage( nItemID, dwState, pHitObj );		
	#endif //__WORLDSERVER			
		}
		break;
	case OBJSTA_ATK2:	
		{
	#ifdef __WORLDSERVER
			int nRandom = xRandom(100);
			if( nRandom <= 50 )
			{
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 301, SI_KRRR_POISON ), 1, "OnSfxHit" );
				if( bSuccess )
				{
					g_cSkillSystem->ApplySkill( this, pHitObj, pSkillProp, pAddSkillProp );
				}
			}
			else
			{
				OnDamage( nItemID, dwState, pHitObj );		
			}
	#endif // WorldServer
		}
		break;
	case OBJSTA_ATK3:		// Strike down with an axe in both hands
		{
		#ifdef __CLIENT
			CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1615, XI_NPCSP1DIRFIRESP ), pHitObj->GetPos() );	// Generate the effect - not created on the server.
			if( pSfx )
				pSfx->SetAngle( -GetAngle() );

			PLAYSND( SND_PC_BOSS_CRASH, &pHitObj->GetPos() );
		#endif //__CLIENT

		#ifdef __WORLDSERVER
			SkillProp *pSkillProp;
			AddSkillProp *pAddSkillProp;
			BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 224, SI_GEN_KNOCK_BACK ), 4, "OnAttackMelee_BigMuscle" );
			if( bSuccess )
				g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );							

			g_xApplyItemEffect->SendDamageAroundPos( &(pHitObj->GetPos()), AF_GENERIC, this, OBJTYPE_PLAYER, ITEM_INDEX( 9261, II_WEA_MOB_MONSTER4_ATK1 ), 7.0f );	
		#endif //__WORLDSERVER
		}
		break;
	case OBJSTA_ATK4:		// Chant a spell, gather the players in one place, then deal area damage
		{
			static D3DXVECTOR3	  vLocal;
			if( m_pActMover->m_nMotionHitCount == 0 )
			{
		#ifdef __CLIENT
				PLAYSND( SND_PC_BOSS_SUMMONS );
		#endif //__CLIENT
				
				AngleToVectorXZ( &vLocal, GetAngle(), 5.0f );	// 5 meters ahead in the strike direction.
				vLocal += GetPos();

				FLOAT fHeight = GetWorld()->GetLandHeight( vLocal.x, vLocal.z );
				vLocal.y = fHeight;
				
		#ifdef __WORLDSERVER
				CPartyQuestProcessor* pProc	= CPartyQuestProcessor::GetInstance();
				CWorld* pWorld	= GetWorld();
				if( pWorld )
				{
					int nId	= pProc->PtInQuestRect( pWorld->GetID(), GetPos() );
					if( nId > -1 )
					{
						PPARTYQUESTELEM pElem	= pProc->GetPartyQuest( nId );
						PPARTYQUESTRECT pRect	= pProc->GetPartyQuestRect( nId );
						if( pElem && pRect )
#ifdef __LAYER_1015
							g_xWSUserManager->ReplaceWorldArea( pElem->idParty, pRect->dwWorldId, pRect->dwWorldId, vLocal.x, vLocal.z, 0.5f, TRUE, GetLayer() );
#else	// __LAYER_1015
							g_xWSUserManager->ReplaceWorldArea( pElem->idParty, pRect->dwWorldId, pRect->dwWorldId, vLocal.x, vLocal.z, 0.5f, TRUE );
#endif	// __LAYER_1015
					}
				}
		#endif //__WORLDSERVER
			}
			else
			if( m_pActMover->m_nMotionHitCount == 1 )		// Stun after about 5 seconds
			{	
		#ifdef __CLIENT
				PLAYSND( SND_PC_BOSS_STUN );
		#endif //__CLIENT
#ifdef __WORLDSERVER
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 302, SI_KRRR_STUNGROUP ), 1, "OnAttackMelee_Krrr" );
				if( bSuccess )
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );	
#endif //__WORLDSERVER
				
			}
			else
			if( m_pActMover->m_nMotionHitCount == 2 )
			{	
#ifdef __CLIENT
				D3DXVECTOR3 v3Pos = vLocal;
				CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 434, XI_SKILL_ELE_MULTI_METEOSHOWER02 ), v3Pos );	// Generate the effect - not created on the server.
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 0.8f, 0.8f, 0.8f ) );
				
				v3Pos.x += ( xRandomF( 12.0f ) + -6.0f );
				pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 434, XI_SKILL_ELE_MULTI_METEOSHOWER02 ), v3Pos );	// Generate the effect - not created on the server.
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 0.8f, 0.8f, 0.8f ) );
				
				v3Pos = vLocal;
				v3Pos.z += ( xRandomF( 12.0f ) + -6.0f );
				pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 434, XI_SKILL_ELE_MULTI_METEOSHOWER02 ), v3Pos );	// Generate the effect - not created on the server.
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 0.8f, 0.8f, 0.8f ) );
				
#endif //__CLIENT
				
			}
			else
			if( m_pActMover->m_nMotionHitCount == 3 )
			{	
		#ifdef __WORLDSERVER
				g_xApplyItemEffect->SendDamageAroundPos( &(pHitObj->GetPos()), AF_GENERIC, this, OBJTYPE_PLAYER, ITEM_INDEX( 9262, II_WEA_MOB_MONSTER4_ATK2 ), 5.0f );	
		#endif //__WORLDSERVER
				
			}
		}
		break;
	}
}

//sun: Meteonyker fire shot!!!
void	CMover::OnAttackMelee_Meteonyker( DWORD dwState, CMover *pHitObj )
{
	int		nItemID = GetActParam( 1 );	// Item id to use

	CModelObject *pModel = (CModelObject *)m_pModel;
	
#ifdef __WORLDSERVER
	UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
	pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
#endif // WorldServer
	
	switch( dwState )
	{
	case OBJSTA_ATK1:
		{
			if( IsValidObj(pHitObj) )
			{
				OnDamage( nItemID, dwState, pHitObj );		
			}
		}
		break;
	case OBJSTA_ATK3:		// Fire a fireball
		{
			if( m_pActMover->m_nMotionHitCount == 0 )
			{
				CMover *pTarget = pHitObj;

				D3DXVECTOR3 vPos;
				CModelObject *pModel = (CModelObject *)m_pModel;
				pModel->GetEventPos( &vPos, 0 );	// Dragon's mouth coordinates.
				D3DXVec3TransformCoord( &vPos, &vPos, GetMatrixWorldPtr() );

				if( IsValidObj(pTarget) )
				{
					OnDamage( nItemID, dwState, pTarget, &pTarget->GetPos() );		// Deal damage centered on the target's coordinates.
					SkillProp *pSkillProp;
					AddSkillProp *pAddSkillProp;
					BOOL bFind	= GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 189, SI_GEN_STUNSINGLE ), 5, "SI_GEN_STUNSINGLE" );
					if( bFind )
					{
						if( xRand() % 2 )
							g_cSkillSystem->DoApplySkill( this, pTarget, pSkillProp, pAddSkillProp , false );
					}

	#ifdef __CLIENT
					CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1616, XI_NPCSP1RANBALL ), vPos, GetId(), pTarget->GetPos(), pTarget->GetId(), -1 );		// Cannonball
					if( pSfx )
					{
						pSfx->SetScale( D3DXVECTOR3(4.0f, 4.0f, 4.0f) );
						{
							FLOAT fAngXZ, fAngH;
							D3DXVECTOR3 vDist = pTarget->GetPos() - vPos;
							xGetDegree( &fAngXZ, &fAngH, vDist );		// Calculate the angle to the target.
							((CSfxAtkStraight *)pSfx)->ShootSfx( fAngXZ, -fAngH, 2.0f, XI_INDEX( 1617, XI_NPCSP1RANBOOM ) );		// Set the flight direction.
						}
					}
	#endif	// __CLIENT
				}
			}
		}
		break;
	case OBJSTA_ATK4:   // Fold and unfold the wings
		{
			if( m_pActMover->m_nMotionHitCount == 0 )
			{
				// Area effect
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 308, SI_GEN_BURN ), 1, "OnAttackMelee_Meteonyker" );
				if( bSuccess )
				{
					D3DXVECTOR3 vPos	= GetPos();
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp, false, FALSE, 10.0F );
					MoverProp* pProp	= GetProp();
					OnDamage( pProp->dwAtk4, OBJSTA_ATK4, NULL, &vPos );
#ifdef __CLIENT
					CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1863, XI_NPCMETEONYKER ), vPos );
#endif	// __CLIENT
				}
			}
		}
		break;
	}
}

void	CMover::OnAttackMelee_Bear( DWORD dwState, CMover *pHitObj )
{
	int		nItemID = GetActParam( 1 );	// Item id to use

	CModelObject *pModel = (CModelObject *)m_pModel;
	
#ifdef __WORLDSERVER
	UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
	pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
#endif // WorldServer
	
	switch( dwState )
	{
	case OBJSTA_ATK1:	
		{
	#ifdef __WORLDSERVER
			SkillProp *pSkillProp;
			AddSkillProp *pAddSkillProp;
			BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 234, SI_GEN_ATKSPELL_RATEGROUP ), 5, "OnAttackMelee_BigMuscle" );
			if( bSuccess )
				g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );			
			
			OnDamage( nItemID, dwState, pHitObj );					
	#endif // WorldServer
		}
		break;
	case OBJSTA_ATK2:	
		{
	#ifdef __WORLDSERVER
			OnDamage( nItemID, dwState, pHitObj );					
	#endif // WorldServer
		}
		break;
	case OBJSTA_ATK3:		
		{
			if( m_pActMover->m_nMotionHitCount == 0 )
			{				
	#ifdef __CLIENT
				CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1743, XI_SKILL_CIRCLE_DUST ), GetPos() );			
				if( pSfx )
					pSfx->SetScale( D3DXVECTOR3( 12.0f, 12.0f, 12.0f ) );
				
				PLAYSND( SND_PC_SKILLD_HITOFPENYA );//, &v2 );
	#endif //__CLIENT 			
				
	#ifdef __WORLDSERVER
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 224, SI_GEN_KNOCK_BACK ), 4, "OnAttackMelee_BigMuscle" );
				if( bSuccess )
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );
	#endif //__WORLDSERVER			
			}
			else
			if( m_pActMover->m_nMotionHitCount == 1 )
			{
	#ifdef __CLIENT
				PLAYSND( SND_PC_BOSS_STUN );
	#endif //__CLIENT
				
	#ifdef __WORLDSERVER
				SkillProp *pSkillProp;
				AddSkillProp *pAddSkillProp;
				BOOL bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 190, SI_GEN_STUNGROUP ), 5, "OnAttackMelee_Bear" );
				if( bSuccess )
					g_cSkillSystem->ApplySkillAround( this, this, OBJTYPE_PLAYER, pSkillProp, pAddSkillProp , false );				
	#endif //__WORLDSERVER			
			}
		}
		break;
	case OBJSTA_ATK4:	
		{	
#ifdef __WORLDSERVER
			SkillProp *pSkillProp;
			AddSkillProp *pAddSkillProp;
			BOOL bSuccess;
	
			// Heal self
			bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 44, SI_ASS_HEAL_HEALING ), 1, "OnAttackMelee_BigMuscle" );
			if( bSuccess )
				g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			//Berserk
			bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 303, SI_MUSHMOOT_BERSERK ), 1, "OnAttackMelee_Bear" );
			if( bSuccess )
				g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			// Wooden Skin
			bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 304, SI_MUSHMOOT_WOODENSKIN ), 1, "OnAttackMelee_Bear" );
			if( bSuccess )
				g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );
			
			//// Strength up
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 49, SI_ASS_CHEER_HEAPUP ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			////Cannon Ball
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 50, SI_ASS_CHEER_CANNONBALL ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			////Mental Sign
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 52, SI_ASS_CHEER_MENTALSIGN ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			////Beef Up
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 53, SI_ASS_CHEER_BEEFUP ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );
			//
			//
			////Cats Reflex
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 115, SI_ASS_CHEER_CATSREFLEX ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			////Accuracy
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 116, SI_ASS_CHEER_ACCURACY ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );

			////Haste
			//bSuccess = GetSkillProp( &pSkillProp, &pAddSkillProp, SKILL_INDEX( 20, SI_ASS_CHEER_HASTE ), 1, "OnAttackMelee_BigMuscle" );
			//if( bSuccess )
			//	g_cSkillSystem->DoApplySkill( this, this, pSkillProp, pAddSkillProp , false );
			

			// The boss monster gradually grows larger.
			D3DXVECTOR3 vScale = GetScale();

			vScale *= 1.3f;

			if( vScale.x < 10.0f && m_dwIndex != OBJECT_INDEX( 1565, MI_GIANTTREEK1 ))
			{
				SetScale( vScale );
				g_xWSUserManager->AddSetScale( this, (vScale.x / m_pModel->m_pModelElem->m_fScale)  );
			}
			
#endif //__WORLDSERVER			
		}
		break;
	}
}
// Part that applies damage. - Depending on the attack type, it may be called several times per hit point.
// pHitObj: target to receive damage. If NULL, deal damage centered on the vDamagePos coordinates.
BOOL	CMover::OnDamage( int nItemID, DWORD dwState, CMover *pHitObj, const D3DXVECTOR3 *pvDamagePos, DWORD dwAtkFlag )
{
	int nParam = 0x01;		//sun

	if( IsPlayer() && IsDualWeapon() )		// Dual-wield mode?
	{
		if( dwAtkFlag & AF_GENERIC )	// If a basic attack
		{
			switch( dwState )
			{
			case OBJSTA_ATK1:	nParam |= 0x01;		break; // Right hand
			case OBJSTA_ATK2:	nParam |= 0x02;		break; // Left hand
			case OBJSTA_ATK3:	nParam |= 0x01;		break; // Right hand
			case OBJSTA_ATK4:	nParam |= 0x03;		break; // Both hands
			case OBJSTA_ATK5:	nParam |= 0x03;		break; // Both hands
			}
		}
	}


#if defined(__CLIENT)
	if( IsValidObj(pHitObj) )
	{
		CModelObject* pHitModel = (CModelObject*)pHitObj->m_pModel;
		if( pHitModel )
		{
			D3DXVECTOR3 vDir;
			pHitModel->m_SparkInfo.m_bUsed = TRUE;
			pHitModel->m_SparkInfo.m_v3Color.x = 2.0f;
			pHitModel->m_SparkInfo.m_v3Color.y = 2.0f;
			pHitModel->m_SparkInfo.m_v3Color.z = 2.0f;
			pHitModel->m_SparkInfo.m_nCnt = 0;
			pHitModel->m_SparkInfo.m_fLerp= 1.0f;

			vDir = pHitObj->GetPos() - GetPos();
			D3DXVec3Normalize( &pHitModel->m_SparkInfo.m_v3SparkDir, &vDir );
		}
	}
#endif //defined(__CLIENT) 
	
	int	nDamage = 0;
	if( IsPlayer() )
	{
		// Player
		nDamage = pHitObj->m_pActMover->SendDamage( dwAtkFlag, GetId(), nParam );
	}
	else
	{
		// Monster
		PT_ITEM_SPEC pItemProp = g_xSpecManager->GetSpecItem( nItemID );
		if( pItemProp )
		{
			if( pItemProp->dwSpellRegion == SRO_AROUND )
			{
				int nType = OBJTYPE_PLAYER;		// Damage players only.
				if( pHitObj )
				{
					if( dwAtkFlag == AF_MAGICSKILL )
					{
						pHitObj->SendDamageAround( dwAtkFlag, this, nType, nItemID, (float)pItemProp->_dwSkillRange, 1.0f, 1.0f );
					}
					else
					{
#ifdef __WORLDSERVER
						g_xApplyItemEffect->SendDamageAroundTarget( dwAtkFlag, this, pHitObj, nType, nItemID, (float)pItemProp->_dwSkillRange, 1.0f );
#endif // __WORLDSERVER
					}
				}
				else
				{
					if( dwAtkFlag == AF_MAGICSKILL )
					{
						GetWorld()->SendDamageAround( pvDamagePos, dwAtkFlag, this, nType, nItemID, (float)pItemProp->_dwSkillRange );
					}
					else
					{
#ifdef __WORLDSERVER
						g_xApplyItemEffect->SendDamageAroundPos( pvDamagePos, dwAtkFlag, this, nType, nItemID, (float)pItemProp->_dwSkillRange );
#endif // __WORLDSERVER
					}
				}
			} else
			{
				if( pHitObj )
					nDamage = pHitObj->m_pActMover->SendDamage( dwAtkFlag, GetId(), 1 );
			}
		} else
		{
			if( pHitObj )
				nDamage = pHitObj->m_pActMover->SendDamage( dwAtkFlag, GetId(), 1 );
		}
	}


 #ifdef __WORLDSERVER
	if( nDamage > 0 )		// THIS attacked and succeeded in dealing damage
	{
		if( pHitObj->m_pActMover->GetState() & OBJSTA_ATK_MELEESKILL )	// The one being hit was in a skill motion.
		{
			DWORD dwSkill = pHitObj->GetActParam(0);		// Skill currently in use. dwSkill
			if( dwSkill == SKILL_INDEX( 14, SI_MER_ONE_REFLEXHIT ) )			// Was hit while using the Reflex Hit skill.
			{
				pHitObj->m_nReflexDmg += nDamage;			// Reflex damage accumulates.
			}
		}

		////< Add aggro >
		////When a monster hits a PC for the first time
		//if( IsMonster() == TRUE && m_nFirstHitObjID == NULL_ID )	
		//{
		//	FLAggro::SumFirstTargetAggro( *this, pHitObj->GetId() );	
		//	m_nFirstHitObjID			= pHitObj->GetId();			
		//}
		////When a PC hits a Monster
		//else if( IsPlayer() == TRUE && pHitObj->IsMonster() )					
		//{
		//	if( m_nFirstAttackerObjID == NULL_ID )						//PC first hits a Monster
		//	{
		//		FLAggro::SumFirstAttackerAggro( *pHitObj, GetId() );
		//		m_nFirstHitObjID		= pHitObj->GetId();					
		//	}
		//	else														
		//	{
		//		FLAggro::SumAttackAggro( *pHitObj, this->GetId(), nDamage );
		//	}
		//}
	}
 #endif
	return nDamage > 0;
}

//
// Handler called at the hit point of a normal attack.
BOOL	CMover::OnAttackMelee( DWORD dwState, CMover *pHitObj )
{
//  	if( GetAct() != OBJACT_MELEE_ATTACK ) {
//  		return FALSE;
//  	}

//	CModelObject	*pModel = (CModelObject *)m_pModel;
	int		nItemID = GetActParam( 1 );	// Item id to use

#ifdef __WORLDSERVER
	PostAIMsg( AIMSG_ATTACK_MELEE );
#endif
	
 	if( m_dwIndex == OBJECT_INDEX( 164, MI_CLOCKWORK1 ) )	// Effect when hitting, in the case of Clockworks.
	{
		OnAttackMelee_ClockWorks( dwState, pHitObj );
		return TRUE;
	}
	
	if( m_dwIndex == OBJECT_INDEX( 165, MI_BIGMUSCLE ) )	// Effect when hitting, in the case of Big Muscle.
	{
		OnAttackMelee_BigMuscle( dwState, pHitObj );
		m_pActMover->m_nMotionHitCount++;		
		return TRUE;
	}

	if( m_dwIndex == OBJECT_INDEX( 166, MI_KRRR ) || m_dwIndex == OBJECT_INDEX( 1554, MI_KRRR2 ) )	// Effect when hitting, in the case of Krrr.
	{
		OnAttackMelee_Krrr( dwState, pHitObj );
		m_pActMover->m_nMotionHitCount++;		
		return TRUE;
	}	

	if( m_dwIndex == OBJECT_INDEX( 167, MI_MUSHMOOT ) || m_dwIndex == OBJECT_INDEX( 1552, MI_MUSHMOOT2 ) || m_dwIndex == OBJECT_INDEX( 1565, MI_GIANTTREEK1 ))	// Effect when hitting, in the case of Mushmoot.
	{
		OnAttackMelee_Bear( dwState, pHitObj );
		m_pActMover->m_nMotionHitCount++;		
		return TRUE;
	}	

//sun: Meteonyker fire shot!!!
	if( m_dwIndex == OBJECT_INDEX( 715, MI_DU_METEONYKER ) || m_dwIndex == OBJECT_INDEX( 753, MI_DU_METEONYKER2 ) || m_dwIndex == OBJECT_INDEX( 754, MI_DU_METEONYKER3 ) ||
		m_dwIndex == OBJECT_INDEX( 755, MI_DU_METEONYKER4 ) || m_dwIndex == OBJECT_INDEX( 1548, MI_DU_METEONYKER5 ) )
	{
		OnAttackMelee_Meteonyker( dwState, pHitObj );
		m_pActMover->m_nMotionHitCount++;		
		return TRUE;
	}

#ifdef __WORLDSERVER
//sun: 12, // __MONSTER_SKILL
	if( IsNPC() && CMonsterSkill::GetInstance()->ApplySkill( this, pHitObj, ATK_MELEE ) )
	{
		//m_pActMover->m_nMotionHitCount++;
		return TRUE;
	}
#endif // __WORLDSERVER

	BOOL bSuccess = FALSE;
	BOOL bDamage = TRUE;

#ifdef __WORLDSERVER
	if( IsNPC() && pHitObj->IsPlayer() && pHitObj->IsRangeObj( this, 10.0f ) == FALSE )		// Added because of cases of dying twice. Mob->user: no hit when 10 meters or more away.
		bDamage = FALSE;
#endif
	if( bDamage )
	{
		const DWORD attackFlag = GetAct() == OBJACT_MELEE_ATTACK ? GetActParam( 3 ) : AF_MISS;
		bSuccess = OnDamage( nItemID, dwState, pHitObj, NULL, attackFlag );	// Deal damage.
	}

#ifdef __WORLDSERVER
	if( _GetContentState( CT_NEWUI_19 ) == CS_VER1 && IsPlayer() == TRUE && bSuccess == TRUE )
	{
		if( dwState == OBJSTA_ATK1 && ((FLWSUser*)this)->m_playTaskBar.m_nActionPoint < 100 )	// On the 2nd hit, action points go up.
		{
			((FLWSUser*)this)->m_playTaskBar.m_nActionPoint++;
		}
	}
#endif	// worldserver

#ifdef __CLIENT
	CModelObject	*pModel = (CModelObject *)m_pModel;
	if( bSuccess )		// If the hit succeeded, play the hit sound.
	{
		if( _GetContentState( CT_NEWUI_19 ) == CS_VER1 && CMover::GetActiveMover() == this )
		{
			if( dwState == OBJSTA_ATK1 && g_WndMng.m_pWndTaskBar->m_nActionPoint < 100 )	// On the 2nd hit, action points go up.
			{
				g_WndMng.m_pWndTaskBar->m_nActionPoint++;
			}
		}
		//  Players have a different hit sound depending on the weapon held.
		PT_ITEM_SPEC pItemProp = GetActiveHandItemProp();
		if( pItemProp )
		{
			PLAYSND( pItemProp->dwSndAttack1, &GetPos() );
		}
		
		if( IsPlayer() )
		{
			pModel->m_nPause = 5;	// Freeze frame
		}
		else
		{
			pModel->m_nPause = 0;	// Monsters do not stop
			pHitObj->m_pModel->m_nPause = 0;
		}

#if defined(__CLIENT)
		{
			if( IsValidObj( pHitObj ) )
			{
				pModel->m_SparkInfo.m_bUsed  = TRUE;
				pModel->m_SparkInfo.m_v3Color.x = 2.0f;
				pModel->m_SparkInfo.m_v3Color.y = 2.0f;
				pModel->m_SparkInfo.m_v3Color.z = 2.0f;
				pModel->m_SparkInfo.m_nCnt = 0;
				pModel->m_SparkInfo.m_fLerp= 1.0f;
				
				D3DXVECTOR3 vDir = GetPos() - pHitObj->GetPos();
				D3DXVec3Normalize( &pModel->m_SparkInfo.m_v3SparkDir, &vDir );
			}
		}
#endif //defined(__CLIENT)
		
		
	}
#endif // client
	
	
	return TRUE;
}

//
//
// Called continuously from after the hit point until the end.
BOOL	CMover::OnAttackMeleeContinue( DWORD dwState )
{
	int		nItemID = GetActParam( 1 );	// Item id to use

	if( m_dwIndex == OBJECT_INDEX( 164, MI_CLOCKWORK1 ) )	// Effect when hitting, in the case of Clockworks.
	{
	#ifdef __WORLDSERVER
		UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
		CModelObject *pModel = (CModelObject *)m_pModel;
		pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
	#endif // WorldServer

		switch( dwState )
		{
		case OBJSTA_ATK3:
			{
				D3DXVECTOR3 v1, v2;
				CModelObject *pModel = (CModelObject *)m_pModel;
				pModel->GetEventPos( &v1, 2 );		// Where the laser comes out.
				D3DXVec3TransformCoord( &v1, &v1, GetMatrixWorldPtr() );	// Convert to world space.
				
				v2 = D3DXVECTOR3( 0, 0, 40.0f );
				D3DXVec3TransformCoord( &v2, &v2, pModel->GetMatrixBone(6) );	// 6 is the head.  Calculate the position of point v2 from the head.
				D3DXVec3TransformCoord( &v2, &v2, GetMatrixWorldPtr() );	// Convert to world space.
				
		#ifdef __CLIENT
				extern CPartsLaser g_Laser;
				g_Laser.SetPos( v1, v2, 0.5f );
		#endif

		#ifdef __CLIENT
				if( (m_pActMover->m_nCount & 1) == 0 )
		#else				
				if( (m_pActMover->m_nCount & 3) == 0 )
		#endif
				{
					CWorld *pWorld = GetWorld();
					D3DXVECTOR3 vOut;
					if( pWorld->IntersectObjLine( &vOut, v1, v2, FALSE, TRUE, FALSE ) )
					{
						OnDamage( nItemID, dwState, NULL, &vOut );		// Deal damage at the position where the effect bursts.

					#ifdef __CLIENT
						CSfx *pSfx = CreateSfx( D3DDEVICE, XI_INDEX( 1618, XI_NPCSP1RANSPARK ), vOut );
						if( pSfx )
							pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
					#endif // __CLIENT
					}
						
				}
			}
			break;
		}
	}
//sun: Meteonyker fire shot!!!
	else
	if( m_dwIndex == OBJECT_INDEX( 715, MI_DU_METEONYKER ) || m_dwIndex == OBJECT_INDEX( 753, MI_DU_METEONYKER2 ) || m_dwIndex == OBJECT_INDEX( 754, MI_DU_METEONYKER3 ) ||
		m_dwIndex == OBJECT_INDEX( 755, MI_DU_METEONYKER4 ) || m_dwIndex == OBJECT_INDEX( 1548, MI_DU_METEONYKER5 ) )
	{
	#ifdef __WORLDSERVER
		UpdateMatrix();		// To handle damage from a specific part of the body, the matrix must also be updated on the server.
		CModelObject *pModel = (CModelObject *)m_pModel;
		pModel->UpdateMatrixBone();		// The server does not do bone animation, so when GetEventPos() is needed, an update must be done.
	#endif // WorldServer

		switch( dwState )
		{
			case OBJSTA_ATK2:
			{
				if( m_pActMover->m_nMotionHitCount == 1 )
				{
					D3DXVECTOR3 v1, v2, v3;
					CModelObject *pModel = (CModelObject *)m_pModel;
					pModel->GetEventPos( &v1, 0 );		// Where the laser comes out.
					pModel->GetEventPos( &v3, 1 );		// Where the laser comes out.
					D3DXVec3TransformCoord( &v1, &v1, GetMatrixWorldPtr() );	// Convert to world space.
					D3DXVec3TransformCoord( &v3, &v3, GetMatrixWorldPtr() );	// Convert to world space.

					v2 = D3DXVECTOR3( 0, 0, 40.0f );
					D3DXVec3TransformCoord( &v2, &v2, pModel->GetMatrixBone(6) );	// 6 is the head.  Calculate the position of point v2 from the head.
					D3DXVec3TransformCoord( &v2, &v2, GetMatrixWorldPtr() );	// Convert to world space.
					
			#ifdef __CLIENT
					D3DXVECTOR3 vDir = v3 - v1;
					D3DXVec3Normalize( &vDir, &vDir );
					D3DXVECTOR3 vTemp;
					D3DXVECTOR3 vScal = D3DXVECTOR3( 0.3f, 0.3f, 0.3f );
					D3DXVECTOR3 vModelScal = GetScale();

					vScal.x *= vModelScal.x;
					vScal.y *= vModelScal.y;
					vScal.z *= vModelScal.z;

					for( int i = 0; i < 2; i ++ )
					{
						vTemp = vDir * (xRandomF( 0.2f ) + 0.1f );
						vTemp *= 0.8f;
						vTemp.y -= (xRandomF( 0.05f ) + 0.01f );
						
						extern CPartsFireDragon	g_FireDragon;
						g_FireDragon.Create( D3DDEVICE, v1, XI_INDEX( 1753, XI_NAT_FIRE01_ADV ), vScal, vTemp );
					}

			#endif

			#ifdef __CLIENT
					if( (m_pActMover->m_nCount & 1) == 0 )
			#else				
					if( (m_pActMover->m_nCount & 3) == 0 )
			#endif
					{
//						CWorld *pWorld = GetWorld();
						D3DXVECTOR3 vOut	= GetPos();
//						if( pWorld->IntersectObjLine( &vOut, v1, v2, FALSE, TRUE, FALSE ) )
						{
							OnDamage( nItemID, dwState, NULL, &vOut );		// Deal damage at the position where the effect bursts.
	/*
						#ifdef __CLIENT
							CSfx *pSfx = CreateSfx( D3DDEVICE,  XI_NPCSP1RANSPARK, vOut );
							if( pSfx )
								pSfx->SetScale( D3DXVECTOR3( 2.0f, 2.0f, 2.0f ) );
						#endif // __CLIENT
	*/
						}
							
					}
				}
				break;
			}
		}
	}

	return TRUE;
}

// Called at the hit part of a monster's special attack
BOOL	CMover::OnAttackSP()
{
	int		idTarget = GetActParam( 0 );		
	int		nItemID = GetActParam( 1 );	// Item id to use
	
	CMover* pHit = prj.GetMover( idTarget );	// Get the target's pointer.
	if( IsInvalidObj(pHit) )	return FALSE;		// It existed when clicked but was deleted before firing.

	PT_ITEM_SPEC pItemProp;
	if( nItemID == NULL_ID || nItemID == 0 )	
		pItemProp = GetActiveHandItemProp();	// In this case, just the weapon in hand (or the default item)
	else
		pItemProp = g_xSpecManager->GetSpecItem( nItemID );	// If an item was specified directly, attack with that (mainly used by monsters)

	if( pItemProp == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "No itemProp for %s. %d" ), m_szName, nItemID );
		return FALSE;
	}

	if( pItemProp->dwSpellRegion == SRO_AROUND )
	{
#ifdef __WORLDSERVER
		g_xApplyItemEffect->SendDamageAroundTarget( AF_GENERIC, this, this, OBJTYPE_PLAYER, nItemID, (float)( pItemProp->_dwSkillRange ), 0.0f );
#endif // __WORLDSERVER
	}
	else
	{
#ifdef __CLIENT
		if( pHit->IsLive() )
			pHit->m_pActMover->SendDamage( AF_MONSTER_SP_CLIENT, GetId(), (nItemID << 16) );	// 09_12_21 Monster special attack
#else
		if( pHit->IsLive() )
			pHit->m_pActMover->SendDamage( AF_GENERIC, GetId(), (nItemID << 16) );	// Direct attack style.
#endif
	}

	return TRUE;
}                                                         

//
//	Called when the character has fallen from a high place
//
void	CMover::OnActDrop()
{
#ifdef __WORLDSERVER
	if( m_pActMover->GetDmgState() & OBJSTA_DMG_FLY_ALL )		// Better not to do this during damage flying.
		return;

	if( FALSE == IsPlayer() )
	{
		if( GetSpeedFactor() < 1.9F	//sun: 9,	//__AI_0509
			&& m_dwAIInterface != AII_PET
			)
		{
			ClearDestPos();
			SendActMsg( OBJMSG_STAND );
			g_xWSUserManager->AddMoverBehavior( this );
		}
	}
#else	// __WORLDSERVER
	/*
	if( IsActiveMover() )
	{
		ClearDest();
		SendActMsg( OBJMSG_STOP );
		g_DPlay.SendPlayerBehavior();
	}
	*/
#endif	// not __WORLDSERVER
}

void	CMover::OnActCollision()
{
#ifdef __WORLDSERVER
	if( FALSE == IsPlayer() )
	{
		//sun: 9, //__AI_0509 
		if( GetSpeedFactor() < 1.9F && m_dwAIInterface != AII_PET )
		{
			ClearDest();
			SendActMsg( OBJMSG_STAND );
			g_xWSUserManager->AddMoverBehavior( this );
			PostAIMsg( AIMSG_COLLISION );
		}
	}
#else	// __WORLDSERVER
	if( TRUE == IsActiveMover() )
	{
		//ClearDest();
		//SendActMsg( OBJMSG_STAND );
		CWndWorld* pWndWorld	= (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
		if( pWndWorld )
		{
			pWndWorld->m_bLButtonDown	= FALSE;
		}

		//gmpbigsun( 20120116 ): cancel action slot when stuck on an obstacle
		/*
		if( CS_VER2 == _GetContentState( CT_NEWUI_19 ) )
		{
			if( g_WndMng.m_pWndTaskBar )
				g_WndMng.m_pWndTaskBar->OnCancelSkill();
		}
		*/
	}
#endif	// __WORLDSERVER
}

// When the melee skill motion ends.
void	CMover::OnActEndMeleeSkill()
{
	ClearActParam();			// Clear action state
	m_dwFlag &= (~MVRF_SKILL);
#ifdef __WORLDSERVER
	if( IsPlayer() )
	{
		if( ((FLWSUser *)this)->m_playTaskBar.m_nUsedSkillQueue != SKILL_QUEUE_NONE )
		{
			((FLWSUser *)this)->m_playTaskBar.SetNextSkill( (FLWSUser *)this );
		}
	}
#endif 

}

// When the magic skill motion ends.
void	CMover::OnActEndMagicSkill()
{
	ClearActParam();			// Clear action state
	m_dwFlag &= (~MVRF_SKILL);
 #ifdef __WORLDSERVER
	if( IsPlayer() )
	{
		if( ((FLWSUser *)this)->m_playTaskBar.m_nUsedSkillQueue != SKILL_QUEUE_NONE )
		{
			((FLWSUser *)this)->m_playTaskBar.SetNextSkill( (FLWSUser *)this );
		}
	}
 #endif 
}

// The moment the landing (JUMP4) flag disappears.
void	CMover::OnActEndJump4()
{
	if( FALSE == IsEmptyDestPos() )
		SetDestPos( GetDestPos(), m_bForward, FALSE );

	if( m_dwIndex == OBJECT_INDEX( 164, MI_CLOCKWORK1 ) )
	{
		SendActMsg( OBJMSG_APPEAR );
	}
}

// Occurs at the moment of landing.
void	CMover::OnActLanding()
{
#ifdef __CLIENT	
	if( m_dwIndex == OBJECT_INDEX( 164, MI_CLOCKWORK1 ) )
	{
		GetWorld()->m_pCamera->SetQuake( 60, 1.0f );		// When the boss lands, the ground shakes.
	}
#endif
}

// Occurs at the moment of moving forward.
void	CMover::OnActFMove()
{
#ifdef __WORLDSERVER
	PostAIMsg( AIMSG_BEGINMOVE );
#endif
}

// When landing on an Interact object.
// pIAObj: which IA object was landed on.
// vPos: coordinates of this that landed.
void	CMover::OnActIALanding( CObj *pIAObj, const D3DXVECTOR3 &/*vPos*/ )
{
	if( pIAObj->GetType() != OT_SHIP )	
		return;
	CShip *pIA = (CShip *)pIAObj;

	CObj *pOldIA = GetIAObjLink();
	SetIAObjLink( pIA );
	
	if( IsActiveMover() )
	{
		if( pIA != pOldIA )	// It is updated continuously even while walking, so it need not be sent every time.
		{
#ifdef __CLIENT			
			D3DXVECTOR3 vLocal = GetPos() - pIA->GetPos();		// Extract the relative coordinates from the IA object.
			g_DPlay.SendLocalPosFromIA( vLocal, pIA->GetId() );				// Send relative coordinates to the server
			FLTRACE_LOG( PROGRAM_NAME, _T( "SendLocalPosFromIA" ) );
#endif //__CLIENT
		}
	}

}

/*
int		CMover::OnActCollecting() 
{ 
#ifdef __CLIENT
	if( (m_dwFlag & MVRF_COLLECT) == 0 )
	{
		SkillProp *pHandProp = GetActiveHandItemProp();
		if( pHandProp->dwSfxObj2 != NULL_ID )
		{
			D3DXVECTOR3 vSrc, vLocal = D3DXVECTOR3(0, 0.5f, 0);
			((CModelObject *)m_pModel)->GetForcePos( &vLocal, 0, PARTS_RWEAPON, GetMatrixWorld() );
			vSrc = vLocal;
			CSfx *pSfx = CreateSfx( D3DDEVICE, pHandProp->dwSfxObj2, vSrc, GetId(), D3DXVECTOR3(0,0,0), NULL_ID, -1 );
			if( pSfx )
			{
				pSfx->SetAngle( -GetAngle() + 90.0f );
				m_dwFlag |= MVRF_COLLECT;		// SFX was created.
			}
		}
	}
#endif // Client
	return 0; 
}				
*/

// When an attack has just started (normal/skill/wand, etc.)
void	CMover::OnAttackStart( CMover * /*pTarget*/, OBJMSG /*dwMsg*/ )
{
}

// If this has invisibility applied, release it.
void	CMover::RemoveInvisible()
{
#ifdef __WORLDSERVER
	if( GetAdjParam( DST_CHRSTATE ) & CHS_INVISIBILITY )		// Invisible state.
	{
		ResetDestParam( DST_CHRSTATE, CHS_INVISIBILITY, TRUE );
	}

	RemoveBuff( BUFF_SKILL, SKILL_INDEX( 193, SI_ACR_SUP_DARKILLUSION ) );		// Release.
#endif // __WORLDSERVER
}


// Determine whether pItem can be looted.
#ifdef __WORLDSERVER
BOOL CMover::IsLoot( CItem *pItem, BOOL bPet )
{
	BOOL bTake	= FALSE;
	
	if( pItem->IsDelete() || ( pItem->m_idHolder != 0 && pItem->m_idHolder != m_idPlayer ) )
	{
		return bTake;
	}

	if( pItem->m_idOwn != NULL_ID )		// When the item has an owner
	{
		// Item that fell normally.
		CMover *pOther = prj.GetMover( pItem->m_idOwn );		// Person with authority to pick up pItem. (e.g. the last hit)
		if( IsValidObj(pOther) )
		{
			if( m_idparty && (pOther->m_idparty == m_idparty) )		// If there is a party and they are in the same party as me, they can pick it up~~~ lol
				bTake = TRUE;
		} else
			bTake = TRUE;		// If idOwn is Invalid, anyone can pick it up.
		
		if( pItem->m_idOwn == GetId() )		// The item's owner can pick it up.
			bTake = TRUE;
		
	} else
		bTake = TRUE;	// If there is no owner, anyone can pick it up.

	DWORD dwTime	= g_tmCurrent;
#ifdef __EVENT_MONSTER
	DWORD dwMonsterId = pItem->m_IdEventMonster;
	if( dwMonsterId != NULL_ID && CEventMonster::GetInstance()->SetEventMonster( dwMonsterId ) )
	{
		DWORD dwLootTime = CEventMonster::GetInstance()->GetLootTime();
		if( (dwTime - pItem->m_dwDropTime) >= (DWORD)( SEC(dwLootTime) ) )
			bTake = TRUE;
		
		if( bPet && !CEventMonster::GetInstance()->IsPetAble() )
			bTake = FALSE;
	}
	else
#endif // __EVENT_MONSTER
//sun: 9th addition
	if( (dwTime - pItem->m_dwDropTime) >= SEC(7) )	// After 7 seconds, anyone can pick it up.
		bTake = TRUE;

	// Pets cannot pick up respawned items.
	if( bPet && bTake )
	{
		if( 0 < ((CCtrl*)pItem)->m_lRespawn )
			bTake = FALSE;
		// Inventory is full, so the item cannot be acquired
		FLItemElem* pItemElem	= (FLItemElem*)pItem->m_pItemBase;
		PT_ITEM_SPEC pItemProp		= pItemElem->GetProp();
		if( pItemProp->dwItemKind3 != IK3_GOLD && m_Inventory.IsFull( pItemElem, pItemElem->m_nItemNum ) )
			bTake	= FALSE;
	}

	return bTake;
}
#endif // WorldServer

// Sub of DoLoot - handling when picking up an item dropped by a mob while solo
BOOL CMover::SubLootDropMobSingle( CItem *pItem )
{
	BOOL bSuccess = TRUE;
#ifdef __WORLDSERVER	
	FLItemBase* pItemBase = pItem->m_pItemBase;
	bSuccess	= CreateItem( pItemBase );
	
	if( IsPlayer() && pItemBase->GetProp() != NULL )
	{
		if( bSuccess )
		{
			((FLWSUser*)this)->AddDefinedText( TID_GAME_REAPITEM, "\"%s\"", pItemBase->GetProp()->szName );

			//if( IsLootSendText( pItemBase->GetProp() ) )
			//	((FLWSUser*)this)->AddChatText( TID_GAME_REAPITEM, "\"%s\"", pItemBase->GetProp()->szName );									
			
		}
		else
			((FLWSUser*)this)->AddDefinedText( TID_GAME_LACKSPACE );
	}
	
	if( ( (FLItemElem*)pItemBase )->IsLogable() && bSuccess )
	{
		switch( pItemBase->GetProp()->dwItemKind2 ) 
		{
		case IK2_FOOD:
		case IK2_MAGIC:
		case IK2_POTION:
		case IK2_REFRESHER:
			{
				if( ( (FLItemElem*)pItemBase )->m_nItemNum > 9 )
				{
					LogItemInfo aLogItem;
					//aLogItem.Action = "R";
					//aLogItem.SendName = "GROUND";
					//aLogItem.RecvName = GetName();
					FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
					FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
					FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), GetName() );
					aLogItem.WorldId = GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = GetGold();
					g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				}
				break;
			}
		default:
			{
				LogItemInfo aLogItem;
				//aLogItem.Action = "R";
				//aLogItem.SendName = "GROUND";
				//aLogItem.RecvName = GetName();

				FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
				FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
				FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), GetName() );

				aLogItem.WorldId = GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = GetGold();
				g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				break;
			}
		}
	}

#endif // WorldServer
	return bSuccess;
} // SubLootDropMobSingle

// Sub of DoLoot - handling when picking up an item dropped by a mob when there is a party
BOOL CMover::SubLootDropMobParty( CItem *pItem, CParty *pParty )
{
	BOOL bSuccess = TRUE;;
#ifdef __WORLDSERVER
	
	int	nMaxListMember = 0;
	FLWSUser* pMember	= NULL;
	FLWSUser* pGetUser = NULL;
//	float fDist;
	D3DXVECTOR3	vDist;
	FLItemBase* pItemBase = pItem->m_pItemBase;
	
	// Select only the members within the radius of the item picker.
	//mem_set( pListMember, 0, sizeof(pListMember) );
	FLWSUser *pListMember[ 8 ] = { 0 };
	for( int i = 0; i < pParty->m_nSizeofMember; i++ )
	{
		pMember		= g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
//		if( IsValidObj( (CObj*)pMember ) )
		// 12-3 (Kang): Item acquisition must be limited to users in the same map within a certain radius.
		/*  
		if( IsValidObj( (CObj*)pMember ) && GetWorld() == pMember->GetWorld() )
		{
			vDist = pMember->GetPos() - GetPos();
			fDist = D3DXVec3LengthSq( &vDist );		// Distance between the item picker and the member.
			if( fDist < 32.0f * 32.0f )		// If less than xx meters
			{
				pListMember[ nMaxListMember++ ] = pMember;
			}
		}
		*/ //2009.01.21 // Added layer to the radius check
		if( IsValidArea( pMember, 32.0f ) )
			pListMember[ nMaxListMember++ ] = pMember;
	}

	if( nMaxListMember == 0 )
	{
		pGetUser	= (FLWSUser*)this;
	}
	else
	{
		switch( pParty->m_nTroupeShareItem )
		{
		case 1 :	// Round-robin distribution

			{
				for( int i = 0 ; i < nMaxListMember ; i++ )
				{
					if( pParty->m_nGetItemPlayerId == pListMember[i]->m_idPlayer )
					{
						if( i + 1 >= nMaxListMember )
						{
							pGetUser = pListMember[0];
							break;												
						}
						else
						{
							pGetUser = pListMember[ i+1 ];
							break;
						}
					}
				}
				
				if( pGetUser == NULL )
				{
					pGetUser = pListMember[0];
				}
			}
			break;
		case 2 :	// Manual distribution: everything goes to the leader
			{
				if( pParty->IsLeader( pListMember[0]->m_idPlayer ) )
				{
					pGetUser = pListMember[0];
				}
				else
				{
					pGetUser = (FLWSUser*)this;
				}
			}
			break;
		case 3 :	// Random distribution: goes to a random member
			{
				DWORD dwRand = xRandom( nMaxListMember );
				pGetUser = pListMember[dwRand];
			}
			break;
		default:	// Default game distribution

			{
				pGetUser = (FLWSUser*)this; 
			}
			break;
		}	// switch
	}	
	pParty->m_nGetItemPlayerId = pGetUser->m_idPlayer;

	bSuccess	= pGetUser->CreateItem( pItemBase );

	for( int i = 0; i < nMaxListMember; i++ )
	{
		pMember = pListMember[i];
		if( TRUE == pMember->IsPlayer() && pItemBase->GetProp() != NULL )
		{
			if( bSuccess )
			{
				if( pMember->m_idPlayer != pGetUser->m_idPlayer )
				{
					if( g_xFlyffConfig->GetMainLanguage() == LANG_TWN || g_xFlyffConfig->GetMainLanguage() == LANG_JAP || g_xFlyffConfig->GetMainLanguage() == LANG_HK )
						( (FLWSUser*)pMember )->AddDefinedText( TID_GAME_TROUPEREAPITEM, "\"%s\" \"%s\"", pGetUser->GetName(), pItemBase->GetProp()->szName );
					else
					{
						if( g_xFlyffConfig->GetMainLanguage() == LANG_THA )
							( (FLWSUser*)pMember )->AddDefinedText( TID_GAME_REAPITEM_THA, "\"%s\" \"%s\"", pGetUser->GetName(), pItemBase->GetProp()->szName );
						else
							( (FLWSUser*)pMember )->AddDefinedText( TID_GAME_REAPITEM, "\"%s%s %s\"", pGetUser->GetName(), prj.GetText(TID_GAME_FROM2), pItemBase->GetProp()->szName );
					}
				}
				else
				{
					( (FLWSUser*)pGetUser )->AddDefinedText( TID_GAME_REAPITEM, "\"%s\"", pItemBase->GetProp()->szName );
				}
			}
			else
			{
				// CreateItem failed: Full
				if( pGetUser == pMember )
					( (FLWSUser*)pGetUser )->AddDefinedText( TID_GAME_LACKSPACE );
			}
		}									
	}
	
	if( ( (FLItemElem*)pItemBase )->IsLogable() && bSuccess )
	{
		switch( pItemBase->GetProp()->dwItemKind2 ) 
		{
		case IK2_FOOD:
		case IK2_MAGIC:
		case IK2_POTION:
		case IK2_REFRESHER:
			{
				if( ( ( (FLItemElem*)pItemBase )->m_nItemNum ) > 9 )
				{
					LogItemInfo aLogItem;
					//aLogItem.Action = "R";
					//aLogItem.SendName = "GROUND";
					//aLogItem.RecvName = pGetUser->GetName();
					FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
					FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
					FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), pGetUser->GetName() );
					aLogItem.WorldId = pGetUser->GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = pGetUser->GetGold();
					g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				}
				break;
			}
		default:
			{
				LogItemInfo aLogItem;
				//aLogItem.Action = "R";
				//aLogItem.SendName = "GROUND";
				//aLogItem.RecvName = pGetUser->GetName();
				FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
				FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
				FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), pGetUser->GetName() );
				aLogItem.WorldId = pGetUser->GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = pGetUser->GetGold();
				g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				break;
			}
		}
	}
#endif // __WORLDSERVER
	return bSuccess;
} // SubLootDropMobParty

//
//
// Sub of DoLoot - looting of items dropped by a mob...
BOOL CMover::SubLootDropMob( CItem *pItem )
{
	BOOL bSuccess = TRUE;
#ifdef __WORLDSERVER
	CParty *pParty	= g_PartyMng.GetParty( m_idparty );
	if( pParty && pParty->IsMember( m_idPlayer )  )	// There is a party, so it must follow the experience distribution
	{
		// Looting handling when there is a party.
		bSuccess = SubLootDropMobParty( pItem, pParty );
	}
	else // When there is no party~
	{
		bSuccess = SubLootDropMobSingle( pItem );
	}
#endif	// __WORLDSERVER

	return bSuccess;
}

// Sub of DoLoot - looting of items NOT dropped by a mob!
BOOL CMover::SubLootDropNotMob( CItem *pItem )
{
	BOOL bSuccess = TRUE;
#ifdef __WORLDSERVER
	FLItemBase* pItemBase = pItem->m_pItemBase;
	
	bSuccess	= CreateItem( pItemBase );
	if( TRUE == IsPlayer() && pItemBase->GetProp() != NULL )
	{
		if( bSuccess )
		{
			((FLWSUser*)this)->AddDefinedText( TID_GAME_REAPITEM, "\"%s\"", pItemBase->GetProp()->szName );						

			//if( IsLootSendText( pItemBase->GetProp() ) )
			//	((FLWSUser*)this)->AddChatText( TID_GAME_REAPITEM, "\"%s\"", pItemBase->GetProp()->szName );									
		}
		else
			((FLWSUser*)this)->AddDefinedText( TID_GAME_LACKSPACE );
	}
	
	if( ( (FLItemElem*)pItemBase )->IsLogable() && bSuccess )
	{
		switch( pItemBase->GetProp()->dwItemKind2 ) 
		{
		case IK2_FOOD:
		case IK2_MAGIC:
		case IK2_POTION:
		case IK2_REFRESHER:
			{
				if( ( (FLItemElem*)pItemBase )->m_nItemNum > 9 )
				{
					LogItemInfo aLogItem;
					//aLogItem.Action = "R";
					//aLogItem.SendName = "GROUND";
					//aLogItem.RecvName = GetName();
					FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
					FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
					FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), GetName() );
					aLogItem.WorldId = GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = GetGold();
					g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				}
				break;
			}
		default:
			{
				LogItemInfo aLogItem;
				//aLogItem.Action = "R";
				//aLogItem.SendName = "GROUND";
				//aLogItem.RecvName = GetName();
				FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
				FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
				FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), GetName() );
				aLogItem.WorldId = GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = GetGold();
				g_DPSrvr.OnLogItem( aLogItem, ( (FLItemElem*)pItemBase ), ( (FLItemElem*)pItemBase )->m_nItemNum );
				break;
			}
		}
	}
#endif // __WORLDSERVER
	
	return bSuccess;
} // SubLootDropNotMob

//////////////////////////////////////////////////////////////////////////
//
// Take the pItem lying on the ground.
//
//////////////////////////////////////////////////////////////////////////
BOOL CMover::DoLoot( CItem *pItem )
{
	if( IsPlayer() == FALSE )	return FALSE;

	FLItemBase* pItemBase = pItem->m_pItemBase;
	BOOL bSuccess = TRUE;

#ifdef __CLIENT	
	PLAYSND( SND_INF_GROUNDPICKUP );
#endif
	
	PT_ITEM_SPEC pItemProp = pItem->GetProp();
	if( pItemProp->dwItemKind1 == IK1_GOLD ) 
	{
		PickupGold( ((FLItemElem*)pItemBase)->GetGold(), pItem->m_bDropMob );
	}
	else 
	{
		// <Item log - acquired>
#ifdef __WORLDSERVER
		if( pItem->m_bDropMob == TRUE ) // Only those dropped by monsters
		{
			// Looting handling for items dropped by a mob
			bSuccess = SubLootDropMob( pItem );
		}
		else	// For something dropped by a user, whoever picks it up is the owner~
		{
			// Handling for looting items not dropped by a mob
			bSuccess = SubLootDropNotMob( pItem );

		}
#endif	// __WORLDSERVER
	}

	if( TRUE == bSuccess )
	{
		pItem->Delete();
#ifdef __WORLDSERVER
//		g_xWSUserManager->AddMotion( this, OBJMSG_PICKUP );
		RemoveInvisible();		// Picking up an item releases invisibility.
#endif	// __WORLDSERVER
	}

	return bSuccess;
}

