#pragma once

#include <limits>
#include <SimpleMath.h>

struct Line
{
	Line() = delete;
	Line(const DirectX::SimpleMath::Vector2& origin, const DirectX::SimpleMath::Vector2& direction, float distance) : origin(origin), direction(direction), distance(distance) {}
	// Sets the distance to infinity
	Line(const DirectX::SimpleMath::Vector2& origin, const DirectX::SimpleMath::Vector2& direction) : origin(origin), direction(direction), distance(std::numeric_limits<float>::infinity()) {}

	DirectX::SimpleMath::Vector2 origin;
	DirectX::SimpleMath::Vector2 direction;
	float distance;
};
