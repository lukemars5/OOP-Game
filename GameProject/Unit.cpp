#include <DirectXColors.h>
#include <DirectXMath.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>

#include "Unit.h"
#include "D3DUtil.h"
#include "Collision.h"
#include "GameObject.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Unit::~Unit()
{
	delete m_colliderData;
	m_colliderData = nullptr;
}

void Unit::Render(SpriteBatch* spriteBatch)
{
	GameObject::Render(spriteBatch);

#ifdef _DEBUG
	float circleStep = XM_2PI / 20.0f;
	for (float angle = 0; angle < XM_2PI; angle += circleStep)
	{
		Vector2 point = m_position + m_colliderData->offset + Vector2(cos(angle), sin(angle)) * m_colliderData->radius;
		point = Vector2::Transform(point - m_position, Matrix::CreateRotationZ(m_rotation)) + m_position;
		spriteBatch->Draw(m_texture, point, nullptr, Colors::White, 0.0f, Vector2::Zero, m_scale * 0.1f);
	}
#endif
}

void Unit::ResolveCollision(Unit* otherUnit)
{
#ifdef _DEBUG
	WDBOUT("Collision detected");
#endif
}

void Unit::Reset()
{
	GameObject::Reset();
	m_lastPosition = Vector2::Zero;
}

Vector2 Unit::GetDirection() const
{
	return m_direction;
}

ColliderData* Unit::GetColliderData() const
{
	return m_colliderData;
}

void Unit::ScaleBounds()
{
	m_bounds *= m_scale;
}
