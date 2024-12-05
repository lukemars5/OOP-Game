#include <filesystem>	// Only available in C++17
#include <DDSTextureLoader.h>
#include <WICTextureLoader.h>
#include "TextureManager.h"
#include "D3DUtil.h"

using namespace DirectX;

TextureManager::~TextureManager()
{
	for (const auto& texture : m_textures)
	{
		// Explicitly release the texture
		texture.second->Release();
		WDBOUT(L"Released texture: " << texture.first);
	}

	m_textures.clear();
}

void TextureManager::LoadTextures(MyD3D& d3d)
{
	for (const auto& file : std::filesystem::directory_iterator(TEXTURE_PATH))
	{
		if (file.is_regular_file())
		{
			const std::wstring filename{ file.path().wstring() };
			const std::wstring extension{ file.path().extension().wstring() };

			if (extension == L".dds")
			{
				m_textures[filename] = LoadDDSTexture(d3d, filename);
			}
			else if (extension == L".png")	// Can also use jpg, jpeg and bmp
			{
				m_textures[filename] = LoadWICTexture(d3d, filename);
			}
			else
			{
#ifdef _DEBUG
				WDBOUT(L"Unsupported texture format: " << filename << '\n');
#endif
				assert(false);
			}
		}
	}
}

void TextureManager::ListTextures() const
{
	WDBOUT(L"Loaded textures (" << m_textures.size() << "):");
	for (const auto& texture : m_textures)
	{
		WDBOUT(texture.first);
	}
}

ID3D11ShaderResourceView* TextureManager::GetTexture(const std::wstring& filename) const
{
	// Find texture by filename in TEXTURE_PATH
	auto it = m_textures.find(TEXTURE_PATH + filename);
	if (it != m_textures.end())
	{
		return it->second;
	}

	WDBOUT(L"Texture not found: " << filename << '\n');
	assert(false);
	return nullptr;
}

ID3D11ShaderResourceView* TextureManager::LoadDDSTexture(MyD3D& d3d, const std::wstring& filename)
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

ID3D11ShaderResourceView* TextureManager::LoadWICTexture(MyD3D& d3d, const std::wstring& filename)
{
	DDS_ALPHA_MODE alpha{};
	ID3D11ShaderResourceView* texture{ nullptr };
	if (CreateWICTextureFromFile(&d3d.GetDevice(), filename.c_str(), nullptr, &texture))
	{
		WDBOUT(L"Failed to load " << filename << '\n');
		assert(false);
	}

	return texture;
}
