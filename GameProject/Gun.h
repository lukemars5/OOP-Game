#pragma once
#include "SpriteBatch.h"
#include "SimpleMath.h"
#include "Utilities.h"
#include "MuzzleFlash.h"
#include "Pool.h"
#include "Bullet.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Gun
{
public:
	Gun(MuzzleFlash& muzzleFlash, Pool<Bullet>& bulletPool) : m_muzzleFlash(muzzleFlash), m_bulletPool(bulletPool) {}

	void Update(float deltaTime, const Vector2& position, float rotation);
	void Fire();
	void Reload();

	bool CanFire() const { return m_canFire; }
	bool IsReloading() const { return m_isReloading; }

private:
	void FinishReload();
	void UpdateHUD();

	MuzzleFlash& m_muzzleFlash;
	Pool<Bullet>& m_bulletPool;

	// Weapon data
	const int MAGAZINE_SIZE{ 17 };
	const int FIRE_RATE{ 1100 };									// Rounds per minute
	const float ACTUAL_FIRE_RATE{ 1.0f / (FIRE_RATE / 60.0f) };		// Rounds per second
	const float TACTICAL_RELOAD_TIME{ 2.165f };
	const float EMPTY_RELOAD_TIME{ 3.0f };
	int m_currentAmmo{ MAGAZINE_SIZE };
	float m_damage{ 65.0f };
	float m_reloadTimer{ 0.0f };
	float m_fireTimer{ 0.0f };
	bool m_canFire{ true };
	bool m_isReloading{ false };

};