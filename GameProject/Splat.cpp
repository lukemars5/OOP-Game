#include <d3d11.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "Splat.h"
#include "GameObject.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Splat::Splat(ID3D11ShaderResourceView* texture) : GameObject(texture, false)
{
	m_origin = Vector2(m_bounds.x, m_bounds.y / 2);
	m_isActive = false;
}

void Splat::Reset()
{
	m_isActive = false;
	GameObject::Reset();
}

void Splat::Render(SpriteBatch* spriteBatch)
{
	spriteBatch->Draw(m_texture, m_position, nullptr, m_colour, m_rotation + 1.5708f, m_origin, m_scale);
}

void Splat::SetTransform(const Vector2& position, float rotation)
{
	m_position = position;
	m_rotation = rotation;
	m_isActive = true;
}
