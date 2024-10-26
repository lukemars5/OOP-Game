#pragma once
#include "D3D.h"
#include "SpriteBatch.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Player
{
public:
	Player() = delete;
	Player(ID3D11ShaderResourceView* texture);

	void Update(const float& deltaTime, MyD3D& d3d);
	void Render(MyD3D& d3d, SpriteBatch* spriteBatch);

private:
	const Vector2 MUZZLE_OFFSET{ 119, 56 };		// From origin

	float m_speed{ 200.0f };
	float m_rotation{ 0.0f };	// In radians
	Vector2 m_position{};
	Vector2 m_origin{};
	Vector2 m_bounds{};
	Vector2 m_muzzlePosition{};
	ID3D11ShaderResourceView* m_texture{ nullptr };

	/// <returns>WASD vector</returns>
	Vector2 GetMovementInput();
	/// <returns>Absolute mouse coordinates</returns>
	Vector2 GetRotationInput();
	/// <returns>New muzzle position after rotation</returns>
	Vector2 CalculateMuzzlePosition() const;
};