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

	void Reset() override {}
	void Update(float deltaTime) override;

	void SetOffset(const DirectX::SimpleMath::Vector2& offset) { m_offset = offset; }

private:
	Input& m_input{ Input::Get() };
	DirectX::SimpleMath::Vector2 m_offset{};
};
