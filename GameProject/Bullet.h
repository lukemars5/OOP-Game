#pragma once

#include <SimpleMath.h>

#include "Unit.h"
#include "LuaHelper.h"

static const float LIFETIME{ LuaHelper::Get().GetFloat("BulletLifetime") };
static const float RANGE_MODIFIER{ LuaHelper::Get().GetFloat("BulletRangeModifier") };

class Bullet : public Unit
{
public:
	Bullet() = delete;
	Bullet(ID3D11ShaderResourceView* texture);
	~Bullet() = default;

	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;
	void Reset() override;

	// Set the bullet's attributes for when it is shot
	void SetAttributes(const DirectX::SimpleMath::Vector2& position, float rotation, float damage, float damageMultiplier);

private:
	// Calculates the final damage the bullet will deal due to distance
	float CalculateDamage() const;

	float m_baseDamage{};
	float m_damageMultiplier{};
	DirectX::SimpleMath::Vector2 m_initialPosition{};
};
