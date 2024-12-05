#pragma once
#include <vector>
#include <SpriteFont.h>
#include <SimpleMath.h>
#include <SpriteBatch.h>
#include "D3D.h"
#include "Label.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class HUD
{
public:
	HUD(MyD3D& d3d, const wchar_t* filePath);
	~HUD();

	void Render(SpriteBatch* spriteBatch);

	void CentreLabelOrigin(Label* label);

	Label* GetHealthLabel() { return m_healthLabel; }
	Label* GetAmmoLabel() { return m_ammoLabel; }
	Label* GetUpgradeLabel() { return m_upgradeLabel; }

private:
	Label* m_healthLabel = new Label("Health: 0", Vector2(500, 850));
	Label* m_ammoLabel = new Label("Ammo: 0", Vector2(700, 850));
	Label* m_upgradeLabel = new Label("Upgrade: Speed Boost", Vector2(640, 64));

	SpriteFont* m_font = nullptr;
	std::vector<Label*> m_labels;
};