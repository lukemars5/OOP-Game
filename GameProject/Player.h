#pragma once
#include "Unit.h"
#include "D3D.h"
#include "Input.h"
#include "Gun.h"
#include "Utilities.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Player : public Unit
{
public:
	Player() = delete;
	Player(MyD3D& d3d, ID3D11ShaderResourceView* texture);

	virtual void Update(const float& deltaTime, MyD3D& d3d) override;
	void Render(MyD3D& d3d, SpriteBatch* spriteBatch) override;

private:
	const Vector2 MUZZLE_OFFSET{ 119, 56 };		// From origin

	Vector2 m_muzzlePosition{};
	Gun m_gun{};

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput(const Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput(const Mouse::State& mouse);
	void HandleInput(const Input& input);
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};
