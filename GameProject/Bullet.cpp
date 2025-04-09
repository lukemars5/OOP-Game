#include <d3d11.h>
#include <cmath>
#include <SimpleMath.h>

#include "Bullet.h"
#include "Utilities.h"
#include "Zombie.h"
#include "Game.h"
#include "Collision.h"
#include "Unit.h"

using namespace DirectX::SimpleMath;

Bullet::Bullet(ID3D11ShaderResourceView* texture) : Unit(texture, false)
{
	m_speed = LuaHelper::Get().GetFloat("BulletSpeed");
	m_scale = Vector2(0.1f, 0.1f);
	m_origin = Vector2(m_bounds.x / 2.0f, m_bounds.y);
	ScaleBounds();

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2::Zero, 2.5f);
}

void Bullet::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;	// Kind of redundant, but it's here for consistency

	m_position += m_direction * m_speed * deltaTime;

	if (m_lifeTime >= LIFETIME)
	{
		SetActive(false);
	}

	Unit::Update(deltaTime);
}

void Bullet::ResolveCollision(Unit* otherUnit)
{
	if (Zombie* zombie = dynamic_cast<Zombie*>(otherUnit))
	{
		zombie->GetHealthComponent()->Damage(CalculateDamage(), m_damageMultiplier);
		Game::Get().SpawnSplat(m_position + (m_direction * zombie->GetColliderData()->radius * 2), m_rotation);
		m_isActive = false;
	}
}

void Bullet::Reset()
{
	m_isActive = false;
	Unit::Reset();
}

float Bullet::CalculateDamage() const
{
	const float distance{ (m_position - m_initialPosition).Length() };

	// https://counterstrike.fandom.com/wiki/Damage_dropoff#Overview
	return m_baseDamage * (pow(RANGE_MODIFIER, distance / 500));
}

void Bullet::SetAttributes(const Vector2& position, float rotation, float damage, float damageMultiplier)
{
	using namespace Utilities;

	m_position = position;
	m_initialPosition = position;
	m_rotation = rotation + LuaHelper::Get().CallDeg2Rad(90.0f);
	m_direction = AngleToVector2(rotation);
	m_baseDamage = damage;
	m_damageMultiplier = damageMultiplier;
}

