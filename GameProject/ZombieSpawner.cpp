#include "ZombieSpawner.h"
#include "Utilities.h"
#include "Pool.h"
#include "Zombie.h"
#include "D3DUtil.h"
#include "LuaHelper.h"

void ZombieSpawner::Update(float deltaTime)
{
	m_spawnTimer -= deltaTime;
	if (m_spawnTimer <= 0.0f)
	{
		SpawnZombie();

		m_currentSpawnTimer -= 0.075f;
		m_spawnTimer = m_currentSpawnTimer;

		if (m_spawnTimer < m_minSpawnTimer)
		{
			m_spawnTimer = m_minSpawnTimer;
		}
	}
}

void ZombieSpawner::Reset()
{
	m_currentSpawnTimer = INITIAL_SPAWN_TIMER;
	m_spawnTimer = INITIAL_SPAWN_TIMER;
}

void ZombieSpawner::SpawnZombie()
{
	Zombie* zombie = m_zombiePool.SpawnObject();
	zombie->SetPosition(Utilities::GetRandomPosition(false));
	zombie->GetHealthComponent()->SetMaxHealth(LuaHelper::Get().CallRandomNumber(BASE_HEALTH * HEALTH_MIN_MULTIPLIER, BASE_HEALTH * HEALTH_MAX_MULTIPLIER), HealthUpdate::FULL);
}
