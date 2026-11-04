#if !defined(AFX_ITEM_H__80E88B36_BD6B_449B_BE76_34F2B5B77552__INCLUDED_)
#define AFX_ITEM_H__80E88B36_BD6B_449B_BE76_34F2B5B77552__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#if defined(__DBSERVER)
#include "..\Network\Objects\Obj.h"
#else
#include "Ctrl.h"
#endif
#include "ProjectCmn.h"
#include "defineLanguage.h"

#include "pet.h"		//sun: 9, 9-10th Pet
#include "accessory.h"	//sun: 11, Gathering system
#include "FLPiercingOption.h"

#include "serialnumber.h"

#include "FLRandomOption.h"

#include "FLItemElem.h"


typedef struct tagSkill
{
	DWORD dwSkill;
	DWORD dwLevel;
	SkillProp* GetProp()	{ return prj.GetSkillProp( dwSkill ); }

} SKILL,* LPSKILL;


//////////////////////////////////////////////////////////////////////////
//
//
//
//
//////////////////////////////////////////////////////////////////////////
#include <memory/FLMemPooler.h>

/// Item existing on the terrain
class CItem  : public CCtrl
{
private:
#ifdef __CLIENT
	float	m_fGroundY;		// Precompute the Y coordinate of the position when the item is created.
	D3DXVECTOR3	 m_vDelta;	//
#endif // __CLIENT

public:
	FLItemBase* m_pItemBase;
	u_long	m_idHolder;
	OBJID	m_idOwn;		// Who has the right to take this item.
	DWORD	m_dwDropTime;	// Time of drop.
	BOOL	m_bDropMob;		// Was it dropped by a dead monster?
#ifdef __EVENT_MONSTER
	BOOL	m_IdEventMonster;	// Is it an item dropped by an event monster?
#endif // __EVENT_MONSTER


public:
	CItem();
	virtual ~CItem();

	void SetOwner( OBJID id );
	void SetItemBase( FLItemBase* pItemBase ) { m_pItemBase = pItemBase; }

	FLItemBase* GetItemBase() const { return m_pItemBase; }

	PT_ITEM_SPEC GetProp() { return g_xSpecManager->GetSpecItem( GetIndex() ); }

	virtual void Serialize( CAr & ar, int nMethod );
	virtual void Process();
	virtual void Render( LPDIRECT3DDEVICE9 pd3dDevice );
	virtual void RenderName( LPDIRECT3DDEVICE9 pd3dDevice, CD3DFont* pFont, DWORD dwColor = 0xffffffff );
	virtual BOOL Read( CFileIO* pFile );

#ifdef __CLIENT
	void SetDelta( float fGroundY, D3DXVECTOR3 &vDelta );
#endif // __CLIENT

public:
	MEMPOOLER_DECLARE( CItem );
};

#endif // !defined(AFX_ITEM_H__80E88B36_BD6B_449B_BE76_34F2B5B77552__INCLUDED_)
