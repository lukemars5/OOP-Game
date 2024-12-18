#pragma once

#include "Unit.h"

enum class HealthUpdate
{
	NO_UPDATE,
	PROPORTIONAL,
	FULL,
};

class HealthComponent
{
public:
	HealthComponent(Unit& owner, float maxHealth);

	void Damage(float damage, float multiplier = 1.0f);
	void Heal(float heal);

	void SetMaxHealth(float health, HealthUpdate healthUpdateMode);
	void SetCurrentHealth(float health);

private:
	void UpdateHUD();

	float m_maxHealth{};
	float m_currentHealth{};

	Unit& m_owner;
};
