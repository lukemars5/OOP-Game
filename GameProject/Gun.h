#pragma once
#include "SpriteBatch.h"
#include "SimpleMath.h"
#include "Utilities.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Gun
{
public:
	void SetTexture(ID3D11ShaderResourceView* texture);
	void Update(const float& deltaTime, const Vector2& position, const float& rotation);
	void Render(SpriteBatch* spriteBatch);
	void Fire();
	void Reload();
	void FinishReload();

	bool CanFire() const { return m_canFire; }
	bool IsReloading() const { return m_isReloading; }
	bool IsMuzzleFlashVisible() const { return m_showMuzzleFlash; }

private:
	// Weapon data
	const int MAGAZINE_SIZE{ 17 };
	const int FIRE_RATE{ 1100 };									// Rounds per minute
	const float ACTUAL_FIRE_RATE{ 1.0f / (FIRE_RATE / 60.0f) };		// Rounds per second
	int m_currentAmmo{ MAGAZINE_SIZE };
	float m_damage{ 35.0f };
	float m_reloadTime{ 2.5f };
	float m_reloadTimer{ 0.0f };
	float m_fireTimer{ 0.0f };
	bool m_canFire{ true };
	bool m_isReloading{ false };

	// Muzzle flash data
	const float MUZZLE_FLASH_TIME{ 0.1f };
	float m_muzzleFlashTimer{ 0.0f };
	bool m_showMuzzleFlash{ false };
	float m_muzzleRotation{};
	Vector2 m_muzzlePosition{};
	Vector2 m_scale{ 0.2f, 0.2f };
	Vector2 m_origin{};
	Vector2 m_bounds{};
	ID3D11ShaderResourceView* m_muzzleFlashTexture{ nullptr };
};