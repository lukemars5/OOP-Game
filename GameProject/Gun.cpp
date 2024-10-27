#include "Gun.h"
#include "D3DUtil.h"
#include "TextureManager.h"

using namespace DirectX::SimpleMath;

void Gun::SetTexture(ID3D11ShaderResourceView* texture)
{
	m_muzzleFlashTexture = texture;
	m_bounds = Utilities::GetTextureBounds(texture);

	m_origin = Vector2(m_bounds.x / 2.0f, m_bounds.y);
}

void Gun::Update(const float& deltaTime, const Vector2& position, const float& rotation)
{
	m_muzzlePosition = position;
	m_muzzleRotation = rotation;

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

	if (m_muzzleFlashTimer >= 0.0f)
	{
		m_muzzleFlashTimer -= deltaTime;

		if (m_muzzleFlashTimer <= 0.0f)
		{
			m_showMuzzleFlash = false;
			m_muzzleFlashTimer = 0.0f;
		}
	}
}

void Gun::Render(SpriteBatch* spriteBatch)
{
	if (m_showMuzzleFlash)
	{
		spriteBatch->Draw(m_muzzleFlashTexture, m_muzzlePosition, nullptr, Colors::White, m_muzzleRotation + 1.5708f, m_origin, m_scale);
	}
}

void Gun::Fire()
{
	if (m_currentAmmo > 0 && m_fireTimer <= 0.0f)
	{
		m_currentAmmo--;
		m_fireTimer = ACTUAL_FIRE_RATE;
		m_canFire = false;

		m_showMuzzleFlash = true;
		m_muzzleFlashTimer = MUZZLE_FLASH_TIME;

		WDBOUT("Ammo: " << m_currentAmmo << "/" << MAGAZINE_SIZE);
	}
}

void Gun::Reload()
{
	if (m_currentAmmo < MAGAZINE_SIZE)
	{
		WDBOUT("Reloading...");
		m_reloadTimer = m_reloadTime;
		m_isReloading = true;
		m_canFire = false;
	}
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
