#pragma once
#include "Unit.h"
#include "SpriteBatch.h"
#include "SimpleMath.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Bullet : public Unit
{
public:
	Bullet() = delete;
	Bullet(ID3D11ShaderResourceView* texture);
	~Bullet() = default;

	virtual void Update(float deltaTime) override;
	void Render(SpriteBatch* spritebatch);

	void SetTransform(const Vector2& position, float rotation);
};