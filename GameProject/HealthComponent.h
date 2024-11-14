#pragma once
#include "Unit.h"

class HealthComponent
{
public:
	HealthComponent(Unit& owner, float maxHealth);

	void Damage(float damage);
	void Heal(float heal);

private:
	float m_maxHealth{};
	float m_currentHealth{};

	Unit& m_owner;
};