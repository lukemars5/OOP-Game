#pragma once
#include "Unit.h"
#include "D3D.h"
#include "Input.h"
#include "Gun.h"
#include "HealthComponent.h"
#include "Upgrade.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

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
	Vector2 GetMovementInput(const Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput(const Mouse::State& mouse);
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;

	const Vector2 MUZZLE_OFFSET{ 95, 46 };		// From origin
	const float UPGRADE_TIME{ 7.5f };

	float m_baseSpeed{};
	float m_upgradeTimer{};
	bool m_hasActiveUpgrade{};
	EUpgradeType m_currentUpgrade{};
	std::string m_currentUpgradeText{};

	Vector2 m_muzzlePosition{};
	Gun* m_gun{ nullptr };
	HealthComponent* m_healthComponent{ nullptr };
};
