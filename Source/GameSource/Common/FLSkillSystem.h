
#ifndef	__FLSKILLSYSTEM_H__
#define	__FLSKILLSYSTEM_H__


class CMover;

const DWORD		MIN_SKILL_USE_LEVEL		= 1;

class	FLSkillSystem
{
public:

	static	FLSkillSystem*	GetInstance();

private:

	FLSkillSystem();
	~FLSkillSystem();

public:
	//////////////////////////////////////////////////////////////////////////
	bool	CanUseSkill( CMover* pUseMover, const DWORD dwSkillID, const DWORD dwSkillLevel, const OBJID idFocusObj, const SKILLUSETYPE sutType );
	bool	IsRemainSkillDelayTime( CMover* pUseMover, const DWORD dwSkillID ) const;
	//////////////////////////////////////////////////////////////////////////

	DWORD	DoUseSkill( CMover* pUseMover, const DWORD dwSkill, const int nLevel, const OBJID idFocusObj, const SKILLUSETYPE sutType = SUT_NORMAL, const BOOL bControl = FALSE, const int nCastingTime = 0 );		// Version usable with just dwSkill/nLevel.
	void	DoActiveSkill( CCtrl* pUseCtrl, DWORD dwSkill, int nLevel, CCtrl *pTarget, bool bIgnoreProp = false, BOOL bControl = FALSE );		// Trigger ActiveSkill

	BOOL	OnMeleeSkill( CMover* pUseMover, int nType, int nCount = 1 );		// Event raised when the hit point is reached after executing OBJMSG_ATK_MELEESKILL.
	BOOL	OnMagicSkill( CMover* pUseMover, int nType, int nCount = 1 );		// Event raised when the hit point is reached after executing OBJMSG_ATK_MAGICSKILL.
	void	OnEndSkillState( CMover* pTarget, DWORD dwSkill, DWORD dwLevel );

	int		DoApplySkill( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp = false, int nParam = 0, BOOL bOnlyDmg = FALSE, BOOL bControl = FALSE );		// Apply the skill centered on the target

	void	ApplySkillAround( CCtrl* pUseCtrl, CCtrl* pTarget, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp = false, BOOL bOnlyDmg = FALSE, FLOAT fRangeCustom = 0.0f, BOOL bControl = FALSE );		// Apply the skill to the surroundings, centered on this.
	void	ApplySkillRegion( CCtrl* pUseCtrl, const D3DXVECTOR3 &vPos, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp = false, BOOL bOnlyDmg = FALSE, CCtrl* pCenter = NULL, BOOL bControl = FALSE );	// Apply the skill centered on vPos

	void	ApplySkill( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp = false, int nParam = 0, BOOL bOnlyDmg = FALSE, BOOL bTarget = TRUE );		// Effect that actually has to be applied per target

	BOOL	ApplyParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, BOOL bSend = TRUE, int nDamage = 0 );	// Apply the parameters to this. pSrc is the caster.
	BOOL	ApplyActiveParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, BOOL bSend = TRUE, int nDamage = 0 );	// Apply the parameters to this. pSrc is the caster.

private:

	int		DoApplySkillEx( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp, int nParam, BOOL bOnlyDmg, BOOL bControl );

	void	ShootSkill( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp* pSkillProp, AddSkillProp* pAddSkillProp );			// Create the projectile for a projectile-type skill

	void	ApplySkillAroundTroupe( CCtrl* pUseCtrl, u_long idParty, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, bool bIgnoreProp = false );		// Apply the skill effect to the idParty party members.
	void	ApplySkillLine( CCtrl* pUseCtrl, int nApplyType, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, float fWidth, float fHeight, float fDepth, bool bIgnoreProp = false, BOOL bControl = FALSE );

	int		ApplyDamage( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, int nParam, BOOL bTarget );
	BOOL	ApplySkillHardCoding( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp );


	BOOL	DoActiveParam( CCtrl* pUseCtrl, CCtrl* pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp, int nIndex, BOOL bSend = TRUE, int nDamage = 0 );	// Apply the parameters to this. pSrc is the caster.

	bool	CanApplyBuff( CMover* pSrcMover, CMover* pTargetMover, SkillProp* pSkillProp );

#ifdef __WORLDSERVER
	void	ApplyHeal( CMover* pHealer, CMover* pTarget, int nHealValue, DWORD dwChgParamVal, DWORD dwExeTarget );
#endif

#ifdef	__CLIENT
	void	CreateSkillSfx( CCtrl* pUseCtrl, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp );		// SFX that the client must create when a skill is cast
	void	CreateYoyoSkill( CCtrl* pUseCtrl, CSfx* pSfx, CCtrl *pTarget, SkillProp *pSkillProp, AddSkillProp *pAddSkillProp );
#endif


};


#define	g_cSkillSystem	FLSkillSystem::GetInstance()







#endif
