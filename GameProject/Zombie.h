#pragma once
#include "Unit.h"
#include "D3D.h"
#include "SpriteBatch.h"
#include <array>
#include "HealthComponent.h"

class Zombie : public Unit
{
public:
	Zombie() = delete;
	Zombie(ID3D11ShaderResourceView* texture);

	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;

	HealthComponent* GetHealthComponent() const { return m_healthComponent; }

private:
	HealthComponent* m_healthComponent{ nullptr };
};