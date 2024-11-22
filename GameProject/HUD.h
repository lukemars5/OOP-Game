#pragma once
#include "GameObject.h"
#include <SpriteFont.h>
#include <string>
#include <SimpleMath.h>
#include "D3D.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

struct Label
{
	Label(std::string content, Vector2 position)
	{
		this->content = content;
		this->position = position;
	}

	void SetContent(const std::string& text);

	std::string content{};
	Vector2 position{};
};

class HUD
{
public:
	HUD(MyD3D& d3d, const wchar_t* filePath);

	void Render(SpriteBatch* spriteBatch);

	Label* GetHealthLabel() { return m_healthLabel; }
	Label* GetAmmoLabel() { return m_ammoLabel; }

private:
	Label* m_healthLabel = new Label("Health: 100", Vector2(500, 850));
	Label* m_ammoLabel = new Label("Ammo: 17", Vector2(700, 850));

	DirectX::SpriteFont* m_font = nullptr;
	std::vector<Label*> m_labels;
};