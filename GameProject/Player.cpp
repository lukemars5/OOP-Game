#include "Player.h"
#include "Input.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Player::Player(ID3D11ShaderResourceView* texture) : Unit(texture)
{
	m_speed = 100.0f;
	m_scale = Vector2(0.375f, 0.375f);
}

void Player::Update(const float& deltaTime, MyD3D& d3d)
{
	Input& input = Input::Get();

	Vector2 direction = GetMovementInput(input.GetKeyboardState());

	m_position += direction * m_speed * deltaTime;

	Vector2 playerToMouse = GetRotationInput(input.GetMouseState()) - m_position;
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();

	HandleInput(input);

	if (m_fireTimer > 0.0f)
	{
		m_fireTimer -= deltaTime;

		if (m_fireTimer <= 0.0f)
		{
			m_canFire = true;
			m_fireTimer = 0.0f;
		}
	}

	if (m_isReloading)
	{
		m_reloadTimer -= deltaTime;
		if (m_reloadTimer <= 0.0f)
		{
			FinishReload();
			m_reloadTimer = 0.0f;
		}
	}
}

Vector2 Player::GetMovementInput(const Keyboard::State& keyboard)
{
	Vector2 input{};

	if (keyboard.W)
	{
		input.y = -1;
	}
	if (keyboard.S)
	{
		input.y = 1;
	}
	if (keyboard.A)
	{
		input.x = -1;
	}
	if (keyboard.D)
	{
		input.x = 1;
	}

	input.Normalize();
	return input;
}

Vector2 Player::GetRotationInput(const Mouse::State& mouse)
{
	return Vector2(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
}

void Player::HandleInput(const Input& input)
{
	if (input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::PRESSED && m_canFire)
	{
		Fire();
	}

	if (input.GetKeyboardTracker().pressed.R && !m_isReloading)
	{
		Reload();
	}
}
void Player::Fire()
{
	if (m_currentAmmo > 0 && m_fireTimer <= 0.0f)
	{
		m_currentAmmo--;
		m_fireTimer = ACTUAL_FIRE_RATE;
		m_canFire = false;
		WDBOUT("Ammo: " << m_currentAmmo << "/" << MAGAZINE_SIZE);
	}
}

void Player::Reload()
{
	if (m_currentAmmo < MAGAZINE_SIZE)
	{
		WDBOUT("Reloading...");
		m_reloadTimer = m_reloadTime;
		m_isReloading = true;
		m_canFire = false;
	}
}

void Player::FinishReload()
{
	if (m_currentAmmo > 0)
	{
		m_currentAmmo = MAGAZINE_SIZE + 1;	// Bullet in chamber for realism
		WDBOUT("Ammo: " << m_currentAmmo - 1 << "+1/" << MAGAZINE_SIZE);
	}
	else
	{
		m_currentAmmo = MAGAZINE_SIZE;
		WDBOUT("Ammo: " << m_currentAmmo << "/" << MAGAZINE_SIZE);
	}

	m_isReloading = false;
	m_canFire = true;
}

Vector2 Player::CalculateMuzzlePosition() const
{
	float cosRotation = cos(m_rotation);
	float sinRotation = sin(m_rotation);

	Vector2 rotatedMuzzleOffset(
		MUZZLE_OFFSET.x * cosRotation - MUZZLE_OFFSET.y * sinRotation,
		MUZZLE_OFFSET.x * sinRotation + MUZZLE_OFFSET.y * cosRotation
	);

	return rotatedMuzzleOffset;
}
