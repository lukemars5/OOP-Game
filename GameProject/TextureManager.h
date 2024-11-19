#pragma once
#include <unordered_map>
#include "D3D.h"

class TextureManager
{
public:
	TextureManager(TextureManager const&) = delete;
	~TextureManager();
	void operator=(TextureManager const&) = delete;

	static TextureManager& Get()
	{
		static TextureManager instance;
		return instance;
	}

	// Loads all textures in the textures folder
	void LoadTextures(MyD3D& d3d);

	// Lists all textures in the manager and the amount
	void ListTextures() const;
	// Returns a texture by filename
	ID3D11ShaderResourceView* GetTexture(const std::wstring& filename) const;

private:
	TextureManager() {}

	ID3D11ShaderResourceView* LoadDDSTexture(MyD3D& d3d, const std::wstring& filename);
	ID3D11ShaderResourceView* LoadWICTexture(MyD3D& d3d, const std::wstring& filename);

	const std::wstring TEXTURE_PATH{ L"../bin/textures/" };
	std::unordered_map<std::wstring, ID3D11ShaderResourceView*> m_textures;
};