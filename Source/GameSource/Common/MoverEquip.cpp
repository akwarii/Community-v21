#include "stdafx.h"
#include "defineText.h"
#include "ModelObject.h"
#include "authorization.h"
#include "CreateObj.h"
#include "lang.h"
#include "party.h"
#include "guild.h"
#include "guildwar.h"

#ifdef __CLIENT
	#include "../Neuz/DPClient.h"
	#include "DialogMsg.h"
	extern	CDPClient	g_DPlay;
	#include "GuildRender.h"
	#include "defineSound.h"
#endif	// __CLIENT

#ifdef	__WORLDSERVER
	#include "../WorldServer/User.h"
	#include "WorldMng.h"

	extern	CWorldMng			g_WorldMng;
#endif	// __WORLDSERVER

#include "accessory.h"		//sun: 11, gathering system

extern	CPartyMng		g_PartyMng;
extern	CGuildMng		g_GuildMng;
extern	CGuildWarMng	g_GuildWarMng;

static const TCHAR	LOG_PARTY_ERROR[]	= _T( "PartyError" );


BYTE  nMaleHairColor[10][3] = { 
	{ 144,  99,  101 },
	{ 100, 107, 125 },
	{ 158,119,109 },
	{ 199,156,100 },
	{ 100,123,117 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 } 
};

BYTE  nFeMaleHairColor[10][3] = { 
	{ 250,250,90 },
	{ 250,250,90 },
	{ 147,118,103 },
	{ 150, 100, 85 },
	{ 213,130,100 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 },
	{ 100,100,100 } 
};

#define TEX_PART_HAIR( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHair01.dds"  ) : _T( "Part_femaleHair01.dds"  ) )
#define TEX_PART_UPPER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleUpper01.dds" ) : _T( "Part_femaleUpper01.dds" ) )
#define TEX_PART_LOWER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleLower01.dds" ) : _T( "Part_femaleLower01.dds" ) )

#define PARTSMESH_HAIR( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHair%02d.o3d" ) : _T( "Part_femaleHair%02d.o3d" ) )
#define PARTSMESH_HEAD( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHead%02d.o3d" ) : _T( "Part_femaleHead%02d.o3d" ) )
#define PARTSMESH_UPPER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleUpper.o3d"    ) : _T( "Part_femaleUpper.o3d"    ) )
#define PARTSMESH_LOWER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleLower.o3d"    ) : _T( "Part_femaleLower.o3d"    ) )
#define PARTSMESH_HAND( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHand.o3d"     ) : _T( "Part_femaleHand.o3d"     ) )
#define PARTSMESH_FOOT( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleFoot.o3d"     ) : _T( "Part_femaleFoot.o3d"     ) )

#define PARTSTEX_HAIR( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHair%02d.dds"  ) : _T( "Part_femaleHair%02d.dds"  ) )
#define PARTSTEX_UPPER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleUpper%02d.dds" ) : _T( "Part_femaleUpper%02d.dds" ) )
#define PARTSTEX_LOWER( nSex ) ( nSex == SEX_MALE ? _T( "Part_maleLower%02d.dds" ) : _T( "Part_femaleLower%02d.dds" ) )
#define PARTSTEX_HAND( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHand.dds"      ) : _T( "Part_femaleHand.dds"      ) )
#define PARTSTEX_FOOT( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleFoot.dds"      ) : _T( "Part_femaleFoot.dds"      ) )

int GetSelfDST( BYTE type )
{
	switch( type )
	{
		case SAI79::FIRE:
			return DST_RESIST_FIRE;
		case SAI79::WATER:
			return DST_RESIST_WATER;
		case SAI79::WIND:
			return DST_RESIST_WIND; 
		case SAI79::ELECTRICITY:
			return DST_RESIST_ELECTRICITY;
		case SAI79::EARTH:
			return DST_RESIST_EARTH;
	}
	return DST_RESIST_FIRE;
}

int GetStrongDST( BYTE type )
{
	switch( type )
	{
		case SAI79::FIRE:
			return DST_RESIST_WIND;
		case SAI79::WATER:
			return DST_RESIST_FIRE;
		case SAI79::WIND:
			return DST_RESIST_EARTH;
		case SAI79::ELECTRICITY:
			return DST_RESIST_WATER;
		case SAI79::EARTH:
			return DST_RESIST_ELECTRICITY;
	}
	return DST_RESIST_FIRE;
}

int GetWeakDST( BYTE type )
{
	switch( type )
	{
		case SAI79::FIRE:
			return DST_RESIST_WATER;
		case SAI79::WATER:
			return DST_RESIST_ELECTRICITY;
		case SAI79::WIND:
			return DST_RESIST_FIRE;
		case SAI79::ELECTRICITY:
			return DST_RESIST_EARTH;
		case SAI79::EARTH:
			return DST_RESIST_WIND;
	}
	return DST_RESIST_FIRE;
}

// Change hair style and color
void CMover::SetHair( int nHair )
{
	if( nHair >= 0 && nHair < MAX_HAIR )
	{
		m_dwHairMesh = nHair;
		CModelObject* pModel = (CModelObject*)m_pModel;
		TCHAR lpszTemp[ 64 ] = { 0, };
		// Hair
		FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSMESH_HAIR( GetSex() ), m_dwHairMesh + 1 );
		pModel->LoadElement( lpszTemp, PARTS_HAIR );
		FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_HAIR( GetSex() ), 0 /*nHairColor*/ + 1 );
		pModel->ChangeTexture( PARTS_HAIR, TEX_PART_HAIR( GetSex() ), lpszTemp );
	}
}

void  CMover::SetHairColor( FLOAT r, FLOAT g, FLOAT b )
{ 
#ifndef __Y_HAIR_BUG_FIX	
	if( ( r == 1.0f && g == 1.0f && b == 1.0f ) || 
		( fabs( r - 1.0f ) < 0.001f && fabs( g - 1.0f ) < 0.001f && fabs( b - 1.0f ) < 0.001f ) )
	{
		if( GetSex() == SEX_MALE )
		{
			m_fHairColorR = (nMaleHairColor[m_dwHairMesh][0])/255.f;
			m_fHairColorG = (nMaleHairColor[m_dwHairMesh][1])/255.f;
			m_fHairColorB = (nMaleHairColor[m_dwHairMesh][2])/255.f;
		}
		else
		{
			m_fHairColorR = (nFeMaleHairColor[m_dwHairMesh][0])/255.f;
			m_fHairColorG = (nFeMaleHairColor[m_dwHairMesh][1])/255.f;
			m_fHairColorB = (nFeMaleHairColor[m_dwHairMesh][2])/255.f;
		}
	}
	else
#endif //__Y_HAIR_BUG_FIX
	{
#ifdef __Y_HAIR_BUG_FIX
		m_fHairColorR = ( r < 0.0f ) ? 0.0f : r;
		m_fHairColorG = ( g < 0.0f ) ? 0.0f : g;
		m_fHairColorB = ( b < 0.0f ) ? 0.0f : b;
#else //__Y_HAIR_BUG_FIX
		m_fHairColorR = ( r < 0.3f ) ? 0.3f : r;
		m_fHairColorG = ( g < 0.3f ) ? 0.3f : g;
		m_fHairColorB = ( b < 0.3f ) ? 0.3f : b;
#endif //__Y_HAIR_BUG_FIX
	}
	
	m_dwHairColor = D3DCOLOR_COLORVALUE( m_fHairColorR, m_fHairColorG, m_fHairColorB, 1.0f );
}


void CMover::SetHairColor( DWORD dwHairColor )
{
	m_dwHairColor = dwHairColor;
	m_fHairColorR = ((dwHairColor>>16) & 0xff) / 255.f;
	m_fHairColorG = ((dwHairColor>>8) & 0xff)  / 255.f;
	m_fHairColorB = ((dwHairColor) & 0xff)     / 255.f;

#ifndef __Y_HAIR_BUG_FIX
	if( ( m_fHairColorR == 1.0f && m_fHairColorG == 1.0f && m_fHairColorB == 1.0f ) || 
		( fabs( m_fHairColorR - 1.0f ) < 0.001f && fabs( m_fHairColorG - 1.0f ) < 0.001f && fabs( m_fHairColorB - 1.0f ) < 0.001f ) )
	{
		if( GetSex() == SEX_MALE )
		{
			m_fHairColorR = (nMaleHairColor[m_dwHairMesh][0])/255.f;
			m_fHairColorG = (nMaleHairColor[m_dwHairMesh][1])/255.f;
			m_fHairColorB = (nMaleHairColor[m_dwHairMesh][2])/255.f;
		}
		else
		{
			m_fHairColorR = (nFeMaleHairColor[m_dwHairMesh][0])/255.f;
			m_fHairColorG = (nFeMaleHairColor[m_dwHairMesh][1])/255.f;
			m_fHairColorB = (nFeMaleHairColor[m_dwHairMesh][2])/255.f;
		}

	}
#endif //__Y_HAIR_BUG_FIX

	m_dwHairColor = D3DCOLOR_COLORVALUE( m_fHairColorR, m_fHairColorG, m_fHairColorB, 1.0f );
}

// Change facial expression
void CMover::SetHead( int nHead )
{
	if( nHead < MAX_HEAD )
	{
		m_dwHeadMesh = nHead;
		CModelObject* pModel = (CModelObject*)m_pModel;
		TCHAR lpszTemp[ 64 ] = { 0, };
		// Hair
		FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSMESH_HEAD( GetSex() ), m_dwHeadMesh + 1 );
		pModel->LoadElement( lpszTemp, PARTS_HEAD );
	}
}
void CMover::SetSkinSet( int nSkinSet )
{
	if( nSkinSet < 2 )
	{
		m_dwSkinSet = nSkinSet;
#ifdef __CLIENT
		UpdateParts();
#endif
	}
}


// This function completes the entire outfit anew.
// Normally this function is called once when creating the character.
void CMover::UpdateParts( BOOL bFakeParts )
{
	UpdateParts( GetSex(), m_dwSkinSet, m_dwFace, m_dwHairMesh, m_dwHeadMesh, 
		m_aEquipInfo, (CModelObject*)m_pModel, bFakeParts ? NULL : &m_Inventory, GetProp()->bIfParts, this );
	((CModelObject*)m_pModel)->RestoreDeviceObjects();
	UpdateBoundBox();
	UpdateParam();
}

PT_ITEM_SPEC GetInventoryProp( PEQUIP_INFO pEquipInfo, CItemContainer< FLItemElem  >* pInventory, int nParts )
{
	FLItemElem* pItemElem = NULL;
	PT_ITEM_SPEC pItemProp = NULL;

	if( pInventory == NULL ) // fake only
	{
		if( pEquipInfo[nParts].dwItemID != 0 ) 
			pItemProp = g_xSpecManager->GetSpecItem( pEquipInfo[nParts].dwItemID );
	}
	else
	{
		pItemElem = pInventory->GetEquip( nParts );
		if( pItemElem )
			pItemProp = pItemElem->GetProp();
	}

	return pItemProp;
}

void CMover::UpdateParts( int nSex, int /*nSkinSet*/, int /*nFace*/, int nHairMesh, int nHeadMesh, PEQUIP_INFO pEquipInfo, CModelObject* pModel, CItemContainer< FLItemElem  >* pInventory, BOOL bIfParts, CMover* pMover )
{
	if( pModel == NULL )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "pModel is NULL" ) );
		return;
	}
	// Set the base parts (skin, hair, etc).
	//LPSKINSET lpSkinset = prj.m_PartsMng.GetSkinSet( nSex, nSkinSet );
	//LPCTSTR lpHair = prj.m_PartsMng.GetHairMeshName( nSex, nHairMesh );
	TCHAR lpszTemp[ 64 ] = { 0, };
	if( bIfParts )
	{
		// Hair
		FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSMESH_HAIR( nSex ), nHairMesh + 1 );
		pModel->LoadElement( lpszTemp, PARTS_HAIR );
		// Head
		FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSMESH_HEAD( nSex ), nHeadMesh + 1 );
		pModel->LoadElement( lpszTemp, PARTS_HEAD );
	}
	// First TakeOff the exclusive objects.
	BOOL abExclusiveParts[ MAX_HUMAN_PARTS ];
	ZeroMemory( abExclusiveParts, sizeof( abExclusiveParts ) );
#ifdef __CLIENT
		if(pMover)
			pMover->m_bExclusiveLowBody = false;
#endif
	for( int i = 0; i < MAX_HUMAN_PARTS; i++ )
	{
		if( i == PARTS_HAIR || i == PARTS_HEAD  )//|| i == PARTS_CAP || i == PARTS_HAND || i == PARTS_FOOT )
			continue;
//		DWORD dwParts = -1;
//		FLItemElem* pItemElem = NULL;
		PT_ITEM_SPEC pItemProp = NULL;
		// Fetch the property
		pItemProp = GetInventoryProp( pEquipInfo, pInventory, i );
		if( pItemProp )
		{
			if( pInventory )
			{
				FLItemElem* pItemElem	= pInventory->GetAt( i );
				if( pItemElem->IsFlag( FLItemElem::expired ) )
					pItemProp	= NULL;
			}
			else
			{
				if( pEquipInfo[i].byFlag & FLItemElem::expired )
					pItemProp	= NULL;
			}
		}

		if( pItemProp && pItemProp->dwExclusive != NULL_ID )
		{
			
#ifdef __CLIENT
		// When there is an exclusive
		if( i == PARTS_CLOTH && pMover)
			pMover->m_bExclusiveLowBody = true;
#endif
			pModel->TakeOffParts( pItemProp->dwExclusive );	// Remove the exclusive
			abExclusiveParts[ pItemProp->dwExclusive ] = TRUE;		// Remember the one that was made exclusive.
		}
	}
	// Set the equip parts.
	for( int i = 0; i < MAX_HUMAN_PARTS; i++ )
	{
		if( i == PARTS_HAIR || i == PARTS_HEAD  )//|| i == PARTS_CAP || i == PARTS_HAND || i == PARTS_FOOT )
			continue;
//		DWORD dwParts = -1;
		FLItemElem* pItemElem = NULL;
		PT_ITEM_SPEC pItemProp = NULL;
		if( pInventory == NULL ) // fake only
		{
			if( pEquipInfo[i].dwItemID != 0 ) 
			{
				if( ( pEquipInfo[i].byFlag & FLItemElem::expired ) != FLItemElem::expired )
				{
					//Appearance change handling
					DWORD dwIndex = pEquipInfo[i].dwItemID;
				
					if( 0 != pEquipInfo[i].dwLooksChangeItemID )
						dwIndex = pEquipInfo[i].dwLooksChangeItemID;

					pItemProp	= g_xSpecManager->GetSpecItem( dwIndex );
				}
			}
		}
		else
		{
			pItemElem = pInventory->GetEquip( i );//AtId( padwEquipment[ i ] );
			if( pItemElem )
			{
				if( !pItemElem->IsFlag( FLItemElem::expired ) )
				{
					//Appearance change handling
					if( pItemElem->GetLooksChangeItemID( ) != 0 )
						pItemProp	= g_xSpecManager->GetSpecItem( pItemElem->GetLooksChangeItemID( ) );
					else
						pItemProp = pItemElem->GetProp();
				}
			}
		}
		TCHAR szPartsName[ 32 ];

		// Load the o3d of each part.
		if( pItemProp )
		{
			if( pItemProp->bPartsFile == TRUE )
				prj.m_modelMng.MakePartsName( szPartsName, _countof( szPartsName ), _T( "part" ), pItemProp->dwID, nSex );
			else
				prj.m_modelMng.MakeModelName( szPartsName, _countof( szPartsName ), OT_ITEM, pItemProp->dwID );
			//prj.m_modelMng.MakePartsName( szPartsName, _T( "item" ), pItemProp->dwID );
			if( bIfParts || ( i == PARTS_RWEAPON || i == PARTS_LWEAPON || i == PARTS_SHIELD ) )
			{
				// Code that tried to attach wings to the cloak		2016.07.11
				//if ( pItemProp->dwItemKind3 != IK3_WING )			// If wings are on a part other than the flying object, do not display them	05
					pModel->LoadElement( szPartsName, i /*pItemProp->dwParts*/ );
			}
		}


		if( abExclusiveParts[ i ] == FALSE )
		{
			switch( i )
			{
			case PARTS_RWEAPON: 
				// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
				if( pItemProp && ( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) ) )
				{
					switch( pItemProp->dwItemKind3 )
					{
					case IK3_KNUCKLEHAMMER:
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRArmIdx() );
						break;

					case IK3_BOW:
#ifdef __ADDWEAPON_CROSSBOW16
						if( pItemProp->nDestData1[0] == 100 )
							((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
						else
							((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
#else
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
#endif

						break;
					case IK3_YOYO:
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
						pModel->LoadElement( szPartsName, PARTS_LWEAPON );
						((CModelObject*)pModel)->SetParent( PARTS_LWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
						break;

#ifdef __ADDWEAPON_CROSSBOW16
					case IK3_CROSSBOW:
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
						break;
#endif //__ADDWEAPON_CROSSBOW16

					default:
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
					}
//					if( pItemProp->dwItemKind3 == IK3_KNUCKLEHAMMER )
//						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRArmIdx() );
//					else
//						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
				}
				else 
					pModel->TakeOffParts( i );
				break;
			case PARTS_LWEAPON: 
				// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
				if( pItemProp && ( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) ) )
				{
					((CModelObject*)pModel)->SetParent( PARTS_LWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
				}
				else 
					pModel->TakeOffParts( i );
				break;
			case PARTS_SHIELD: 
				// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
				if( pItemProp && ( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) ) )
					((CModelObject*)pModel)->SetParent( PARTS_SHIELD, ((CModelObject*)pModel)->GetLArmIdx() );
				else 
					pModel->TakeOffParts( i );
				break;
			case PARTS_UPPER_BODY:
				if( bIfParts )
					if( pItemProp == NULL )	
						pModel->LoadElement( PARTSMESH_UPPER( nSex ), PARTS_UPPER_BODY );
				break;
			case PARTS_LOWER_BODY:
				if( bIfParts )
					if( pItemProp == NULL ) 
						pModel->LoadElement( PARTSMESH_LOWER( nSex ), PARTS_LOWER_BODY );
				break;
			case PARTS_HAND:
				if( bIfParts )
					if( pItemProp == NULL ) 
						pModel->LoadElement( PARTSMESH_HAND( nSex ), PARTS_HAND );
				break;
			case PARTS_FOOT:
				if( bIfParts )
					if( pItemProp == NULL ) 
						pModel->LoadElement( PARTSMESH_FOOT( nSex ), PARTS_FOOT );
				break;
			default:
				if( bIfParts )
				{
					if( pItemProp == NULL ) 
						pModel->TakeOffParts( i );
				}

			}
		}
	}
}

void CMover::SetDefaultLowerBody(CModelObject* pModel)
{
	if( pModel != NULL )
		pModel->LoadElement( PARTSMESH_LOWER( m_bySex ), PARTS_LOWER_BODY );
}
// Equip equipment. The outfit change work is done here.
// nOption is only used when equipping Fake items. - xuzhu -
BOOL CMover::DoEquip( int nSex, int nSkinSet, 
					  FLItemElem* pItemElem, int nPart, const EQUIP_INFO & rEquipInfo, CItemContainer< FLItemElem  >* pInventory, 
					  PEQUIP_INFO pEquipInfo, CModelObject* pModel, BOOL bEquip, CMover *pMover ) 
{
	PT_ITEM_SPEC pItemProp = pItemElem ? pItemElem->GetProp() : g_xSpecManager->GetSpecItem( rEquipInfo.dwItemID );

	DWORD dwIndex = pItemElem ? pItemElem->m_dwObjIndex : 0;
	DWORD dwParts = pItemProp->dwParts;
	BOOL bIfParts = pMover ? pMover->GetProp()->bIfParts : 0;
	TCHAR lpszTemp[ 64 ];
//	BOOL bFake = (pInventory == NULL) ? TRUE : FALSE;
	if( dwParts == NULL_ID )
		return FALSE;

	// Handling when taking off rings/earrings.
	if( !bEquip )
	{
		if( dwParts == PARTS_RING1 || dwParts == PARTS_EARRING1 )
		{
			FLItemElem *pItemElemTemp;
			
			if( pInventory )
			{
				pItemElemTemp = (FLItemElem*)pInventory->GetEquip( dwParts );
				if( pItemElemTemp != pItemElem )
					dwParts = pItemProp->dwPartsub;
			}
		}
	}
	// Dual wield (two swords) handling.
	if( pItemProp && pItemProp->dwHanded == HD_ONE && pItemProp->dwParts == PARTS_RWEAPON )	// Is it trying to equip a one-hand weapon?
	{
		if( bEquip )
		{
			// Default is the right hand equip position
			// Check for the situation where the weapon must go to the left hand
			PT_ITEM_SPEC pProp = pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_RWEAPON );
//sun: 10th succession system  Neuz, World, Trans

			if( pMover->GetJob() == JOB_BLADE || pMover->GetJob() == JOB_BLADE_MASTER ||
				pMover->GetJob() == JOB_BLADE_HERO || pMover->GetJob() == JOB_STORMBLADE_HERO )	// Dual wield attribute
			{
				if( pItemProp->dwID != ITEM_INDEX( 6323, II_WEA_KNU_ISHOFIST ) )
				{
					if( pProp && pProp->dwHanded == HD_ONE )	// Is there a weapon in the right hand? Is that weapon one-hand?
					{
						if( pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_SHIELD ) == NULL )	//No shield in the left hand?
							dwParts = PARTS_LWEAPON;		// Change the equip position to the left hand
					} 
				}
			}

			if( pProp && pProp->dwItemKind3 == IK3_YOYO )		// If the right hand weapon was a yo-yo
				pModel->TakeOffParts( PARTS_LWEAPON );			// Also delete the yo-yo model in the left hand. The right hand model is handled automatically below
			
		} 
		else
		{
			//////////////////////////////////////////////////////////////////////////
			if( pItemElem != NULL && pInventory != NULL )
			{
				if( pItemElem->m_dwObjIndex >= pInventory->GetSize() )
				{
					dwParts = pItemElem->m_dwObjIndex - pInventory->GetSize();
				}
				else
				{
					dwParts = pItemElem->m_dwObjIndex;
				}
			}
			//////////////////////////////////////////////////////////////////////////
			// Try to unequip.
//			if( nPart >= 0  )		// Only when parts are specified directly
//				dwParts = nPart;	// Unequip the part that was told to be unequipped..
		}
	} // Dual wield handling.
	
#ifndef __WORLDSERVER	// <<<< Wouldn't there be a memory leak if the world doesn't handle it? -xuzhu-
	((CModelObject*)pModel)->TakeOffParts( dwParts );	
#endif

	if( pItemProp && pItemProp->dwItemKind3 == IK3_YOYO )	// If the weapon being taken off was a yo-yo
		pModel->TakeOffParts( PARTS_LWEAPON );		// Also remove the yo-yo model that was in the left hand.

	if( bEquip )	// Only when trying to equip...
	{
		PT_ITEM_SPEC pHandItemProp	= NULL;
		PT_ITEM_SPEC pLHandItemProp = NULL;

		// Fetch the held weapon property.
		pHandItemProp = pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_RWEAPON );		// Right hand weapon property.
		pLHandItemProp = pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_LWEAPON );		// Left hand weapon property.
		
		// Condition check.
		if( pItemProp->dwItemKind3 == IK3_SHIELD || pItemProp->dwItemKind3 == IK3_ZEMBARUNA
			|| pItemProp->dwItemKind3 == IK3_MAGICBARUNA || pItemProp->dwItemKind3 == IK3_SHILDBARUNA )	// When trying to wear a shield type
		{
			if( pHandItemProp && pHandItemProp->dwHanded == HD_TWO )		// If what is held in hand is two-handed.
			{
				if( pInventory )
				{
					FLItemElem *pItemElemOld = pInventory->GetEquip( PARTS_RWEAPON );
					if( pInventory->UnEquip( PARTS_RWEAPON ) == FALSE )	
						return FALSE;
#ifdef __WORLDSERVER
					// Take off the two-hand weapon
					if( pItemElemOld )
					{
						PT_ITEM_SPEC pOldItemProp = pItemElemOld->GetProp();
						pMover->ResetDestParamEquip( pOldItemProp, pItemElemOld );

						g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElemOld );

						g_xWSUserManager->AddDoEquip( pMover, -1, pItemElemOld, FALSE );
					}
//sun: 9,10th refining __ULTIMATE
					prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemElemOld, FALSE, PARTS_RWEAPON );

#endif // worldserver
					if( pEquipInfo )
						pEquipInfo[PARTS_RWEAPON].dwItemID	= 0;
				} else
				{
					if( pEquipInfo )
						pEquipInfo[PARTS_RWEAPON].dwItemID	= 0;
				}
				pModel->TakeOffParts( PARTS_RWEAPON );
				if( pHandItemProp->dwItemKind3 == IK3_YOYO )	// If the weapon that was held was a yo-yo
					pModel->TakeOffParts( PARTS_LWEAPON );		// Also remove the yo-yo model that was in the left hand.
			}
			else
			if( pLHandItemProp && pLHandItemProp->dwParts == PARTS_RWEAPON )	// If a weapon is in the left hand. A weapon held in the left hand also has the PARTS name RWEAPON.
			{
				if( pInventory )
				{
					FLItemElem *pItemElemOld = pInventory->GetEquip( PARTS_LWEAPON );
					if( pInventory->UnEquip( PARTS_LWEAPON ) == FALSE )	
						return FALSE;
#ifdef __WORLDSERVER
					// Take off the left hand weapon
					if( pItemElemOld )
					{
						PT_ITEM_SPEC pOldItemProp = pItemElemOld->GetProp();
						pMover->ResetDestParamEquip( pOldItemProp, pItemElemOld );

						g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElemOld );

						g_xWSUserManager->AddDoEquip( pMover, PARTS_LWEAPON, pItemElemOld, FALSE );
					}
#endif // worldserver
					if( pEquipInfo )
						pEquipInfo[PARTS_LWEAPON].dwItemID	= 0;
				}
				else
				{
					if( pEquipInfo )
						pEquipInfo[PARTS_LWEAPON].dwItemID	= 0;
				}
				pModel->TakeOffParts( PARTS_LWEAPON );
			}
		} // IK3_SHIELD
		if( pItemProp->dwHanded == HD_TWO )		// When the weapon being equipped was two-handed
		{
			if( pHandItemProp && pHandItemProp->dwItemKind3 == IK3_YOYO )	// If the weapon that was held was a yo-yo
				pModel->TakeOffParts( PARTS_LWEAPON );		// Also remove the yo-yo model that was in the left hand.
			if( pInventory == NULL )
			{
				if( pEquipInfo[PARTS_SHIELD].dwItemID != 0 )		// Check whether there was a shield and take it off if so.
				{
					pModel->TakeOffParts( PARTS_SHIELD );
					if( pEquipInfo )
						pEquipInfo[PARTS_SHIELD].dwItemID	= 0;
				}
				if( pEquipInfo[PARTS_RWEAPON].dwItemID != 0 )		// Check whether there was a weapon and take it off.
				{
					pModel->TakeOffParts( PARTS_RWEAPON );
					if( pEquipInfo )
						pEquipInfo[PARTS_RWEAPON].dwItemID	= 0;
				}
			}
			else
			{
				FLItemElem *pItemElemOld = pInventory->GetEquip( PARTS_SHIELD );
				if( pItemElemOld )
				{
					if( pInventory->UnEquip( PARTS_SHIELD ) == FALSE )	// Take off the shield
						return FALSE;	// If inventory is full, just cancel
#ifdef __WORLDSERVER
					if( pItemElemOld )	// If there was existing equipment
					{
						PT_ITEM_SPEC pOldItemProp = pItemElemOld->GetProp();
						pMover->ResetDestParamEquip( pOldItemProp, pItemElemOld );
						
						g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElemOld );

						g_xWSUserManager->AddDoEquip( pMover, -1, pItemElemOld, FALSE );
					}
#endif
					pModel->TakeOffParts( PARTS_SHIELD );
					if( pEquipInfo )
						pEquipInfo[PARTS_SHIELD].dwItemID	= 0;
				}
				
				pItemElemOld = pInventory->GetEquip( PARTS_RWEAPON );
				if( pInventory->GetEquip( PARTS_RWEAPON ) )
				{
					if( pInventory->UnEquip( PARTS_RWEAPON ) == FALSE )	// Take off the weapon
						return FALSE;	// If inventory is full, just cancel
#ifdef __WORLDSERVER
					if( pItemElemOld )	// If there was existing equipment
					{
						PT_ITEM_SPEC pOldItemProp = pItemElemOld->GetProp();
						pMover->ResetDestParamEquip( pOldItemProp, pItemElemOld );

						g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElemOld );

						g_xWSUserManager->AddDoEquip( pMover, -1, pItemElemOld, FALSE );
					}
//sun: 9,10th refining __ULTIMATE
					prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemElemOld, FALSE, PARTS_RWEAPON );

#endif // __WORLDSERVER
					pModel->TakeOffParts( PARTS_RWEAPON );
					if( pEquipInfo )
						pEquipInfo[PARTS_RWEAPON].dwItemID	= 0;
				}
			}
		} // HD_TWO
	} // bEquip == TRUE

	if( bEquip )
	{
		if( pInventory == NULL )
		{
			// Remove exclusive item
			if( pItemProp->dwExclusive != NULL_ID )
			{
				pModel->TakeOffParts( pItemProp->dwExclusive );
				if( pEquipInfo )
					pEquipInfo[pItemProp->dwExclusive].dwItemID		= 0;
			}
			// Fake equip
			if( pEquipInfo )
				memcpy( &pEquipInfo[dwParts], &rEquipInfo, sizeof(EQUIP_INFO) );
		}
		else
		{
			// Remove exclusive item
			if( pItemProp->dwExclusive != NULL_ID )
			{
				FLItemElem* pExclusive	= pInventory->GetEquip( pItemProp->dwExclusive );
				if( pExclusive )
				{
					if( pInventory->UnEquip( pItemProp->dwExclusive ) == FALSE )
						return FALSE;
#ifdef __WORLDSERVER
					PT_ITEM_SPEC pProp	= pExclusive->GetProp();
					pMover->ResetDestParamEquip( pProp, pExclusive );

					g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pExclusive );

					g_xWSUserManager->AddDoEquip( pMover, -1, pExclusive, FALSE );
#endif	// __WORLDSERVER

				}
				pModel->TakeOffParts( pItemProp->dwExclusive );

			}

			// Remove existing equipment
			if( dwParts == PARTS_RING1 || dwParts == PARTS_EARRING1 )
			{
				DWORD dwElem1 = NULL_ID, dwElem2 = NULL_ID;
				FLItemElem* pItemElemTemp1 = (FLItemElem*)pInventory->GetEquip( dwParts );
				FLItemElem* pItemElemTemp2 = (FLItemElem*)pInventory->GetEquip( dwParts + 1 );
				if( pItemElemTemp1 ) dwElem1 = pItemElemTemp1->m_dwItemId;
				if( pItemElemTemp2 ) dwElem2 = pItemElemTemp2->m_dwItemId;
				if( dwElem1 != NULL_ID && dwElem2 == NULL_ID )
					dwParts = pItemProp->dwPartsub;
			}
			FLItemElem *pItemElemOld = pInventory->GetEquip( dwParts );
			if( pItemElemOld )
			{
				if( pInventory->UnEquip( dwParts ) == FALSE )
					return FALSE;
#ifdef __WORLDSERVER
				PT_ITEM_SPEC pOldItemProp = pItemElemOld->GetProp();
				pMover->ResetDestParamEquip( pOldItemProp, pItemElemOld );

				g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElemOld );

				if( pItemElemOld->m_nResistSMItemId != 0 )	// If a paid item is set
					((FLWSUser* )pMover)->DoSMItemUnEquip( pItemElemOld, dwParts );
//sun: 9,10th refining __ULTIMATE
				prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemElemOld, FALSE, dwParts );

#endif // worldserver
				
			}
			
			// Equip new equipment
			if( TRUE == pInventory->DoEquip( dwIndex, /*MAX_INVENTORY +*/ dwParts ) )
			{
				if( pEquipInfo )
				{
//					pEquipInfo[dwParts].dwId	= pItemElem->m_dwObjId;		// TODO : I cannot tell what the intent is..
					pEquipInfo[dwParts].dwItemID	= pItemElem->m_dwItemId;
					pEquipInfo[dwParts].nOption		= pItemElem->GetAttrOption();
				}

#ifdef __WORLDSERVER
				if( pItemElem && pItemElem->m_nResistSMItemId != 0 ) // If a paid item is set
				{
					((FLWSUser* )pMover)->DoSMItemEquip( pItemElem, dwParts );
				}
//sun: 9,10th refining __ULTIMATE
				prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemElem, TRUE, dwParts );

#endif // __WORLDSERVER
			}
			else
			{
				FLERROR_LOG( PROGRAM_NAME, _T( "" ) );
				return FALSE;
			}
		} // not Fake

#ifndef __WORLDSERVER
		TCHAR szPartsName[ 32 ];
		if( pItemProp->bPartsFile == TRUE )
			prj.m_modelMng.MakePartsName( szPartsName, _countof( szPartsName ), _T( "part" ), pItemProp->dwID, nSex );
		else
			prj.m_modelMng.MakeModelName( szPartsName, _countof( szPartsName ), OT_ITEM, pItemProp->dwID );
			//prj.m_modelMng.MakePartsName( szPartsName, _T( "item" ), pItemProp->dwID );
		switch( dwParts )
		{
		case PARTS_RWEAPON: 
			// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
			if( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) )
			{
				((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
				switch( pItemProp->dwItemKind3 )
				{
				case IK3_KNUCKLEHAMMER:
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRArmIdx() );
					break;
				case IK3_BOW:
#ifdef __ADDWEAPON_CROSSBOW16
					if( pItemProp->nDestData1[0] == 100 )
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
					else
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
#else
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
#endif
					break;

#ifdef __ADDWEAPON_CROSSBOW16
				case IK3_CROSSBOW:
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
					break;
#endif //__ADDWEAPON_CROSSBOW
				case IK3_YOYO:
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
					((CModelObject*)pModel)->LoadElement( szPartsName, PARTS_LWEAPON );
					((CModelObject*)pModel)->SetParent( PARTS_LWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
					break;
				default:
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
				}
	//			if( pItemProp->dwItemKind3 == IK3_KNUCKLEHAMMER )
	//				((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRArmIdx() );
	//			else
	//				((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
			}
			break;
		case PARTS_LWEAPON: 
			// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
			if( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) )
			{
				((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
				((CModelObject*)pModel)->SetParent( PARTS_LWEAPON, ((CModelObject*)pModel)->GetLHandIdx() );
			}
			break;
		case PARTS_SHIELD: 
			// Make transformed characters unable to see the equipped weapon (only parts equipping is disabled; stat calculation still applies)
			if( pMover == NULL || ( pMover && pMover->IsDisguise() == FALSE ) )
			{
				((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
				((CModelObject*)pModel)->SetParent( PARTS_SHIELD, ((CModelObject*)pModel)->GetLArmIdx() );
			}
			break;
		case PARTS_UPPER_BODY:
			if( bIfParts )
			{
				((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
				FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_UPPER( nSex ), nSkinSet + 1 );
				pModel->ChangeTexture( PARTS_UPPER_BODY, TEX_PART_UPPER( nSex ), lpszTemp );
			}
			break;
		case PARTS_LOWER_BODY:
			if( bIfParts )
			{
				{
					((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
					FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_LOWER( nSex ), nSkinSet + 1 );
					pModel->ChangeTexture( PARTS_LOWER_BODY, TEX_PART_LOWER( nSex ), lpszTemp );
				}
			}
			break;
		default:
			if( bIfParts )
			{
				// Code that tried to attach wings to the cloak		2016.07.11
				//if ( pItemProp->dwItemKind3 != IK3_WING )				// If wings are on a part other than the flying object, do not display them	05
					((CModelObject*)pModel)->LoadElement( szPartsName, dwParts );
			}
			break;

		}

#ifdef __CLIENT
		if( PARTS_LWEAPON == dwParts || PARTS_RWEAPON == dwParts || PARTS_SHIELD == dwParts )
			pMover->SetMotion( MTI_STAND, ANILOOP_1PLAY , MOP_NO_TRANS );

#endif //__CLIENT
		
#endif // not WorldServer
	} // Equip.
	else
	// Unequip.
	{
		if( bIfParts )
		{
			if( pItemProp->dwExclusive != NULL_ID )
			{
				switch( pItemProp->dwExclusive )
				{
				case PARTS_UPPER_BODY:
					pModel->LoadElement( PARTSMESH_UPPER( nSex ), PARTS_UPPER_BODY );
					FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_UPPER( nSex ), nSkinSet + 1 );
					pModel->ChangeTexture( PARTS_UPPER_BODY, TEX_PART_UPPER( nSex ), lpszTemp );
					break;
				case PARTS_LOWER_BODY:
					{

						PT_ITEM_SPEC pItemPropEquip = NULL;
						if( pItemProp->dwParts == PARTS_CLOTH )
						{
							pItemPropEquip = pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_UPPER_BODY );
						}
						else
						{
							pItemPropEquip = pMover->GetEquipItemProp( pInventory, pEquipInfo, PARTS_CLOTH );
						}

						if( pItemPropEquip == NULL )
						{
							pModel->LoadElement( PARTSMESH_LOWER( nSex ), PARTS_LOWER_BODY );
							FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_LOWER( nSex ), nSkinSet + 1 );
							pModel->ChangeTexture( PARTS_LOWER_BODY, TEX_PART_LOWER( nSex ), lpszTemp );
						}					
					}					
					break;
				case PARTS_HAND:
					pModel->LoadElement( PARTSMESH_HAND( nSex ), PARTS_HAND );
					break;
				case PARTS_FOOT:
					pModel->LoadElement( PARTSMESH_FOOT( nSex ), PARTS_FOOT );
					break;
				}
			}
		}
		if( pInventory && pInventory->GetEquip( dwParts ) )
		{
			if( pInventory->UnEquip( dwParts ) == FALSE )
			{
#ifdef __WORLDSERVER
				if( TRUE == pMover->IsPlayer() )
					( (FLWSUser*)pMover )->AddDefinedText(TID_GAME_LACKSPACE, "" );
#endif	// __WORLDSERVER				
				return FALSE;
			}

#ifdef __WORLDSERVER
			g_xApplyItemEffect->RemoveEquipActiveSkill( pMover, pItemElem );

//sun: 9,10th refining __ULTIMATE
			prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemElem, FALSE, dwParts );
			if( pItemElem && pItemElem->m_nResistSMItemId != 0 )	// If a paid item is set
			{
				((FLWSUser* )pMover)->DoSMItemUnEquip( pItemElem, dwParts );
			}
#endif // __WORLDSERVER
		}

		if( pEquipInfo )
		{
			pEquipInfo[dwParts].dwItemID			= 0;
			pEquipInfo[dwParts].nOption				= 0;
			pEquipInfo[dwParts].byFlag				= 0;
			pEquipInfo[dwParts].dwLooksChangeItemID	= 0;
			pEquipInfo[dwParts].bIsCombined			= false;
		}

#ifndef __WORLDSERVER
		if( bIfParts )
		{
			switch( dwParts )
			{
			case PARTS_UPPER_BODY:
				pModel->LoadElement( PARTSMESH_UPPER( nSex ), PARTS_UPPER_BODY );
				FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_UPPER( nSex ), nSkinSet + 1 );
				pModel->ChangeTexture( PARTS_UPPER_BODY, TEX_PART_UPPER( nSex ), lpszTemp );
				break;
			case PARTS_LOWER_BODY:
				pModel->LoadElement( PARTSMESH_LOWER( nSex ), PARTS_LOWER_BODY );
				FLSPrintf( lpszTemp, _countof( lpszTemp ), PARTSTEX_LOWER( nSex ), nSkinSet + 1 );
				pModel->ChangeTexture( PARTS_LOWER_BODY, TEX_PART_LOWER( nSex ), lpszTemp );
				break;
			case PARTS_HAND:
				pModel->LoadElement( PARTSMESH_HAND( nSex ), PARTS_HAND );
				break;
			case PARTS_FOOT:
				pModel->LoadElement( PARTSMESH_FOOT( nSex ), PARTS_FOOT );
				break;
			}
		}
#endif

#ifdef __CLIENT
		if( PARTS_LWEAPON == dwParts || PARTS_RWEAPON == dwParts || PARTS_SHIELD == dwParts )
			pMover->SetMotion( MTI_STAND, ANILOOP_1PLAY , MOP_FIXED );
#endif //__CLIENT

	} // Unequip


	// When taking off
	if( bEquip == FALSE )
	{
		// The right hand weapon was released above.
		if( nPart == PARTS_RWEAPON )
		{
			if( pInventory )
			{
				FLItemElem* pItemLeft = pInventory->GetEquip( PARTS_LWEAPON );
				if( pItemLeft )	// A weapon remains in the left hand.
				{
					//Move it to the right hand.
					#ifdef __WORLDSERVER
					if( pMover->IsSMMode( SM_RESIST_ATTACK_LEFT ) )
					{
						pMover->m_nAttackResistRight = pMover->m_nAttackResistLeft;
						pMover->m_nAttackResistLeft = 0xff;
						DWORD dwSMTime = pMover->m_dwSMTime[SM_RESIST_ATTACK_LEFT];
						pMover->SetSMMode( SM_RESIST_ATTACK_LEFT, 1 );
						pMover->SetSMMode( SM_RESIST_ATTACK_RIGHT, dwSMTime );
						((FLWSUser*)pMover)->AddResistSMMode( pMover->m_nAttackResistLeft, pMover->m_nAttackResistRight, pMover->m_nDefenseResist );
					}
					#endif // __WORLDSERVER
					
					pInventory->Swap( PARTS_LWEAPON, PARTS_RWEAPON );	
#ifdef __WORLDSERVER			
//sun: 9,10th refining __ULTIMATE
					prj.m_UltimateWeapon.SetDestParamUltimate( pMover, pItemLeft, TRUE, PARTS_RWEAPON );
#endif // __WORLDSERVER

				#ifdef __CLIENT
					((CModelObject*)pModel)->MovePart( PARTS_RWEAPON, PARTS_LWEAPON );
					((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
				#endif //__CLIENT
				}
			}
			else
			{	// fake
				if( pEquipInfo )
				{
					if( pEquipInfo[PARTS_LWEAPON].dwItemID != 0 )
					{
						memcpy( &pEquipInfo[PARTS_RWEAPON], &pEquipInfo[PARTS_LWEAPON], sizeof(EQUIP_INFO) );
						pEquipInfo[PARTS_LWEAPON].dwItemID	= 0;
						pEquipInfo[PARTS_LWEAPON].nOption	= 0;
						pEquipInfo[PARTS_LWEAPON].byFlag	= 0;
					#ifdef __CLIENT
						((CModelObject*)pModel)->MovePart( PARTS_RWEAPON, PARTS_LWEAPON );
						((CModelObject*)pModel)->SetParent( PARTS_RWEAPON, ((CModelObject*)pModel)->GetRHandIdx() );
					#endif	// __CLIENT
					}
				}
			}
		}
	}

#ifdef __CLIENT
	D3DXVECTOR3 vPos = pMover->GetPos();
				
	if( bEquip )
	{
		if( pItemProp )
		{
			if( pItemProp->dwItemKind1 == IK1_WEAPON )
			{
				PLAYSND( SND_INF_EQUIPWEAPON, &vPos );
			}
			else
			if( pItemProp->dwItemKind1 == IK1_GENERAL && pItemProp->dwItemKind2 == IK2_JEWELRY )
			{
				PLAYSND( SND_INF_EQUIPACCESSORY, &vPos );
			}
			else
			if( pItemProp->dwItemKind1 == IK1_ARMOR && pItemProp->dwItemKind2 == IK2_CLOTH )
			{
				PLAYSND( SND_INF_EQUIPCLOTH, &vPos );
			}
			else
			if( pItemProp->dwItemKind1 == IK1_ARMOR && pItemProp->dwItemKind2 == IK2_ARMOR 
				|| pItemProp->dwItemKind2 == IK2_ARMORETC )
			{
				PLAYSND( SND_INF_EQUIPARMOR, &vPos );
			}	
		}
	}
	else
	{
		PLAYSND( SND_INF_INVENTORYDROP, &vPos );		
	}
#endif //__CLIENT

	return TRUE;
}

// Check whether it can be equipped.
//sun: 11, awakening, blessing
BOOL CMover::IsEquipAble( FLItemElem* pItem,BOOL bIgnoreLevel )
{
//sun: 11, awakening, blessing
	if( !pItem )
		return FALSE;
	PT_ITEM_SPEC pItemProp	= pItem->GetProp();
//	OBJID dwObjid	= pItem->m_dwObjId;

	// Broom type check.
	if( pItemProp->dwParts == PARTS_RIDE )
	{
		int nLimitLv = pItemProp->dwFlightLimit;
		if( nLimitLv == NULL_ID )
			nLimitLv = 1;
//sun: all, __NOLIMIT_RIDE_ITEM
		if( pItemProp->dwID == ITEM_INDEX( 26514, II_RID_RID_STI_MAGIC01 ) )
			nLimitLv = 0;
		
		CWorld* pWorld = GetWorld();
		if( pWorld )
		{
			int nAttr	= pWorld->GetHeightAttribute( GetPos().x, GetPos().z );
			
			if( GetFlightLv() < nLimitLv )		// Cannot ride if the flight level is not met.
			{
#ifdef __WORLDSERVER
				if( TRUE == IsPlayer() )
					( (FLWSUser*)this )->AddDefinedText( TID_GAME_USEAIRCRAFT, "" );	// Please wait a moment.
#else // __WORLDSERVER
				g_WndMng.PutString( prj.GetText( TID_GAME_USEAIRCRAFT ), NULL, prj.GetTextColor( TID_GAME_USEAIRCRAFT ) );
#endif // __WORLDSERVER
				return FALSE;
			}
			
			if( !pWorld->m_bFly )
			{
#ifdef __WORLDSERVER
				( (FLWSUser*)this )->AddDefinedText( TID_ERROR_NOFLY, "" );	// This is a no-fly zone.
#else // __WORLDSERVER
				g_WndMng.PutString( prj.GetText( TID_ERROR_NOFLY ), NULL, prj.GetTextColor( TID_ERROR_NOFLY ) );
#endif // __WORLDSERVER
				return FALSE;
			}

			if( HasBuffByIk3( IK3_TEXT_DISGUISE ) )
			{
#ifdef __WORLDSERVER
				( (FLWSUser*)this )->AddDefinedText( TID_QUEST_DISQUISE_NOTFLY, "" );	// You cannot fly while transformed
#else // __WORLDSERVER
				g_WndMng.PutString( prj.GetText( TID_QUEST_DISQUISE_NOTFLY ), NULL, prj.GetTextColor( TID_QUEST_DISQUISE_NOTFLY ) );
#endif // __WORLDSERVER
				return FALSE;
			}
			
			// Must be checked before equipping.
			if( nAttr == HATTR_NOFLY )		// Cannot ride in a no-fly zone.
				return FALSE;
			
		#ifdef __WORLDSERVER
			if( m_pActMover->IsState( OBJSTA_STAND ) == FALSE )
				return FALSE;
		#endif 
		}

//sun: 8, // __S8_PK
#ifdef __WORLDSERVER
		if( IsChaotic() )
		{
			CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( GetPKPropensity() );
			if( !Propensity.nFly )
			{
				((FLWSUser*)this)->AddDefinedText( TID_GAME_CHAOTIC_NOT_FLY );
				return FALSE;
			}
		}
#endif // __WORLDSERVER

//sun: 9, 9-10th pet
#ifdef __WORLDSERVER
		if( HasActivatedEatPet() || HasActivatedSystemPet() )	// Cannot fly if a pet is summoned
		{
			( (FLWSUser*)this )->AddDefinedText( TID_GAME_CANNOT_FLY_WITH_PET );
			return FALSE;
		}
#endif	// __WORLDSERVER
	}

	// For non-weapons (armor), check gender.
	{
		// Gender check ( weapons excluded )
		if( pItemProp->dwItemSex != NULL_ID && pItemProp->dwItemSex != GetSex() )
		{
#ifdef __WORLDSERVER
			if( TRUE == IsPlayer() )
				( (FLWSUser*)this )->AddDefinedText( TID_GAME_WRONGSEX, "\"%s\"", pItemProp->szName );
#endif	// __WORLDSERVER
			return FALSE;
		} // Gender
	}// Weapon
	
	// Check job when wearing armor.
	if( pItemProp->dwItemKind1 != IK1_WEAPON )
	{
		if( pItemProp->dwItemJob != NULL_ID && FALSE == IsInteriorityJob( pItemProp->dwItemJob ) ) {
#ifdef __WORLDSERVER
			if( TRUE == IsPlayer() )
				( (FLWSUser*)this )->AddDefinedText( TID_GAME_WRONGJOB, "\"%s\"", pItemProp->szName );
#endif	// __WORLDSERVER
			return FALSE;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// mirchang_100820 Set time-limited item..
	if( pItem->IsFlag( FLItemElem::expired ) == TRUE )
	{
#ifdef __WORLDSERVER
		if( IsPlayer() == TRUE )
		{
			( (FLWSUser*)this )->AddDefinedText( TID_GAME_ITEM_EXPIRED );
		}
#endif	// __WORLDSERVER
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	// Check the item's required job.
	if( pItemProp->dwItemKind1 == IK1_WEAPON )		// When trying to equip a weapon type
	{
		if( pItemProp->dwItemJob != NULL_ID && FALSE == IsInteriorityJob( pItemProp->dwItemJob ) )	// If a required job is specified on the item and
		{
#ifdef __WORLDSERVER
			if( TRUE == IsPlayer() )
				( (FLWSUser*)this )->AddDefinedText( TID_GAME_WRONGJOB, "\"%s\"", pItemProp->szName );
#endif	// __WORLDSERVER
			return FALSE;
		}
	}

	if( !g_eLocal.GetState( EVE_SCHOOL ) && !bIgnoreLevel )
	{

		// Check the item's required level.
		if( pItem->CanUseLevel( this ) == false )	// Cannot equip if level is not met.
		{
#ifdef __WORLDSERVER
			if( TRUE == IsPlayer() )
			{
				//sun: 11, awakening, blessing
				( (FLWSUser*)this )->AddDefinedText( TID_GAME_REQLEVEL, "\"%d\"", pItem->GetMinLimitLevel() );
			}
#endif	// __WORLDSERVER
			return FALSE;
		}
		// Equip jewelry type
		if( pItemProp->dwItemKind2 == IK2_JEWELRY )
		{
			if( pItem->CanUseLevel( this ) == false )	// Cannot equip if level is not met.
			{
#ifdef __WORLDSERVER
				if( TRUE == IsPlayer() )
				{
					//sun: 11, awakening, blessing
					( (FLWSUser*)this )->AddDefinedText( TID_GAME_REQLEVEL, "\"%d\"", pItem->GetMinLimitLevel() );
				}
#endif	// __WORLDSERVER
				return FALSE;
			}
		}

	}

	PT_ITEM_SPEC pHandItemProp	= NULL;
	
	// Fetch the held weapon property.
	FLItemElem *pItemElem = m_Inventory.GetEquip( PARTS_RWEAPON );		
	if( pItemElem )
	{
		pHandItemProp = pItemElem->GetProp();
	}

	// When trying to wear arrows, they must be worn only with a bow
	if( pItemProp->dwItemKind3 == IK3_ARROW && ( pHandItemProp == NULL || pHandItemProp->dwItemKind3 != IK3_BOW ) )
		return FALSE;			

#ifdef __ADDWEAPON_CROSSBOW16
	if( pItemProp->dwItemKind3 == IK3_CROSSARROW && ( pHandItemProp == NULL || pHandItemProp->dwItemKind3 != IK3_CROSSBOW ) )
		return FALSE;
#endif //__ADDWEAPON_CROSSBOW16

	return TRUE;
}

//
//
// Check whether pItemElem can be taken off.
BOOL CMover::IsUnEquipAble( PT_ITEM_SPEC pItemProp )
{
	if( pItemProp->dwParts == PARTS_RIDE )
	{
		if( m_pActMover->IsSit() )	// Taking off a broom is forbidden while sitting
			return FALSE;

		if( GetWorld() )	// May be NULL when called from RedoEquip. If NULL, just take it off
		{
			int nAttr = GetWorld()->GetHeightAttribute( GetPos().x, GetPos().z );		// Read the attribute of the destination position.
			// Cannot dismount in a no-fly or no-walk or no-move area.
			if( (nAttr == HATTR_NOFLY || nAttr == HATTR_NOWALK || nAttr == HATTR_NOMOVE ) )		
				return FALSE;
		}
	}

	if( g_eLocal.GetState( EVE_SCHOOL ) && pItemProp->dwItemKind3 == IK3_CLOAK )
		return FALSE;
	
	return TRUE;
}

//
//
// Normal item equip, unequip
BOOL CMover::DoEquip( FLItemElem* pItemElem, BOOL bEquip, int nPart )
{
	PT_ITEM_SPEC pItemProp = pItemElem->GetProp();
	
	if( IsDie() )	// Equipping/unequipping is forbidden while dead
	{
		return FALSE;
	}

	if( bEquip )
	{
		if( pItemProp->dwParts == PARTS_RIDE && m_Inventory.GetEquip( PARTS_RIDE ) )
			return FALSE;
		if( pItemProp->dwParts == PARTS_RIDE && pItemElem && pItemElem->IsFlag( FLItemElem::expired ) )
			return FALSE;
//sun: 11, awakening, blessing
		if( IsEquipAble( pItemElem ) == FALSE )
			return FALSE;
	}
	else
	{
		if( IsUnEquipAble( pItemProp ) == FALSE )
			return FALSE;
	}

	EQUIP_INFO equipInfo;
	equipInfo.dwItemID	= pItemElem->m_dwItemId;
	equipInfo.nOption	= pItemElem->GetAttrOption();
	equipInfo.byFlag	= pItemElem->m_byFlag;
	BOOL bResult = DoEquip( GetSex(), m_dwSkinSet, pItemElem, nPart, equipInfo, &m_Inventory, m_aEquipInfo, (CModelObject*)m_pModel, bEquip, this );
		
	if( !bResult )	// 2004/04/27
		return FALSE;

#ifndef __CLIENT
	if( bEquip )
	{
		SetDestParamEquip( pItemProp, pItemElem );		// Set the DestParam of the equipped gear

		if( pItemProp->nBindCondition == BIND_CONDITION_USE
			&& pItemElem->IsFlag( FLItemElem::binds ) == FALSE
			&& pItemElem->IsFlag( FLItemElem::reset_bind ) == FALSE )
		{
			pItemElem->SetFlag( FLItemElem::binds );
			UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_FLAG, MAKELONG( pItemElem->m_dwObjIndex, pItemElem->m_byFlag ) );
		}

		else if( pItemProp->nResetBindCondition == BIND_CONDITION_USE
			&& pItemElem->IsFlag( FLItemElem::binds ) == FALSE
			&& pItemElem->IsFlag( FLItemElem::reset_bind ) == TRUE )
		{
			pItemElem->SetFlag( FLItemElem::binds );
			UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_FLAG, MAKELONG( pItemElem->m_dwObjIndex, pItemElem->m_byFlag ) );
		}
	}
	else
	if( bEquip == FALSE )
	{
		ResetDestParamEquip( pItemProp, pItemElem );	// Reset the DestParam of the gear being removed
		
		if( pItemProp->dwItemKind1 == IK1_WEAPON ) 
		{
			if( m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) )
				SendActMsg( OBJMSG_MODE_PEACE );
		}

	}
#endif	// __CLIENT

	if( pItemProp->dwParts == PARTS_RIDE )
	{
		if( bEquip )
		{
#ifdef __CLIENT	
			if( IsPlayer() )
			{
				if( g_WndMng.m_pWndWorld->m_bFirstFlying == FALSE )
				{
					PlayMusic(BGM_TH_FLYING);
					g_WndMng.m_pWndWorld->m_bFirstFlying = TRUE;
				}
				else
				{
					PlayMusic(BGM_EV_LIGHTWING);
				}
				g_WndMng.m_bAutoRun = FALSE;
			}
#endif//__CLIENT				
			SendActMsg( OBJMSG_MODE_FLY, pItemProp->dwID, 0, 1 );
		}
		else
		{
			SendActMsg( OBJMSG_MODE_GROUND, 0, 0, 1 );
		}
		ClearDest();	// 2004/04/30
	}

	// Handling when wearing a cloak.
	if( bEquip )
	{
		if( pItemProp->dwID == ITEM_INDEX( 4601, II_ARM_S_CLO_CLO_BLANK ) )		// Plain guild-only cloak.
		{
			m_idGuildCloak = pItemElem->m_idGuild;			// Receive the guild id embedded in the cloak.
#ifdef __XCLOAK
			m_pCloakTexture = g_GuildTexture.LoadGuildTexture( pItemElem->m_idGuild );
#endif
		} 
		else
		{
#ifdef __XCLOAK
			m_pCloakTexture = NULL;
			m_idGuildCloak = 0;			// Receive the guild id embedded in the cloak.
#endif
		}
	}

	UpdateBoundBox();
	UpdateParam();

	return bResult;
}


#ifdef __CLIENT
// This Method, which uses only dwItemIndex when equipping, is used for Fake items
// A case where pModel has a value is somewhat special. In that case, the internal equip-related settings do not change even after equipping/unequipping.
BOOL CMover::DoFakeEquip( const EQUIP_INFO & rEquipInfo, BOOL bEquip, int nPart, CModelObject* pModel )
{
	BOOL bResult;
	if( pModel )
		bResult	= CMover::DoEquip( GetSex(), m_dwSkinSet, NULL, nPart, rEquipInfo, NULL, m_aEquipInfo, (CModelObject*)pModel, bEquip, this );
	else
		bResult = CMover::DoEquip( GetSex(), m_dwSkinSet, NULL, nPart, rEquipInfo, NULL, m_aEquipInfo, (CModelObject*)m_pModel, bEquip, this );

	if( !bResult )	// 2004/04/27
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "return FALSE" ) );
		return FALSE;
	}

	UpdateBoundBox();
	UpdateParam();

	PT_ITEM_SPEC pProp = g_xSpecManager->GetSpecItem( rEquipInfo.dwItemID );
#ifndef __CLIENT
	if( pProp && pProp->dwItemKind1 >= IK2_WEAPON_DIRECT && pProp->dwItemKind1 <= IK2_WEAPON_MAGIC )
	{
		if( bEquip ) {
			if( !m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) )
				SendActMsg( OBJMSG_MODE_COMBAT );
		}
		else {
			if( m_pActMover->IsStateFlag( OBJSTAF_COMBAT ) )
				SendActMsg( OBJMSG_MODE_PEACE );
		}
	}
#endif	// __CLIENT
	
	
	if( pProp->dwParts == PARTS_RIDE )
	{
		if( bEquip )
		{
			SendActMsg( OBJMSG_MODE_FLY, pProp->dwID, 0, 1 );
			ClearDest();
		}
		else
		{
			SendActMsg( OBJMSG_MODE_GROUND, 0, 0, 1 );
			ClearDest();
		}
	}
	// Handling when wearing a cloak.
	if( bEquip )
	{
		if( pProp->dwID == ITEM_INDEX( 4601, II_ARM_S_CLO_CLO_BLANK ) )		// Plain guild-only cloak.
		{
#ifdef __XCLOAK
			m_pCloakTexture = g_GuildTexture.LoadGuildTexture( m_idGuildCloak );
#endif
		} else
		{
#ifdef __XCLOAK
			m_pCloakTexture = NULL;
#endif
		}
	}

	return bResult;
}
#endif // CLIENT

void CMover::RedoEquip( BOOL fFakeParts, BOOL bDestParam )
{
	FLItemElem* pItemElem = NULL;
	PT_ITEM_SPEC pItemProp	= NULL;
	BOOL bEquip;

	// Pre-processing for the item to be equipped
	for( DWORD i = 0; i < MAX_HUMAN_PARTS; i++ )
	{
		bEquip	= fFakeParts? ( m_aEquipInfo[i].dwItemID != 0 ) : ( m_Inventory.GetEquip( i ) != NULL );
		if( bEquip )
		{
			pItemElem = NULL;			pItemProp = NULL;
			
			// Fetch the property of the equipped item.
			if( !fFakeParts )	// Is it real equipment.
			{
				pItemElem	= m_Inventory.GetEquip( i );
				if( NULL != pItemElem )
					pItemProp	= pItemElem->GetProp();
			}
			else
			{
				pItemProp	= g_xSpecManager->GetSpecItem( m_aEquipInfo[i].dwItemID );
			}

			
				
			if( ( pItemProp != NULL && pItemProp->dwID > 0 && 
				( pItemProp->dwParts == i || pItemProp->dwPartsub == i || 
				  (pItemProp->dwParts == PARTS_RWEAPON && i == PARTS_LWEAPON) )		// RWEAPON is treated as the same as LWEAPON.
				) &&
				( fFakeParts || m_Inventory.IsEquip( pItemElem->m_dwObjId ) ) )
			{
				// Going to equip a broom and
				if( i == PARTS_RIDE )
				{
					if( FALSE == m_pActMover->IsFly() )	// if not in flight
					{
//						FLERROR_LOG( PROGRAM_NAME, _T( "OBJSTAF_FLY" ) );
						SendActMsg( OBJMSG_MODE_FLY, pItemProp->dwID, 0, 1 );	// Switch to flight mode
					}
					if( m_dwRideItemIdx == 0 )	// If there is no broom ID
					{
//						FLERROR_LOG( PROGRAM_NAME, _T( "m_dwRideItemIdx	= pItemProp->dwID" ) );
						m_dwRideItemIdx	= pItemProp->dwID;	// Value correction.
					}
				} 
				if( pItemProp->dwID == ITEM_INDEX( 4601, II_ARM_S_CLO_CLO_BLANK ) )		// Plain guild-only cloak.
				{
					if( pItemElem )		// Server / client (active mover)
						m_idGuildCloak = pItemElem->m_idGuild;
 #ifdef __XCLOAK
					m_pCloakTexture = g_GuildTexture.LoadGuildTexture( m_idGuildCloak );
 #endif
				}
				if( pItemElem )
					m_aEquipInfo[i].nOption	= pItemElem->GetAttrOption();

				if( bDestParam )
				{
					SetDestParamEquip( pItemProp, pItemElem, TRUE );
//sun: 9,10th refining __ULTIMATE
					if( i == PARTS_RWEAPON )
						prj.m_UltimateWeapon.SetDestParamUltimate( this, pItemElem, TRUE, PARTS_RWEAPON );
				}
			}
			else
			{
				//gmpbigsun( 20120227 ): log removed
				//FLERROR_LOG( PROGRAM_NAME, _T( "Illegal dwParts, %s, %d" ), m_szName, i );
				m_aEquipInfo[i].dwItemID	= 0;
			}
		}
		else 
		{	// Nothing to equip.
			if( i == PARTS_RIDE )	// A broom is not equipped, but
			{
				if( m_pActMover->IsFly() )	// is in flight.
				{
//					FLERROR_LOG( PROGRAM_NAME, _T( "OBJSTAF_GROUND" ) );
					SendActMsg( OBJMSG_MODE_GROUND, 0, 0, 1 );	// Then must switch to ground mode.
				}
				if( m_dwRideItemIdx != 0 )		// The broom index should also be 0, but something is there.
				{
//					FLERROR_LOG( PROGRAM_NAME, _T( "m_dwRideItemIdx	= 0" ) );
					m_dwRideItemIdx		= 0;	// Then clear to 0.
				}
				if( m_Inventory.GetEquip( i ) )
				{
//					FLERROR_LOG( PROGRAM_NAME, _T( "pRide is not null" ) );
					m_Inventory.UnEquip( i );
				}
			}
		}
	}


	pItemElem	= m_Inventory.GetEquip( PARTS_RWEAPON );		// It seems all parts could be put in uniformly like this in the loop above.
	if( pItemElem )
	{
		m_aEquipInfo[PARTS_RWEAPON].nOption	= pItemElem->GetAttrOption();
	}
	pItemElem	= m_Inventory.GetEquip( PARTS_LWEAPON );
	if( pItemElem )
	{
		m_aEquipInfo[PARTS_LWEAPON].nOption	= pItemElem->GetAttrOption();
	}

	// The item is actually equipped.
	UpdateParts( fFakeParts );

#ifdef __WORLDSERVER
	InvalidEquipOff( fFakeParts );		// If gear that should not be equipped is equipped, take it off
#endif

	if( bDestParam )
	{
		int nAbilityOption	= GetSetItem();
		if( nAbilityOption > 0 )
			SetSetItemAvail( nAbilityOption );

		
		SetDestParamSetItem( NULL );
	}
}

// If gear that should not be equipped is equipped, take it off
int	CMover::InvalidEquipOff( BOOL bFakeParts )
{
	FLItemElem* pItemElem = NULL;
	PT_ITEM_SPEC pItemProp	= NULL;
	int		i;

	for( i = 0; i < MAX_HUMAN_PARTS; i ++ )
	{
		pItemElem = NULL;		
		pItemProp = NULL;

		// Fetch the property of the equipped item.
		if( bFakeParts )	// Fake equipment
		{
			if( m_aEquipInfo[i].dwItemID	== 0 )	continue;
			pItemProp	= g_xSpecManager->GetSpecItem( m_aEquipInfo[i].dwItemID );
		}
		else
		{
			pItemElem = m_Inventory.GetEquip( i );
			if( pItemElem )
				pItemProp  = pItemElem->GetProp();	
		}

		if( pItemProp == NULL )	
			continue;	// Fail if there is no property.

//sun: 8, // __S8_PK
//sun: 11, awakening, blessing
		if( IsEquipAble( pItemElem,TRUE ) == FALSE )	// This is an item that cannot be equipped.
//!		if( IsEquipAble( pItemProp, pItemElem->m_dwObjId, TRUE ) == FALSE )	// This is an item that cannot be equipped..
//!		if( IsEquipAble( pItemProp, pItemElem->m_dwObjId) == FALSE )	// This is an item that cannot be equipped..
		{
			if( pItemElem )
			{
				if( DoEquip( pItemElem, FALSE ) == FALSE )		// Take it off.
				{
				#ifdef __WORLDSERVER
					// Failed to take off. Reasons such as the inventory being full, etc.
					#ifndef _DEBUG
						FLERROR_LOG( PROGRAM_NAME, _T( "Failed to take off item:%s" ), GetName() );
					#endif
				#endif
				}
			} 
		}
	} // for
	
	return FALSE;
}

void CMover::SetDestParamEquip( PT_ITEM_SPEC pItemProp, FLItemElem* pItemElem, BOOL bIgnoreSetItem )
{
	if( pItemProp == NULL || pItemElem == NULL )
	{
		return;
	}

	if( pItemElem->IsFlag( FLItemElem::expired ) )
	{
		return;
	}

	for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
	{
		if( pItemProp->dwDestParam[ Nth ] != NULL_ID )
		{
			SetDestParam( pItemProp->dwDestParam[ Nth ], pItemProp->nAdjParamVal[ Nth ], pItemProp->dwChgParamVal[ Nth ] );
		}
	}
// 	if( pItemProp->dwDestParam[0] != -1 )
// 	{
// 		SetDestParam( pItemProp->dwDestParam[0], pItemProp->nAdjParamVal[0], pItemProp->dwChgParamVal[0] );
// 	}
// 	if( pItemProp->dwDestParam[1] != -1 )
// 	{
// 		SetDestParam( pItemProp->dwDestParam[1], pItemProp->nAdjParamVal[1], pItemProp->dwChgParamVal[1] );
// 	}
// 	if( pItemProp->dwDestParam[2] != -1 )
// 	{
// 		SetDestParam( pItemProp->dwDestParam[2], pItemProp->nAdjParamVal[2], pItemProp->dwChgParamVal[2] );
// 	}
	
	// Set when the item has an elemental attribute attached.
	
	// If it is armor and has an element option value...
	if( pItemElem && pItemElem->m_nResistAbilityOption && pItemElem->GetProp()->dwItemKind1 == IK1_ARMOR )
	{
		if( pItemElem->m_byItemResist != SAI79::NO_PROP )
		{
			int nStrong = GetStrongDST( pItemElem->m_byItemResist );
			int nWeak   = GetWeakDST( pItemElem->m_byItemResist );

			SetDestParam( nWeak,  -pItemElem->m_nResistAbilityOption*2, NULL_CHGPARAM );
			SetDestParam( nStrong, pItemElem->m_nResistAbilityOption*2, NULL_CHGPARAM );
		}
	}
	else
	{
		if( pItemProp->nItemResistElecricity )
			SetDestParam( DST_RESIST_ELECTRICITY, pItemProp->nItemResistElecricity, NULL_CHGPARAM );
		if( pItemProp->nItemResistFire )
			SetDestParam( DST_RESIST_FIRE, pItemProp->nItemResistFire, NULL_CHGPARAM );
		if( pItemProp->nItemResistWind )
			SetDestParam( DST_RESIST_WIND, pItemProp->nItemResistWind, NULL_CHGPARAM );
		if( pItemProp->nItemResistWater )
			SetDestParam( DST_RESIST_WATER, pItemProp->nItemResistWater, NULL_CHGPARAM );
		if( pItemProp->nItemResistEarth )
			SetDestParam( DST_RESIST_EARTH, pItemProp->nItemResistEarth, NULL_CHGPARAM );
	}

//sun: 11, gathering system
	CAccessoryProperty* pProperty	= CAccessoryProperty::GetInstance();
	if( pItemElem && pItemElem->IsAccessory() )		// Accessory
	{
		const std::vector<SINGLE_DST>* pDst	= pProperty->GetDst( pItemElem->m_dwItemId, pItemElem->GetAbilityOption() );
		if( pDst != NULL && pDst->empty() == false )
		{
			const size_t nSize	= pDst->size();
			for( size_t i = 0; i < nSize; i++ )
			{
				SetDestParam( (*pDst).at( i ).nDst, (*pDst).at( i ).nAdj, NULL_CHGPARAM );
			}
		}
	}

#ifdef __WORLDSERVER
	for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
	{
		if( pItemProp->dwDestParam[ Nth ] == DST_GIFTBOX )
		{
			AddBuff( BUFF_EQUIP, static_cast<WORD>( pItemProp->dwID ), 1, 999999999, 0, BT_TICK );	// TODO
			break;
		}
	}

// 	if( pItemProp->dwDestParam[0] == DST_GIFTBOX || pItemProp->dwDestParam[1] == DST_GIFTBOX || pItemProp->dwDestParam[2] == DST_GIFTBOX )
// 		AddBuff( BUFF_EQUIP, (WORD)( pItemProp->dwID ), 1, 999999999, 0, BT_TICK );	// TODO
#endif // __WORLDSERVER

	if( !bIgnoreSetItem )
	{
		if( pItemElem )
		{
			int nAbilityOption	= GetSetItem( pItemElem );
			if( nAbilityOption > 0 )
				SetSetItemAvail( nAbilityOption );
			SetDestParamSetItem( pItemElem );
		}
	}

	if( pItemElem && !pItemElem->IsFlag( FLItemElem::expired ) )
	{
		DestParamPiercingAvail( pItemElem, TRUE );
		SetDestParamRandomOpt( pItemElem );
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
		DestParamGemAvail( pItemElem, TRUE );
#endif
	}
}

void CMover::ResetDestParamEquip( PT_ITEM_SPEC pItemProp, FLItemElem* pItemElem )
{
	if( pItemProp == NULL || pItemElem == NULL )
	{
		return;
	}

	if( pItemElem->IsFlag( FLItemElem::expired ) )
	{
		return;
	}

	for( size_t Nth = 0; Nth < MAX_ITEM_PARAM; ++Nth )
	{
		if( pItemProp->dwDestParam[ Nth ] != NULL_ID )
		{
			ResetDestParam( pItemProp->dwDestParam[ Nth ], pItemProp->nAdjParamVal[ Nth ] );
		}
	}

// 	if( pItemProp->dwDestParam1 != -1 )
// 		ResetDestParam( pItemProp->dwDestParam1, pItemProp->nAdjParamVal1 );
// 	if( pItemProp->dwDestParam2 != -1 )
// 		ResetDestParam( pItemProp->dwDestParam2, pItemProp->nAdjParamVal2 );
// //sun: 10, __PROP_0827
// 	if( pItemProp->dwDestParam3 != -1 )
// 		ResetDestParam( pItemProp->dwDestParam3, pItemProp->nAdjParamVal3 );
	
	if( pItemElem->m_nResistAbilityOption && pItemElem->GetProp()->dwItemKind1 == IK1_ARMOR )
	{
		if( pItemElem->m_byItemResist != SAI79::NO_PROP )
		{
			int nSelf   = GetSelfDST( pItemElem->m_byItemResist );
			int nStrong = GetStrongDST( pItemElem->m_byItemResist );
			int nWeak   = GetWeakDST( pItemElem->m_byItemResist );

			if( g_xFlyffConfig->GetMainLanguage() == LANG_THA )			
			{
				float fResult = ((float)pItemElem->m_nResistAbilityOption+1.2f) * (0.7f+(float)(pItemElem->m_nResistAbilityOption*0.01f));
				int nResult = (int)( fResult * fResult );

				ResetDestParam( nSelf,   nResult );
				ResetDestParam( nWeak,  -nResult/2 );
				ResetDestParam( nStrong, nResult/2 );
			}
			else
			{
				ResetDestParam( nWeak,  -pItemElem->m_nResistAbilityOption*2 );
				ResetDestParam( nStrong, pItemElem->m_nResistAbilityOption*2 );
			}
		}
	} 
	else
	{	
		if( pItemProp->nItemResistElecricity )
			ResetDestParam( DST_RESIST_ELECTRICITY, pItemProp->nItemResistElecricity);
		if( pItemProp->nItemResistFire )
			ResetDestParam( DST_RESIST_FIRE, pItemProp->nItemResistFire );
		if( pItemProp->nItemResistWind )
			ResetDestParam( DST_RESIST_WIND, pItemProp->nItemResistWind );
		if( pItemProp->nItemResistWater )
			ResetDestParam( DST_RESIST_WATER, pItemProp->nItemResistWater );
		if( pItemProp->nItemResistEarth )
			ResetDestParam( DST_RESIST_EARTH, pItemProp->nItemResistEarth );
	}

	if( pItemElem )
	{
//sun: 11, gathering system
		CAccessoryProperty* pProperty	= CAccessoryProperty::GetInstance();
		if( pItemElem->IsAccessory() )		// Accessory
		{
			const std::vector<SINGLE_DST>* pDst	= pProperty->GetDst( pItemElem->m_dwItemId, pItemElem->GetAbilityOption() );
			if( pDst != NULL && pDst->empty() == false )
			{
				const size_t nSize	= pDst->size();
				for( size_t i = 0; i < nSize; i++ )
				{
					ResetDestParam( (*pDst).at( i ).nDst, (*pDst).at( i ).nAdj );
				}
			}
		}

#ifdef __WORLDSERVER
		if( pItemProp->dwDestParam[0] == DST_GIFTBOX || pItemProp->dwDestParam[1] == DST_GIFTBOX || pItemProp->dwDestParam[2] == DST_GIFTBOX )
		{
			((FLWSUser*)this)->RemoveBuff( BUFF_EQUIP, (WORD)( pItemProp->dwID ) );
		}
#endif // __WORLDSERVER

		int nAbilityOption	= GetSetItem( pItemElem );
		if( nAbilityOption > 0 )
			ResetSetItemAvail( nAbilityOption );
		DestParamPiercingAvail( pItemElem, FALSE );
		ResetDestParamSetItem( pItemElem );
		ResetDestParamRandomOpt( pItemElem );
#ifdef COSTUME_UPGRADE_ENHANCEMENT_GEM
		DestParamGemAvail( pItemElem, FALSE );
#endif
	}
}


// Acquire money
void CMover::PickupGold( int nGold, BOOL bDropMob )
{
	FLASSERT( nGold > 0 );
	if( nGold <= 0 )
	{
		FLERROR_LOG( PROGRAM_NAME, _T( "%s PickupGold - %d" ), GetName(), nGold );
		return;
	}

#ifdef __WORLDSERVER
	CParty *pParty	= g_PartyMng.GetParty( m_idparty );
	if( pParty && pParty->IsMember( m_idPlayer ) && bDropMob )	// Only money dropped by mobs is distributed when there is a party.
	{
		// When picking up money with a party, the money is distributed.
		// Only money dropped by monsters should be distributed.
//		int nNumInsideMember = 1;		// Check how many people are within xx meters radius around the person picking up money..
		
		int	nMaxListMember = 0;
		FLWSUser* pMember	= NULL;
		int i;
//		float fDist;
		D3DXVECTOR3	vDist;

		// Select only the members within the radius of the money picker.
		//mem_set( pListMember, 0, sizeof(pListMember) );
		FLWSUser *pListMember[MAX_PTMEMBER_SIZE] = { 0 };
		for( i = 0; i < pParty->m_nSizeofMember; i++ )
		{
			pMember	= g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
			/*
			if( IsValidObj( pMember ) )
			{
				vDist = pMember->GetPos() - GetPos();
				fDist = D3DXVec3LengthSq( &vDist );		// Distance between the money picker and the member.
				if( fDist < 32.0f * 32.0f )				// If less than xx meters
				{
					pListMember[ nMaxListMember++ ] = pMember;
				}
			}
			*/ //2009.01.21 // Added layer to the radius check
			if( IsValidArea( pMember, 32.0f ) )
				pListMember[ nMaxListMember++ ] = pMember;
		}

		if( nMaxListMember > 0 )
		{
			int nShare = nGold / nMaxListMember;		// Each member's share
			int nRest  = nGold % nMaxListMember;		// Remainder after dividing.
			if( nShare )	// When there is a share.
			{
				for( i = 0; i < nMaxListMember; i++ )
				{
					pMember = pListMember[i];
					pMember->PickupGoldCore( nShare );
				}
			}

			// The remainder goes to one person at random.
			if( nRest )
			{
				pMember = pListMember[ random(nMaxListMember) ];	
				pMember->PickupGoldCore( nRest );
			}
		}
		else
		{
			FLERROR_LOG( LOG_PARTY_ERROR, _T( "party pick money error:%s %d %d" ), GetName(), pParty->m_nSizeofMember, nMaxListMember );
			for( i = 0; i < pParty->m_nSizeofMember; i ++ )
			{
				pMember		= g_xWSUserManager->GetUserByPlayerID( pParty->m_aMember[i].m_uPlayerId );
				if( IsValidObj( pMember ) )
				{
					FLERROR_LOG( LOG_PARTY_ERROR, _T( "%d %s" ), i, pMember->GetName() );
				}
			}
		}
	} 
	else
#endif // WORLDSERVER	
	{
		// When there is no party
		PickupGoldCore( nGold );
	}
}


void CMover::PickupGoldCore( int nGold )
{
	if( AddGold( nGold ) == FALSE )
		return;

#ifdef __WORLDSERVER
	if( IsPlayer() )
	{
		((FLWSUser*)this)->AddGoldText( nGold );
		if( nGold >= 500 )
		{
			LogItemInfo aLogItem;
			//aLogItem.Action = "R";
			//aLogItem.SendName = "GROUND";
			//aLogItem.RecvName = GetName();
			FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "R" );
			FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), "GROUND" );
			FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), GetName() );

			aLogItem.WorldId = GetWorld()->GetID();
			aLogItem.Gold = GetGold() - nGold;
			aLogItem.Gold2 = GetGold();
			//aLogItem.ItemName = "SEED";
			FLSPrintf( aLogItem.kLogItem.szItemName, _countof( aLogItem.kLogItem.szItemName ), "%d", ITEM_INDEX( 12, II_GOLD_SEED1 ) );
			aLogItem.kLogItem.nQuantity = nGold;
			g_DPSrvr.OnLogItem( aLogItem );
		}										
	}
#endif	// __WORLDSERVER
}


#ifdef __WORLDSERVER
// Drop money on the ground.  bPK - when PK'd
CItem* CMover::DropGold( DWORD dwGold, const D3DXVECTOR3& vPos, BOOL bPK )
{
	if( IsDropableState( bPK ) == FALSE )
		return NULL;

	CWorld *pWorld = GetWorld();

	int nGold	= (int)dwGold;
//	if( nGold > 0 && nGold <= (int)GetGold() )
	if( nGold > 0 && CheckUserGold( nGold, false ) == true )
	{
		if( nGold >= 500 )
		{
			LogItemInfo aLogItem;
			//aLogItem.Action = "D";
			//aLogItem.SendName = GetName();
			//aLogItem.RecvName = "GROUND";	// Thrown on the ground

			FLStrcpy( aLogItem.Action, _countof( aLogItem.Action ), "D" );
			FLStrcpy( aLogItem.SendName, _countof( aLogItem.SendName ), GetName() );
			FLStrcpy( aLogItem.RecvName, _countof( aLogItem.RecvName ), "GROUND" );

			aLogItem.WorldId = pWorld->GetID();
			aLogItem.Gold = GetGold();
			aLogItem.Gold2 = GetGold() - nGold;
			//aLogItem.ItemName = "SEED";
			FLSPrintf( aLogItem.kLogItem.szItemName, _countof( aLogItem.kLogItem.szItemName ), "%d", ITEM_INDEX( 12, II_GOLD_SEED1 ) );
			aLogItem.kLogItem.nQuantity = nGold;
			g_DPSrvr.OnLogItem( aLogItem );
		}

		AddGold( -nGold );

		FLItemElem* pItemElem	= new FLItemElem;
		
		if( nGold <= (int)g_xSpecManager->GetSpecItem( ITEM_INDEX( 12, II_GOLD_SEED1 ) )->dwAbilityMax )
			pItemElem->m_dwItemId	= ITEM_INDEX( 12, II_GOLD_SEED1 );
		else if( nGold <= (int)g_xSpecManager->GetSpecItem( ITEM_INDEX( 13, II_GOLD_SEED2 ) )->dwAbilityMax )
			pItemElem->m_dwItemId	= ITEM_INDEX( 13, II_GOLD_SEED2 );
		else if( nGold <= (int)g_xSpecManager->GetSpecItem( ITEM_INDEX( 14, II_GOLD_SEED3 ) )->dwAbilityMax )
			pItemElem->m_dwItemId	= ITEM_INDEX( 14, II_GOLD_SEED3 );
		else
			pItemElem->m_dwItemId	= ITEM_INDEX( 15, II_GOLD_SEED4 );

		pItemElem->m_nItemNum	= (int)nGold;				// Do not use after __NPP_050308
		pItemElem->m_nHitPoint  = nGold;					// This variable is used to make money be dropped as an int

		CItem* pItem	= new CItem;
		pItem->m_pItemBase	= pItemElem;
		pItem->SetIndex( D3DDEVICE, pItemElem->m_dwItemId );
		pItem->SetPos( vPos );
		pItem->SetAngle( (float)xRandom( 360 ) );
		pItem->m_dwDropTime		= timeGetTime();	
		if( pWorld->ADDOBJ( pItem, TRUE, GetLayer() ) == TRUE )
		{
			return pItem;
		}
		else
		{
			SAFE_DELETE( pItem );
		}
	}
	
	return NULL;
}
#endif // __WORLDSERVER



#ifdef __CLIENT
BOOL CMover::GetEquipFlag( int nParts, BYTE* pbyFlag )
{
	if( IsActiveMover() )
	{
		FLItemElem* pItemElem	= GetEquipItem( nParts );
		if( pItemElem )
		{
			*pbyFlag	= pItemElem->m_byFlag;
			return TRUE;
		}
		return FALSE;
	}
	else
	{
		if( nParts < 0 || nParts >= MAX_HUMAN_PARTS )
			return FALSE;

		if( m_aEquipInfo[nParts].dwItemID != 0 )
		{
			*pbyFlag	= m_aEquipInfo[nParts].byFlag;
			return TRUE;
		}
		return FALSE;
	}
}
#endif	// __CLIENT


// Equip/unequip equipment.
// pItemElem - item to equip/unequip
// bEquip - TRUE equip
// nPart - parts number
void CMover::EquipItem( FLItemElem *pItemElem, BOOL bEquip, int nPart )
{
	if( m_pActMover && m_pActMover->IsActAttack() )
		return;

	if( DoEquip( pItemElem, bEquip, nPart ) )
	{
	#ifdef __WORLDSERVER
		
		g_xApplyItemEffect->RefreshAllEquipActiveSkill( this );

		g_xWSUserManager->AddDoEquip( this, nPart, pItemElem, static_cast< BYTE >( bEquip ) );
		if( pItemElem->GetProp()->dwParts == PARTS_RIDE && pItemElem->GetProp()->dwItemJob == JOB_VAGRANT && bEquip == FALSE )
//			( ( pItemElem->m_dwItemId == II_RID_RID_BOR_EVEINSHOVER || pItemElem->m_dwItemId == ITEM_INDEX( 5801, II_RID_RID_BOR_LADOLF ) ) && bEquip == FALSE )
			RemoveItem( pItemElem->m_dwObjId, pItemElem->m_nItemNum );
	#endif // __WORLDSERVER
	}
}

// Dismount from the mount.
void CMover::UnequipRide()
{
	if( IsPlayer() )
	{
		FLItemElem* pItemElem = GetEquipItem( PARTS_RIDE );
		if( pItemElem )
			EquipItem( pItemElem, FALSE, -1 );	// -1 parts number
	}
}

void CMover::ClearEquipInfo()
{
	memset( m_aEquipInfo, 0, sizeof(m_aEquipInfo) );
// 	for( int i = 0; i < MAX_HUMAN_PARTS; i++ )
// 		m_aEquipInfo[i].dwId = NULL_ID;
}
