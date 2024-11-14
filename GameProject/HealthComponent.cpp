#include "HealthComponent.h"

HealthComponent::HealthComponent(Unit& owner, float maxHealth)
	: m_owner(owner), m_maxHealth(maxHealth)
{
	m_currentHealth = m_maxHealth;
}

void HealthComponent::Damage(float amount)
{
	m_currentHealth -= amount;

	if (m_currentHealth <= 0.0f)
	{
		m_owner.SetActive(false);
		m_currentHealth = m_maxHealth;
	}
}

void HealthComponent::Heal(float amount)
{
	m_currentHealth += amount;

	if (m_currentHealth > m_maxHealth)
	{
		m_currentHealth = m_maxHealth;
	}
}
