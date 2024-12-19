#pragma once

#include <vector>
#include <SpriteFont.h>
#include <SpriteBatch.h>

#include "D3D.h"
#include "Label.h"

class HUD
{
public:
	HUD(MyD3D& d3d, const wchar_t* filePath);
	~HUD();

	void Render(DirectX::DX11::SpriteBatch* spriteBatch);
	void GameOver(float m_score);
	void Reset();

	void CentreLabelOrigin(Label* label);

	Label* GetHealthLabel() const;
	Label* GetAmmoLabel() const;
	Label* GetReloadLabel() const;
	Label* GetUpgradeLabel() const;
	Label* GetScoreLabel() const;

private:
	Label* m_healthLabel = new Label("Health: 0");
	Label* m_ammoLabel = new Label("Ammo: 0");
	Label* m_reloadLabel = new Label("Reloading...");
	Label* m_upgradeLabel = new Label("Upgrade: Speed Boost");
	Label* m_scoreLabel = new Label("Score: 0", 1.5f);

	DirectX::DX11::SpriteFont* m_font = nullptr;
	std::vector<Label*> m_labels;
};
