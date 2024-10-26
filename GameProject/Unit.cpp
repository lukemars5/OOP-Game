#include "Unit.h"
#include "WindowUtils.h"
#include "Utilities.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Unit::Unit(ID3D11ShaderResourceView* texture) : m_texture(texture)
{
	auto& winData{ WinUtil::Get().GetData() };

	m_position = Vector2(winData.clientWidth / 2, winData.clientHeight / 2);

	m_bounds = Utilities::GetTextureBounds(m_texture);
	m_origin = m_bounds / 2;
}

void Unit::Render(MyD3D& d3d, SpriteBatch* spriteBatch)
{
	spriteBatch->Draw(m_texture, m_position, nullptr, Colors::White, m_rotation, m_origin, m_scale);
}
