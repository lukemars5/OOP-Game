PlayerMaxHealth = 500.0
UpgradeChance = 100 -- 0-100% chance to spawn an upgrade
SpeedBoostMultiplier = 3.0
WindowSize = {x = 1280, y = 960}

math.randomseed(os.time())

function RandomNumber(min, max)
    return math.random(min, max)
end
