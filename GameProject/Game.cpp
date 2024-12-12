#include <cassert>
#include <SimpleMath.h>
#include <SpriteBatch.h>
#include <cstdlib>
#include <ctime>

#include "Game.h"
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
	delete m_hud;
	m_hud = nullptr;
	ReleaseObjects();
}

void Game::Initialise(MyD3D& d3d)
{
	m_d3d = &d3d;
	Input::Get().Initialise();
	srand(static_cast<unsigned>(time(nullptr)));

	m_hud = new HUD(*m_d3d, L"../bin/fonts/agency_fb.spritefont");
	assert(m_hud);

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

void Game::StartGame()
{
	m_gameState = EGameState::GAMEPLAY;
	m_zombieSpawner->SpawnZombie();
}

void Game::LoadObjects()
{
	m_splatPool = new Pool<Splat>(125, m_d3d->GetTextureManager()->GetTexture("splatter.dds"));
	assert(m_splatPool);

	m_upgradePool = new Pool<Upgrade>(5, m_d3d->GetTextureManager()->GetTexture("upgrade.png"));
	assert(m_upgradePool);

	m_bulletPool = new Pool<Bullet>(65, m_d3d->GetTextureManager()->GetTexture("bullet.dds"));
	assert(m_bulletPool);

	m_zombiePool = new Pool<Zombie>(75, m_d3d->GetTextureManager()->GetTexture("zombie.dds"));
	assert(m_zombiePool);

	m_zombieSpawner = new ZombieSpawner(*m_zombiePool);
	assert(m_zombieSpawner);

	m_spriteBatch = new SpriteBatch(&m_d3d->GetDeviceCtx());
	assert(m_spriteBatch);

	m_muzzleFlash = new MuzzleFlash(m_d3d->GetTextureManager()->GetTexture("muzzle_flash.dds"));
	assert(m_muzzleFlash);

	m_gun = new Gun(*m_muzzleFlash, *m_bulletPool);
	assert(m_gun);

	m_player = new Player(m_d3d->GetTextureManager()->GetTexture("player.dds"), true);
	m_player->Initialise(*m_gun);
	assert(m_player);

	m_crosshair = new Crosshair(m_d3d->GetTextureManager()->GetTexture("crosshair.png"), true);
	assert(m_crosshair);
}

void Game::ReleaseObjects()
{
	delete m_crosshair;
	m_crosshair = nullptr;
	delete m_player;
	m_player = nullptr;
	delete m_gun;
	m_gun = nullptr;
	delete m_muzzleFlash;
	m_muzzleFlash = nullptr;
	delete m_spriteBatch;
	m_spriteBatch = nullptr;
	delete m_zombieSpawner;
	m_zombieSpawner = nullptr;
	delete m_bulletPool;
	m_bulletPool = nullptr;
	delete m_zombiePool;
	m_zombiePool = nullptr;
	delete m_upgradePool;
	m_upgradePool = nullptr;
	delete m_splatPool;
	m_splatPool = nullptr;

	m_gameObjects.clear();
}

void Game::Restart()
{
	for (auto& gameObject : m_gameObjects)
	{
		gameObject->Reset();
	}

	m_zombieSpawner->Reset();
	m_hud->Reset();
	m_score = 0.0f;

	StartGame();
}

void Game::EndGameplay()
{
	m_gameState = EGameState::MENU;

	PostQuitMessage(0); // For testing, remove when game-over is implemented
	ReleaseObjects();
}

void Game::GameOver()
{
	m_gameState = EGameState::GAME_OVER;

	m_hud->GameOver(m_score);
}

void Game::Update(float deltaTime)
{
	Input& input = Input::Get();
	input.Update();

	switch (m_gameState)
	{
	case EGameState::MENU:
		if (input.GetKeyboardTracker().pressed.Space)
		{
			LoadObjects();
			StartGame();
		}
		break;
	case EGameState::GAMEPLAY:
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
		break;
	case EGameState::GAME_OVER:
		if (input.GetKeyboardTracker().pressed.Space)
		{
			Restart();
		}
		break;
	default:
		break;
	}

	if (input.GetKeyboardTracker().pressed.Q || input.GetKeyboardTracker().pressed.Escape)
	{
		PostQuitMessage(0);
	}
}

void Game::Render()
{
	if (m_gameState == EGameState::MENU)
	{
		m_d3d->BeginRender(Vector4::Zero);

		// Render 3d stuff

		m_d3d->EndRender();
	}
	else // Gameplay or Game Over
	{
		m_d3d->BeginRender(Vector4::Zero);
		m_spriteBatch->Begin();

		if (m_gameState == EGameState::GAMEPLAY)
		{
			for (auto& gameObject : m_gameObjects)
			{
				if (gameObject->IsActive())
				{
					gameObject->Render(m_spriteBatch);
				}
			}
		}

		m_hud->Render(m_spriteBatch);

		m_spriteBatch->End();
		m_d3d->EndRender();
	}
}

void Game::CheckCollisions(int gameObjIndex, float deltaTime)
{
	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		Unit* unitA{ dynamic_cast<Unit*>(m_gameObjects[gameObjIndex]) };
		assert(unitA);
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
