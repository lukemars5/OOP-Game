#pragma once
#include "D3D.h"
#include "SpriteBatch.h"
#include "Object.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Unit : public Object
{
public:
	Unit() = delete;
	Unit(ID3D11ShaderResourceView* texture) : Object(texture, true) {}
	~Unit() = default;

	virtual void Update(const float& deltaTime) = 0;
	virtual void Render(SpriteBatch* spriteBatch);

	void SetActive(const bool& isActive) { m_isActive = isActive; }

protected:
	float m_speed{ 200.0f };
};
