#pragma once
#include "Unit.h"
#include "D3D.h"
#include "Input.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Player : public Unit
{
public:
	Player() = delete;
	Player(ID3D11ShaderResourceView* texture);

	virtual void Update(const float& deltaTime, MyD3D& d3d) override;

private:
	const Vector2 MUZZLE_OFFSET{ 119, 56 };		// From origin

	Vector2 m_muzzlePosition{};

	// Weapon Data
	const int MAGAZINE_SIZE{ 17 };
	const int FIRE_RATE{ 1100 };										// Rounds per minute
	const float ACTUAL_FIRE_RATE{ 1.0f / (FIRE_RATE  / 60.0f) };		// Rounds per second
	int m_currentAmmo{ MAGAZINE_SIZE };
	float m_damage{ 35.0f };
	float m_reloadTime{ 2.5f };
	float m_reloadTimer{ 0.0f };
	float m_fireTimer{ 0.0f };
	bool m_canFire{ true };
	bool m_isReloading{ false };

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput(const Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput(const Mouse::State& mouse);
	void HandleInput(const Input& input);
	void Fire();
	void Reload();
	void FinishReload();
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};
