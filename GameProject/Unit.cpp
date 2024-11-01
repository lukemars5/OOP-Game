#include "Unit.h"
#include "WindowUtils.h"
#include "Utilities.h"
#include "D3DUtil.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

void Unit::Render(SpriteBatch* spriteBatch)
{
	Object::Render(spriteBatch);
}

void Unit::ResolveCollision()
{
	WDBOUT("Collision detected");
}
