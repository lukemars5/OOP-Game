#pragma once

#include <d3d11.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "GameObject.h"

struct ColliderData;

class Unit : public GameObject
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture, bool centreOrigin) : GameObject(texture, centreOrigin) {}
	~Unit();

	virtual void Update(float deltaTime) { GameObject::Update(deltaTime); }
	void Render(DirectX::DX11::SpriteBatch* spriteBatch) override;
	virtual void ResolveCollision(Unit* otherUnit);
	virtual void Reset();

	DirectX::SimpleMath::Vector2 GetDirection() const;
	ColliderData* GetColliderData() const;

protected:
	// Scales the bounds of the unit to match the scale and texture
	void ScaleBounds();

	float m_speed{};
	float m_lastRotation{};
	DirectX::SimpleMath::Vector2 m_direction{};
	DirectX::SimpleMath::Vector2 m_lastPosition{};
	ColliderData* m_colliderData{};
};
