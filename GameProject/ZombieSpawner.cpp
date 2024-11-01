#include "ZombieSpawner.h"
#include "Utilities.h"
#include "Pool.h"
#include "Zombie.h"
#include "D3DUtil.h"

void ZombieSpawner::SpawnZombie()
{
	Zombie* zombie = m_zombiePool.SpawnObject();
	zombie->SetPosition(Utilities::GetRandomPosition(false));
	WDBOUT("Zombie Position: " << zombie->GetPosition().x << ", " << zombie->GetPosition().y);
}
