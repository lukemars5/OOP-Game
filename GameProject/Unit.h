#pragma once
#include "D3D.h"
#include "SpriteBatch.h"
#include "Object.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit : public Object
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin) : Object(texture, centreOrigin) {}
	~Unit() = default;

	virtual void Update(float deltaTime) = 0;
	virtual void Render(SpriteBatch* spriteBatch);
	virtual void ResolveCollision();

protected:
	float m_speed{ 200.0f };
	Vector2 m_direction{};
};
