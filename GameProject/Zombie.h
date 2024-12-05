#pragma once
#include "Unit.h"
#include "D3D.h"
#include "SpriteBatch.h"
#include <array>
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

	HealthComponent* GetHealthComponent() const { return m_healthComponent; }

private:
	void StartAttack();
	void FinishAttack(Player* player);

	const float ATTACK_DELAY{ 1.2f };
	const float ATTACK_DISTANCE{ 50.0f };

	float m_attackTimer{};
	float m_damage{ 40.0f };
	bool m_canAttack{};
	bool m_isAttacking{};
	HealthComponent* m_healthComponent{ nullptr };
};