#pragma once

#include <SpriteBatch.h>
#include <SimpleMath.h>

class GameObject
{
public:
	GameObject() = delete;
	GameObject(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~GameObject() = default;

	virtual void Update(float deltaTime);
	virtual void Render(DirectX::DX11::SpriteBatch* spriteBatch);
	virtual void Reset();

	void SetActive(bool isActive);
	void SetPosition(const DirectX::SimpleMath::Vector2& position);

	bool IsActive() const;
	float GetLifeTime() const;
	float GetRotation() const;
	DirectX::SimpleMath::Vector2 GetPosition() const;
	DirectX::SimpleMath::Vector2 GetScale() const;
	DirectX::SimpleMath::Vector2 GetBounds() const;

protected:
	bool m_isActive{};
	float m_lifeTime{};
	float m_rotation{ 0.0f };	// In radians
	DirectX::SimpleMath::Vector2 m_position{};
	DirectX::SimpleMath::Vector2 m_scale{ 1.0f, 1.0f };
	DirectX::SimpleMath::Vector2 m_origin{};
	DirectX::SimpleMath::Vector2 m_bounds{};
	ID3D11ShaderResourceView* m_texture{ nullptr };
};
