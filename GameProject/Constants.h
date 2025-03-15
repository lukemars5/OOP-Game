#pragma once

#include "LuaHelper.h"

static const unsigned UPGRADE_CHANCE{ LuaHelper::Get().GetUint("UpgradeChance") };
static const float SPEED_BOOST_MULT{ LuaHelper::Get().GetFloat("SpeedBoostMultiplier") };
