#pragma once

#include <d3d11.h>

#include "Unit.h"

enum class EUpgradeType
{
	MINIGUN,
	QUICK_RELOAD,
	FULL_HEALTH,
	SPEED_BOOST,
	INSTA_KILL,
	COUNT,
};

// Should really derive from GameObject, but some functionality like collisions relies on Units and not GameObjects
class Upgrade : public Unit
{
public:
	Upgrade() = delete;
	Upgrade(ID3D11ShaderResourceView* texture);

	void Reset() override;
	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;

	void SetRandomUpgrade();

private:
	const float TOTAL_LIFE_TIME{ 15.0f };
	EUpgradeType m_upgrade{};
};
