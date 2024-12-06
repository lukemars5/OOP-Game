#include "Label.h"
#include <string>
#include <SimpleMath.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

void Label::SetContent(const std::string& text)
{
	m_content = text;
}

void Label::SetActive(bool active)
{
	m_isActive = active;
}

void Label::SetPosition(Vector2 position)
{
	m_position = position;
}

void Label::SetOrigin(Vector2 origin)
{
	m_origin = origin;
}

void Label::SetFontScale(float scale)
{
	assert(scale > 0.0f);
	m_scale = scale;
}
