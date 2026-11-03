
#ifndef __FLITEMBASE_H__
#define __FLITEMBASE_H__


class FLItemBase
{
	public:
		FLItemBase();
		FLItemBase( const FLItemBase & rhs );
		virtual ~FLItemBase()	{}

		virtual	FLItemBase &	operator = ( const FLItemBase & rhs );


		virtual void	Serialize( CAr & ar ) const;
		virtual void	Deserialize( CAr & ar );

		BOOL			IsEmpty() const { return m_dwItemId ? FALSE : TRUE; }
		BOOL			IsQuest() const;

		PT_ITEM_SPEC	GetProp();

		virtual	void	Empty();

		// all data members to zero; memset over the object would also wipe the vtable pointer
		void			ZeroFields();

		int				GetCost() const;
		void			SetExtra( int nExtra );
		int				GetExtra() const;

		DWORD			GetChipCost();

		SERIALNUMBER	GetSerialNumber( void ) const		{	return m_iSerialNumber;	}
		void			SetSerialNumber( void );
		void			SetSerialNumber( const SERIALNUMBER iSerialNumber );

		void			SetTexture();

#ifdef __CLIENT
		void			SetTexture( CTexture* pTexture );
		CTexture*		GetTexture();
#endif // __CLIENT


	private:
		void			Init();


	public:
		OBJID			m_dwObjId;		// ID within the item container (used as the item's ID)
		DWORD			m_dwObjIndex;	// Index within the item container
		DWORD			m_dwItemId;		// Item identification index ( used in Property )
		int 			m_nExtra;		// Item count when trading or count registered in a personal shop
		TCHAR			m_szItemText[ 32 ];
		int				m_nCost;

#ifdef __CLIENT
		CTexture*		m_pTexture;
		BOOL			m_bControlForbidden;
#endif // __CLIENT

	private:
		SERIALNUMBER	m_iSerialNumber;
};

inline void ZeroItems( FLItemBase* pItems, const size_t nCount )
{
	for( size_t i = 0; i < nCount; ++i )
		pItems[ i ].ZeroFields();
}

extern BOOL IsUsableItem( FLItemBase* pItem );

extern BOOL IsUsingItem( FLItemBase* pItem );

#endif // __FLITEMBASE_H__
