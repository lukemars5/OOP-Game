#pragma once

#include <d3d11.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "GameObject.h"

class MuzzleFlash : public GameObject
{
public:
	MuzzleFlash() = delete;
	MuzzleFlash(ID3D11ShaderResourceView* texture);
	~MuzzleFlash() = default;

	void Reset() override {}
	void Update(float deltaTime) override;
	void Render(DirectX::DX11::SpriteBatch* spriteBatch) override;
	void StartFlash();

	void SetTransform(const DirectX::SimpleMath::Vector2& position, float rotation);

private:
	const float MUZZLE_FLASH_TIME{ 0.1f };

	float m_muzzleFlashTimer{ 0.0f };
};
