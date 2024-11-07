#include "Collision.h"
#include "SimpleMath.h"
#include "Line.h"

using namespace DirectX::SimpleMath;

bool OrientedBoxTest(const Unit& unitA, const Unit& unitB)
{
	return false;
}

bool AxisAlignedBoxTest(const Unit& unitA, const Unit& unitB)
{
	Vector2 boundsA{ unitA.GetBounds() * unitA.GetScale() };
	Vector2 boundsB{ unitB.GetBounds() * unitB.GetScale() };

	Vector2 positionA{ unitA.GetPosition() };
	Vector2 positionB{ unitB.GetPosition() };

	return positionA.x < positionB.x + boundsB.x
		&& positionA.x + boundsA.x > positionB.x
		&& positionA.y < positionB.y + boundsB.y
		&& positionA.y + boundsA.y > positionB.y;
}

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
