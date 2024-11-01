#include "Zombie.h"
#include "SimpleMath.h"
#include "Game.h"
#include "Bullet.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Zombie::Zombie(ID3D11ShaderResourceView* texture, bool centreOrigin) : Unit(texture, centreOrigin)
{
	m_speed = 80.0f;
	m_scale = Vector2(0.35f, 0.35f);
	m_isActive = true;	// For testing, remove when pooling is implemented
}

void Zombie::Update(float deltaTime)
{
	m_direction = Game::Get().GetPlayerPosition() - m_position;
	m_direction.Normalize();
	m_rotation = atan2(m_direction.y, m_direction.x);

	m_position += m_direction * m_speed * deltaTime;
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
