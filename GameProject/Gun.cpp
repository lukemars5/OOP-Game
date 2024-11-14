#include "Gun.h"
#include "D3DUtil.h"
#include "TextureManager.h"

using namespace DirectX::SimpleMath;

void Gun::Update(float deltaTime, const Vector2& position, float rotation)
{
	m_muzzleFlash.SetTransform(position, rotation);

	if (m_fireTimer > 0.0f)
	{
		m_fireTimer -= deltaTime;

		if (m_fireTimer <= 0.0f)
		{
			m_canFire = true;
			m_fireTimer = 0.0f;
		}
	}

	if (m_isReloading)
	{
		m_reloadTimer -= deltaTime;
		if (m_reloadTimer <= 0.0f)
		{
			FinishReload();
		}
	}
}

void Gun::Fire()
{
	if (m_currentAmmo > 0 && m_fireTimer <= 0.0f)
	{
		m_currentAmmo--;
		m_fireTimer = ACTUAL_FIRE_RATE;
		m_canFire = false;

		m_muzzleFlash.StartFlash();

		Bullet* bullet = m_bulletPool.SpawnObject();
		bullet->SetAttributes(m_muzzleFlash.GetPosition(), m_muzzleFlash.GetRotation(), m_damage);
		bullet->OnEnable();

		WDBOUT("Ammo: " << m_currentAmmo << "/" << MAGAZINE_SIZE);
	}
}

void Gun::Reload()
{
	if (m_currentAmmo > MAGAZINE_SIZE) return;	// Early return if magazine + chamber is full

	WDBOUT("Reloading...");
	m_reloadTimer = (m_currentAmmo > 0) ? TACTICAL_RELOAD_TIME : EMPTY_RELOAD_TIME;		// Tactical reload if there's still ammo, otherwise empty reload which is slower
	WDBOUT("Reload time: " << m_reloadTimer);
	m_isReloading = true;
	m_canFire = false;
}

void Gun::FinishReload()
{
	m_reloadTimer = 0.0f;

	if (m_currentAmmo > 0)
	{
		m_currentAmmo = MAGAZINE_SIZE + 1;	// Bullet in chamber for realism
		WDBOUT("Ammo: " << m_currentAmmo - 1 << "+1/" << MAGAZINE_SIZE);
	}
	else
	{
		m_currentAmmo = MAGAZINE_SIZE;
		WDBOUT("Ammo: " << m_currentAmmo << "/" << MAGAZINE_SIZE);
	}

	m_isReloading = false;
	m_canFire = true;
}
