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

		WDBOUT("Spawn Timer: " << m_spawnTimer);
	}
}

void ZombieSpawner::SpawnZombie()
{
	Zombie* zombie = m_zombiePool.SpawnObject();
	zombie->SetPosition(Utilities::GetRandomPosition(false));
	WDBOUT("Zombie Position: " << zombie->GetPosition().x << ", " << zombie->GetPosition().y);
}
