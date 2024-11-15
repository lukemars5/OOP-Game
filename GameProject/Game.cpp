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

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;

	m_gameObjects.clear();
}

void Game::Initialise(MyD3D& d3d)
{
	m_d3d = &d3d;
	Input::Get().Initialise();
	srand(static_cast<unsigned>(time(nullptr)));

	m_bulletPool = new Pool<Bullet>(25, TextureManager::Get().GetTexture(L"bullet.dds"));
	assert(m_bulletPool);

	m_zombiePool = new Pool<Zombie>(50, TextureManager::Get().GetTexture(L"zombie.dds"));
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
	m_d3d->BeginRender(Vector4(0, 0, 0, 0));
	m_spriteBatch->Begin();

	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		GameObject* gameObject{ m_gameObjects[i] };

		if (gameObject->IsActive() && Utilities::IsOnScreen(gameObject->GetPosition(), gameObject->GetBounds() * gameObject->GetScale() / 2))
		{
			gameObject->Render(m_spriteBatch);
		}
	}

	m_spriteBatch->End();
	m_d3d->EndRender();
}

void Game::CheckCollisions(int gameObjIndex, float deltaTime)
{
	// TODO: Implement a do...while loop to make sure there are no collisions before proceeding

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
			Vector2 overlap{};
			if (CircleCircleTest(*unitA, *unitB, overlap))
			{
				unitA->ResolveCollision(unitB, overlap, deltaTime);
				unitB->ResolveCollision(unitA, -overlap, deltaTime);
				continue;
			}
		}
	}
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
