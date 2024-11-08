#include "Unit.h"
#include "WindowUtils.h"
#include "Utilities.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Unit::Unit(ID3D11ShaderResourceView* texture, bool centreOrigin) : GameObject (texture, centreOrigin)
{
	if (centreOrigin)
	{
		m_rect[0] = -m_bounds / 2;
		m_rect[1] = Vector2(m_bounds.x, -m_bounds.y) / 2;
		m_rect[2] = m_bounds / 2;
		m_rect[3] = Vector2(-m_bounds.x, m_bounds.y) / 2;
	}
	else
	{
		m_rect[0] = Vector2::Zero;
		m_rect[1] = Vector2(m_bounds.x, 0);
		m_rect[2] = m_bounds;
		m_rect[3] = Vector2(0, m_bounds.y);
	}
}

void Unit::Update(float deltaTime)
{
	UpdateRect();
}

void Unit::Render(SpriteBatch* spriteBatch)
{
	GameObject::Render(spriteBatch);

#ifdef _DEBUG
	for (auto& rectPoint : m_rect)
	{
		spriteBatch->Draw(m_texture, m_position + rectPoint * m_scale, nullptr, Colors::White, 0.0f, Vector2::Zero, m_scale * 0.1f);
	}
#endif
}

void Unit::ResolveCollision(Unit* otherUnit)
{
	WDBOUT("Collision detected");
}

void Unit::UpdateRect()
{
	for (auto& rectPoint : m_rect)
	{
		rectPoint = Vector2::Transform(rectPoint, Matrix::CreateRotationZ(m_rotation - m_lastRotation));
	}
}
