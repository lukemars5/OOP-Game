#pragma once
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

namespace Utilities
{
	Vector2 GetTextureBounds(ID3D11ShaderResourceView* texture);
}