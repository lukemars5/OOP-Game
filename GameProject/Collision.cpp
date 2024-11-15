#include "Collision.h"
#include "SimpleMath.h"
#include "Line.h"

using namespace DirectX::SimpleMath;

bool LineAlignedBoxTest(const Line& line, const Unit& unit)
{
	Vector2 bounds{ unit.GetBounds() * unit.GetScale() };
	Vector2 position{ unit.GetPosition() };

	Vector2 min{ position - bounds / 2.0f };
	Vector2 max{ position + bounds / 2.0f };

	Vector2 direction{ line.direction };
	Vector2 origin{ line.origin };

	float minX = (min.x - origin.x) / direction.x;
	float maxX = (max.x - origin.x) / direction.x;

	if (minX > maxX)
	{
		std::swap(minX, maxX);
	}

	float minY = (min.y - origin.y) / direction.y;
	float maxY = (max.y - origin.y) / direction.y;

	if (minY > maxY)
	{
		std::swap(minY, maxY);
	}

	if ((minX > maxY) || (minY > maxX))
	{
		return false;
	}

	if (minY > minX)
	{
		minX = minY;
	}

	if (maxY < maxX)
	{
		maxX = maxY;
	}

	return minX < 1.0f && maxX > 0.0f;
}

bool CircleCircleTest(const Unit& unitA, const Unit& unitB)
{
	const auto colliderA = unitA.GetColliderData();
	const auto colliderB = unitB.GetColliderData();

	Vector2 positionA{ unitA.GetPosition() + colliderA->offset };
	Vector2 positionB{ unitB.GetPosition() + colliderB->offset };

	positionA = Vector2::Transform(positionA - unitA.GetPosition(), Matrix::CreateRotationZ(unitA.GetRotation())) + unitA.GetPosition();
	positionB = Vector2::Transform(positionB - unitB.GetPosition(), Matrix::CreateRotationZ(unitB.GetRotation())) + unitB.GetPosition();

	const float distance{ (positionA - positionB).Length() };
	return distance < colliderA->radius + colliderB->radius;
}

bool CircleCircleTest(const Unit& unitA, const Unit& unitB, Vector2& overlap)
{
	const auto colliderA = unitA.GetColliderData();
	const auto colliderB = unitB.GetColliderData();

	Vector2 positionA{ unitA.GetPosition() + colliderA->offset };
	Vector2 positionB{ unitB.GetPosition() + colliderB->offset };

	positionA = Vector2::Transform(positionA - unitA.GetPosition(), Matrix::CreateRotationZ(unitA.GetRotation())) + unitA.GetPosition();
	positionB = Vector2::Transform(positionB - unitB.GetPosition(), Matrix::CreateRotationZ(unitB.GetRotation())) + unitB.GetPosition();

	const float distance{ (positionA - positionB).Length()};
	if (distance < colliderA->radius + colliderB->radius)
	{
		overlap = Vector2((positionA.x + colliderA->radius - positionB.x + colliderB->radius), (positionA.y + colliderA->radius - positionB.y + colliderB->radius));
		return true;
	}

	return false;
}
