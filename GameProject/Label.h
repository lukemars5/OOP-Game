#pragma once
#include <string>
#include <SimpleMath.h>
#include <SpriteFont.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Label
{
public:
	Label() = delete;
	Label(std::string content) : m_content(content) {}
	Label(std::string content, Vector2 position) : m_content(content), m_position(position) {}
	Label(std::string content, float scale) : m_content(content), m_scale(scale) {}

	void SetContent(const std::string& text);
	void SetActive(bool active);
	void SetPosition(Vector2 position);
	void SetOrigin(Vector2 origin);
	void SetFontScale(float scale);

	bool IsActive() const { return m_isActive; }
	std::string GetContent() const { return m_content; }
	Vector2 GetPosition() const { return m_position; }
	Vector2 GetOrigin() const { return m_origin; }
	float GetScale() const { return m_scale; }

private:
	bool m_isActive{ true };
	std::string m_content{};
	Vector2 m_position{};
	Vector2 m_origin{};
	float m_scale{ 1.0f };
};