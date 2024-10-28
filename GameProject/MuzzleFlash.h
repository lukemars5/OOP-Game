#pragma once
#include "Object.h"

class MuzzleFlash : public Object
{
public:
	MuzzleFlash() = delete;
	MuzzleFlash(ID3D11ShaderResourceView* texture);
	~MuzzleFlash() = default;

	virtual void Update(const float& deltaTime) override;
	virtual void Render(SpriteBatch* spriteBatch) override;

	void SetTransform(const Vector2& position, const float& rotation);
	void StartFlash();

private:
	const float MUZZLE_FLASH_TIME{ 0.1f };
	float m_muzzleFlashTimer{ 0.0f };
};