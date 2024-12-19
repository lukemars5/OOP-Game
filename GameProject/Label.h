#pragma once

#include <string>
#include <SimpleMath.h>

class Label
{
public:
	Label() = delete;
	Label(std::string content);
	Label(std::string content, DirectX::SimpleMath::Vector2 position);
	Label(std::string content, float scale);

	void SetContent(const std::string& text);
	void SetActive(bool active);
	void SetPosition(DirectX::SimpleMath::Vector2 position);
	void SetOrigin(DirectX::SimpleMath::Vector2 origin);
	void SetFontScale(float scale);

	bool IsActive() const;
	std::string GetContent() const;
	DirectX::SimpleMath::Vector2 GetPosition() const;
	DirectX::SimpleMath::Vector2 GetOrigin() const;
	float GetScale() const;

private:
	bool m_isActive{ true };
	std::string m_content{};
	DirectX::SimpleMath::Vector2 m_position{};
	DirectX::SimpleMath::Vector2 m_origin{};
	float m_scale{ 1.0f };
};
