#pragma once
#include "SpriteBatch.h"
#include "Object.h"
#include <array>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit : public Object
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Unit() = default;

	virtual void Update(float deltaTime) = 0;
	virtual void Render(SpriteBatch* spriteBatch);
	virtual void ResolveCollision(Unit* otherUnit);

	Vector2 GetDirection() const { return m_direction; }

protected:
	float m_speed{ 200.0f };
	Vector2 m_direction{};

	std::array<Vector2, 4> m_debugPoints{};
};
