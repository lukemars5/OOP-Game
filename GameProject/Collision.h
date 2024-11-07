#pragma once
#include "Unit.h"
#include "Line.h"

bool OrientedBoxTest(const Unit& unitA, const Unit& unitB);
bool AxisAlignedBoxTest(const Unit& unitA, const Unit& unitB);
bool LineAlignedBoxTest(const Line& line, const Unit& unit);