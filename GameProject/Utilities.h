#pragma once
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

namespace Utilities
{
	const float PI = 3.1415926535f;

	Vector2 GetTextureBounds(ID3D11ShaderResourceView* texture);
	Vector2 GetRandomPosition(bool confineToWindow);
	Vector2 AngleToVector2(float angle);
	float DegreesToRadians(float angle);
	float GetRandomRange(float min, float max);
	bool IsOnScreen(const Vector2& position, const Vector2& halfSize);
}