--------------------------------------------------------------------
-- Initialization ----------------------------------------------------------
--------------------------------------------------------------------
dofile( ".\\Lua\\Func\\CampusFunc.lua" )
--------------------------------------------------------------------

RecoveryTime		=	MIN(60)		-- Master point recovery interval
RecoveryPoint		=	1		-- Recovery points


-- Master-disciple quests to complete
SetQuest( "QUEST_SCE_MDRIGALTEACHER5" )


-- Buffs by level depending on the connected master-disciple pair
SetBuffLevel( 1, "II_TS_BUFF_POWER_LOVE01" )
SetBuffLevel( 2, "II_TS_BUFF_POWER_LOVE02" )
SetBuffLevel( 3, "II_TS_BUFF_POWER_LOVE03" )


-- Master points granted when the disciple reaches the given level
SetCampusReward( 15, 1, 1 )
SetCampusReward( 40, 1, 2 )
SetCampusReward( 60, 1, 2 )
SetCampusReward( 75, 2, 5 ) -- Graduation


