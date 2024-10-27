#pragma once
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

namespace Utilities
{
	Vector2 GetTextureBounds(ID3D11ShaderResourceView* texture);
	ID3D11ShaderResourceView* LoadTexture(MyD3D& d3d, const std::wstring& filename);
	ID3D11ShaderResourceView* LoadWICTexture(MyD3D& d3d, const std::wstring& filename);
}