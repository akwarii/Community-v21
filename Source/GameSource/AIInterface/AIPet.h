#ifndef __AI_PET_H
#define __AI_PET_H

#include "..\AIInterface\AIInterface.h"
#include <memory/FLMemPooler.h>
#include <Mover.h>

class CAIPet : public CAIInterface
{
private:
	OBJID m_idOwner;		// Master
	BOOL	m_bLootMove;				// On the way to loot.
	DWORD	m_idLootItem;				// Item to loot.
	int		m_nState;					// Current state.
	
	void MoveToDst(	OBJID idTarget );
	void MoveToDst(	D3DXVECTOR3 vDst );

	BOOL  MoveProcessIdle( const AIMSG & msg );
	BOOL  MoveProcessRage( const AIMSG & msg );

	void Init( void );
	void Destroy( void );
	
public:
	CAIPet();
	CAIPet( CObj* pObj );
	virtual ~CAIPet();

	virtual void InitAI();
	virtual BOOL			IsIdleMode();

	void	SetOwner( OBJID idOwner ) { m_idOwner = idOwner; }
	BOOL	GetLootMove( void ) { return m_bLootMove; }
	DWORD	GetLootItem( void ) { return m_idLootItem; }
	int		GetState( void ) { return m_nState; }
	BOOL	StateInit( const AIMSG & msg );
	BOOL	StateIdle( const AIMSG & msg );
	BOOL	StateRage( const AIMSG & msg );
#ifdef PAT_LOOTOPTION
	BOOL	LootType( int nType, DWORD dwItemKind2, DWORD dwItemKind3 );
#endif // PAT_LOOTOPTION
	BOOL SubItemLoot( void );

	// Set owner and eat pet item; awakening effect is applied on setting
	void	SetItem( CMover* pPlayer, FLItemElem* pItem );
	// Remove the eat pet awakening effect from the owner
	void	ResetItem( void );
	// Return the identifier of the eat pet item
	OBJID	GetPetItemId( void )	{	return m_idPetItem;		}
private:
	void	SetSkillId( DWORD dwSkill )		{ m_dwSkillId = dwSkill; }	// No usage example
	DWORD	GetSkillId()	{	return m_dwSkillId;	}	// No usage example
	void	SetSkill( CMover* pPlayer, PT_ITEM_SPEC pProp );	// No usage example
	void	ResetSkill( CMover* pPlayer );	// No usage example
	DWORD	m_dwSkillId;	// No usage example
	OBJID	m_idPetItem;	// Eat pet item identifier

private:
	BOOL	NotOwnedPetInactivated();

public:
	MEMPOOLER_DECLARE( CAIPet );
	
	DECLARE_AISTATE( CAIPet )
};

#endif

