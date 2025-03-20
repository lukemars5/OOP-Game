-- Program Properties
WindowSize = {x = 1280, y = 960}	-- (Default value = 1280x960) The gameplay is heavily dependent on the window size so other values may ruin the game

-- Player Properties
PlayerMaxHealth = 500.0		-- (Default value = 100.0)
ScoreMultiplier = 1.0		-- (Default value is 1.0)

-- Upgrade Properties
UpgradeChance = 100				-- (Default value = 15) 0-100% chance to spawn an upgrade
SpeedBoostMultiplier = 3.0		-- (Default value = 2.0)
UpgradeTexture = "upgrade.png"	-- (Default value = "upgrade.png")

-- Bullet Properties
BulletLifetime = 1.5		-- (Default value = 1.5)
BulletRangeModifier = 0.45	-- (Default value = 0.45) On a 0.0-100.0 range

math.randomseed(os.time())

function RandomNumber(min, max)
	return math.random(min, max)
end
