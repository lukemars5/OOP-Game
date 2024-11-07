#pragma once
#include "SpriteBatch.h"
#include "GameObject.h"
#include <array>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit : public GameObject
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Unit() = default;

	virtual void Update(float deltaTime) override;
	virtual void Render(SpriteBatch* spriteBatch) override;
	virtual void ResolveCollision(Unit* otherUnit);

	Vector2 GetDirection() const { return m_direction; }

protected:
	float m_speed{ 200.0f };
	Vector2 m_direction{};
	float m_lastRotation{};

	std::array<Vector2, 4> m_debugPoints{};
};
