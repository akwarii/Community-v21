--------------------------------------------------------------------
-- Initialization ----------------------------------------------------------
--------------------------------------------------------------------
dofile( ".\\Lua\\Func\\QuizEventFunc.lua" )
--------------------------------------------------------------------

-- !!! Set identically on both the trans server and the world server !!! -----------


-- Auto start ( true or false )
AutoMode		=	false

-- Quiz type ( OX : TYPE_OX, multiple choice : TYPE_4C )
QuizType		=	TYPE_4C

-- Channel to run ( in auto mode, 0 runs on all channels; unaffected by this setting in manual mode )
QuizChannel		=	01

-- Host NPC settings
SetNPC( "MI_MAFL_ETE", "MaFl_Ete", 6960, 100, 3320 )

--------------------------------------------------------------------
-- Run time -------------------------------------------------------
--------------------------------------------------------------------
EntranceTime		=	MIN(10)		-- Entry time
WaitTime		=	SEC(5)		-- Wait time
QuestionTime		=	SEC(15)		-- Question answering time
AnswerTime		=	SEC(5)		-- Answer reveal time
WatchingZoneOpenTime	=	MIN(3)		-- Waiting zone open time
CloseWaitTime		=	MIN(3)		-- Quiz event end wait time

--------------------------------------------------------------------
-- Winner prize -------------------------------------------------------
--------------------------------------------------------------------
PrizeItemId		=	"II_SYS_SYS_SCR_BXLEAGENDG01"	-- Item ID
PrizeItemNum		=	1				-- Count
