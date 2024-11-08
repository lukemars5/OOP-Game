#include "GameObject.h"
#include "Utilities.h"
#include "Game.h"

GameObject::GameObject(ID3D11ShaderResourceView* texture, bool centreOrigin) : m_texture(texture), m_isOriginCentred(centreOrigin)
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

void GameObject::Render(SpriteBatch* spriteBatch)
{
	if (m_isActive)
	{
		spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation, m_origin, m_scale);
	}
}
