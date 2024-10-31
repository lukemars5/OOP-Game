#include <cassert>
#include "Game.h"
#include "Input.h"
#include "TextureManager.h"

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;

	m_objects.clear();
}

void Game::Initialise(MyD3D& d3d)
{
	m_d3d = &d3d;
	Input::Get().Initialise();

	m_currentScreenSize = Vector2(m_winUtil.GetData().clientWidth, m_winUtil.GetData().clientHeight);

	m_bulletPool = new Pool<Bullet>(25, TextureManager::Get().GetTexture(L"muzzle_flash.dds"));
	assert(m_bulletPool);

	m_spriteBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(m_spriteBatch);

	m_muzzleFlash = new MuzzleFlash(TextureManager::Get().GetTexture(L"muzzle_flash.dds"));
	assert(m_muzzleFlash);

	m_gun = new Gun(*m_muzzleFlash, *m_bulletPool);
	assert(m_gun);

	m_player = new Player(TextureManager::Get().GetTexture(L"player.png"), true);
	m_player->Initialise(*m_gun);
	assert(m_player);

	m_zombie = new Zombie(TextureManager::Get().GetTexture(L"zombie.png"), true);	// For testing, replace with pooling
	assert(m_zombie);

	m_crosshair = new Crosshair(TextureManager::Get().GetTexture(L"crosshair.png"), true);
	assert(m_crosshair);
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

void Game::Update(float deltaTime)
{
	Input::Get().Update();

	for (int i = 0; i < m_objects.size(); i++)
	{
		if (m_objects[i]->IsActive())
		{
			m_objects[i]->Update(deltaTime);
		}
	}
}

void Game::Render(float deltaTime)
{
	m_d3d->BeginRender(Vector4(0, 0, 0, 0));
	m_spriteBatch->Begin();

	for (int i = 0; i < m_objects.size(); i++)
	{
		if (m_objects[i]->IsActive())
		{
			m_objects[i]->Render(m_spriteBatch);
		}
	}

	m_spriteBatch->End();
	m_d3d->EndRender();
}

void Game::SetCrosshairOffset(const Vector2& offset)
{
	m_crosshair->SetOffset(offset);
}
