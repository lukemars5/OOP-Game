#include "Zombie.h"
#include "SimpleMath.h"
#include "Game.h"
#include "Bullet.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Zombie::Zombie(ID3D11ShaderResourceView* texture) : Unit(texture, true)
{
	m_speed = 80.0f;
	m_scale = Vector2(0.35f, 0.35f);
	ScaleBounds();
	InitialiseRect();
}

void Zombie::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;

	m_direction = Game::Get().GetPlayerPosition() - m_position;
	m_direction.Normalize();
	m_rotation = atan2(m_direction.y, m_direction.x);

	m_position += m_direction * m_speed * deltaTime;

	Unit::Update(deltaTime);
}

void Zombie::Render(SpriteBatch* spriteBatch)
{
	Unit::Render(spriteBatch);
}

void Zombie::ResolveCollision(Unit* otherUnit)
{
	if (dynamic_cast<Bullet*>(otherUnit))
	{
		m_isActive = false;
	}
}
