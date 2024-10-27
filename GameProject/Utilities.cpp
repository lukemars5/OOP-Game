#include "Utilities.h"
#include <DDSTextureLoader.h>
#include "D3DUtil.h"
#include <WICTextureLoader.h>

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
