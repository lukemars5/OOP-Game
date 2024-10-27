#pragma once
#include "D3D.h"
#include "SpriteBatch.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture);
	~Unit() = default;

	virtual void Update(const float& deltaTime, MyD3D& d3d) = 0;
	virtual void Render(MyD3D& d3d, SpriteBatch* spriteBatch);

protected:
	float m_speed{ 200.0f };
	float m_rotation{ 0.0f };	// In radians
	Vector2 m_position{};
	Vector2 m_scale{ 1.0f, 1.0f };
	ID3D11ShaderResourceView* m_texture{ nullptr };

private:
	Vector2 m_origin{};
	Vector2 m_bounds{};
};
