-----------------------------------------------------------------------------------------
-- Begin Script -------------------------------------------------------------------------
-----------------------------------------------------------------------------------------
-- In Lua scripts, comments use "--" instead of "//".
-- Block comments use "--[[, --]]" instead of the C-style block comment markers.
-----------------------------------------------------------------------------------------

-- Set minimum PENYA to participate
MinJoinPenya = 			110000000

-- Set minimum guild level to participate
MinGuildLevel =			20

-- Minimum number of participating guilds
MinJoinGuild =			2

-- Maximum number of guilds that can war
MaxJoinGuild =			8

-- Minimum number of participants
MinJoinPlayer = 		6

-- Maximum number of participants
MaxJoinPlayer =			11

-- Minimum participation level
MinJoinPlayerLevel =	30

-- Maximum lives of combat participants
PlayerLife =			1

-- Penya % returned on cancelling participation
CancelReturnRate =		80

-- Penya % returned on a failed bid
FailReturnRate =		98

-- Participant registration time(msec)
MemberLineUpTime =		3600000

REWARD_ITEM = "II_CHP_RED"


OPENTIME = {} -- Initialization (do not modify)
-- Set auto open time ( in day-of-week order, index starts at 1, time in 2 digits [e.g. 07:08] )
-- Day order - Sun, Mon, Tue, Wed, Thu, Fri, Sat : case-sensitive, the earliest day is assigned index 1.
OPENTIME[1] = "Sat 17:00"





------------------------------------------------------------------------------
-- Function ------------------------------------------------------------------
------------------------------------------------------------------------------

-- __DBSERVER
function CheckOpenTime()
	local strNowTime = os.date("%a %H:%M")
	
	for i in pairs(OPENTIME) do
		if( OPENTIME[i] == strNowTime ) then
			return 1
		end
	end
	return 0
end

-- Remaining time __WORLDSERVER
function GetRemainNextTime()
	if( #OPENTIME == 0 ) then 
		return 0
	end
	
	local nNowDay = tonumber( os.date("%w") )
	local nNowHour = tonumber( os.date("%H") )
	local nNowMin = tonumber( os.date("%M") )
	local nNowSec = tonumber( os.date("%S") )
			
	for i in pairs(OPENTIME) do
		local a, b, c = GetWeekDayStrToNum( OPENTIME[i] )
		if( a > nNowDay ) then
			return ((a-nNowDay)*24*3600)+((b-nNowHour)*3600)+((c-nNowMin)*60)-nNowSec
		elseif( (a == nNowDay) and (b > nNowHour) ) then
			return ((b-nNowHour)*3600)+((c-nNowMin)*60)-nNowSec
		elseif( (a == nNowDay) and (b == nNowHour) and (c > nNowMin) ) then 
			return ((c-nNowMin)*60)-nNowSec
		elseif( (a == nNowDay) and (b == nNowHour) and (c == nNowMin) ) then 
			return nNowSec
		end
	end
	
	-- If there is no next...
	local a, b, c = GetWeekDayStrToNum( OPENTIME[1] )
	
	return ((7-nNowDay+a)*24*3600)+((b-nNowHour)*3600)+((c-nNowMin)*60)-nNowSec
end

-- Convert the day of week to a number
function GetWeekDayStrToNum( strTime )
	local a = 0
	local nTemp1, nTemp2 = string.find(strTime, "%d%d:")
	local b = tonumber( string.sub(strTime, nTemp1, nTemp2-1) )
	nTemp1, nTemp2 = string.find(strTime, ":%d%d")
	local c = tonumber( string.sub(strTime, nTemp1+1, nTemp2) )

	local strDay = string.sub(strTime, string.find(strTime, "%a+"))
	if( strDay == "Sun" ) then a=0
	elseif( strDay == "Mon" ) then a=1
	elseif( strDay == "Tue" ) then a=2
	elseif( strDay == "Wed" ) then a=3
	elseif( strDay == "Thu" ) then a=4
	elseif( strDay == "Fri" ) then a=5
	elseif( strDay == "Sat" ) then a=6
	end
	
	return a, b, c
end
