#include <string>
#include <cassert>
#include <SimpleMath.h>

#include "Label.h"

using namespace DirectX::SimpleMath;

Label::Label(std::string content) : m_content(content) {}

Label::Label(std::string content, Vector2 position) : m_content(content), m_position(position) {}

Label::Label(std::string content, float scale) : m_content(content), m_scale(scale) {}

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

bool Label::IsActive() const
{
	return m_isActive;
}

std::string Label::GetContent() const
{
	return m_content;
}

Vector2 Label::GetPosition() const
{
	return m_position;
}

Vector2 Label::GetOrigin() const
{
	return m_origin;
}

float Label::GetScale() const
{
	return m_scale;
}
