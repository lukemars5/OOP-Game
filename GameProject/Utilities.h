#pragma once

#include <d3d11.h>
#include <SimpleMath.h>

namespace Utilities
{
	DirectX::SimpleMath::Vector2 GetTextureBounds(ID3D11ShaderResourceView* texture);
	DirectX::SimpleMath::Vector2 GetRandomPosition(bool confineToWindow);
	DirectX::SimpleMath::Vector2 AngleToVector2(float angle);
	float DegreesToRadians(float angle);
	float GetRandomRange(float min, float max);
	bool IsOnScreen(const DirectX::SimpleMath::Vector2& position, const DirectX::SimpleMath::Vector2& halfSize);
}
