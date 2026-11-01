#ifndef __PATHOBJ_H__
#define __PATHOBJ_H__

typedef struct _VECINFO
{
	D3DXVECTOR3		m_vDir;			// direction vector
	FLOAT			m_fLength;		// distance
	DWORD			m_dwState;		// motion type
	DWORD			m_dwDelay;		// stop time
	CTimer			m_ctStop;       // stop time
} _VECINFO;

class CPatrolPath
{
	std::map< DWORD, std::vector<_VECINFO> > m_mapPatrolPath;
	std::map< DWORD, BOOL	 > m_bReturn;
	
public:
	CPatrolPath();
	~CPatrolPath();
	
	static	CPatrolPath*				GetInstance( void );
	
	BOOL			LoadPatrol			( LPCTSTR szFileName );
	void			AddPatrolIndex		( DWORD dwIndex );
	BOOL			IsFirstPath			( DWORD dwIndex );
	void			Clear				();
	void			SetReturn			( DWORD dwIndex, BOOL bReturn );
	void			AddPatrolPath		( DWORD dwIndex, _VECINFO vecInfo );
	void			GetNextPosInfo		( CObj* pObj, const D3DXVECTOR3 vPos, D3DXVECTOR3& vDest, _VECINFO& _vecInfo );
};




#endif //__PATHOBJ_H__