#include "Collision.h"
#include "SimpleMath.h"

using namespace DirectX::SimpleMath;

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
