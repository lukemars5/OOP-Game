#pragma once
#include "SpriteBatch.h"
#include "SimpleMath.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class GameObject
{
public:
	GameObject() = delete;
	GameObject(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~GameObject() = default;

	virtual void Update(float deltaTime) = 0;
	virtual void Render(SpriteBatch* spriteBatch);
	virtual void SetActive(bool isActive) { m_isActive = isActive; }

	bool IsActive() const { return m_isActive; }
	void SetPosition(const Vector2& position) { m_position = position; }
	float GetRotation() const { return m_rotation; }
	Vector2 GetPosition() const { return m_position; }
	Vector2 GetScale() const { return m_scale; }
	Vector2 GetBounds() const { return m_bounds; }

protected:
	bool m_isActive{};
	bool m_isOriginCentred{};
	float m_rotation{ 0.0f };	// In radians
	Vector2 m_position{};
	Vector2 m_scale{ 1.0f, 1.0f };
	Vector2 m_origin{};
	Vector2 m_bounds{};
	ID3D11ShaderResourceView* m_texture{ nullptr };
};