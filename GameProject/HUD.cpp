#include "HUD.h"
#include <vector>
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include "D3D.h"
#include "Label.h"

HUD::HUD(MyD3D& d3d, const wchar_t* filePath)
{
	m_font = new SpriteFont(&d3d.GetDevice(), filePath);

	m_labels.emplace_back(m_healthLabel);
	m_labels.emplace_back(m_ammoLabel);
	m_labels.emplace_back(m_upgradeLabel);
	m_upgradeLabel->SetActive(false);
}

void HUD::Render(SpriteBatch* spriteBatch)
{
	for each (Label* label in m_labels)
	{
		if (!label->IsActive()) return;

		m_font->DrawString(spriteBatch, label->GetContent().c_str(), label->GetPosition());
	}
}
