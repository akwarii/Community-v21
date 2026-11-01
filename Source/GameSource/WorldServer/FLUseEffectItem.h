#ifndef __FLUSEEFFECTITEM_H__
#define __FLUSEEFFECTITEM_H__


class FLUseEffectItem
{
	public:
		static	FLUseEffectItem*	GetInstance();

		FLUseEffectItem();
		~FLUseEffectItem();

		int		OnDoUseEffectItem( FLWSUser* pUser, FLItemElem* pItemElem );

	private:
		int		DoUseEffectItem( FLWSUser* pUSer, FLItemElem* pItemElem );
		int		CheckEffectItem( FLWSUser* pUser, PT_ITEM_SPEC pItemProp );
		int		GetLimitCountUseMax( PT_ITEM_SPEC pItemProp );


	public:
		enum USE_EFFECTITEM_RESULT
		{
			ERR_GENERAL_ERROR = 0
			, ERR_SUCCESS_USE							// Success
			, ERR_USER_INVALID							// Strange user
			, ERR_ITEM_INVALID							// Strange item
			, ERR_DONOT_USE_STATE						// Not in an applicable state
			, ERR_ALEADY_USE							// Already using an item of the same kind
			, ERR_DONOTUSE_ANOTHER						// Cannot be used together with a use-restricted group item
			, ERR_MISMATCH_USE_LEVEL					// Use level not met
			, ERR_MAX_OVER								// Maximum use count exceeded
			, ERR_NOT_PK_ENABLE_CHANNEL					// Not a PK-enabled channel
			, ERR_NOT_CHAO_PLAYER						// Not a chaotic player ( no PK value )

		};

};


#define		g_xUseEffectItem	FLUseEffectItem::GetInstance()


#endif // __FLUSEEFFECTITEM_H__

