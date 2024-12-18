#pragma once

#include "Zombie.h"
#include "Pool.h"

class ZombieSpawner
{
public:
	ZombieSpawner(Pool<Zombie>& zombiePool) : m_zombiePool(zombiePool) {}
	~ZombieSpawner() = default;

	void Reset();
	void Update(float deltaTime);
	void SpawnZombie();

private:
	const float BASE_HEALTH{ 100.0f };
	const float HEALTH_MIN_MULTIPLIER{ 0.75f };
	const float HEALTH_MAX_MULTIPLIER{ 1.5f };
	const float INITIAL_SPAWN_TIMER{ 2.0f };

	float m_currentSpawnTimer{ INITIAL_SPAWN_TIMER };
	float m_spawnTimer{ INITIAL_SPAWN_TIMER };
	float m_minSpawnTimer{ 1.0f };
	Pool<Zombie>& m_zombiePool;
};
