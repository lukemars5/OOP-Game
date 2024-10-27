#include <cassert>
#include "Game.h"
#include "D3DUtil.h"
#include "DDSTextureLoader.h"
#include "WICTextureLoader.h"
#include "Input.h"
#include "Utilities.h"

Game::Game(MyD3D& d3d) : m_d3d(d3d)
{
	m_currentScreenSize = Vector2(m_winUtil.GetData().clientWidth, m_winUtil.GetData().clientHeight);

	m_spriteBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(m_spriteBatch);

	m_player = new Player(d3d, Utilities::LoadWICTexture(d3d, L"../bin/textures/player.png"));
	assert(m_player);

	Input::Get().Initialise();
}

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;
	delete m_player;
	m_player = nullptr;
}

void Game::Start()
{
	bool canUpdateRender;
	float deltaTime = 0;
	while (m_winUtil.BeginLoop(canUpdateRender))
	{
		if (canUpdateRender)
		{
			Update(deltaTime);
			Render(deltaTime);
		}
		deltaTime = m_winUtil.EndLoop(canUpdateRender);
	}
}

void Game::Update(const float& deltaTime)
{
	Input::Get().Update();

	m_player->Update(deltaTime, m_d3d);
}

void Game::Render(float deltaTime)
{
	m_d3d.BeginRender(Vector4(0, 0, 0, 0));
	m_spriteBatch->Begin();

	m_player->Render(m_d3d, m_spriteBatch);

	m_spriteBatch->End();
	m_d3d.EndRender();
}
