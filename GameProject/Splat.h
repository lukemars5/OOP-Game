#pragma once

#include <d3d11.h>
#include <DirectXColors.h>
#include <DirectXMath.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "GameObject.h"

class Splat : public GameObject
{
public:
	Splat() = delete;
	Splat(ID3D11ShaderResourceView* texture);

	void Reset() override;
	void Render(DirectX::DX11::SpriteBatch* spriteBatch) override;

	void SetTransform(const DirectX::SimpleMath::Vector2& position, float rotation);

private:
	const DirectX::XMVECTORF32 m_colour{ DirectX::Colors::DarkRed };
};

