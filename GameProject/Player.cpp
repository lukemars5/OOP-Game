#include "Player.h"
#include "Input.h"
#include "WindowUtils.h"
#include "Game.h"
#include "Zombie.h"
#include "Upgrade.h"
#include "Constants.h"
#include "Collision.h"
#include "D3DUtil.h"
#include "LuaHelper.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Player::~Player()
{
	delete m_healthComponent;
}

void Player::Initialise(Gun& gun)
{
	m_gun = &gun;

	m_speed = LuaHelper::Get().GetFloat("PlayerSpeed");
	m_baseSpeed = m_speed;
	m_position = WinUtil::Get().GetWindowSize() / 2.0f;
	m_scale = Vector2(0.375f, 0.375f);

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2(-10, 0), 25.0f);

	m_healthComponent = new HealthComponent(*this, LuaHelper::Get().GetFloat("PlayerMaxHealth"));

	ScaleBounds();
	SetActive(true);
}

void Player::Reset()
{
	m_speed = m_baseSpeed;
	m_position = WinUtil::Get().GetWindowSize() / 2.0f;
	m_healthComponent->SetCurrentHealth(LuaHelper::Get().GetFloat("PlayerMaxHealth"));
	m_isActive = true;
	ResetUpgrade();

	m_gun->Reset();
	Unit::Reset();
}

void Player::Update(float deltaTime)
{
	m_lastPosition = m_position;
	m_lastRotation = m_rotation;

	Input& input = Input::Get();

	m_direction = GetMovementInput(input);

	m_position += m_direction * m_speed * deltaTime;

	Vector2 playerToMouse = GetRotationInput(input);
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();

	if (m_gamepadLook)
	{
		Game::Get().SetCrosshairOffset(Vector2::One * 1000.0f);
	}
	else
	{
		Game::Get().SetCrosshairOffset(m_muzzlePosition * m_scale);
	}

	HandleInput(input);

	m_gun->Update(deltaTime, m_position + m_muzzlePosition * m_scale, m_rotation);

	if (m_upgradeTimer > 0.0f)
	{
		m_upgradeTimer -= deltaTime;

		if (m_upgradeTimer <= 0.0f)
		{
			m_hasActiveUpgrade = false;
			ResetUpgrade();
		}
	}

	Unit::Update(deltaTime);
}

void Player::ApplyUpgrade(EUpgradeType upgrade)
{
	switch (upgrade)
	{
	case EUpgradeType::MINIGUN:
		if (m_hasActiveUpgrade) return;
		m_currentUpgradeText = "Minigun";
		StartUpgrade(upgrade);
		m_gun->ActivateMinigun();
		break;
	case EUpgradeType::QUICK_RELOAD:
		m_gun->FinishReload();
		break;
	case EUpgradeType::FULL_HEALTH:
		m_healthComponent->Heal(LuaHelper::Get().GetFloat("PlayerMaxHealth"));
		break;
	case EUpgradeType::SPEED_BOOST:
		if (m_hasActiveUpgrade) return;
		m_currentUpgradeText = "Speed Boost";
		StartUpgrade(upgrade);
		m_speed *= SPEED_BOOST_MULT;
		break;
	case EUpgradeType::INSTA_KILL:
		if (m_hasActiveUpgrade) return;
		m_currentUpgradeText = "Insta-Kill";
		StartUpgrade(upgrade);
		m_gun->SetDamageMultiplier(1000.0f);
		break;
	default:
		break;
	}
}

HealthComponent* Player::GetHealthComponent() const
{
	return m_healthComponent;
}

Vector2 Player::GetMovementInput(const Input& input)
{
	Vector2 inputDirection{};
	const auto& keyboard{ input.GetKeyboardState() };
	const auto& gamepad{ input.GetGamepad() };

	if (keyboard.W)
	{
		inputDirection.y = -1;
	}
	else if (gamepad->GetLeftStick().y > 0.0f)
	{
		inputDirection.y = -gamepad->GetLeftStick().y;
	}
	if (keyboard.S)
	{
		inputDirection.y = 1;
	}
	else if (gamepad->GetLeftStick().y < 0.0f)
	{
		inputDirection.y = -gamepad->GetLeftStick().y;
	}
	if (keyboard.A)
	{
		inputDirection.x = -1;
	}
	else if (gamepad->GetLeftStick().x > 0.0f)
	{
		inputDirection.x = gamepad->GetLeftStick().x;
	}
	if (keyboard.D)
	{
		inputDirection.x = 1;
	}
	else if (gamepad->GetLeftStick().x < 0.0f)
	{
		inputDirection.x = gamepad->GetLeftStick().x;
	}

	if (inputDirection.Length() > 1.0f)
	{
		inputDirection.Normalize();
	}

	return inputDirection;
}

Vector2 Player::GetRotationInput(const Input& input)
{
	m_gamepadLook = false;
	if (const auto& gamepad{ input.GetGamepad() }; gamepad->GetRightStick().Length())
	{
		Vector2 direction{};
		if (gamepad->GetRightStick().y > 0.0f)
		{
			direction.y = -gamepad->GetRightStick().y;
		}
		else if (gamepad->GetRightStick().y < 0.0f)
		{
			direction.y = -gamepad->GetRightStick().y;
		}
		if (gamepad->GetRightStick().x > 0.0f)
		{
			direction.x = gamepad->GetRightStick().x;
		}
		else if (gamepad->GetRightStick().x < 0.0f)
		{
			direction.x = gamepad->GetRightStick().x;
		}

		m_gamepadLook = true;
		return direction;
	}
	else
	{
		const auto& mouse{ input.GetMouseState() };
		return Vector2(static_cast<float>(mouse.x), static_cast<float>(mouse.y)) - m_position;
	}
}

void Player::HandleInput(const Input& input)
{
	switch (m_gun->GetFireMode())
	{
	case EFireMode::SemiAuto:
		if ((input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::PRESSED || input.GetGamepad()->RightTriggerPressed()) && m_gun->CanFire())
		{
			m_gun->Fire();
		}
		break;
	case EFireMode::FullAuto:
		if ((input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::HELD || input.GetGamepad()->RightTriggerHeld()) && m_gun->CanFire())
		{
			m_gun->Fire();
		}
		break;
	default:
		assert(false);
	}

	if ((input.GetKeyboardTracker().pressed.R || input.GetGamepad()->IsPressed(XINPUT_GAMEPAD_X)) && !m_gun->IsReloading())
	{
		m_gun->Reload();
	}
}

void Player::StartUpgrade(EUpgradeType upgrade)
{
	m_upgradeTimer = UPGRADE_TIME;
	m_currentUpgrade = upgrade;
	m_hasActiveUpgrade = true;

	const auto hud{ Game::Get().GetHUD() };
	const auto upgradeLabel{ hud->GetUpgradeLabel() };
	upgradeLabel->SetContent("Upgrade: " + m_currentUpgradeText);
	upgradeLabel->SetActive(true);
	hud->CentreLabelOrigin(upgradeLabel);
}

void Player::ResetUpgrade()
{
	switch (m_currentUpgrade)
	{
	case EUpgradeType::MINIGUN:
		m_gun->DeactivateMinigun();
		break;
	case EUpgradeType::SPEED_BOOST:
		m_speed = m_baseSpeed;
		break;
	case EUpgradeType::INSTA_KILL:
		m_gun->SetDamageMultiplier(1.0f);
		break;
	default:
		break;
	}

	m_currentUpgrade = static_cast<EUpgradeType>(-1);
	m_hasActiveUpgrade = false;
	Game::Get().GetHUD()->GetUpgradeLabel()->SetActive(false);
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
