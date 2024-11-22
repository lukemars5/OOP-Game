#pragma once
#include "SpriteBatch.h"
#include "GameObject.h"
#include <array>
#include "Collision.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

struct ColliderData;

class Unit : public GameObject
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin) : GameObject(texture, centreOrigin) {}
	~Unit() = default;

	virtual void Update(float deltaTime) { GameObject::Update(deltaTime); }
	void Render(SpriteBatch* spriteBatch) override;
	virtual void ResolveCollision(Unit* otherUnit);

	Vector2 GetDirection() const { return m_direction; }
	ColliderData* GetColliderData() const { return m_colliderData; }

protected:
	void ScaleBounds();

	float m_speed{ 200.0f };
	float m_lastRotation{};
	Vector2 m_direction{};
	Vector2 m_lastPosition{};
	ColliderData* m_colliderData{};
};
