#include "Player.h"
#include "WindowUtils.h"
#include "D3DUtil.h"
#include "Utilities.h"
#include "Input.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Player::Player(ID3D11ShaderResourceView* texture) : m_texture(texture)
{
	auto& winData{ WinUtil::Get().GetData() };

	m_position = Vector2(winData.clientWidth / 2, winData.clientHeight / 2);

	m_bounds = Utilities::GetTextureBounds(m_texture);
	m_origin = m_bounds / 2;
}

void Player::Update(const float& deltaTime, MyD3D& d3d)
{
	Vector2 input = GetMovementInput();

	m_position += input * m_speed * deltaTime;

	Vector2 playerToMouse = GetRotationInput() - m_position;
	m_rotation = atan2(playerToMouse.y, playerToMouse.x);

	m_muzzlePosition = CalculateMuzzlePosition();
}

void Player::Render(MyD3D& d3d, SpriteBatch* spriteBatch)
{
	spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation, m_origin);
}

Vector2 Player::GetMovementInput()
{
	auto kb = Input::Get().GetKeyboardState();

	Vector2 input{};

	if (kb.W)
	{
		input.y = -1;
	}
	if (kb.S)
	{
		input.y = 1;
	}
	if (kb.A)
	{
		input.x = -1;
	}
	if (kb.D)
	{
		input.x = 1;
	}

	input.Normalize();
	return input;
}

Vector2 Player::GetRotationInput()
{
	auto mouse = Input::Get().GetMouseState();
	return Vector2(static_cast<float>(mouse.x), static_cast<float>(mouse.y));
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
