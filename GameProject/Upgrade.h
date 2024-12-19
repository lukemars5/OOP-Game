#pragma once

#include <d3d11.h>

#include "Unit.h"

enum class EUpgradeType
{
	MINIGUN,		// Gives the player a minigun. Improved fire-rate and effectively unlimited ammo
	QUICK_RELOAD,	// Instantly reloads the player's weapon
	FULL_HEALTH,	// Instantly restores the player's health to full
	SPEED_BOOST,	// Doubles the player's movement speed
	INSTA_KILL,		// Makes the player's weapon able to kill enemies in one hit
	COUNT,			// Number of upgrade types (for loops)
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
