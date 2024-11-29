#pragma once
#include <string>
#include <SimpleMath.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Label
{
public:
	Label(std::string content, Vector2 position) : m_content(content), m_position(position) {}

	void SetContent(const std::string& text);
	void SetActive(bool active);

	bool IsActive() const { return m_isActive; }
	std::string GetContent() const { return m_content; }
	Vector2 GetPosition() const { return m_position; }

private:
	bool m_isActive{ true };
	std::string m_content{};
	Vector2 m_position{};
};