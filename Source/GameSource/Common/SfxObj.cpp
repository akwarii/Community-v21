#include "stdafx.h"
#include "Sfx.h"

#ifdef __CLIENT
#include "../Neuz/dpclient.h"
extern	CDPClient	g_DPlay;
#endif	// __CLIENT


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSfx::CSfx()
{
	m_dwType = OT_SFX;
	m_idSrc = NULL_ID;
	m_idDest = NULL_ID;
	m_vPosDest = D3DXVECTOR3( 0, 0, 0 );
	m_nFrame = 0;
	m_nSec = -1;
#ifdef __CLIENT
	m_idSfxHit	= 0;
	m_nMagicPower = 0;
	m_dwSkill = NULL_ID;
//	m_dwSkillLevel = 0;
#endif	// __CLIENT
	m_pSfxObj = NULL;
}
CSfx::CSfx( int nIndex, const OBJID idSrc, const D3DXVECTOR3& vPosSrc, const OBJID idDest, const D3DXVECTOR3& vPosDest )
{
//	SetSfx( nIndex, idSrc, vPosSrc, idDest, vPosDest );
#ifdef __CLIENT
	m_idSfxHit	= 0;
	m_nMagicPower = 0;
#endif	// __CLIENT
	m_pSfxObj = NULL;
}
CSfx::~CSfx()
{
#ifdef __CLIENT
	if( m_idSfxHit )
	{
		if( m_idSrc == NULL_ID )	// This situation should never occur.
		{
			FLERROR_LOG( PROGRAM_NAME, _T( "%d %d %d" ), m_dwIndex, m_idSfxHit, m_idSrc );
		} 
	#ifdef __CLIENT
		else
			g_DPlay.SendSfxClear( m_idSfxHit, m_idSrc );	// If it had an m_idSfxHit, send to the server to delete this one
	#endif//__CLIENT
	}
#endif // __CLIENT
}

BOOL CSfx::SetIndex( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwIndex, BOOL bInitProp )
{
	BOOL bResult = FALSE;
	m_idSrc = NULL_ID;
	m_idDest = NULL_ID;
	m_vPosDest = D3DXVECTOR3( 0, 0, 0);

	if( dwIndex >= 0 ) 
	{
#ifndef __WORLDSERVER
		bResult = SetTypeIndex( pd3dDevice, OT_SFX, dwIndex, bInitProp );
		m_pSfxObj = (CSfxModel*)m_pModel;
#endif	// __WORLDSERVER
	}
	UpdateLocalMatrix();
	return bResult;
}

int	CSfx::SetSfx( LPDIRECT3DDEVICE9 pd3dDevice, int nIndex, 
				   const D3DXVECTOR3& vPosSrc, OBJID idSrc, const D3DXVECTOR3& vPosDest, OBJID idDest, int nSec )
{
	m_idSrc = idSrc;
	m_idDest = idDest;
	m_vPosDest = vPosDest;
	m_nSec = nSec;

	D3DXVECTOR3 vNewPos = vPosSrc;
	vNewPos.y += 0.01f; // Raise it slightly off the ground. Otherwise it sinks below and flickers.
	SetPos( vNewPos );
	
	if( nIndex >= 0 ) 
	{
#ifndef __WORLDSERVER
		SetTypeIndex( pd3dDevice, OT_SFX, nIndex,TRUE);
		m_pSfxObj = (CSfxModel*)m_pModel;
#endif	// __WORLDSERVER
		return 1;
	}
	UpdateLocalMatrix();

	if( m_pSfxObj )
		return 1;

	return 0;
}

//
// nDmgCnt : normally 0 : a non-zero value comes in when using persistent damage.
//
void CSfx::DamageToTarget( int nDmgCnt, float fDmgAngle, float fDmgPower, int nMaxDmgCnt )
{
	CMover* pObjSrc = (CMover*)prj.GetCtrl( m_idSrc );
	CCtrl* pObjDest = prj.GetCtrl( m_idDest );
	
	if( IsInvalidObj(pObjSrc) )		return;		// For now it just returns, but in such a failure case m_idSfxHit needs to be cleared.
	if(	IsInvalidObj(pObjDest) )	return;

	if( pObjDest->GetType() == OT_MOVER )
	{
		CMover* pMover = (CMover*) pObjDest;
#ifdef __CLIENT
		PLAYSND( pMover->GetProp()->dwSndDmg2, &pMover->GetPos() );	// Hit sound for magic.	
#endif 

#ifdef __CLIENT
		// Send if the shooter is a player / or the shooter is not a player but the one hit is a player
		if( pObjSrc->IsActiveMover() || (pObjSrc->IsPlayer() == FALSE && pObjDest->IsActiveObj()) )
		{
			pMover->SetDmgCnt( 10 );	// Now it shakes even when hit by a projectile,
			g_DPlay.SendSfxHit( m_idSfxHit, m_nMagicPower, m_dwSkill, pObjSrc->GetId(), nDmgCnt, fDmgAngle, fDmgPower );
			if( nMaxDmgCnt == 1 )	// Only clear the id for one-hit damage.
				m_idSfxHit = 0;		// Must be set to 0 so SendSfxClear is not sent again when this is deleted.
		}
#endif	// __CLIENT
	}
}
void CSfx::Process()
{
#ifdef _DEBUG
	if( m_dwIndex == XI_INDEX( 265, XI_SKILL_MAG_FIRE_HOTAIR01 ) )	// Change this if you want to debug.
	{
		int a = 0;
	}
#endif
	m_nFrame++;
	if( m_nSec == 0 )	// 0 means end after playing once.
	{
		if( m_pSfxObj->Process() )		// return true means the animation has ended.
			Delete();
	}
	else
	{
		// Repeating animation
		if( m_pSfxObj->Process() )		
			m_pSfxObj->m_nCurFrame = 0;
		if( m_nSec != -1 )		// If it is not infinite repeat (-1)
		{
			if( m_nFrame > ( m_nSec * 60 ) )	// check the time.
				Delete();
		}
	}

#ifdef __CLIENT
	if(m_pSfxObj->m_pSfxBase != NULL)
	{
		for( int j=0; j<m_pSfxObj->m_pSfxBase->m_apParts.GetSize(); j++ )
		{
			if( m_pSfxObj->m_pSfxBase->Part(j)->m_nType != SFXPARTTYPE_MESH )
				continue;
			
			CModelObject* pMesh = NULL;
			
			pMesh = g_SfxMeshMng.Mesh( m_pSfxObj->m_pSfxBase->Part(j)->m_strTex );
			
			if( pMesh )
				pMesh->FrameMove();
		}
	}
#endif //__CLIENT

	if( m_idDest != NULL_ID )		// When Dest is specified.
	{
		CMover* pObjDest = (CMover*)prj.GetCtrl( m_idDest );
		if( IsValidObj( pObjDest ) )		// Is it a valid one?
		{
			m_vPosDest = pObjDest->GetPos();	// Keep receiving the coordinates at that time.  When it becomes Invalid, it is set to the last coordinates.

			//gmpbigsun( 20101229 ) : Adjust normal sfx scale ( to fit the model size, up to 5x ), 20110116 back
			//float fR = pObjDest->GetRadius( );
			//	if( fR > 0.1f && fR < 5.0f )
			//	SetScale( D3DXVECTOR3( fR, fR, fR ) );
			//else if( fR >= 5.0f )
			//	SetScale( D3DXVECTOR3( 5.0f, 5.0f, 5.0f ) );
		}
		else
		{
			Delete();
			return;
		}
		
		SetPos( m_vPosDest );	// Activate the object on the target.
	} 
	else
	{
		// When Dest is not specified. To Src...
		if( m_idSrc != NULL_ID )
		{
			CMover* pObjSrc = (CMover*)prj.GetCtrl( m_idSrc );
			if( IsValidObj( pObjSrc ) )			// If a source ID is specified
				SetPos( pObjSrc->GetPos() );	// activate the effect on the source side.
			else
				Delete();
		}
	}
}
#ifndef __WORLDSERVER
// Version that rotates only around the y axis.
void CSfx::Render( LPDIRECT3DDEVICE9 pd3dDevice )
{
	if( !IsVisible() || ( IsCull() && GetType() != 1 ))
		return;
	if( IsUpdateMatrix() )
		UpdateMatrix();
	
	LPMODELELEM lpModelElem = prj.m_modelMng.GetModelElem( m_dwType, m_dwIndex );
	// Do not render if there is no Model
	if( lpModelElem == NULL )
		return;

	m_pSfxObj->m_vPos = GetPos();
	m_pSfxObj->m_vPos.y += 0.2f;		// Is there any need to raise it by as much as 0.2?
	m_pSfxObj->m_vRotate.y = GetAngle();
	m_pSfxObj->m_vScale = GetScale();
	m_pSfxObj->m_matScale = m_matScale;
	m_pSfxObj->Render( pd3dDevice, NULL );
	
}
#endif // not worldserver
