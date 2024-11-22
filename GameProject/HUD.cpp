#include "HUD.h"

HUD::HUD(MyD3D& d3d, const wchar_t* filePath)
{
	m_font = new SpriteFont(&d3d.GetDevice(), filePath);

	m_labels.emplace_back(m_healthLabel);
	m_labels.emplace_back(m_ammoLabel);
}

void HUD::Render(SpriteBatch* spriteBatch)
{
	for each (Label* label in m_labels)
	{
		m_font->DrawString(spriteBatch, label->content.c_str(), label->position);
	}
}

void Label::SetContent(const std::string& text)
{
	content = text;
}
