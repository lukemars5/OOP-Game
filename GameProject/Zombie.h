#pragma once
#include "Unit.h"
#include "D3D.h"
#include "SpriteBatch.h"
#include <array>

class Zombie : public Unit
{
public:
	Zombie() = delete;
	Zombie(ID3D11ShaderResourceView* texture);

	void Update(float deltaTime) override;
	void Render(SpriteBatch* spriteBatch);
	void ResolveCollision(Unit* otherUnit) override;
};