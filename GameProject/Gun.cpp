#include "Gun.h"
#include "D3DUtil.h"
#include "TextureManager.h"
#include "Game.h"

using namespace DirectX::SimpleMath;

Gun::Gun(MuzzleFlash& muzzleFlash, Pool<Bullet>& bulletPool) : m_muzzleFlash(muzzleFlash), m_bulletPool(bulletPool)
{
	UpdateHUD();
}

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

		UpdateHUD();
	}
}

void Gun::Reload()
{
	if (m_currentAmmo > MAGAZINE_SIZE) return;	// Early return if magazine + chamber is full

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
	}
	else
	{
		m_currentAmmo = MAGAZINE_SIZE;
	}

	m_isReloading = false;
	m_canFire = true;
	UpdateHUD();
}

void Gun::UpdateHUD()
{
	Game::Get().GetHUD()->GetAmmoLabel()->SetContent("Ammo: " + std::to_string(m_currentAmmo));
}

