#ifndef __COMMONCTRL_H__
#define __COMMONCTRL_H__

#include "Ctrl.h"
//#include "Respawn.h"
#include "ProjectCmn.h"


#define			MAX_CTRLDROPITEM		4
#define			MAX_CTRLDROPMOB			3
#define			MAX_TRAP                3

#define			MAX_KEY					64

#define         OPEN_COOLTIME			SEC(10)

typedef struct CCtrlElem
{
	DWORD		m_dwSet;				    //- Set open conditions UA_ITEM, UA_LEVEL...
	DWORD 		m_dwSetItem;				//- Box open condition (item)\t\t\t\t\t\t\t\t- UA_ITEM
	DWORD		m_dwSetLevel;				//- Box open condition (level)\t\t\t\t\t\t\t\t\t- UA_LEVEL
	DWORD		m_dwSetQuestNum;			//- Box open condition (quest number, quest flag number)       - UA_QUEST
	DWORD		m_dwSetFlagNum;
	DWORD		m_dwSetGender;				//- Box open condition (gender)\t\t\t\t\t\t\t\t\t- UA_GENDER
	//////////////////////////////////////////////////////////////////////////
	// mirchang_100817 Fixed size...currently not used..(by Yang Seung-il..-_-)
	BOOL		m_bSetJob[32];				//- Box open condition (class)\t\t\t\t\t\t\t\t- UA_CLASS
	//////////////////////////////////////////////////////////////////////////
	
	DWORD		m_dwSetEndu;				//- Box durability ? applied together with hp\t
	 
	DWORD		m_dwMinItemNum;				//- Min number of items generated
	DWORD		m_dwMaxiItemNum;			//- Max number of items generated
	DWORD		m_dwInsideItemKind[MAX_CTRLDROPITEM];		//- Item kind values that go inside !!!CAUTION!!! The last MAX_CTRLDROPITEM-1 is the rare item slot
	DWORD		m_dwInsideItemPer [MAX_CTRLDROPITEM];		//- Spawn probability of the contained item ( 3000000000 )
	
	DWORD       m_dwMonResKind  [MAX_CTRLDROPMOB];          //- Monster 1 spawn kind (enter monster ID)
	DWORD		m_dwMonResNum   [MAX_CTRLDROPMOB];			//- Monster 1 spawn quantity
	DWORD		m_dwMonActAttack[MAX_CTRLDROPMOB];			//- Quantity of aggressive monsters spawned within monster type 1 (must not exceed the field quantity above)

	// Trap related
	DWORD		m_dwTrapOperType;              // Trap activation type TOT_RANDOM, TOT_NOENDU
	DWORD		m_dwTrapRandomPer;             // Trap activation probability (for TOT_RANDOM)
	DWORD		m_dwTrapDelay;				   // Trap activation delay; 0 means immediate
	
	DWORD		m_dwTrapKind	[MAX_TRAP];    // Trap kind - used as a virtual skill; every trap is a skill (ID value of the skill property)
 	DWORD		m_dwTrapLevel	[MAX_TRAP];
	TCHAR		m_strLinkCtrlKey[MAX_KEY];		// Key name of the linked control
	TCHAR		m_strCtrlKey[MAX_KEY];			// Key name of the control
	DWORD		m_dwSetQuestNum1;			//- Applied after opening the box (quest number, quest flag number)       - UA_QUEST
	DWORD		m_dwSetFlagNum1;
	DWORD		m_dwSetQuestNum2;			//- Applied after opening the box (quest number, quest flag number)       - UA_QUEST
	DWORD		m_dwSetFlagNum2;
	DWORD 		m_dwSetItemCount;
	DWORD		m_dwTeleWorldId;
	DWORD		m_dwTeleX;
	DWORD		m_dwTeleY;
	DWORD		m_dwTeleZ;
	
} CCtrlElem, *LPCtrlElem;

/// Boxes and traps on the terrain
class CCommonCtrl : public CCtrl
{
public:
	CCommonCtrl();
	virtual ~CCommonCtrl();

public:
	OBJID		m_nMoverID;
	CCtrlElem	m_CtrlElem;

	BOOL		 m_bTrap;
	BOOL		 m_bAniPlay;
	BOOL		 m_bAlpha;
	int			 m_nBlendFactorLocal;
	DWORD		 m_dwTrapProcessTime;
	
	float		 m_fFrameCount;
	BOOL		 m_bAniDelay;
	DWORD		 m_dwAniDelay;
	
public:
	void Init();
	SkillProp *m_pSkillProp;
	AddSkillProp *m_pAddSkillProp;
#ifdef __CLIENT
	CSfxModel *m_pSfxModel;
	CSfxModel *m_pSfxModel2;
#endif // __CLIENT
	OBJID	m_idAttacker;			// Psychic Wall caster.
	BOOL	m_bControl;
	int		m_nCount;
	int		m_nEvent;
	DWORD	m_tmStart;
	int		m_nLife;				// How many collisions before it disappears.

	BOOL	m_bAction;
	DWORD   m_dwCtrlReadyTime;

	DWORD		m_dwDelete;
	EXPINTEGER	m_nExpBox;
	u_long      m_idExpPlayer;		
	
	void DestroyWall( void );
	void _ProcessWall( void );
	void _CreateTrapSkill();
	void _ProcessTrap();
	void _ProcessAction();
	void DropNPC();
	
	void			DropItem();
	void			SetActionPlay();
//#ifdef __WORLDSERVER
//	void			SendActionError();
//#endif //__WORLDSERVER
	CtrlProp*		GetProp() { return prj.GetCtrlProp( GetIndex() ); }

	//////////////////////////////////////////////////////////////////////////
	// Hardcoded server-side collision handling for controls animated by events ( ex. CK1_DOOR )
private:
#ifdef __WORLDSERVER
	float	m_fOriginalOBBCenterHeight;

	bool	IsDynamicBoundBoxCtrl_HardCording();
	void	ForceSetBoundBoxHeight_HardCording();
	void	ForceRestoreBoundBoxHeight_HardCording();
#endif // __WORLDSERVER
	//////////////////////////////////////////////////////////////////////////

public:
	virtual void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	virtual void RenderName( LPDIRECT3DDEVICE9 pd3dDevice, CD3DFont* pFont, DWORD dwColor = 0xffffffff );
	virtual BOOL Read( CFileIO* pFile );
};

#endif //__COMMONCTRL_H__
