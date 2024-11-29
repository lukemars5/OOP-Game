#pragma once
#include <string>
#include <SimpleMath.h>
#include <SpriteFont.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Label
{
public:
	Label(std::string content, Vector2 position) : m_content(content), m_position(position) {}

	void SetContent(const std::string& text);
	void SetActive(bool active);
	void SetPosition(Vector2 position);
	void SetOrigin(Vector2 origin);

	bool IsActive() const { return m_isActive; }
	std::string GetContent() const { return m_content; }
	Vector2 GetPosition() const { return m_position; }
	Vector2 GetOrigin() const { return m_origin; }

private:
	bool m_isActive{ true };
	std::string m_content{};
	Vector2 m_position{};
	Vector2 m_origin{};
};