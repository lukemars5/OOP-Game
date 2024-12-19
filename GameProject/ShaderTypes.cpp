#include <SimpleMath.h>

#include "ShaderTypes.h"

using namespace DirectX::SimpleMath;

const D3D11_INPUT_ELEMENT_DESC VertexPosNormTex::sVertexDesc[3]
{
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 }
};

BasicMaterial::BasicMaterial() : diffuse(1, 1, 1, 1), ambient(1, 1, 1, 1), specular(0, 0, 0, 1) {}

BasicMaterial::BasicMaterial(const Vector4& d, const Vector4& a, const Vector4& s)
{
	Set(d, a, s);
}

void BasicMaterial::Set(const Vector4& d, const Vector4& a, const Vector4& s)
{
	diffuse = d;
	ambient = a;
	specular = s;
}

Material::Material() : flags(TFlags::APPEND_PATH | TFlags::LIT | TFlags::CULL | TFlags::CCW_WINDING)
{
	blendFactors[0] = blendFactors[1] = blendFactors[2] = blendFactors[3] = 1;
	textureRV = nullptr;
}

Material::Material(const BasicMaterial& mat, ID3D11ShaderResourceView* pTex, TexTransform texTrsfm, int _flags, const std::string& _name, const std::string& file)
	: gfxData(mat), name(_name), texture(file), flags(_flags)
{
	blendFactors[0] = blendFactors[1] = blendFactors[2] = blendFactors[3] = 1;
	textureRV = pTex;
}

void Material::SetBlendFactors(float r, float g, float b, float a)
{
	blendFactors[0] = r;
	blendFactors[1] = g;
	blendFactors[2] = b;
	blendFactors[3] = a;
}

const Material Material::default {
	{ { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 1, 1, 1, 1 } },
		nullptr,
	{},
		TFlags::APPEND_PATH | TFlags::LIT | TFlags::CULL | TFlags::CCW_WINDING,
		"default",
		""
};

Light::Light()
{
	type = OFF;
}
