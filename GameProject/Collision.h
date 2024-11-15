#pragma once
#include "Unit.h"
#include "Line.h"

class Unit;

bool LineAlignedBoxTest(const Line& line, const Unit& unit);
bool CircleCircleTest(const Unit& unitA, const Unit& unitB);
bool CircleCircleTest(const Unit& unitA, const Unit& unitB, Vector2& overlap);

struct ColliderData
{
	void Initialise(Vector2 offset, float radius)
	{
		this->offset = offset;
		this->radius = radius;
	}

	Vector2 offset{};
	float radius{};
};