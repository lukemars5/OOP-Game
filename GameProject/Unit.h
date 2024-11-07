#pragma once
#include "SpriteBatch.h"
#include "GameObject.h"
#include <array>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit : public GameObject
{
private:
	struct Rect
	{
		Vector2 UpperLeft;
		Vector2 UpperRight;
		Vector2 LowerRight;
		Vector2 LowerLeft;
	};

public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Unit() = default;

	virtual void Update(float deltaTime) override;
	virtual void Render(SpriteBatch* spriteBatch) override;
	virtual void ResolveCollision(Unit* otherUnit);

	Vector2 GetDirection() const { return m_direction; }
	Rect GetRect() const { return m_rect; }

protected:
	float m_speed{ 200.0f };
	float m_lastRotation{};
	Vector2 m_direction{};

	Rect m_rect{};

	std::array<Vector2, 4> m_debugPoints{};
};
