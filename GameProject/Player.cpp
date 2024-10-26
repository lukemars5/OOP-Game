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
	auto keyboard = Input::Get().GetKeyboardState();

	Vector2 direction = GetMovementInput(keyboard);

	m_position += direction * m_speed * deltaTime;

	auto mouse = Input::Get().GetMouseState();
	Vector2 playerToMouse = GetRotationInput(mouse) - m_position;
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();

	HandleInput(keyboard, mouse);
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

void Player::HandleInput(const Keyboard::State& keyboard, const Mouse::State& mouse)
{
	if (mouse.leftButton)
	{
		WDBOUT("Fire");		// Currently calls every frame mouse is held down, should be changed to only call once per click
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
