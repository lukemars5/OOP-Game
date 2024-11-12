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

	virtual void Update(float deltaTime) override;
	virtual void Render(SpriteBatch* spriteBatch) override;
	virtual void ResolveCollision(Unit* otherUnit);
	void SetActive(bool isActive) override;
	virtual void OnEnable();

	Vector2 GetDirection() const { return m_direction; }
	std::array<Vector2, 4> GetRect() const { return m_rect; }
	ColliderData* GetColliderData() const { return m_colliderData; }

protected:
	float m_speed{ 200.0f };
	float m_lastRotation{};
	Vector2 m_direction{};
	Vector2 m_lastPosition{};

	//Each point goes clockwise from the top-left, so index 0 is top-left, 1 is top-right, etc...
	std::array<Vector2, 4> m_rect{};

	ColliderData* m_colliderData{};

	void ScaleBounds();
	void InitialiseRect();

private:
	void UpdateRect();
};
