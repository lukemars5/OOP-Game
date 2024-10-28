#include <cassert>
#include "Game.h"
#include "Input.h"
#include "TextureManager.h"

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;
	delete m_player;
	m_player = nullptr;
}

void Game::Initialise(MyD3D& d3d)
{
	m_d3d = &d3d;

	m_currentScreenSize = Vector2(m_winUtil.GetData().clientWidth, m_winUtil.GetData().clientHeight);

	m_spriteBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(m_spriteBatch);

	m_muzzleFlash = new MuzzleFlash(TextureManager::Get().GetTexture(L"muzzle_flash.dds"));

	m_gun = new Gun(*m_muzzleFlash);

	m_player = new Player(TextureManager::Get().GetTexture(L"player.png"), true);
	m_player->Initialise(*m_gun);
	assert(m_player);

	m_objects.reserve(50);

	Input::Get().Initialise();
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

	for (auto& object : m_objects)
	{
		object->Update(deltaTime);
	}
}

void Game::Render(float deltaTime)
{
	m_d3d->BeginRender(Vector4(0, 0, 0, 0));
	m_spriteBatch->Begin();

	for (auto& object : m_objects)
	{
		object->Render(m_spriteBatch);
	}

	m_spriteBatch->End();
	m_d3d->EndRender();
}
