----------------------------------------------------------------------
---- Loading event related Lua functions --------------------------------------
----------------------------------------------------------------------
dofile(".\\Lua\\Func\\EventFunc.lua")

----------------------------------------------------------------------
-- Auto announcement (only the TRANS Server of each server group needs editing ^^) ------------
----------------------------------------------------------------------
bNotice = false		-- Whether to run the auto announcement (true or false)
Notice( 1 )
--{
	SetNoticeTime( "Thu 08:50", 3 , 3 )	-- Auto announcement time, announcement interval (MIN), number of announcements
	AddMessage( "Hello. This is Flyff." )
	AddMessage( "Regular maintenance will begin at 9 o'clock shortly, so " )
	AddMessage( "please log out in a safe place." )	
--}

Notice( 2 )
--{
	SetNoticeTime( "Thu 10:00", 120, 99 )	-- Auto announcement time, announcement interval (MIN), number of announcements
	AddMessage( "Hello. This is Flyff." )
	AddMessage( "Lending or loaning items to others cannot be restored or compensated." )
	AddMessage( "Please never lend your items to others." )
--}

Notice( 3 )
--{
	SetNoticeTime( "Any 23:00", 1440, 99 )	-- Auto announcement time, announcement interval (MIN), number of announcements
	AddMessage( "Hello. This is Flyff." )
	AddMessage( "Under the youth protection system, customers under the age of 16" )
	AddMessage( "are restricted from logging in from 12 PM to 6 AM, so please note this and" )
	AddMessage( "log out in a safe place." )	
--}

Notice( 4 )
--{
	SetNoticeTime( "Any 23:50", 1440, 99 )	-- Auto announcement time, announcement interval (MIN), number of announcements
	AddMessage( "Hello. This is Flyff." )
	AddMessage( "Under the youth protection system, customers under the age of 16" )
	AddMessage( "are restricted from logging in from 12 PM to 6 AM, so please note this and" )
	AddMessage( "log out in a safe place." )	
--}

----------------------------------------------------------------------
---- Initialization ----------------------------------------------------------
----------------------------------------------------------------------

-- Item drop weight by time of day
tHour = { 505, 409, 324, 280, 220, 203, 202, 212,
	  227, 261, 302, 349, 571, 701, 764, 803,
	  790, 789, 754, 849, 936, 940, 919, 720 }
----------------------------------------------------------------------


----------------------------------------------------------------------------------------------------------------
----  1. AddEvent( strDesc ) -- Add an event and register its description
----  2. SetTime( strStartTime, strEndTime ) -- Register the start and end time of the event (multiple can be set)
----											   ( time format -- "2007-05-03 17:53" )
----  3. SetItem( ItemId, nMax, nNum, nMinLevel, nMaxLevel ) -- Event drop item, daily maximum, drop count (random),
----   								Min and max level of the monsters that drop the item - multiple allowed
----  4. SetExpFactor( fFactor ) -- EXP increase multiplier
----  5. SetItemDropRate( fFactor ) -- Item drop rate increase multiplier
----  6. SetPieceItemDropRate( fFactor ) -- Drop rate increase multiplier of individual items a monster carries
----  7. SetGoldDropFactor( fFactor ) -- Penya drop multiplier
----  8. SetAttackPower( nAttackPower ) -- Attack power increase
----  9. SetDefensePower( nDefensePower ) -- Defense increase
---- 10. SetCouponEvent( SEC(n) ) -- Coupon event ( play time - SEC(n) or MIN(n) )
---- 11. SetLevelUpGift( nLevel, "all", ItemId, nNum, byFlag, nLegendClass, nJob ) -- Level-up gift ( gives an item when nLevel is reached; a specific account can be specified in the "all" part (e.g. "__bu" - Buddy, "__an" - Angel ), specify a job with nJob (enter JOB_MAX for all jobs) 
---- 12. SetCheerExpFactor( fFactor ) -- Set cheer EXP
---- 13. SetSpawn( TYPE, strId, nNum, byFlag ) -- Spawn event : Type - ITEM or MONSTER, ID, spawn amount per day, flag value ( item : 0-normal, 2-soulbound / monster : aggressive setting (0:non-aggressive, 1:aggressive) 
---- 14. SetKeepConnectEvent( nTime, strItemId, nItemNum, byFlag ) -- Cumulative play time item reward event ( play time, item ID, item count, flag value: 0-normal, 2-soulbound )
---- 15. SetWeatherEvent( fExpFactor, strTitle ) -- Weather event (EXP increase multiplier, weather event title) : added in the 15th update
---- 16. SetShopBuyFactor( fBuyFactor ) -- Change shop price rate (changes the rate at which users buy)
---- 17. SetShopSellFactor( fSellFactor ) -- Change shop price rate (changes the rate at which users sell)
---- 18. SetTroupeExpUpEvent( nTroupeMemberCount, fExpFactor ) -- EXP increase multiplier when hunting in a party ( minimum number of party members needed for the effect, EXP increase multiplier )
---- 19. SetDailyKeepConnectEvent( day of week (0 = Sunday, 1 = Monday, ..., 6 = Saturday), play time, item ID, min payout count (normal mode), max payout count (burning mode), item flag:0-normal, 2-soulbound )
---- *** When registering an additional event, repeat from number 1; numbers 3~19 can be omitted as needed.
----------------------------------------------------------------------------------------------------------------
--[[ SAMPLE
AddEvent( "EVENT TEST 01" )
--{
	SetTime( "2007-06-08 14:23", "2007-06-08 16:11" )
	SetTime( "2007-06-09 14:23", "2007-06-10 00:00" )
	
	SetItem( "II_SYS_SYS_EVE_HAPPYMONEY01", 30000, 5, 15, 80 )
	SetItem( "II_SYS_SYS_EVE_PUMPKIN01", 2000, 3, 81, 150 )
	SetExpFactor( 2 )
	SetItemDropRate( 2 )
	SetPieceItemDropRate( 2 )
	SetGoldDropFactor( 2 )
	SetAttackPower( 150 )
	SetDefensePower( 100 )
	SetCouponEvent( MIN(120) )
	SetLevelUpGift( 60, "all", "II_SYS_SYS_SCR_BX_PET_LAWOLF7", 1, 2, LEGEND_CLASS_NORMAL, JOB_KNIGHT )
	SetLevelUpGift( 80, "all", "II_SYS_SYS_SCR_BX_PET_LAWOLF7", 1, 2, LEGEND_CLASS_MASTER, JOB_KNIGHT_MASTER )
	SetLevelUpGift( 125, "all", "II_SYS_SYS_SCR_BX_PET_LAWOLF7", 1, 2, LEGEND_CLASS_HERO, JOB_KNIGHT_HERO)
	SetLevelUpGift( 140, "all", "II_SYS_SYS_SCR_BX_PET_LAWOLF7", 1, 2, LEGEND_CLASS_LEGEND_HERO, JOB_LORDTEMPLER_HERO )
	SetCheerExpFactor( 1.3 )
	SetSpawn( ITEM, "II_SYS_SYS_EVE_HAPPYMONEY01", 10000, 0 )
	SetSpawn( ITEM, "II_SYS_SYS_EVE_HAPPYMONEY01", 10000, 2 )
	SetSpawn( MONSTER, "MI_AIBATT1", 2000, 0 )
	SetSpawn( MONSTER, "MI_AIBATT4", 2000, 1 )
	SetKeepConnectEvent( MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 2 )
	SetWeatherEvent( 2, "EXP is doubled when it rains~!" )
	SetShopBuyFactor( 1.5 )
	SetShopSellFactor( 0.5 )
	SetTroupeExpUpEvent( 8, 1.2 )
	SetDailyKeepConnectEvent( 0, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 1, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 2, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 3, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 4, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 5, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
	SetDailyKeepConnectEvent( 6, MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1, 3, 2 )
--}
--]]

-------------------------------------------------------------------------
---- Begin Script -------------------------------------------------------
-------------------------------------------------------------------------



