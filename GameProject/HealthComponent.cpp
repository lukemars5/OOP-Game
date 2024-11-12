#include "HealthComponent.h"

void HealthComponent::Initialise(float maxHealth)
{
	m_maxHealth = maxHealth;
	m_currentHealth = maxHealth;
}

void HealthComponent::Damage(float damage)
{
	m_currentHealth -= damage;

	if (m_currentHealth < 0.0f)
	{
		m_currentHealth = 0.0f;
	}
}

void HealthComponent::Heal(float heal)
{
	m_currentHealth += heal;

	if (m_currentHealth > m_maxHealth)
	{
		m_currentHealth = m_maxHealth;
	}
}
