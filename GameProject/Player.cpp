#include "Player.h"
#include "Input.h"
#include "TextureManager.h"
#include "WindowUtils.h"
#include "Game.h"
#include "Zombie.h"
#include "Upgrade.h"
#include "Constants.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Player::~Player()
{
	delete m_healthComponent;
}

void Player::Initialise(Gun& gun)
{
	m_gun = &gun;

	m_speed = 100.0f;
	m_baseSpeed = m_speed;
	m_position = Vector2(WinUtil::Get().GetData().clientWidth / 2.0f, (WinUtil::Get().GetData().clientHeight / 2.0f));
	m_scale = Vector2(0.375f, 0.375f);

	m_colliderData = new ColliderData();
	m_colliderData->Initialise(Vector2(-10, 0), 25.0f);

	m_healthComponent = new HealthComponent(*this, 100.0f);

	ScaleBounds();
	SetActive(true);
}

void Player::Reset()
{
	m_speed = m_baseSpeed;
	m_position = Vector2(WinUtil::Get().GetData().clientWidth / 2.0f, (WinUtil::Get().GetData().clientHeight / 2.0f));
	m_healthComponent->SetCurrentHealth(100.0f);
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

	m_direction = GetMovementInput(input.GetKeyboardState());

	m_position += m_direction * m_speed * deltaTime;

	Vector2 playerToMouse = GetRotationInput(input.GetMouseState()) - m_position;
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();
	Game::Get().SetCrosshairOffset(m_muzzlePosition * m_scale);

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
		if (m_hasActiveUpgrade) return;
		m_currentUpgradeText = "Minigun";
		StartUpgrade(upgrade);
		m_gun->ActivateMinigun();
		break;
	case EUpgradeType::QUICK_RELOAD:
		m_gun->FinishReload();
		break;
	case EUpgradeType::FULL_HEALTH:
		m_healthComponent->Heal(500.0f);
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
	switch (m_gun->GetFireMode())
	{
	case EFireMode::SemiAuto:
		if (input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::PRESSED && m_gun->CanFire())
		{
			m_gun->Fire();
		}
		break;
	case EFireMode::FullAuto:
		if (input.GetMouseTracker().leftButton == Mouse::ButtonStateTracker::HELD && m_gun->CanFire())
		{
			m_gun->Fire();
		}
		break;
	default:
		assert(false);
	}

	if (input.GetKeyboardTracker().pressed.R && !m_gun->IsReloading())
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
