#pragma once
#include "Unit.h"
#include "D3D.h"
#include "Input.h"
#include "Gun.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Player : public Unit
{
public:
	Player() = delete;
	Player(ID3D11ShaderResourceView* texture, bool centreOrigin);
	
	void Initialise(Gun& gun);
	virtual void Update(float deltaTime) override;
	void Render(SpriteBatch* spriteBatch);
	virtual void ResolveCollision(Unit* otherUnit) { Unit::ResolveCollision(otherUnit); }

private:
	const Vector2 MUZZLE_OFFSET{ 100, 55 };		// From origin

	Vector2 m_muzzlePosition{};
	Gun* m_gun{ nullptr };

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput(const Keyboard::State& keyboard);
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput(const Mouse::State& mouse);
	void HandleInput(const Input& input);
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};
