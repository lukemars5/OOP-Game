#include "Object.h"
#include "Utilities.h"
#include "Game.h"

Object::Object(ID3D11ShaderResourceView* texture, const bool& centreOrigin) : m_texture(texture)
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

void Object::Render(SpriteBatch* spriteBatch)
{
	if (m_isActive)
	{
		spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation, m_origin, m_scale);
	}
}
