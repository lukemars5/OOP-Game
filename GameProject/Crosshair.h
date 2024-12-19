#pragma once

#include <d3d11.h>
#include <SimpleMath.h>

#include "GameObject.h"
#include "Input.h"

class Crosshair : public GameObject
{
public:
	Crosshair() = delete;
	Crosshair(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Crosshair() = default;

	void Reset() override;
	void Update(float deltaTime) override;

	// An offset is necessary otherwise the crosshair will always be a few pixels off from the bullet's trajectory
	void SetOffset(const DirectX::SimpleMath::Vector2& offset);

private:
	Input& m_input{ Input::Get() };
	DirectX::SimpleMath::Vector2 m_offset{};
};
