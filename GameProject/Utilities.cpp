#include "Utilities.h"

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

	return Vector2(desc.Width, desc.Height);
}

Vector2 Utilities::AngleToVector2(const float& angle)
{
	return Vector2(std::cosf(angle), std::sinf(angle));
}

float Utilities::DegreesToRadians(const float& angle)
{
	return angle * PI / 180.0f;
}
