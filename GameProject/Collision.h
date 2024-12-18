#pragma once

#include <SimpleMath.h>

#include "Line.h"

class Unit;

bool LineAlignedBoxTest(const Line& line, const Unit& unit);
bool CircleCircleTest(const Unit& unitA, const Unit& unitB);
void ResolveCollision(Unit* unitA, Unit* unitB, float deltaTime);

struct ColliderData
{
	void Initialise(DirectX::SimpleMath::Vector2 offset, float radius)
	{
		this->offset = offset;
		this->radius = radius;
	}

	DirectX::SimpleMath::Vector2 offset{};
	float radius{};
};
