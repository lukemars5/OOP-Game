#pragma once
#include "Zombie.h"
#include "Pool.h"

class ZombieSpawner
{
public:
	ZombieSpawner(Pool<Zombie>& zombiePool) : m_zombiePool(zombiePool) {}
	~ZombieSpawner() = default;

	void Update(float deltaTime);
	void SpawnZombie();

private:
	const float INITIAL_SPAWN_TIMER{ 2.0f };
	float m_currentSpawnTimer{ INITIAL_SPAWN_TIMER };
	float m_spawnTimer{ INITIAL_SPAWN_TIMER };
	float m_minSpawnTimer{ 1.0f };

	Pool<Zombie>& m_zombiePool;
};