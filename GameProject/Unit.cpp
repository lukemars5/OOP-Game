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
		m_rect.UpperLeft = -m_bounds / 2;
		m_rect.UpperRight = Vector2(m_bounds.x, -m_bounds.y) / 2;
		m_rect.LowerRight = m_bounds / 2;
		m_rect.LowerLeft = Vector2(-m_bounds.x, m_bounds.y) / 2;
	}
	else
	{
		m_rect.UpperLeft = Vector2::Zero;
		m_rect.UpperRight = Vector2(m_bounds.x, 0);
		m_rect.LowerRight = m_bounds;
		m_rect.LowerLeft = Vector2(0, m_bounds.y);
	}

#ifdef _DEBUG
	if (centreOrigin)
	{
		m_debugPoints[0] = -m_bounds / 2;
		m_debugPoints[1] = Vector2(m_bounds.x, -m_bounds.y) / 2;
		m_debugPoints[2] = m_bounds / 2;
		m_debugPoints[3] = Vector2(-m_bounds.x, m_bounds.y) / 2;
	}
	else
	{
		m_debugPoints[0] = Vector2::Zero;
		m_debugPoints[1] = Vector2(m_bounds.x, 0);
		m_debugPoints[2] = m_bounds;
		m_debugPoints[3] = Vector2(0, m_bounds.y);
	}
#endif
}

void Unit::Update(float deltaTime)
{
	m_bounds = Vector2::Transform(m_bounds, Matrix::CreateRotationZ(m_rotation - m_lastRotation));

#ifdef _DEBUG
	for (int i = 0; i < m_debugPoints.size(); i++)
	{
		m_debugPoints[i] = Vector2::Transform(m_debugPoints[i], Matrix::CreateRotationZ(m_rotation - m_lastRotation));
	}
#endif
}

void Unit::Render(SpriteBatch* spriteBatch)
{
	GameObject::Render(spriteBatch);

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
