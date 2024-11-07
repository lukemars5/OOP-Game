#pragma once
#include "GameObject.h"
#include "Input.h"

class Crosshair : public GameObject
{
public:
	Crosshair() = delete;
	Crosshair(ID3D11ShaderResourceView* texture, bool centreOrigin);
	~Crosshair() = default;

	void Update(float deltaTime) override;
	void Render(SpriteBatch* spriteBatch) override;
	void SetOffset(const Vector2& offset) { m_offset = offset; }

private:
	Input& m_input{ Input::Get() };

	Vector2 m_offset{};
};