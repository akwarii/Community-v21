--------------------------------------------------------------------
-- Initialization ----------------------------------------------------------
--------------------------------------------------------------------
dofile( ".\\Lua\\Func\\SecretRoomFunc.lua" )
--------------------------------------------------------------------

--------------------------------------------------------------------
-- Conditions for participating guilds ---------------------------------------------
--------------------------------------------------------------------
MinGuildLevel		=	20		-- Minimum guild level to participate (level 20)
MinGuildMemberLevel	=	30     		-- Minimum level of participating guild members
MinPenya		= 	100000000	-- Minimum bid Penya (undecided)
MinGuildNum		=	1		-- Minimum number of participating guilds
MaxGuildNum		=	8		-- Maximum number of participating guilds
MinGuildMemberNum	=	1      		-- Minimum number of participating guild members
MaxGuildMemberNum	= 	11	    	-- Maximum number of participating guild members

CancelReturnRate	=	20		-- Bid cancellation refund rate (%)
DropoutReturnRate	=	2		-- Bid failure refund rate (%)
--------------------------------------------------------------------

--------------------------------------------------------------------
-- Time related -------------------------------------------------------
--------------------------------------------------------------------
-- Day of week - Sun, Mon, Tue, Wed, Thu, Fri, Sat
OpenTime			= 	"Sun 17:00"

LineUpTime			=	MIN(60)		-- Participating guild member registration time
EntranceTime			=	SEC(0)		-- Entry time limit
WarWaitTime			=	MIN(10)		-- Battle preparation time
WarTime				=	MIN(120)	-- Battle time
CloseWaitTime			=	SEC(30)		-- Wait time after battle ends
--------------------------------------------------------------------

--------------------------------------------------------------------
-- Monster respawn related ------------------------------------------------
--------------------------------------------------------------------
MonsterGenNum		= 2	-- Number of monsters spawned at once
--------------------------------------------------------------------
-- AddMonster( Type, MonsterID, Count, Aggressive monster, x1 coordinate, z1 coordinate, x2 coordinate, z2 coordinate, y coordinate )
-- AddMonster( MONSTER_NORMAL,		"MI_AIBATT1",	10,	false,	500, 500, 505, 505, 10 )
-- AddMonster( MONSTER_MIDBOSS,		"MI_AIBATT1",	5,	true,	500, 500, 505, 505, 10 )
-- AddMonster( MONSTER_BOSS,		"MI_AIBATT2",	2,	true,	500, 500, 505, 505, 10 )

--Zone 1-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_CAITSITH04_1",	14,	false,	284, 556, 304, 667, 100 )
AddMonster( MONSTER_NORMAL,		"MI_HARPY04_1",		5,	false,	284, 556, 304, 667, 100 )

--Zone 2-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_HARPY04_1",		13,	false,	324, 703, 428, 684, 100 )
AddMonster( MONSTER_NORMAL,		"MI_POLEVIK04_1",	4,	false,	324, 703, 428, 684, 100 )

--Zone 3-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_POLEVIK04_1",	11,	false,	444, 666, 463, 564, 100 )
AddMonster( MONSTER_NORMAL,		"MI_ABRAXAS04_1",	4,	false,	444, 666, 463, 564, 100 )

--Zone 4-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_ABRAXAS04_1",	10,	false,	426, 545, 349, 526, 100 )
AddMonster( MONSTER_NORMAL,		"MI_HAG04_1",		3,	false,	426, 545, 349, 526, 100 )

--Zone 5-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_HAG04_1",		8,	false,	331, 564, 313, 644, 100 )
AddMonster( MONSTER_NORMAL,		"MI_THOTH04_1",		3,	false,	331, 564, 313, 644, 100 )

--Zone 6-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_THOTH04_1",		8,	false,	348, 677, 400, 659, 100 )
AddMonster( MONSTER_NORMAL,		"MI_KHNEMU04_1",	2,	false,	348, 677, 400, 659, 100 )

--Zone 7-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_KHNEMU04_1",	6,	false,	418, 643, 436, 589, 100 )
AddMonster( MONSTER_NORMAL,		"MI_DANTALIAN04_1",	2,	false,	418, 643, 436, 589, 100 )

--Zone 8-------------------------------------------------------------
AddMonster( MONSTER_NORMAL,		"MI_DANTALIAN04_1",	5,	false,	399, 571, 350, 552, 100 )
AddMonster( MONSTER_NORMAL,		"MI_GANESA04_1",	2,	false,	399, 571, 350, 552, 100 )

--Zone 9-------------------------------------------------------------
AddMonster( MONSTER_MIDBOSS,		"MI_ASURA04_1",		1,	true,	370, 625, 375, 630, 100 )

--Secret Room----------------------------------------------------------
AddMonster( MONSTER_BOSS,		"MI_LUCIFER01",		1,	true,	600, 360, 605, 365, 100 )
