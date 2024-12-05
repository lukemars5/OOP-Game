#pragma once
#include "Unit.h"
#include "SpriteBatch.h"
#include "SimpleMath.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Bullet : public Unit
{
public:
	Bullet() = delete;
	Bullet(ID3D11ShaderResourceView* texture);
	~Bullet() = default;

	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;
	void Reset() override;

	void SetAttributes(const Vector2& position, float rotation, float damage, float multiplier);

private:
	float CalculateDamage() const;

	const float LIFETIME{ 1.5f };
	const float RANGE_MODIFIER{ 0.45f };

	float m_timer{ 0.0f };
	float m_baseDamage{};
	float m_multiplier{};
	Vector2 m_initialPosition{};
};