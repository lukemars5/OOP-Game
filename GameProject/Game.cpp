#include "Game.h"
#include <cassert>
#include <SimpleMath.h>
#include <SpriteBatch.h>
#include <cstdlib>
#include <ctime>
#include "Input.h"
#include "TextureManager.h"
#include "Collision.h"
#include "Bullet.h"
#include "Crosshair.h"
#include "D3D.h"
#include "Gun.h"
#include "MuzzleFlash.h"
#include "GameObject.h"
#include "Player.h"
#include "Pool.h"
#include "Unit.h"
#include "Zombie.h"
#include "ZombieSpawner.h"
#include "Line.h"
#include "Upgrade.h"
#include "Constants.h"

Game::~Game()
{
	ReleaseObjects();
}

void Game::Initialise(MyD3D& d3d)
{
	m_d3d = &d3d;
	Input::Get().Initialise();
	srand(static_cast<unsigned>(time(nullptr)));

	LoadObjects(d3d);
	Start();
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
			Render();
		}
		deltaTime = m_winUtil.EndLoop(canUpdateRender);
	}
}

void Game::LoadObjects(MyD3D& d3d)
{
	m_hud = new HUD(d3d, L"../bin/fonts/agency_fb.spritefont");
	assert(m_hud);

	m_splatPool = new Pool<Splat>(125, TextureManager::Get().GetTexture(L"splatter.dds"));
	assert(m_splatPool);

	m_upgradePool = new Pool<Upgrade>(5, TextureManager::Get().GetTexture(L"upgrade.png"));
	assert(m_upgradePool);

	m_bulletPool = new Pool<Bullet>(65, TextureManager::Get().GetTexture(L"bullet.dds"));
	assert(m_bulletPool);

	m_zombiePool = new Pool<Zombie>(75, TextureManager::Get().GetTexture(L"zombie.dds"));
	assert(m_zombiePool);

	m_zombieSpawner = new ZombieSpawner(*m_zombiePool);
	assert(m_zombieSpawner);

	m_spriteBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(m_spriteBatch);

	m_muzzleFlash = new MuzzleFlash(TextureManager::Get().GetTexture(L"muzzle_flash.dds"));
	assert(m_muzzleFlash);

	m_gun = new Gun(*m_muzzleFlash, *m_bulletPool);
	assert(m_gun);

	m_player = new Player(TextureManager::Get().GetTexture(L"player.dds"), true);
	m_player->Initialise(*m_gun);
	assert(m_player);

	m_crosshair = new Crosshair(TextureManager::Get().GetTexture(L"crosshair.png"), true);
	assert(m_crosshair);

	m_zombieSpawner->SpawnZombie();
}

void Game::ReleaseObjects()
{
	delete m_crosshair;
	delete m_player;
	delete m_gun;
	delete m_muzzleFlash;
	delete m_spriteBatch;
	delete m_zombieSpawner;
	delete m_bulletPool;
	delete m_splatPool;
	delete m_hud;

	for (unsigned i = 0; i < m_gameObjects.size(); i++)
	{
		if (m_gameObjects[i])
		{
			delete m_gameObjects[i];
		}
	}
	m_gameObjects.clear();
}

void Game::EndGameplay()
{
	PostQuitMessage(0); // For testing, remove when game-over is implemented
	ReleaseObjects();
}

void Game::Update(float deltaTime)
{
	Input::Get().Update();

	m_zombieSpawner->Update(deltaTime);

	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		GameObject* gameObject{ m_gameObjects[i] };

		if (gameObject->IsActive())
		{
			gameObject->Update(deltaTime);

			if (dynamic_cast<Unit*>(gameObject))
			{
				CheckCollisions(i, deltaTime);
			}
		}
	}
}

void Game::Render()
{
	m_d3d->BeginRender(Vector4::Zero);
	m_spriteBatch->Begin();

	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		GameObject* gameObject{ m_gameObjects[i] };

		if (gameObject->IsActive())
		{
			gameObject->Render(m_spriteBatch);
		}
	}

	m_hud->Render(m_spriteBatch);

	m_spriteBatch->End();
	m_d3d->EndRender();
}

void Game::CheckCollisions(int gameObjIndex, float deltaTime)
{
	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		Unit* unitA{ dynamic_cast<Unit*>(m_gameObjects[gameObjIndex]) };
		Unit* unitB{ dynamic_cast<Unit*>(m_gameObjects[i]) };

		if (!unitB || !unitB->IsActive() || unitB == unitA)
		{
			continue;
		}

		if (dynamic_cast<Bullet*>(unitA) || dynamic_cast<Bullet*>(unitB))
		{
			if (CircleCircleTest(*unitA, *unitB))
			{
				unitA->ResolveCollision(unitB);
				unitB->ResolveCollision(unitA);
				continue;
			}
			else
			{
				Line line{ unitA->GetPosition(), -unitA->GetDirection(), 50.0f };

				if (LineAlignedBoxTest(line, *unitB))
				{
					unitA->ResolveCollision(unitB);
					unitB->ResolveCollision(unitA);
				}
			}
		}
		else
		{
			if ((dynamic_cast<Player*>(unitA) && dynamic_cast<Upgrade*>(unitB)) || (dynamic_cast<Player*>(unitB) && dynamic_cast<Upgrade*>(unitA)))
			{
				if (CircleCircleTest(*unitA, *unitB))
				{
					unitA->ResolveCollision(unitB);
					unitB->ResolveCollision(unitA);
					continue;
				}
			}
			else if (CircleCircleTest(*unitA, *unitB))
			{
				ResolveCollision(unitA, unitB, deltaTime);
				continue;
			}
		}
	}
}

void Game::HandleZombieDeath(const Vector2& position)
{
	const int random{ rand() % 100 };
	if (random < UPGRADE_CHANCE)
	{
		if (auto upgrade = m_upgradePool->SpawnObject(false))
		{
			upgrade->SetRandomUpgrade();
			upgrade->SetPosition(position);
		}
	}
}

void Game::SpawnSplat(const Vector2& position, float rotation)
{
	Splat* splat{ m_splatPool->SpawnObject(false) };
	splat->SetTransform(position, rotation);
}

void Game::SetCrosshairOffset(const Vector2& offset)
{
	m_crosshair->SetOffset(offset);
}

void Game::IncreaseScore(float amount)
{
	m_score += amount;
}

void Game::DecreaseScore(float amount)
{
	m_score -= amount;
}
