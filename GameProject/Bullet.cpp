#include "Bullet.h"
#include "Utilities.h"

Bullet::Bullet(ID3D11ShaderResourceView* texture) : Unit(texture, false)
{
	m_speed = 750.0f;
	m_scale = Vector2(0.1f, 0.1f);
	m_origin = Vector2(m_bounds.x / 2.0f, m_bounds.y);
	SetActive(true);
}

void Bullet::Update(const float& deltaTime)
{
	m_position += m_direction * m_speed * deltaTime;
}

void Bullet::Render(SpriteBatch* spritebatch)
{
	Unit::Render(spritebatch);
}

void Bullet::SetTransform(const Vector2& position, const float& rotation)
{
	using namespace Utilities;

	m_position = position;
	m_rotation = rotation + DegreesToRadians(90.0f);
	m_direction = AngleToVector2(rotation);
}

