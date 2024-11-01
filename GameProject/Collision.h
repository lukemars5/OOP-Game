#pragma once
#include "Unit.h"
#include "Line.h"

bool AxisAlignedBoxTest(const Unit& unitA, const Unit& unitB);
bool LineAlignedBoxTest(const Line& line, const Unit& unit);