#include "HealthComponent.h"
#include "Game.h"
#include "Zombie.h"
#include "Player.h"
#include "D3DUtil.h"

HealthComponent::HealthComponent(Unit& owner, float maxHealth)
	: m_owner(owner), m_maxHealth(maxHealth)
{
	m_currentHealth = m_maxHealth;
	UpdateHUD();
}

void HealthComponent::Damage(float amount, float multiplier)
{
	m_currentHealth -= amount * multiplier;

	if (dynamic_cast<Zombie*>(&m_owner))
	{
		Game::Get().IncreaseScore(amount);
		WDBOUT("Score: " << Game::Get().GetScore());
	}
	else if (dynamic_cast<Player*>(&m_owner))
	{
		Game::Get().DecreaseScore(amount);
	}

	if (m_currentHealth <= 0.0f)
	{
		if (dynamic_cast<Zombie*>(&m_owner))
		{
			Game::Get().HandleZombieDeath(m_owner.GetPosition());
		}
		else if (dynamic_cast<Player*>(&m_owner))
		{
			Game::Get().GameOver();	// Replace with game-over
		}

		m_currentHealth = 0.0f;
		m_owner.SetActive(false);
	}

	UpdateHUD();
}

void HealthComponent::Heal(float amount)
{
	m_currentHealth += amount;

	if (m_currentHealth > m_maxHealth)
	{
		m_currentHealth = m_maxHealth;
	}

	UpdateHUD();
}

void HealthComponent::SetMaxHealth(float health, HealthUpdate healthUpdateMode)
{
	switch (healthUpdateMode)
	{
	case HealthUpdate::NO_UPDATE:
		break;
	case HealthUpdate::PROPORTIONAL:
		m_currentHealth *= health / m_maxHealth;
		break;
	case HealthUpdate::FULL:
		m_currentHealth = health;
		break;
	default:
		break;
	}

	m_maxHealth = health;
	UpdateHUD();
}

void HealthComponent::SetCurrentHealth(float health)
{
	m_currentHealth = health;
	UpdateHUD();
}

void HealthComponent::UpdateHUD()
{
	if (dynamic_cast<Player*>(&m_owner))
	{
		Game::Get().GetHUD()->GetHealthLabel()->SetContent("Health: " + std::to_string((int)m_currentHealth));
	}
}
