#pragma once
#include "Unit.h"
#include "D3D.h"
#include "SpriteBatch.h"

class Zombie : public Unit
{
public:
	Zombie() = delete;
	Zombie(ID3D11ShaderResourceView* texture, bool centreOrigin);

	virtual void Update(float deltaTime) override;
	void Render(SpriteBatch* spriteBatch);
	virtual void ResolveCollision() { Unit::ResolveCollision(); }
};