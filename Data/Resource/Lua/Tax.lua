----------------------------------------------------------------------------
dofile( ".\\Lua\\Func\\TaxFunc.lua" )
----------------------------------------------------------------------------

MinTaxRate = 5				-- Minimum tax rate
MaxTaxRate = 20				-- Maximum tax rate

TaxSecretRoomRate	= 45	-- Continent-occupying guild profit rate (%)
TaxLordRate			= 45	-- Lord profit rate (%)

AdmissionSecretRoomRate	= 45	-- Entrance fee profit rate (%)
AdmissionLordRate		= 45	-- Lord entrance fee profit rate (%)

PayTime			= "00:00"		-- Tax payout time
ChangeTaxTime	= "Mon 00:00"	-- Tax rate change time

DBSaveCount		= 10			-- DB save frequency (count)

----------------------------------------------------------------------------
-- Purchase item settings exclusive to the occupying guild ------------------------------------------
----------------------------------------------------------------------------
AddOccupationShopItem( "II_CHP_RED" )