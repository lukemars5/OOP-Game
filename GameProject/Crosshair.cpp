#include "Crosshair.h"

Crosshair::Crosshair(ID3D11ShaderResourceView* texture, bool centreOrigin) : GameObject(texture, centreOrigin)
{
	m_isActive = true;
	m_input.SetMouseVisible(false);
}

void Crosshair::Reset()
{
	return;
}

void Crosshair::Update(float deltaTime)
{
	// Having an offset is necessary otherwise the crosshair will always be a few pixels off from the bullet's trajectory
	m_position = m_input.GetMousePosition() + m_offset;
}

void Crosshair::SetOffset(const DirectX::SimpleMath::Vector2& offset)
{
	m_offset = offset;
}
