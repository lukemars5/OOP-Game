#include "Unit.h"
#include "WindowUtils.h"
#include "Utilities.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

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
		spriteBatch->Draw(m_texture, rectPoint, nullptr, Colors::White, 0.0f, Vector2::Zero, m_scale * 0.1f);
	}
#endif
}

void Unit::ResolveCollision(Unit* otherUnit)
{
	WDBOUT("Collision detected");
}

void Unit::SetActive(bool isActive)
{
	GameObject::SetActive(isActive);

	if (isActive)
	{
		OnEnable();
	}
}

void Unit::OnEnable()
{
	InitialiseRect();
}

void Unit::ScaleBounds()
{
	m_bounds *= m_scale;
}

void Unit::InitialiseRect()
{
	if (m_isOriginCentred)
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

	for (auto& rectPoint : m_rect)
	{
		rectPoint += m_position;
	}
}

void Unit::UpdateRect()
{
    // Calculate the translation vector
	Vector2 translation = m_position - m_lastPosition;

	// Calculate the rotation matrix
	Matrix rotationMatrix = Matrix::CreateRotationZ(m_rotation - m_lastRotation);

	for (auto& rectPoint : m_rect)
	{
		// Apply translation
		rectPoint += translation;

		// Rotate the rect
		rectPoint = Vector2::Transform(rectPoint - m_position, rotationMatrix) + m_position;
	}
}
