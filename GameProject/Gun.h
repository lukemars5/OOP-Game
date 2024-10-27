#pragma once

class Gun
{
public:
	void Update(const float& deltaTime);
	void Fire();
	void Reload();
	void FinishReload();

	bool CanFire() const { return m_canFire; }
	bool IsReloading() const { return m_isReloading; }
	
private:
	const int MAGAZINE_SIZE{ 17 };
	const int FIRE_RATE{ 1100 };									// Rounds per minute
	const float ACTUAL_FIRE_RATE{ 1.0f / (FIRE_RATE / 60.0f) };		// Rounds per second
	int m_currentAmmo{ MAGAZINE_SIZE };
	float m_damage{ 35.0f };
	float m_reloadTime{ 2.5f };
	float m_reloadTimer{ 0.0f };
	float m_fireTimer{ 0.0f };
	bool m_canFire{ true };
	bool m_isReloading{ false };
};