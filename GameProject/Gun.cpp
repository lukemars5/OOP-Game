#include "Audio.h"

#include "Gun.h"
#include "D3DUtil.h"
#include "Game.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Gun::Gun(MuzzleFlash& muzzleFlash, Pool<Bullet>& bulletPool) : m_muzzleFlash(muzzleFlash), m_bulletPool(bulletPool)
{
	m_gunshotSound = new SoundEffect(Game::Get().GetAudioEngine(), L"../bin/sounds/gunshot.wav");
	m_dryFireSound = new SoundEffect(Game::Get().GetAudioEngine(), L"../bin/sounds/dryfire.wav");

	UpdateAmmoLabel();
}

Gun::~Gun()
{
	delete m_gunshotSound;
	m_gunshotSound = nullptr;
	delete m_dryFireSound;
	m_dryFireSound = nullptr;
}

void Gun::Reset()
{
	m_currentAmmo = MAGAZINE_SIZE;
	m_damage = BASE_DAMAGE;
	m_fireRate = FIRE_RATE;
	m_reloadTimer = 0.0f;
	m_fireTimer = 0.0f;
	m_canFire = true;
	m_isReloading = false;
	m_isMinigunActive = false;
	m_fireMode = EFireMode::SemiAuto;

	UpdateAmmoLabel();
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
	if (m_currentAmmo == 0)
	{
		m_dryFireSound->Play();
		return;
	}

	if (m_currentAmmo > 0 && m_fireTimer <= 0.0f)
	{
		m_currentAmmo--;
		m_fireTimer = FIRE_RATE;
		m_canFire = false;

		m_muzzleFlash.StartFlash();
		m_gunshotSound->Play();

		Bullet* bullet = m_bulletPool.SpawnObject();
		bullet->SetAttributes(m_muzzleFlash.GetPosition(), m_muzzleFlash.GetRotation(), m_damage, m_damageMulitplier);

		UpdateAmmoLabel();
	}
}

void Gun::Reload()
{
	if (m_currentAmmo > MAGAZINE_SIZE) return;	// Early return if magazine + chamber is full

	m_reloadTimer = (m_currentAmmo > 0) ? TACTICAL_RELOAD_TIME : EMPTY_RELOAD_TIME;		// Tactical reload if there's still ammo, otherwise empty reload which is slower
	WDBOUT("Reload time: " << m_reloadTimer);
	m_isReloading = true;
	m_canFire = false;
	UpdateReloadLabel();
}

void Gun::FinishReload()
{
	m_reloadTimer = 0.0f;

	if (m_isMinigunActive)
	{
		m_currentAmmo = MINIGUN_MAGAZINE_SIZE;
	}
	else if (m_currentAmmo > 0)
	{
		m_currentAmmo = MAGAZINE_SIZE + 1;	// Bullet in chamber for realism
	}
	else
	{
		m_currentAmmo = MAGAZINE_SIZE;
	}

	m_isReloading = false;
	m_canFire = true;
	UpdateAmmoLabel();
	UpdateReloadLabel();
}

void Gun::ActivateMinigun()
{
	if (m_isReloading)
	{
		FinishReload();
	}

	m_isMinigunActive = true;
	m_fireMode = EFireMode::FullAuto;
	m_damage = MINIGUN_DAMAGE;
	m_fireRate = MINIGUN_FIRE_RATE;

	FinishReload();
}

void Gun::DeactivateMinigun()
{
	m_isMinigunActive = false;
	m_fireMode = EFireMode::SemiAuto;
	m_damage = BASE_DAMAGE;
	m_fireRate = FIRE_RATE;
	m_currentAmmo = MAGAZINE_SIZE;
	UpdateAmmoLabel();
}

bool Gun::CanFire() const
{
	return m_canFire;
}

bool Gun::IsReloading() const
{
	return m_isReloading;
}

EFireMode Gun::GetFireMode() const
{
	return m_fireMode;
}

void Gun::SetFireMode(EFireMode fireMode)
{
	m_fireMode = fireMode;
}

void Gun::SetDamageMultiplier(float multiplier)
{
	m_damageMulitplier = multiplier;
}

void Gun::UpdateAmmoLabel()
{
	Game::Get().GetHUD()->GetAmmoLabel()->SetContent("Ammo: " + std::to_string(m_currentAmmo));
}

void Gun::UpdateReloadLabel()
{
	Game::Get().GetHUD()->GetReloadLabel()->SetActive(m_isReloading);
}
