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

	void Update(float deltaTime, MyD3D& d3d);
	void Render(MyD3D& d3d, SpriteBatch* spriteBatch);

private:
	float m_speed{ 200.0f };
	float m_rotation{ 0.0f };	// In radians
	Vector2 m_position{};
	Vector2 m_origin{};
	Vector2 m_bounds{};
	ID3D11ShaderResourceView* m_texture{ nullptr };

	Vector2 GetMovementInput();
	Vector2 GetRotationInput();
};