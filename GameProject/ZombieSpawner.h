#pragma once
#include "Zombie.h"
#include "Pool.h"

class ZombieSpawner
{
public:
	ZombieSpawner::ZombieSpawner(Pool<Zombie>& zombiePool) : m_zombiePool(zombiePool) {}
	~ZombieSpawner() = default;

	//void Update(float deltaTime);
	void SpawnZombie();

private:
	Pool<Zombie>& m_zombiePool;
};