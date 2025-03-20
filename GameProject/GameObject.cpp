#include <d3d11.h>
#include <DirectXColors.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "GameObject.h"
#include "Utilities.h"
#include "Game.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

GameObject::GameObject(ID3D11ShaderResourceView* texture, bool centreOrigin) : m_texture(texture)
{
	m_bounds = Utilities::GetTextureBounds(m_texture);

	if (centreOrigin)
	{
		m_origin = m_bounds / 2;
	}
	else
	{
		m_origin = Vector2::Zero;	// Default origin, but explicitly set to zero (top-left corner)
	}

	Game::Get().AddObject(this);
}

void GameObject::Update(float deltaTime)
{
	if (m_isActive)
	{
		m_lifeTime += deltaTime;
	}
}

void GameObject::Render(SpriteBatch* spriteBatch)
{
	if (m_isActive)
	{
		spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation, m_origin, m_scale);
	}
}

void GameObject::Reset()
{
	m_lifeTime = 0.0f;
}

void GameObject::SetActive(bool isActive)
{
	m_isActive = isActive;

	if (m_isActive)
	{
		m_lifeTime = 0.0f;
	}
}

void GameObject::SetPosition(const DirectX::SimpleMath::Vector2& position)
{
	m_position = position;
}

bool GameObject::IsActive() const
{
	return m_isActive;
}

float GameObject::GetLifeTime() const
{
	return m_lifeTime;
}

float GameObject::GetRotation() const
{
	return m_rotation;
}

Vector2 GameObject::GetPosition() const
{
	return m_position;
}

Vector2 GameObject::GetScale() const
{
	return m_scale;
}

Vector2 GameObject::GetBounds() const
{
	return m_bounds;
}
