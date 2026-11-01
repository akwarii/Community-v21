#ifndef __FLUSEACTIVEITEM_H__
#define __FLUSEACTIVEITEM_H__


class FLUseActiveItem
{
	public:
		static	FLUseActiveItem*	GetInstance();

		FLUseActiveItem();
		~FLUseActiveItem();

		int		OnDoUseActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		OnDoUseActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem );

	private:
		int		DoUseActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		CheckActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseResetBind( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseBarunaGeneralEnchantProtection( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseBarunaAttributeEnchantProtection( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseBarunaAttributeEnchantProbability( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseBarunaPiercingProtection( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );
		int		UseBarunaPiercingProb( FLWSUser* pUser, FLItemElem* pSrcItem, FLItemElem* pDestItem );

		int		DoUseActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem );
		int		CheckActiveItem( FLWSUser* pUser, FLItemElem* pSrcItem );
		int		UseColosseumRetry( FLWSUser* pUser, FLItemElem* pSrcItem );
		int		UseColosseumBossRate( FLWSUser* pUser, FLItemElem* pSrcItem );


	public:
		enum USE_ACTIVEITEM_RESULT
		{
			ERR_GENERAL_ERROR = 0
			, ERR_SUCCESS_USE										// Success
			, ERR_USER_INVALID										// Strange user
			, ERR_ITEM_INVALID										// Strange item
			, ERR_DONOT_USE_STATE									// Not in an applicable state
			, ERR_DONOTUSE_ANOTHER									// Cannot be used together with a use-restricted group item
			, ERR_MISMATCH_USE_LEVEL								// Use level not met
			, ERR_MISMATCH_ENCHANT_LEVEL							// Refine level does not match

			, ERR_SUCCESS_RESET_BIND								// Binding release succeeded
			, ERR_NOT_BIND_ITEM										// Not a bound item
			, ERR_DONOT_RESET_BIND									// Item that cannot have binding released

			, ERR_SUCCESS_BARUNA_GENERAL_ENCHANT_PROTECT			// Varuna normal refine destruction protection
			, ERR_SUCCESS_BARUNA_GENERAL_ENCHANT_PROTECT_KEEP		// Varuna normal refine destruction protection and minus protection
			, ERR_SUCCESS_BARUNA_ATTRIBUTE_ENCHANT_PROTECT			// Varuna attribute refine destruction protection
			, ERR_SUCCESS_BARUNA_ATTRIBUTE_ENCHANT_PROTECT_KEEP		// Varuna attribute refine destruction protection and minus protection
			, ERR_SUCCESS_BARUNA_ATTRIBUTE_ENCHANT_PROB				// Varuna attribute refine success probability increase
			, ERR_SUCCESS_BARUNA_PIERCING_PROTECT					// Varuna piercing rune stone destruction protection
			, ERR_SUCCESS_BARUNA_PIERCING_PROB						// Varuna piercing success probability increase

			, ERR_SUCCESS_COLOSSEUM_RETRY							// Colosseum retry and so on..
			, ERR_FAIL_COLOSSEUM_RETRY								// Colosseum retry and so on..

			, ERR_SUCCESS_COLOSSEUM_BOSS_RATE						// Colosseum true boss probability and so on..
			, ERR_FAIL_COLOSSEUM_BOSS_RATE							// Colosseum true boss probability and so on..

		};

};


#define		g_xUseActiveItem	FLUseActiveItem::GetInstance()


#endif // __FLUSEACTIVEITEM_H__

