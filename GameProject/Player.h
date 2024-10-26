#pragma once
#include "Unit.h"
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Player : public Unit
{
public:
	Player() = delete;
	Player(ID3D11ShaderResourceView* texture) : Unit(texture) {}

	virtual void Update(const float& deltaTime, MyD3D& d3d) override;

private:
	const Vector2 MUZZLE_OFFSET{ 119, 56 };		// From origin
	Vector2 m_muzzlePosition{};

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput();
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput();
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};
