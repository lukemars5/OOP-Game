#include <SimpleMath.h>

#include "Zombie.h"
#include "Game.h"
#include "Collision.h"
#include "Utilities.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Zombie::Zombie(ID3D11ShaderResourceView* texture) : Unit(texture, true)
{
	m_speed = LuaHelper::Get().GetFloat("ZombieSpeed");
	m_scale = Vector2(0.35f, 0.35f);
	ScaleBounds();

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2(-12.5f, 0), 25.0f);

	m_healthComponent = new HealthComponent(*this, 100.0f);
}

Zombie::~Zombie()
{
	delete m_healthComponent;
}

void Zombie::Reset()
{
	m_isActive = false;
	Unit::Reset();
}

void Zombie::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;

	m_direction = Game::Get().GetPlayerPosition() - m_position;
	float distance = m_direction.Length();
	m_direction.Normalize();
	m_rotation = atan2(m_direction.y, m_direction.x);

	m_position += m_direction * m_speed * deltaTime;

	if (!m_isAttacking && distance <= ATTACK_DISTANCE)
	{
		StartAttack();
	}

	if (m_attackTimer > 0.0f)
	{
		m_attackTimer -= deltaTime;

		if (distance > ATTACK_DISTANCE)
		{
			m_attackTimer = 0.0f;
			m_isAttacking = false;
		}
		else if (m_attackTimer <= 0.0f)
		{
			FinishAttack(Game::Get().GetPlayer());
		}
	}

	Unit::Update(deltaTime);
}

void Zombie::ResolveCollision(Unit* otherUnit)
{
	Unit::ResolveCollision(otherUnit);
}

HealthComponent* Zombie::GetHealthComponent() const
{
	return m_healthComponent;
}

void Zombie::StartAttack()
{
	m_attackTimer = ATTACK_DELAY;
	m_isAttacking = true;
}

void Zombie::FinishAttack(Player* player)
{
	player->GetHealthComponent()->Damage(Utilities::GetRandomRange(MIN_DAMAGE, MAX_DAMAGE));
	m_attackTimer = 0.0f;
	m_isAttacking = false;
}
