#include "ZombieSpawner.h"
#include "Utilities.h"
#include "Pool.h"
#include "Zombie.h"
#include "D3DUtil.h"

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

void ZombieSpawner::SpawnZombie()
{
	Zombie* zombie = m_zombiePool.SpawnObject();
	zombie->SetPosition(Utilities::GetRandomPosition(false));
	zombie->OnEnable();
}
