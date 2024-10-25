#pragma once
#include <cassert>
#include <string>
#include <DDSTextureLoader.h>
#include "D3DUtil.h"
#include "D3D.h"
#include "SpriteBatch.h"
#include "WindowUtils.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

class Game
{
private:
	WinUtil& m_winUtil{ WinUtil::Get() };
	MyD3D& m_d3d;

	float deltaTime{};
	Vector2 m_currentScreenSize{};
	SpriteBatch* m_spriteBatch{ nullptr };

public:
	Game() = delete;
	Game(MyD3D& d3d);
	~Game();

	void Start();
	void Update(float deltaTime);
	void Render(float deltaTime);
	ID3D11ShaderResourceView* LoadTexture(MyD3D& d3d, const std::wstring& filename);
};