#pragma once
#include <SimpleMath.h>
#include <Audio.h>

#include "MuzzleFlash.h"
#include "Pool.h"
#include "Bullet.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

enum class EFireMode
{
	SemiAuto,
	FullAuto,
};

class Gun
{
public:
	Gun(MuzzleFlash& muzzleFlash, Pool<Bullet>& bulletPool);
	~Gun();

	void Reset();
	void Update(float deltaTime, const Vector2& position, float rotation);
	void Fire();
	void Reload();
	void FinishReload();
	void ActivateMinigun();
	void DeactivateMinigun();

	bool CanFire() const { return m_canFire; }
	bool IsReloading() const { return m_isReloading; }
	EFireMode GetFireMode() const { return m_fireMode; }

	void SetFireMode(EFireMode fireMode);
	void SetDamageMultiplier(float multiplier);

private:
	void UpdateAmmoLabel();
	void UpdateReloadLabel();

	MuzzleFlash& m_muzzleFlash;
	Pool<Bullet>& m_bulletPool;

	// Weapon data
	const int MAGAZINE_SIZE{ 17 };
	const int MINIGUN_MAGAZINE_SIZE{ 1500 };
	const float FIRE_RATE{ 1.0f / (1100.0f / 60.0f) };		// Rounds per second
	const float MINIGUN_FIRE_RATE{ 1.0f / (2500.0f / 60.0f) };		// Rounds per second
	const float TACTICAL_RELOAD_TIME{ 2.165f };
	const float EMPTY_RELOAD_TIME{ 3.0f };
	const float BASE_DAMAGE{ 65.0f };
	const float MINIGUN_DAMAGE{ 35.0f };
	int m_currentAmmo{ MAGAZINE_SIZE };
	float m_damage{ BASE_DAMAGE };
	float m_damageMulitplier{ 1.0f };
	float m_fireRate{ FIRE_RATE };
	float m_reloadTimer{ 0.0f };
	float m_fireTimer{ 0.0f };
	bool m_canFire{ true };
	bool m_isReloading{ false };
	bool m_isMinigunActive{ false };
	SoundEffect* m_gunshotSound{ nullptr };
	SoundEffect* m_dryFireSound{ nullptr };
	EFireMode m_fireMode{ EFireMode::SemiAuto };
};