-- Init -------------------------------------
-- tEventMonster initialization, function loading
dofile( ".\\Lua\\Func\\EventMonsterFunc.lua" ) -- Do not modify!!!
---------------------------------------------
-- AddMonster( "Monster_ID", nLevel, nLootTime, fItemDropRate, bPet, bGiftBox )
-- 		"Monster_ID" -> Monster ID
-- 		nLevel -> Cannot attack when character level - monster level >= nLevel
-- 		nLootTime -> Item loot priority time (sec)
--		fItemDropRate -> Item drop range (decimals allowed)
-- 		bPet -> Whether the loot pet can pick up
-- 		bGiftBox -> Whether gift box is possible
--
-- ** Only add new monsters created for events!!!
--------------------------------------------------

--AddMonster( "MI_AIBATT1", 15, 0, false, false )
--AddMonster( "MI_AIBATT2", 15, 0, false, false )
AddMonster( "MI_EVENT01", 20, 3, 10, false, false )
AddMonster( "MI_EVENT02", 20, 3, 10, false, false )
AddMonster( "MI_EVENT03", 20, 3, 10, false, false )
AddMonster( "MI_EVENT04", 20, 3, 10, false, false )