#include "Unit.h"
#include "WindowUtils.h"
#include "Utilities.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Unit::Unit(ID3D11ShaderResourceView* texture, bool centreOrigin) : Object (texture, centreOrigin)
{
	m_debugPoints[0] = Vector2(-m_bounds.x / 2, -m_bounds.y / 2) * m_scale;
	m_debugPoints[1] = Vector2(m_bounds.x / 2, -m_bounds.y / 2) * m_scale;
	m_debugPoints[2] = m_bounds / 2 * m_scale;
	m_debugPoints[3] = Vector2(-m_bounds.x / 2, m_bounds.y / 2) * m_scale;
}

void Unit::Render(SpriteBatch* spriteBatch)
{
	Object::Render(spriteBatch);

#ifdef _DEBUG
	for (int i = 0; i < m_debugPoints.size(); i++)
	{
		spriteBatch->Draw(m_texture, m_position + m_debugPoints[i] * m_scale, nullptr, Colors::White, 0.0f, Vector2::Zero, m_scale * 0.1f);
	}
#endif
}

void Unit::ResolveCollision(Unit* otherUnit)
{
	WDBOUT("Collision detected");
}
