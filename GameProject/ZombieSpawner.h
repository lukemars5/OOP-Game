#pragma once
#include "Zombie.h"
#include "Pool.h"

class ZombieSpawner
{
public:
	ZombieSpawner::ZombieSpawner(Pool<Zombie>& zombiePool) : m_zombiePool(zombiePool) {}
	~ZombieSpawner() = default;

	void Update(float deltaTime);
	void SpawnZombie();

private:
	const float m_intialSpawnTimer{ 2.0f };
	float m_currentSpawnTimer{ m_intialSpawnTimer };
	float m_spawnTimer{ m_intialSpawnTimer };
	float m_minSpawnTimer{ 1.0f };

	Pool<Zombie>& m_zombiePool;
};