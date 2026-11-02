#ifndef	__COOLTIMEMGR_H__
#define __COOLTIMEMGR_H__

const int MAX_COOLTIME_TYPE = 17;

// Class that manages cooltime info
class CCooltimeMgr 
{
public:
	CCooltimeMgr();	
	virtual ~CCooltimeMgr();	

	static DWORD		GetGroup( PT_ITEM_SPEC pItemProp );

	BOOL				CanUse( DWORD dwGroup );
	void				SetTime( DWORD dwGroup, DWORD dwCoolTime );	
	DWORD				GetTime( DWORD dwGroup ) 
	{ 
		FLASSERT( dwGroup > 0 );
		return m_times[ dwGroup - 1];
	}

	DWORD				GetBase( DWORD dwGroup ) 
	{ 
		FLASSERT( dwGroup > 0 );
		return m_bases[ dwGroup - 1];
	}

protected:
	DWORD				m_times[MAX_COOLTIME_TYPE];		// Final usable time
	DWORD				m_bases[MAX_COOLTIME_TYPE];		// Event occurrence time ( time the item was picked up )
};

#endif // __COOLTIMEMGR_H__