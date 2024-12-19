#include "HUD.h"
#include <vector>
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include "D3D.h"
#include "Label.h"
#include "WindowUtils.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

HUD::HUD(MyD3D& d3d, const wchar_t* filePath)
{
	m_font = new SpriteFont(&d3d.GetDevice(), filePath);

	m_labels.emplace_back(m_healthLabel);
	m_labels.emplace_back(m_ammoLabel);
	m_labels.emplace_back(m_reloadLabel);
	m_labels.emplace_back(m_upgradeLabel);
	m_labels.emplace_back(m_scoreLabel);

	m_reloadLabel->SetActive(false);
	m_upgradeLabel->SetActive(false);
	m_scoreLabel->SetActive(false);

	const Vector2 windowSize{ WinUtil::Get().GetWindowSize() };

	for (auto& label : m_labels)
	{
		CentreLabelOrigin(label);
	}

	m_healthLabel->SetPosition(Vector2(windowSize.x * 0.25f, windowSize.y * 0.85f));
	m_ammoLabel->SetPosition(Vector2(windowSize.x * 0.75f, windowSize.y * 0.85f));
	m_reloadLabel->SetPosition(Vector2(windowSize.x * 0.5f, windowSize.y * 0.85f));
	m_upgradeLabel->SetPosition(Vector2(windowSize.x * 0.5f, windowSize.y * 0.15f));
	m_scoreLabel->SetPosition(Vector2(windowSize.x * 0.5f, windowSize.y * 0.5f));
}

HUD::~HUD()
{
	delete m_font;

	for (unsigned i = 0; i < m_labels.size(); i++)
	{
		delete m_labels[i];
	}
	m_labels.clear();
}

void HUD::Render(SpriteBatch* spriteBatch)
{
	for each (Label* label in m_labels)
	{
		if (!label->IsActive()) continue;

		m_font->DrawString(spriteBatch, label->GetContent().c_str(), label->GetPosition(), Colors::White, 0.0f, label->GetOrigin(), label->GetScale());
	}
}

void HUD::GameOver(float score)
{
	for (auto& label : m_labels)
	{
		label->SetActive(false);
	}

	m_scoreLabel->SetActive(true);
	m_scoreLabel->SetContent("Score: " + std::to_string(static_cast<int>((score))));
}

void HUD::Reset()
{
	m_ammoLabel->SetActive(true);
	m_healthLabel->SetActive(true);
	m_upgradeLabel->SetActive(false);
	m_scoreLabel->SetActive(false);
}

void HUD::CentreLabelOrigin(Label* label)
{
	label->SetOrigin(m_font->MeasureString(label->GetContent().c_str()) * 0.5f * label->GetScale());
}

Label* HUD::GetHealthLabel() const
{
	return m_healthLabel;
}

Label* HUD::GetAmmoLabel() const
{
	return m_ammoLabel;
}

Label* HUD::GetReloadLabel() const
{
	return m_reloadLabel;
}

Label* HUD::GetUpgradeLabel() const
{
	return m_upgradeLabel;
}

Label* HUD::GetScoreLabel() const
{
	return m_scoreLabel;
}
