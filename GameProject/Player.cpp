#include "Player.h"
#include "WindowUtils.h"
#include "D3DUtil.h"
#include "Utilities.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Player::Player(ID3D11ShaderResourceView* texture) : m_texture(texture)
{
	auto& winData{ WinUtil::Get().GetData() };

	m_position = Vector2(winData.clientWidth / 2, winData.clientHeight / 2);

	m_bounds = Utilities::GetTextureBounds(m_texture);
	m_origin = m_bounds / 2;
}

void Player::Update(float deltaTime, MyD3D& d3d)
{

}

void Player::Render(MyD3D& d3d, SpriteBatch* spriteBatch)
{
	spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, 0.0f, m_origin);
}
