#pragma once
#include "GameObject.h"

class Splat : public GameObject
{
public:
	Splat() = delete;
	Splat(ID3D11ShaderResourceView* texture);

	void Render(SpriteBatch* spriteBatch) override;

	void SetTransform(const Vector2& position, float rotation);

private:
	const XMVECTORF32 m_colour{ Colors::DarkRed };
};

