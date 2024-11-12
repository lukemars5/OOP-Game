#pragma once

class HealthComponent
{
public:
	void Initialise(float maxHealth);
	void Damage(float damage);
	void Heal(float heal);

private:
	float m_maxHealth{};
	float m_currentHealth{};
};