#include <d3d11.h>
#include <DirectXColors.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "MuzzleFlash.h"
#include "GameObject.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

MuzzleFlash::MuzzleFlash(ID3D11ShaderResourceView* texture) : GameObject(texture, false)
{
	m_scale = Vector2(0.2f, 0.2f);
	m_origin = Vector2(m_bounds.x / 2.0f, m_bounds.y);
	SetActive(true);
}

void MuzzleFlash::Update(float deltaTime)
{
	if (m_isActive && m_muzzleFlashTimer >= 0.0f)
	{
		m_muzzleFlashTimer -= deltaTime;

		if (m_muzzleFlashTimer <= 0.0f)
		{
			m_isActive = false;
			m_muzzleFlashTimer = 0.0f;
		}
	}
}

void MuzzleFlash::Render(SpriteBatch* spriteBatch)
{
	if (m_isActive)
	{
		spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation + 1.5708f, m_origin, m_scale);
	}
}

void MuzzleFlash::SetTransform(const Vector2& position, float rotation)
{
	m_position = position;
	m_rotation = rotation;
}

void MuzzleFlash::StartFlash()
{
	m_isActive = true;
	m_muzzleFlashTimer = MUZZLE_FLASH_TIME;
}
