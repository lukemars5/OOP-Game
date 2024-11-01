#pragma once
#include <SimpleMath.h>
#include <limits>

using namespace DirectX::SimpleMath;

struct Line
{
	Line() = delete;
	Line(const Vector2& origin, const Vector2& direction, float distance) : origin(origin), direction(direction), distance(distance) {}
	// Sets the distance to infinity
	Line(const Vector2& origin, const Vector2& direction) : origin(origin), direction(direction), distance(std::numeric_limits<float>::infinity()) {}

	Vector2 origin;
	Vector2 direction;
	float distance;
};