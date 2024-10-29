#pragma once
#include "Object.h"
#include "Input.h"

class Crosshair : public Object
{
public:
	Crosshair() = delete;
	Crosshair(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Crosshair() = default;

	virtual void Update(float deltaTime) override;
	virtual void Render(SpriteBatch* spriteBatch) override;
	void SetOffset(const Vector2& offset) { m_offset = offset; }

private:
	Input& m_input{ Input::Get() };

	Vector2 m_offset{};
};