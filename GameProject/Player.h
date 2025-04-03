#pragma once

#include <string>
#include <d3d11.h>
#include <SimpleMath.h>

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

	void ApplyUpgrade(EUpgradeType upgrade);

	HealthComponent* GetHealthComponent() const;

private:
	void HandleInput(const Input& input);
	void StartUpgrade(EUpgradeType upgrade);
	void ResetUpgrade();

	/// <returns>Direction vector</returns>
	DirectX::SimpleMath::Vector2 GetMovementInput(const Input& input);
	/// <returns>Rotation vector</returns>
	DirectX::SimpleMath::Vector2 GetRotationInput(const Input& input);
	/// <returns>New muzzle position after rotation</returns>
	DirectX::SimpleMath::Vector2 CalculateMuzzlePosition() const;

	const DirectX::SimpleMath::Vector2 MUZZLE_OFFSET{ 95, 46 };		// From origin
	const float UPGRADE_TIME{ LuaHelper::Get().GetFloat("UpgradeDuration") };

	float m_baseSpeed{};
	float m_upgradeTimer{};
	bool m_hasActiveUpgrade{};
	bool m_gamepadLook{};
	EUpgradeType m_currentUpgrade{};
	std::string m_currentUpgradeText{};

	DirectX::SimpleMath::Vector2 m_muzzlePosition{};
	Gun* m_gun{ nullptr };
	HealthComponent* m_healthComponent{ nullptr };
};
