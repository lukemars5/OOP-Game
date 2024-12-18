#pragma once

#include <string>
#include <d3d11.h>
#include <SimpleMath.h>
#include <Keyboard.h>
#include <Mouse.h>

#include "Unit.h"
#include "Input.h"
#include "Gun.h"
#include "HealthComponent.h"
#include "Upgrade.h"

class Player : public Unit
{
public:
	Player() = delete;
	Player(ID3D11ShaderResourceView* texture, bool centreOrigin) : Unit(texture, centreOrigin) {}
	~Player();
	
	void Initialise(Gun& gun);
	void Reset() override;
	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;

	void ApplyUpgrade(EUpgradeType upgrade);

	HealthComponent* GetHealthComponent() const { return m_healthComponent; }

private:

	void HandleInput(const Input& input);
	void StartUpgrade(EUpgradeType upgrade);
	void ResetUpgrade();

	/// <returns>WASD vector</returns>
	DirectX::SimpleMath::Vector2 GetMovementInput(const DirectX::Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	DirectX::SimpleMath::Vector2 GetRotationInput(const DirectX::Mouse::State& mouse);
	/// <returns>New muzzle position after rotation</returns>
	DirectX::SimpleMath::Vector2 CalculateMuzzlePosition() const;

	const DirectX::SimpleMath::Vector2 MUZZLE_OFFSET{ 95, 46 };		// From origin
	const float UPGRADE_TIME{ 7.5f };

	float m_baseSpeed{};
	float m_upgradeTimer{};
	bool m_hasActiveUpgrade{};
	EUpgradeType m_currentUpgrade{};
	std::string m_currentUpgradeText{};

	DirectX::SimpleMath::Vector2 m_muzzlePosition{};
	Gun* m_gun{ nullptr };
	HealthComponent* m_healthComponent{ nullptr };
};
