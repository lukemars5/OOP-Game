#include "Upgrade.h"
#include "Player.h"
#include "Collision.h"

using namespace DirectX::SimpleMath;

Upgrade::Upgrade(ID3D11ShaderResourceView* texture) : Unit(texture, true)
{
	m_scale = Vector2(0.05f, 0.05f);

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2::Zero, 12.5f);

	ScaleBounds();
	m_isActive = false;
}

void Upgrade::Reset()
{
	m_isActive = false;
	Unit::Reset();
}

void Upgrade::Update(float deltaTime)
{
	if (m_isActive)
	{
		if (m_lifeTime >= TOTAL_LIFE_TIME)
		{
			m_isActive = false;
		}
	}

	Unit::Update(deltaTime);
}

void Upgrade::ResolveCollision(Unit* otherUnit)
{
	if (Player* player = dynamic_cast<Player*>(otherUnit))
	{
		player->ApplyUpgrade(m_upgrade);
		m_isActive = false;
	}
}

void Upgrade::SetRandomUpgrade()
{
	m_upgrade = static_cast<EUpgradeType>(rand() % static_cast<int>(EUpgradeType::COUNT));
}
