return {
	-- Pet: stat-increase probability on level up and lifespan recovery amount probability
	Pet_LevelupAvail = { -- Stat increase probability on level up
		-- 1	2	3	4	5	6	7	8	9
		{ 10000, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 5100, 3100, 1800, 0, 0, 0, 0, 0, 0 },
		{ 4000, 2800, 1800, 1000, 400, 0, 0, 0, 0 },
		{ 3500, 2300, 1700, 1200, 700, 400, 200, 0, 0 },
		{ 2700, 2100, 1700, 1300, 900, 600, 400, 200, 100 },
	},

	Pet_AddLifeProbability = { -- Lifespan recovery amount probability // when adding more, extend so the sum is 100
		35, -- +1
		30, -- +2
		20, -- +3
		10, -- +4
		5, -- +5
	},

}
