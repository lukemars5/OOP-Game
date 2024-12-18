#pragma once

#include <string>
#include <SimpleMath.h>

class Label
{
public:
	Label() = delete;
	Label(std::string content) : m_content(content) {}
	Label(std::string content, DirectX::SimpleMath::Vector2 position) : m_content(content), m_position(position) {}
	Label(std::string content, float scale) : m_content(content), m_scale(scale) {}

	void SetContent(const std::string& text);
	void SetActive(bool active);
	void SetPosition(DirectX::SimpleMath::Vector2 position);
	void SetOrigin(DirectX::SimpleMath::Vector2 origin);
	void SetFontScale(float scale);

	bool IsActive() const { return m_isActive; }
	std::string GetContent() const { return m_content; }
	DirectX::SimpleMath::Vector2 GetPosition() const { return m_position; }
	DirectX::SimpleMath::Vector2 GetOrigin() const { return m_origin; }
	float GetScale() const { return m_scale; }

private:
	bool m_isActive{ true };
	std::string m_content{};
	DirectX::SimpleMath::Vector2 m_position{};
	DirectX::SimpleMath::Vector2 m_origin{};
	float m_scale{ 1.0f };
};
