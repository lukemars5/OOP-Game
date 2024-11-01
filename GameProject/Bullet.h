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
	virtual void ResolveCollision(Unit* otherUnit) override;

	void OnEnable();
	void SetTransform(const Vector2& position, float rotation);

private:
	const float m_lifetime{ 1.5f };
	float m_timer{ 0.0f };
};