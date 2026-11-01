// Sfx.h: interface for the CSfx class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SFX_H__D652787A_4E67_419F_AB52_0A8E2FED08AE__INCLUDED_)
#define AFX_SFX_H__D652787A_4E67_419F_AB52_0A8E2FED08AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "light.h"
class CSfxGenMoveMark;
extern CSfxGenMoveMark* g_pMoveMark;

#ifdef __CLIENT
#include <memory/FLMemPooler.h>
#endif	// __CLIENT

class CSfxModel;

/// Base class that handles effects (particles, projectiles)
class CSfx  : public CCtrl
{
protected:
	CSfxModel m_SfxObj2; // Continuous effect : use it or not
	CSfxModel m_SfxObj3; // Continuous effect : use it or not

#if defined( __CLIENT ) 
	DWORD	m_dwSkill;		// If it is a skill projectile, the skill ID..
#endif	// 
	
public:
	int m_nSec;
	int m_nFrame;

	CSfxModel* m_pSfxObj; // Effect model pointer
	OBJID       m_idSrc;    // ID of the shooter
	OBJID       m_idDest;   // ID of the one to be hit
	D3DXVECTOR3 m_vPosDest; // Position to be hit
//	D3DXVECTOR3 m_vPosCur;  // Current position - why is this even needed.
#if defined( __CLIENT ) 
	CLight  m_light;
	int		m_idSfxHit;
	int		m_nMagicPower;	// Charge stage
//	DWORD	m_dwSkillLevel;	// Skill level.
#endif	// 

	CSfx();
	CSfx( int nIndex, const OBJID idSrc, const D3DXVECTOR3& vPosSrc, const OBJID idDest, const D3DXVECTOR3& vPosDest );
	virtual ~CSfx();

#if defined( __CLIENT ) 
	void	SetSkill( DWORD dwSkill )
	{
		m_dwSkill = dwSkill;
	}
	DWORD	GetSkill()
	{
		return m_dwSkill;
	}
#endif
	
	void Process(); // Handle position movement, animation, etc. every frame
	void DamageToTarget( int nDmgCnt = 0, float fDmgAngle = 0, float fDmgPower = 0, int nMaxDmgCnt = 1 ); // Deal damage when the target is hit
	BOOL SetIndex( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwIndex, BOOL bInitProp = FALSE );

	virtual	int SetSfx( LPDIRECT3DDEVICE9 pd3dDevice, int nIndex, const D3DXVECTOR3& vPosSrc, OBJID idSrc, 
		const D3DXVECTOR3& vPosDest, OBJID idDest, int nSec = 0 ); // Specify the SFX to use

	virtual void ShootSfx( float fAngXZ, float fAngY, float fSpeed ) {}
	virtual void SetPartLink( int nPart ) {}
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice ); // Render
#endif	// __WORLDSERVER

};

// General effect that is shot, flies, hits and explodes
class CSfxShoot : public CSfx
{
public:
	BOOL	m_bHit; // Whether it hit
	BOOL	m_bDir;
	DWORD	m_dwSndHit;		// Sound when hit.
	DWORD	m_dwSfxHit;		// Explosion effect
	FLOAT	m_fHitScale;	// Explosion scene scaling.
	
	CSfxShoot();
	virtual ~CSfxShoot();
	
	void	SetHitSfx( LPCTSTR szFileName, OBJID idSrc, OBJID idDst, FLOAT fScale = 1.0f );	// Register effect for when hit
	void	SetHitSfx( DWORD dwIndex, OBJID idSrc, OBJID idDst, FLOAT fScale = 1.0f );	// Register effect for when hit
	void	SetDir( BOOL bDir );		// Is it a directional sfx.
	void	SetSndHit( DWORD dwSndHit ) { m_dwSndHit = dwSndHit; }
	
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// Same as CSfx, but also matches the rotation direction of idSrc.
class CSfxRotate : public CSfx
{
public:
	CSfxRotate() {}
	~CSfxRotate() {}

	void Process();
#ifndef __WORLDSERVER
	void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif
};

class CSfxDuelParty : public CSfx
{
public:
	int	m_nType;
	CSfxDuelParty() { m_nType = 0; };	// 0:Duel  1:War.
	~CSfxDuelParty() {};

	void Process();
	void DeleteSfx( CMover* pEnemy );
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif		
};

class CSfxSetItem : public CSfx
{
public:
	CSfxSetItem() {};
	~CSfxSetItem();
	void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif		
};


class CSfxCollect : public CSfx
{
public:
	CSfxCollect() {};	
	~CSfxCollect() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
};

// Clockworks boss laser charge.
class CSfxClockWorksCharge : public CSfx
{
public:
	CSfxClockWorksCharge() {};	
	~CSfxClockWorksCharge() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
};

// Effect that appears when firing from the Clockworks boss's left arm.
class CSfxClockWorksCannon : public CSfx
{
public:
	CSfxClockWorksCannon() {};	
	~CSfxClockWorksCannon() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
};

// Mushmoot boss laser charge.
class CSfxMushmootCharge : public CSfx
{
public:
	int	m_nEventPos;
	CSfxMushmootCharge() {};	
	~CSfxMushmootCharge() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
};


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __WORLDSERVER
// General effect : normal damage
class CSfxGenNormalDmg01 : public CSfx
{
public:
	CSfxGenNormalDmg01();
	virtual ~CSfxGenNormalDmg01();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
#ifdef __CLIENT
public:
	MEMPOOLER_DECLARE( CSfxGenNormalDmg01 );
#endif	// __CLIENT
};

// Troupe skill effect : Stretching01
class CSfxTroStretching01 : public CSfx
{
public:
	CSfxTroStretching01();
	virtual ~CSfxTroStretching01();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};
// Troupe skill effect : Stretching02
class CSfxTroStretching02 : public CSfx
{
public:
	CSfxTroStretching02();
	virtual ~CSfxTroStretching02();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};
// Troupe skill effect : Focus attack
class CSfxTroBlitz : public CSfx
{
public:
	CSfxTroBlitz();
	virtual ~CSfxTroBlitz();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

// General effect : not used yet
class CSfxGenSuperDmg01 : public CSfx
{
public:
	CSfxGenSuperDmg01();
	virtual ~CSfxGenSuperDmg01();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : not used yet
class CSfxGenSkillDmg01 : public CSfx
{
public:
	CSfxGenSkillDmg01();
	virtual ~CSfxGenSkillDmg01();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : not used yet
class CSfxGenMonsterDmg01 : public CSfx
{
public:
	CSfxGenMonsterDmg01();
	virtual ~CSfxGenMonsterDmg01();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};
// General effect : Resurrection
class CSfxGenRestoration01 : public CSfx
{
public:
	CSfxGenRestoration01();
	virtual ~CSfxGenRestoration01();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Healing
class CSfxGenCure: public CSfx
{
public:
	CSfxGenCure();
	virtual ~CSfxGenCure();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Buff
class CSfxGenIncrease01 : public CSfx
{
public:
	CSfxGenIncrease01();
	virtual ~CSfxGenIncrease01();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Level up
class CSfxGenLevelUp : public CSfx
{
public:
	CSfxGenLevelUp();
	virtual ~CSfxGenLevelUp();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Login
class CSfxGenLogin : public CSfx
{
public:
	CSfxGenLogin();
	virtual ~CSfxGenLogin();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Warp
class CSfxGenWarp : public CSfx
{
public:
	CSfxGenWarp();
	virtual ~CSfxGenWarp();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Death
class CSfxGenPcDie : public CSfx
{
public:
	CSfxGenPcDie();
	virtual ~CSfxGenPcDie();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Mob respawn
class CSfxGenMonsterSpawn : public CSfx
{
public:
	CSfxGenMonsterSpawn();
	virtual ~CSfxGenMonsterSpawn();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Move position
class CSfxGenMoveMark: public CSfx
{
public:
	CSfxGenMoveMark();
	virtual ~CSfxGenMoveMark();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
#ifdef __CLIENT
public:
	MEMPOOLER_DECLARE( CSfxGenMoveMark );
#endif	// __CLIENT
	int nRemove;
};
// General effect : Water ripple
class CSfxGenWaterCircle: public CSfx
{
public:
	CSfxGenWaterCircle();
	virtual ~CSfxGenWaterCircle();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
#ifdef __CLIENT
public:
	MEMPOOLER_DECLARE( CSfxGenWaterCircle );
#endif	// __CLIENT
};

// General effect : Water ripple
class CSfxGenRainCircle: public CSfx
{
public:
	CSfxGenRainCircle();
	virtual ~CSfxGenRainCircle();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
#ifdef __CLIENT
public:
	MEMPOOLER_DECLARE( CSfxGenRainCircle );
#endif	// __CLIENT
};

// General effect : Water splash
class CSfxGenWaterCrown: public CSfx
{
public:
	CSfxGenWaterCrown();
	virtual ~CSfxGenWaterCrown();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



class CSfxMagicMiAtk1 : public CSfxShoot
{
public:
	FLOAT m_fCenter;		// Target's coordinate.y correction value.
	FLOAT m_fRadiusXZ;		// Radius of the target's XZ plane.
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxMagicMiAtk1();
	virtual ~CSfxMagicMiAtk1();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// The wand has 4 types, one for each charge attack stage
// General effect : Wand1
class CSfxItemWandAtk1 : public CSfxShoot
{
public:
	FLOAT m_fCenter;		// Target's coordinate.y correction value.
	FLOAT m_fRadiusXZ;		// Radius of the target's XZ plane.
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxItemWandAtk1();
	virtual ~CSfxItemWandAtk1();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};

class CSfxItemRangeAtk1 : public CSfxShoot
{
public:
#ifdef __CLIENT
	CTailEffectBelt*	m_pTail;		// Tail effect	
#endif
	FLOAT			m_fOriLen;
	D3DXVECTOR3		m_v3SrcPos;

	FLOAT m_fCenter;		// Target's coordinate.y correction value.
	FLOAT m_fRadiusXZ;		// Radius of the target's XZ plane.
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxItemRangeAtk1();
	virtual ~CSfxItemRangeAtk1();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

// Arrow effect falling downward
class CSfxItemRangeAtk1_Allow : public CSfxShoot
{
public:
	FLOAT	m_fSpeed;
	CSfxItemRangeAtk1_Allow();
	virtual ~CSfxItemRangeAtk1_Allow();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

// CSfxItemRangeAtk1_Allow creation management - the part actually used
class CSfxItemRangeAtk1_AllowRain : public CSfxShoot
{
public:
	int		m_nCount;
	CSfxItemRangeAtk1_AllowRain();
	virtual ~CSfxItemRangeAtk1_AllowRain();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

// CSfxItemRangeAtk1_Allow creation management - the part actually used
class CSfxItemRangeAtk1_Stone : public CSfxShoot
{
public:
	FLOAT	m_fSpeed;
	CSfxItemRangeAtk1_Stone();
	virtual ~CSfxItemRangeAtk1_Stone();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


class CSfxItemRangeAtk1_StoneRain : public CSfxShoot
{
public:
	int		m_nCount;
	CSfxItemRangeAtk1_StoneRain();
	virtual ~CSfxItemRangeAtk1_StoneRain();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxItemRangeAtk_JunkBow : public CSfxShoot
{
public:
#ifdef __CLIENT
	CTailEffectBelt*	m_pTail[3];		// Tail effect	
#endif
	FLOAT			m_fOriLen;
	D3DXVECTOR3		m_v3SrcPos;

	FLOAT m_fCenter;		// Target's coordinate.y correction value.
	FLOAT m_fRadiusXZ;		// Radius of the target's XZ plane.
	CSfxItemRangeAtk_JunkBow();
	virtual ~CSfxItemRangeAtk_JunkBow();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxItemYoyoAtk : public CSfxShoot
{
public:
#ifdef __CLIENT
	int				m_nMaxSpline;
	CTailEffectModel*	m_pTail;		// Tail effect	
	D3DXVECTOR3		m_aSpline[30];
	int				m_nStep;
	int				m_nType;
	int				m_nCount;

	int				m_nTailIndex;
	CSfxModel		m_pSfxTailModel[20];
	void			ProcessTail();
	void			AddSfxTail( CSfxModel* pSfxModel );	// Register effect for when hit
	
#endif
	FLOAT			m_fMaxLength;
	D3DXVECTOR3		m_v3SrcPos;
	D3DXVECTOR3		m_vDelta;
	int				m_nDelayCount;
	
	

	
	FLOAT m_fCenter;		// Target's coordinate.y correction value.
	FLOAT m_fRadiusXZ;		// Radius of the target's XZ plane.

	void  MakePath(int nType);
	D3DXVECTOR3	SplineSlerp( D3DXVECTOR3 *v1, D3DXVECTOR3 *v2, D3DXVECTOR3 *v3, D3DXVECTOR3 *v4, float fSlerp );
	
	CSfxItemYoyoAtk();
	virtual ~CSfxItemYoyoAtk();
	virtual void Process();
#ifndef __WORLDSERVER
	void	RenderTail( LPDIRECT3DDEVICE9 pd3dDevice );
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// Long-range bullets fired in a straight line.
class CSfxAtkStraight : public CSfxShoot
{
	D3DXVECTOR3 m_vDelta;			// Movement increment.
	DWORD		m_dwExplosion;		// Explosion ID to be created after hitting.
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxAtkStraight();
	virtual ~CSfxAtkStraight();
	virtual void Process();
	void ShootSfx( float fAngXZ, float fAngH, float fSpeed, DWORD dwExplosion );		// Pre-calculate the projectile's movement increment.
	
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxItemWandAtkAir : public CSfxShoot
{
	D3DXVECTOR3		m_vDelta;		// Inertia.
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxItemWandAtkAir();
	virtual ~CSfxItemWandAtkAir();
	virtual void Process();
	virtual	int SetSfx( LPDIRECT3DDEVICE9 pd3dDevice, int nIndex, D3DXVECTOR3& vPosSrc, OBJID idSrc, D3DXVECTOR3& vPosDest, OBJID idDest, int nSec = 0 ); // Specify the SFX to use
	virtual void ShootSfx( float fAngXZ, float fAngY, float fSpeed );
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// General effect : Wand2
class CSfxItemWandAtk2 : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxItemWandAtk2();
	virtual ~CSfxItemWandAtk2();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Wand3
class CSfxItemWandAtk3 : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxItemWandAtk3();
	virtual ~CSfxItemWandAtk3();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// General effect : Wand4
class CSfxItemWandAtk4 : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxItemWandAtk4();
	virtual ~CSfxItemWandAtk4();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Vagrant skill : Overcutter
class CSfxSkillVagOverCutter: public CSfx
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxSkillVagOverCutter();
	virtual ~CSfxSkillVagOverCutter();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Vagrant skill : Clean Hit
class CSfxSkillVagCleanHit : public CSfx
{
public:
	CSfxSkillVagCleanHit();
	virtual ~CSfxSkillVagCleanHit();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Vagrant skill : Brandish
class CSfxSkillVagBrandish : public CSfx
{
public:
	CSfxSkillVagBrandish();
	virtual ~CSfxSkillVagBrandish();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};

// Mercenary skill : Keenwheel
class CSfxSkillMerKeenWheel : public CSfx
{
public:
	CSfxSkillMerKeenWheel();
	virtual ~CSfxSkillMerKeenWheel();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Mercenary skill : Splmash
class CSfxSkillMerSplmash : public CSfx
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxSkillMerSplmash();
	virtual ~CSfxSkillMerSplmash();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Mercenary skill : Blind Side
class CSfxSkillMerBlindSide : public CSfx
{
public:
	CSfxSkillMerBlindSide();
	virtual ~CSfxSkillMerBlindSide();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Mercenary skill : Pan Barrier
class CSfxSkillMerPanBarrier : public CSfx
{
public:
	//CTimer m_timer;
	//BOOL m_bSfxObj2;
	//CSfxModel m_SfxObj2;
	CSfxSkillMerPanBarrier();
	virtual ~CSfxSkillMerPanBarrier();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Mercenary skill : Protection
class CSfxSkillMerProtection : public CSfx
{
public:
	//CTimer m_timer;
	//BOOL m_bSfxObj2;
	//CSfxModel m_SfxObj2;
	CSfxSkillMerProtection();
	virtual ~CSfxSkillMerProtection();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};


// Magician spell chanting
class CSfxSkillMagFireCasting : public CSfx
{
public:
	CSfxSkillMagFireCasting();
	virtual ~CSfxSkillMagFireCasting();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
class CSfxSkillMagWindCasting : public CSfx
{
public:
	CSfxSkillMagWindCasting();
	virtual ~CSfxSkillMagWindCasting();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};

// Added Assist knuckle..
#ifdef __CLIENT

class CSfxSkillAssBurstcrack : public CSfx
{
public:
	CSfxSkillAssBurstcrack();
	virtual ~CSfxSkillAssBurstcrack();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxSkillAssTampinghole : public CSfx
{
public:
	CSfxSkillAssTampinghole();
	virtual ~CSfxSkillAssTampinghole();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxNpcDirSteam : public CSfx
{
public:
	BOOL m_fInit;

	CSfxNpcDirSteam();
	virtual ~CSfxNpcDirSteam();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

#endif // __CLIENT
	

// Magician skill : Strong Wind
class CSfxSkillMagStrongWind : public CSfxShoot
{
	float m_fAngle;	
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagStrongWind();
	virtual ~CSfxSkillMagStrongWind();
//	int SetSfx( LPDIRECT3DDEVICE9 pd3dDevice, int nIndex, D3DXVECTOR3& vPosSrc, OBJID idSrc, D3DXVECTOR3& vPosDest, OBJID idDest, int nSec );
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Magician skill : Sword Wind
class CSfxSkillMagSwordWind : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagSwordWind();
	virtual ~CSfxSkillMagSwordWind();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Magician skill : Fire Boomerang
class CSfxSkillMagFireBoomerang : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagFireBoomerang();
	virtual ~CSfxSkillMagFireBoomerang();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Magician skill : Fire Bomber
class CSfxSkillMagFireBomb : public CSfx
{
public:
	CSfxSkillMagFireBomb();
	virtual ~CSfxSkillMagFireBomb();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
// Magician skill : Hot Air
class CSfxSkillMagHotAir : public CSfxShoot
{
	int m_nDmgCnt;		// Damage count for persistent damage. Increases by one each time damage is dealt.
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	CSfxSkillMagHotAir();
	virtual ~CSfxSkillMagHotAir();
	virtual void Process();
	#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	#endif	// __WORLDSERVER
};
#endif	// __WORLDSERVER



// Magician skill : Ice Missile
class CSfxSkillMagIceMissile : public CSfxShoot
{
public:
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagIceMissile();
	virtual ~CSfxSkillMagIceMissile();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

// Magician skill : Lightning Ball
class CSfxSkillMagLightningBall : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagLightningBall();
	virtual ~CSfxSkillMagLightningBall();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// Magician skill : Spike Stone
class CSfxSkillMagSpikeStone : public CSfxShoot
{
public:
	//CSfxModel m_SfxObj2; // For displaying the effect on hit
	BOOL m_bHit; // Whether it hit
	CSfxSkillMagSpikeStone();
	virtual ~CSfxSkillMagSpikeStone();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


#define MAX_SHOOTWAVE_TAIL		8
// Effect that flies hugging the ground.
class CSfxShootWave : public CSfxShoot
{
public:
	BOOL	m_bHit; // Whether it hit
	BOOL	m_bDir;
	DWORD	m_dwSndHit;		// Sound when hit.
	FLOAT	m_fHitScale;	// Explosion scene scaling.
	D3DXVECTOR3 m_vTail[MAX_SHOOTWAVE_TAIL];	// Stack the coordinates passed through, in order.
	int		m_nTailFrame[ MAX_SHOOTWAVE_TAIL ];	// Frame number.

	CSfxShootWave();
	virtual ~CSfxShootWave();
	
	void	SetHitSfx( LPCTSTR szFileName, OBJID idSrc, OBJID idDst, FLOAT fScale = 1.0f );	// Register effect for when hit
	void	SetHitSfx( DWORD dwIndex, OBJID idSrc, OBJID idDst, FLOAT fScale = 1.0f );	// Register effect for when hit
	void	SetDir( BOOL bDir );		// Is it a directional sfx.
	void	SetSndHit( DWORD dwSndHit ) { m_dwSndHit = dwSndHit; }
	
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};


// General-purpose sfx based on fixed coordinates
class CSfxFixed : public CSfx
{
	float m_fAngle;
public:
	CSfxFixed();
	virtual ~CSfxFixed();
	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif	// __WORLDSERVER
};

class CSfxPartsLink : public CSfx	// Effect that persists		
{
public:
	BOOL	m_bEndFrame;
	int		m_nPartsLink;		// Position to link to. 0:right hand 1:left hand
	CSfxPartsLink() 
	{ 
		m_bEndFrame = FALSE;
		m_nPartsLink = 0; 
	}
	~CSfxPartsLink() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	virtual void SetPartLink( int nPart ) { m_nPartsLink = nPart; }
	
};

// sfx linked to a part (used on the Blade's hand)
class CSfxPartsLinkBlade : public CSfxPartsLink		// Blade part link effect : disappears when the melee motion ends
{
public:
	CSfxPartsLinkBlade() {};
	~CSfxPartsLinkBlade() {};
	
	void Process();
};

class CSfxPartsLinkJst : public CSfxPartsLink		// Jester part link effect : disappears when the effect is at EndFrame
{
public:
	CSfxPartsLinkJst() {};
	~CSfxPartsLinkJst() {};
	
	void Process();
};



// sfx linked to a part (used on the Acrobat's hand)
class CSfxAllowPartsLink : public CSfx
{
public:
	int		m_nPartsLink;		// Position to link to. 0:right hand 1:left hand
	CSfxAllowPartsLink() { m_nPartsLink = 0; }
	~CSfxAllowPartsLink() {};
	
	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	virtual void SetPartLink( int nPart ) { m_nPartsLink = nPart; }
	
};

#ifndef __WORLDSERVER
class CSfxPartsLinkShoulder : public CSfxPartsLink		// Blade part link effect : disappears when the melee motion ends
{
public:
	int				m_nOldAbilityOption;
	int				m_nOldEffectValue;
	D3DXVECTOR3		m_v3Offset;

	CSfxPartsLinkShoulder();
	~CSfxPartsLinkShoulder();

	void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
};
#endif //__WORLDSERVER

// Item cast effect
class CSfxReady : public CSfx
{
public:
	CSfxReady() {}
	~CSfxReady() {}

	void Process();
};

//sun: 12, Monster creation Neuz, World
class CSfxCursor : public CSfx
{
public:
	CSfxCursor();
	virtual ~CSfxCursor();
	virtual void Process();
};

class CSfxLinkMover : public CSfx			
{
public:
	//gmpbigsun : For general scene staging that follows a mover
	CSfxLinkMover( );
	virtual ~CSfxLinkMover( );
	virtual void Process( );
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );

protected:
	DWORD  _idSFX;
};

class CSfxHitParts : public CSfxPartsLink			
{
public:
	enum HIT_PARTS
	{
		HIT_BODY,
		HIT_OVERHEAD,
	};
	//gmpbigsun : For general scene staging that follows a mover
	CSfxHitParts( const HIT_PARTS eParts  = HIT_BODY, BOOL bBuff = FALSE );
	virtual ~CSfxHitParts( );
	virtual void Process( );
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );

protected:
	HIT_PARTS m_eHitParts;
	BOOL m_bBuff;
};

class CSfxAttackParts : public CSfxPartsLink			
{
public:
	enum HIT_PARTS
	{
		HIT_BODY,
		HIT_OVERHEAD,
		HIT_RHAND,
	};
	//gmpbigsun : For general scene staging that follows a mover
	CSfxAttackParts( const HIT_PARTS eParts  = HIT_BODY );
	virtual ~CSfxAttackParts( );
	virtual void Process( );
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );

	HIT_PARTS m_eHitParts;
};

// Same as CSfx, but also matches the rotation direction of idSrc.
class CSfxRotate_New : public CSfx
{
public:
	CSfxRotate_New() {}
	virtual ~CSfxRotate_New() {}

	virtual void Process();
#ifndef __WORLDSERVER
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
#endif
};


//Integrated type for lua
class CSfxUnion : public CCtrl //public CSfx	
{
public:
	enum N_PATTERN
	{
		PATTERN_FIXED,			//Fixed position that does not change; at the bone's position if the bone is valid, otherwise at the master's position
		PATTERN_FIXED_A,		//About 1m away in the attack direction, from the master's position
		PATTERN_LINKED,			//Connected and following
		PATTERN_ANGLED,			//Connected and following, including angle
		PATEERN_PROJECTILE, 	//Projectile
	};

public:
	//time : included due to flyff's structure ( duration ), _angle : initial angle
	CSfxUnion( ) { }
	CSfxUnion( const OBJID _master, const char* _sfx, const char* _bone = "", N_PATTERN _pattern = PATTERN_FIXED, 
		const float _scale = 1.0f, int _sec = 0, float _angle = 0.0f );

	virtual ~CSfxUnion( );

	virtual void Process( );
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );

protected:
	BOOL UpdateByPattern_FIXED( );
	BOOL UpdateByPattern_FIXED_A( );
	BOOL UpdateByPattern_LINKED( );
	BOOL UpdateByPattern_ANGLED( );
	BOOL UpdateByPattern_PROJECTILE( );

protected:
	CSfxModel* m_pSfxObj;
	int m_nSec;
	int m_nFrame;

	OBJID m_idMaster;
	N_PATTERN m_ePattern;
	CString m_strBone;
	CString m_strSfx;
	float m_fScale;
	float m_fAngle;
};


#endif // !defined(AFX_SFX_H__D652787A_4E67_419F_AB52_0A8E2FED08AE__INCLUDED_)
