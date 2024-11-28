#include "Player.h"
#include "Input.h"
#include "TextureManager.h"
#include "WindowUtils.h"
#include "Game.h"
#include "Zombie.h"
#include "Upgrade.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

void Player::Initialise(Gun& gun)
{
	m_gun = &gun;

	m_speed = 100.0f;
	m_position = Vector2(WinUtil::Get().GetData().clientWidth / 2.0f, (WinUtil::Get().GetData().clientHeight / 2.0f));
	m_scale = Vector2(0.375f, 0.375f);

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2(-10, 0), 25.0f);

	m_healthComponent = new HealthComponent(*this, 100.0f);

	ScaleBounds();
	SetActive(true);
}

void Player::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;

	Input& input = Input::Get();

	m_direction = GetMovementInput(input.GetKeyboardState());

	m_position += m_direction * m_speed * deltaTime;

	Vector2 playerToMouse = GetRotationInput(input.GetMouseState()) - m_position;
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();
	Game::Get().SetCrosshairOffset(m_muzzlePosition * m_scale);

	HandleInput(input);

	m_gun->Update(deltaTime, m_position + m_muzzlePosition * m_scale, m_rotation);

	Unit::Update(deltaTime);
}

void Player::ResolveCollision(Unit* otherUnit)
{
	if (dynamic_cast<Zombie*>(otherUnit))	// Replace with an actual attack system in the Zombie class
	{
		m_healthComponent->Damage(40.0f);
	}
}

void Player::ApplyUpgrade(EUpgradeType upgrade)
{
	switch (upgrade)
	{
	case EUpgradeType::MINIGUN:
		break;
	case EUpgradeType::QUICK_RELOAD:
		break;
	case EUpgradeType::FULL_HEALTH:
		break;
	case EUpgradeType::SPEED_BOOST:
		break;
	default:
		break;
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
	if (input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::PRESSED && m_gun->CanFire())
	{
		m_gun->Fire();
	}

	if (input.GetKeyboardTracker().pressed.R && !m_gun->IsReloading())
	{
		m_gun->Reload();
	}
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
