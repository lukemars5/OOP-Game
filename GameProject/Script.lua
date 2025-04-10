-- Program Properties
WindowSize = {x = 1280, y = 960}	-- (Default value = 1280x960) The gameplay is heavily dependent on the window size so other values may ruin the game

-- Player Properties
PlayerMaxHealth = 500.0		-- (Default value = 100.0)
ScoreMultiplier = 1.0		-- (Default value = 1.0)
PlayerSpeed = 100.0			-- (Default value = 100.0)

-- Upgrade Properties
UpgradeChance = 100				-- (Default value = 15) 0-100% chance to spawn an upgrade
SpeedBoostMultiplier = 3.0		-- (Default value = 2.0)
UpgradeTexture = "upgrade.png"	-- (Default value = "upgrade.png")
UpgradeDuration = 7.5			-- (Default value = 7.5)

-- Bullet Properties
BulletLifetime = 1.5		-- (Default value = 1.5)
BulletRangeModifier = 0.45	-- (Default value = 0.45) On a 0.0-100.0 range
BulletSpeed = 750.0			-- (Default value = 750.0)

-- Zombie Properties
MinDamage = 25.0		-- (Default value = 25.0)
MaxDamage = 45.0		-- (Default value = 45.0)
AttackDelay = 1.2		-- (Default value = 1.2) Timer that starts when the zombie comes into contact with the player before completing attack
AttackDistance = 50.0	-- (Default value = 50.0)
ZombieSpeed = 80.0		-- (Default value = 80.0)

math.randomseed(os.time())

function RandomNumber(min, max)
	return math.random(min, max)
end

function Deg2Rad(angle)
	return angle * math.pi / 180
end

function AngleToVector2(angle)
	return {x = math.cos(angle), y = math.sin(angle)}
end

function RandomPosition(isInsideWindow)
	if (isInsideWindow == true) then
		return {x = math.random(0, WindowSize.x), y = math.random(0, WindowSize.y)}
	else 
		local minX = -WindowSize.x / 2
		local minY = -WindowSize.y / 2
		local maxX = WindowSize.x * 2
		local maxY = WindowSize.y * 2

		local randomPosition = {x = 0, y = 0}
		
		while (randomPosition.x >= 0 and randomPosition.x <= WindowSize.x and randomPosition.y >= 0 and randomPosition.y <= WindowSize.y) do
			randomPosition.x = math.random(maxX - minX)
			randomPosition.y = math.random(maxY - minY)
		end

		return randomPosition
	end
end

function IncreasePlayerScore()
	CDispatcher("IncreaseScore", 1)
end
