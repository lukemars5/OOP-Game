#include <SimpleMath.h>

#include "Collision.h"
#include "Line.h"
#include "Unit.h"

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
	const auto& colliderA = unitA.GetColliderData();
	const auto& colliderB = unitB.GetColliderData();

	Vector2 positionA{ unitA.GetPosition() + colliderA->offset };
	Vector2 positionB{ unitB.GetPosition() + colliderB->offset };

	positionA = Vector2::Transform(positionA - unitA.GetPosition(), Matrix::CreateRotationZ(unitA.GetRotation())) + unitA.GetPosition();
	positionB = Vector2::Transform(positionB - unitB.GetPosition(), Matrix::CreateRotationZ(unitB.GetRotation())) + unitB.GetPosition();

	const float distance{ (positionA - positionB).Length() };
	return distance < colliderA->radius + colliderB->radius;
}

void ResolveCollision(Unit* unitA, Unit* unitB, float deltaTime)
{
	const auto& colliderA = unitA->GetColliderData();
	const auto& colliderB = unitB->GetColliderData();

	Vector2 positionA = unitA->GetPosition() + Vector2::Transform(colliderA->offset, Matrix::CreateRotationZ(unitA->GetRotation()));
	Vector2 positionB = unitB->GetPosition() + Vector2::Transform(colliderB->offset, Matrix::CreateRotationZ(unitB->GetRotation()));

	Vector2 direction = positionB - positionA;
	float distance = direction.Length();
	float overlap = (colliderA->radius + colliderB->radius) - distance;

	if (overlap > 0)
	{
		Vector2 collisionNormal = direction / distance;

		unitA->SetPosition(unitA->GetPosition() - collisionNormal * (overlap / 2.0f));
		unitB->SetPosition(unitB->GetPosition() + collisionNormal * (overlap / 2.0f));
	}
}

void ColliderData::Initialise(DirectX::SimpleMath::Vector2 offset, float radius)
{
	this->offset = offset;
	this->radius = radius;
}
