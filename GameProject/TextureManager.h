#pragma once

#include <string>
#include <unordered_map>
#include <d3d11.h>

class MyD3D;

class TextureManager
{
public:
	TextureManager(MyD3D& d3d);
	~TextureManager();

	// Lists all textures in the manager and the amount
	void ListTextures() const;
	// Returns a texture by filename
	ID3D11ShaderResourceView* GetTexture(const std::string& filename) const;

private:
	ID3D11ShaderResourceView* LoadDDSTexture(MyD3D& d3d, const std::string& filename);
	ID3D11ShaderResourceView* LoadWICTexture(MyD3D& d3d, const std::string& filename);

	const std::string TEXTURE_PATH{ "../bin/textures/" };
	std::unordered_map<std::string, ID3D11ShaderResourceView*> m_textures;
};
