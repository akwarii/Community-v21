----------------------------------------------------------------------
---- Loading event drop related Lua functions --------------------------------------
----------------------------------------------------------------------
dofile(".\\Lua\\Func\\EventDropFunc.lua")



----------------------------------------------------------------------------------------------------------------
----  1. AddEvent( szDesc ) -- Add an event and register its description
----  2. SetLang( KANG_KOR, LANG_JAP, .... ) -- Set country
----  3. SetTime( szStartTime, szEndTime ) -- Register the start and end time of the event (multiple can be set)
----						   ( time format -- "2007-05-03 17:53" )
----  4. SetMonsterLevel( dwLevelMin, dwLevelMax ) -- Set the monster level range
----  5. SetItem( szItemId, dwprop, dwNumPerOneDay ) -- Event drop item, drop probability (10000 = 100%), drop count (per day),
----------------------------------------------------------------------------------------------------------------
--[[ SAMPLE
AddEventDrop( "EVENT TEST 01" )
--{
	SetLang( LANG_KOR )
	SetLang( LANG_JAP )
	
	SetTime( "2007-06-08 14:23", "2007-06-08 16:11" )
	SetTime( "2007-06-09 14:23", "2007-06-10 00:00" )

	SetLevel( 1, 15 )
	
	SetItem( "II_SYS_SYS_EVE_HAPPYMONEY01", 3000, 15 )
	SetItem( "II_SYS_SYS_EVE_PUMPKIN01", 2000, 16 )
--}
--]]

-------------------------------------------------------------------------
---- Begin Script -------------------------------------------------------
-------------------------------------------------------------------------

AddEventDrop( "National Education's Day" )
--{
	SetLang( "LANG_ID" )

	SetTime( "2012-05-02 00:01", "2012-05-05 23:59" )

	SetLevel( 15, 152 )

	SetItem( "II_SYS_SYS_SCR_BXFSUPER0107", 2000, 48 )
	SetItem( "II_SYS_SYS_SCR_BXMSUPER0107", 1500, 48 )
--}

-----------------