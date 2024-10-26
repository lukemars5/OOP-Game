#pragma once
#include "Unit.h"
#include "D3D.h"
#include "Keyboard.h"
#include "Mouse.h"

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

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput(const Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput(const Mouse::State& mouse);
	void HandleInput(const Keyboard::State& keyboard, const Mouse::State& mouse);
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};
