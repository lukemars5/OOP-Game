#include <d3d11.h>
#include <SimpleMath.h>

#include "Utilities.h"
#include "WindowUtils.h"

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
