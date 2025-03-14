#pragma once

#include "LuaHelper.h"

static const unsigned UPGRADE_CHANCE{ LuaHelper::Get().GetUint("upgradeChance") };
static const float SPEED_BOOST_MULT{ 2.0f };
