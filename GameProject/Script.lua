PlayerMaxHealth = 500.0 -- (Default value = 100.0)
UpgradeChance = 100 -- 0-100% chance to spawn an upgrade (Default value = 15)
SpeedBoostMultiplier = 3.0 -- (Default value = 2.0)
WindowSize = {x = 1280, y = 960} -- (Default value = 1280x960)
BulletLifetime = 1.5 -- (Default value = 1.5)
BulletRangeModifier = 0.45 -- On a 0.0-100.0 range (Default value = 0.45)

math.randomseed(os.time())

function RandomNumber(min, max)
    return math.random(min, max)
end
