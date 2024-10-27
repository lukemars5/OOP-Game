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

ID3D11ShaderResourceView* Utilities::LoadTexture(MyD3D& d3d, const std::wstring& filename)
{
	DDS_ALPHA_MODE alpha{};
	ID3D11ShaderResourceView* texture{ nullptr };
	if (CreateDDSTextureFromFile(&d3d.GetDevice(), filename.c_str(), nullptr, &texture, 0U, &alpha) != S_OK)
	{
		WDBOUT(L"Failed to load " << filename << '\n');
		assert(false);
	}

	return texture;
}

ID3D11ShaderResourceView* Utilities::LoadWICTexture(MyD3D& d3d, const std::wstring& filename)
{
	DDS_ALPHA_MODE alpha{};
	ID3D11ShaderResourceView* texture{ nullptr };
	if (CreateWICTextureFromFile(&d3d.GetDevice(), filename.c_str(), nullptr, &texture, 0U))
	{
		WDBOUT(L"Failed to load " << filename << '\n');
		assert(false);
	}

	return texture;
}
