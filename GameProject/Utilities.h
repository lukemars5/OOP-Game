#pragma once
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

namespace Utilities
{
	const float PI = 3.1415926535f;

	Vector2 GetTextureBounds(ID3D11ShaderResourceView* texture);
	Vector2 AngleToVector2(const float& angle);
	float DegreesToRadians(const float& angle);
}