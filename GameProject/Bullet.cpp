#include "Bullet.h"
#include "Utilities.h"
#include "Zombie.h"

Bullet::Bullet(ID3D11ShaderResourceView* texture) : Unit(texture, false)
{
	m_speed = 750.0f;
	m_scale = Vector2(0.1f, 0.1f);
	m_origin = Vector2(m_bounds.x / 2.0f, m_bounds.y);
	ScaleBounds();
	InitialiseRect();

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2::Zero, 5.0f);
}

void Bullet::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;	// Kind of redundant, but it's here for consistency

	m_position += m_direction * m_speed * deltaTime;
	m_timer += deltaTime;

	if (m_timer >= LIFETIME)
	{
		SetActive(false);
		m_timer = 0.0f;
	}

	Unit::Update(deltaTime);
}

void Bullet::Render(SpriteBatch* spritebatch)
{
	Unit::Render(spritebatch);
}

void Bullet::ResolveCollision(Unit* otherUnit)
{
	if (dynamic_cast<Zombie*>(otherUnit))
	{
		m_isActive = false;
	}
}

void Bullet::OnEnable()
{
	m_timer = 0.0f;
}

void Bullet::SetTransform(const Vector2& position, float rotation)
{
	using namespace Utilities;

	m_position = position;
	m_rotation = rotation + DegreesToRadians(90.0f);
	m_direction = AngleToVector2(rotation);
}

