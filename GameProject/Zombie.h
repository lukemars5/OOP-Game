#pragma once

#include <d3d11.h>

#include "Unit.h"
#include "HealthComponent.h"
#include "Player.h"

class Zombie : public Unit
{
public:
	Zombie() = delete;
	Zombie(ID3D11ShaderResourceView* texture);
	~Zombie();

	void Reset() override;
	void Update(float deltaTime) override;
	void ResolveCollision(Unit* otherUnit) override;

	HealthComponent* GetHealthComponent() const;

private:
	void StartAttack();
	void FinishAttack(Player* player);

	const float MIN_DAMAGE{ 25.0f };
	const float MAX_DAMAGE{ 45.0f };
	const float ATTACK_DELAY{ 1.2f };
	const float ATTACK_DISTANCE{ 50.0f };

	float m_attackTimer{};
	bool m_canAttack{};
	bool m_isAttacking{};
	HealthComponent* m_healthComponent{ nullptr };
};
