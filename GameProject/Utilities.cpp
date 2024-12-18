#include <d3d11.h>
#include <SimpleMath.h>

#include "Utilities.h"
#include "WindowUtils.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Vector2 Utilities::GetTextureBounds(ID3D11ShaderResourceView* texture)
{
	ID3D11Texture2D* textureInterface{ nullptr };
	ID3D11Resource* resource{ nullptr };

	texture->GetResource(&resource);
	resource->QueryInterface<ID3D11Texture2D>(&textureInterface);
	D3D11_TEXTURE2D_DESC desc;
	textureInterface->GetDesc(&desc);

	textureInterface->Release();
	resource->Release();

	return Vector2(static_cast<float>(desc.Width), static_cast<float>(desc.Height));
}

Vector2 Utilities::GetRandomPosition(bool insideWindow)
{
	int windowX{ WinUtil::Get().GetClientWidth() };
	int windowY{ WinUtil::Get().GetClientHeight() };

	if (insideWindow)
	{
		return Vector2(static_cast<float>(rand() % int(windowX)), static_cast<float>(rand() % windowY));
	}
	else
	{
		int minX{ (-windowX / 15) * 10 };
		int maxX{ (windowX * 15) / 10 };
		int minY{ (-windowY / 15) * 10 };
		int maxY{ (windowY * 15) / 10 };

		Vector2 randomPosition{};
		do
		{
			randomPosition.x = static_cast<float>(minX + (rand() % (maxX - minX)));
			randomPosition.y = static_cast<float>(minY + (rand() % (maxY - minY)));
		} while (randomPosition.x >= 0 && randomPosition.x <= windowX && randomPosition.y >= 0 && randomPosition.y <= windowY);

		return randomPosition;
	}

}

Vector2 Utilities::AngleToVector2(float angle)
{
	return Vector2(std::cosf(angle), std::sinf(angle));
}

float Utilities::DegreesToRadians(float angle)
{
	return angle * PI / 180.0f;
}

float Utilities::GetRandomRange(float min, float max)
{
	return (max - min) * ((float)rand() / (float)RAND_MAX) + min;
}

bool Utilities::IsOnScreen(const Vector2& position, const Vector2& halfSize)
{
	Vector2 screen{ WinUtil::Get().GetWindowSize() };

	if (position.x + halfSize.x < 0 || position.x + halfSize.x > screen.x || position.y + halfSize.y < 0 || position.y + halfSize.y > screen.y)
	{
		return false;
	}

	return true;
}
