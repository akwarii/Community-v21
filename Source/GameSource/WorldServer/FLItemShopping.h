#ifndef __FLITEMSHOPPING_H__
#define __FLITEMSHOPPING_H__


class FLItemShopping
{
	public:
		static FLItemShopping* GetInstance();

		FLItemShopping();
		~FLItemShopping();

		int		BuyItemByBasket( FLWSUser* pUser, const PT_PACKET_SHOPPING_BASKET ptShoppingBasket );


	private:
		int		BuyItemFromNPC( FLWSUser* pUser, const PT_PACKET_SHOPPING_BASKET ptShoppingBasket );
		int		CheckBuyItemFromNPC( FLWSUser* pUser, const PT_PACKET_SHOPPING_BASKET ptShoppingBasket );
		int		CreateItemFromNPC( FLWSUser* pUser, const PT_PACKET_SHOPPING_BASKET ptShoppingBasket );


		int		BuyItemFromPC( FLWSUser* pUser, const PT_PACKET_SHOPPING_BASKET ptShoppingBasket );


	public:
		enum ITEM_SHOPPING_RESULT
		{
			ERR_GENERAL_ERROR = 0
			, ERR_SUCCESS						// Success
			, ERR_USER_INVALID					// Strange user
			, ERR_ITEM_INVALID					// Strange item
			, ERR_VENDOR_INVALID				// Trader error
			, ERR_SHOPPING_INFO_INVALID			// Purchase info error
			, ERR_LACK_SPACE					// Not enough space
			, ERR_LACK_MONEY					// Not enough money
			, ERR_LACK_CHIP						// Not enough chips
			, ERR_BUY_ONLY_OCCUPATION			// Item exclusive to the occupying guild
			, ERR_SUMCOST_OVERFLOW				// The total price of purchased items exceeds the amount of Penya the user can hold
			, ERR_SUMCHIP_OVERFLOW				// The total chips of purchased items exceed the chips the user can hold
		};

};

#define g_xItemShopping	FLItemShopping::GetInstance()


#endif // __FLITEMSHOPPING_H__
