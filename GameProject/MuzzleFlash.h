#pragma once
#include "GameObject.h"

class MuzzleFlash : public GameObject
{
public:
	MuzzleFlash() = delete;
	MuzzleFlash(ID3D11ShaderResourceView* texture);
	~MuzzleFlash() = default;

	void Reset() override {}
	void Update(float deltaTime) override;
	void Render(SpriteBatch* spriteBatch) override;
	void StartFlash();

	void SetTransform(const Vector2& position, float rotation);

private:
	const float MUZZLE_FLASH_TIME{ 0.1f };

	float m_muzzleFlashTimer{ 0.0f };
};