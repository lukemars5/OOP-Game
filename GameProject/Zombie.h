#pragma once

#include <d3d11.h>

#include "Unit.h"
#include "HealthComponent.h"
#include "Player.h"
#include "LuaHelper.h"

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

	const float MIN_DAMAGE{ LuaHelper::Get().GetFloat("MinDamage") };
	const float MAX_DAMAGE{ LuaHelper::Get().GetFloat("MaxDamage") };
	const float ATTACK_DELAY{ LuaHelper::Get().GetFloat("AttackDelay") };
	const float ATTACK_DISTANCE{ LuaHelper::Get().GetFloat("AttackDistance") };

	float m_attackTimer{};
	bool m_canAttack{};
	bool m_isAttacking{};
	HealthComponent* m_healthComponent{ nullptr };
};
