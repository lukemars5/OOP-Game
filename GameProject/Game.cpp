#include <cassert>
#include <cstdlib>
#include <ctime>
#include <future>
#include <SimpleMath.h>
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include <Audio.h>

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
#include "Model.h"
#include "Mesh.h"
#include "GeometryBuilder.h"
#include "Utilities.h"
#include "D3DUtil.h"
#include "LuaHelper.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;

	delete m_spriteFont;
	m_spriteFont = nullptr;

	delete m_audioEngine;
	m_audioEngine = nullptr;

	delete m_backgroundMusic;
	m_backgroundMusic = nullptr;

	if (m_gameState == EGameState::MENU)
	{
		ReleaseMenuModels();
	}
	else
	{
		ReleaseGameplayObjects();
	}
}

void Game::Initialise(MyD3D& d3d, Dispatcher& dispatcher)
{
	m_d3d = &d3d;

	Dispatcher::Command::voidintfunc f{ [this](int score) { return IncreaseScore(score); } };
	dispatcher.Register("IncreaseScore", Dispatcher::Command{ f });

	AUDIO_ENGINE_FLAGS eflags = AudioEngine_Default;
#ifdef _DEBUG
	eflags |= AudioEngine_Debug;
#endif
	m_audioEngine = new AudioEngine();

	Input::Get().Initialise();
	srand(static_cast<unsigned>(time(nullptr)));

	m_spriteBatch = new SpriteBatch(&m_d3d->GetDeviceCtx());
	assert(m_spriteBatch);

	m_spriteFont = new SpriteFont(&m_d3d->GetDevice(), L"../bin/fonts/agency_fb.spritefont");
	assert(m_spriteFont);

	m_backgroundMusic = new SoundEffect(m_audioEngine, L"../bin/sounds/background_music.wav");
	assert(m_backgroundMusic);
	m_bgMusicInstance = m_backgroundMusic->CreateInstance();
	assert(m_bgMusicInstance);
	m_bgMusicInstance->SetVolume(0.4f);
	m_bgMusicInstance->Play(true);

	LoadMainMenu();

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

void Game::LoadMenuModels()
{
	Model model;
	m_models.insert(m_models.begin(), ModelID::COUNT, model);

	Mesh& quadMesh{ BuildQuad(m_d3d->GetMeshManager()) };

	Mesh& zombieMesh{ m_d3d->GetMeshManager().CreateMesh("zombie") };
	zombieMesh.CreateFrom("../bin/meshes/zombie.fbx", *m_d3d);
	m_models[ModelID::ZOMBIE].Initialise(zombieMesh, Vector3::Zero, Vector3(1.5708f, 1.35f, 0.0f), Vector3::One * 0.5f);
	Material material{ m_models[ModelID::ZOMBIE].GetMesh().GetSubMesh(0).material };
	material.gfxData.specular = Vector4::Zero;
	m_models[ModelID::ZOMBIE].SetOverrideMat(&material);
	m_loadData.totalLoaded++;

	m_models[ModelID::FLOOR].Initialise(quadMesh, Vector3::Zero, Vector3::Zero, Vector3(7.5f, 1.0f, 7.5f));
	material = m_models[ModelID::FLOOR].GetMesh().GetSubMesh(0).material;
	material.gfxData.specular = Vector4::One * 0.05f;
	material.textureRV = m_d3d->GetTextureManager()->GetTexture("garage_floor_diff.png");
	material.texture = "garage_floor_diff.png";
	m_models[ModelID::FLOOR].SetOverrideMat(&material);
	m_loadData.totalLoaded++;

	m_models[ModelID::LEFT_WALL].Initialise(quadMesh, Vector3(7.5f, 5.0f, 0.0f), Vector3(PI * 0.5f, -PI * 0.5f, 0.0f), Vector3(7.5f, 1.0f, 5.0f));
	material.textureRV = m_d3d->GetTextureManager()->GetTexture("factory_wall_diff.png");
	material.texture = "factory_wall_diff.png";
	material.texTransform.scale = Vector2::One * 2.5f;
	material.gfxData.specular = Vector4(0.05f, 0.05f, 0.05f, 0.2f);
	m_models[ModelID::LEFT_WALL].SetOverrideMat(&material);
	m_loadData.totalLoaded++;

	m_models[ModelID::BACK_WALL].Initialise(quadMesh, Vector3(0.0f, 5.0f, 7.5f), Vector3(-PI * 0.5f, 0.0f, 0.0f), Vector3(7.5f, 1.0f, 5.0f));
	m_models[ModelID::BACK_WALL].SetOverrideMat(&material);
	m_loadData.totalLoaded++;

	m_d3d->GetFX().SetupDirectionalLight(0, true, Vector3(-0.7f, -0.7f, 0.7f), Vector3::One * 0.15f, Vector3::One * 0.25f, Vector3::One * 0.25f);
}

void Game::StartGame()
{
	m_gameState = EGameState::GAMEPLAY;
	m_zombieSpawner->SpawnZombie();
}

void Game::LoadGameplayObjects()
{
	m_hud = new HUD(*m_d3d, L"../bin/fonts/agency_fb.spritefont");
	assert(m_hud);

	m_splatPool = new Pool<Splat>(125, m_d3d->GetTextureManager()->GetTexture("splatter.dds"));
	assert(m_splatPool);

	m_upgradePool = new Pool<Upgrade>(5, m_d3d->GetTextureManager()->GetTexture(LuaHelper::Get().GetString("UpgradeTexture")));
	assert(m_upgradePool);

	m_bulletPool = new Pool<Bullet>(65, m_d3d->GetTextureManager()->GetTexture("bullet.dds"));
	assert(m_bulletPool);

	m_zombiePool = new Pool<Zombie>(75, m_d3d->GetTextureManager()->GetTexture("zombie.dds"));
	assert(m_zombiePool);

	m_zombieSpawner = new ZombieSpawner(*m_zombiePool);
	assert(m_zombieSpawner);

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

void Game::LoadMainMenu()
{
	m_loadData.totalToLoad = ModelID::COUNT;
	m_loadData.totalLoaded = 0;
	m_loadData.isRunning = true;
	m_loadData.loader = std::async(std::launch::async, &Game::LoadMenuModels, this);
}

void Game::ReleaseGameplayObjects()
{
	delete m_crosshair;
	m_crosshair = nullptr;
	delete m_player;
	m_player = nullptr;
	delete m_gun;
	m_gun = nullptr;
	delete m_muzzleFlash;
	m_muzzleFlash = nullptr;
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
	delete m_hud;
	m_hud = nullptr;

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

	ReleaseGameplayObjects();
	LoadMainMenu();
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

	m_audioEngine->Update();

	if (m_gameState != EGameState::GAME_OVER && (input.GetKeyboardTracker().pressed.Escape || input.GetGamepad()->IsPressed(XINPUT_GAMEPAD_BACK)))
	{
		PostQuitMessage(0);
	}

	switch (m_gameState)
	{
	case EGameState::MENU:
		if (m_loadData.isRunning)
		{
			if (!m_loadData.loader._Is_ready())
			{
				return;
			}
			m_loadData.loader.get();
			m_loadData.isRunning = false;
			return;
		}

		m_lightAngle += deltaTime * 2.5f;

		if (input.GetKeyboardTracker().pressed.Space || input.GetGamepad()->IsPressed(XINPUT_GAMEPAD_START))
		{
			for (auto& i : m_d3d->GetMeshManager().meshes)
			{
				delete i.second;
			}
			m_d3d->GetMeshManager().meshes.clear();

			ReleaseMenuModels();
			LoadGameplayObjects();
			StartGame();
		}

#ifdef _DEBUG
		if (input.GetKeyboardTracker().pressed.W)
		{
			m_cameraPosition.z += 2.5f;
		}
		else if (input.GetKeyboardTracker().pressed.S)
		{
			m_cameraPosition.z -= 2.5f;
		}
		if (input.GetKeyboardTracker().pressed.D)
		{
			m_cameraPosition.x += 2.5f;
		}
		else if (input.GetKeyboardTracker().pressed.A)
		{
			m_cameraPosition.x -= 2.5f;
		}
		if (input.GetKeyboardTracker().pressed.E)
		{
			m_cameraPosition.y += 2.5f;
		}
		else if (input.GetKeyboardTracker().pressed.Q)
		{
			m_cameraPosition.y -= 2.5f;
		}
#endif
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
		if (input.GetKeyboardTracker().pressed.Space || input.GetGamepad()->IsPressed(XINPUT_GAMEPAD_START))
		{
			Restart();
		}
		if (input.GetKeyboardTracker().pressed.Escape || input.GetGamepad()->IsPressed(XINPUT_GAMEPAD_BACK))
		{
			EndGameplay();
		}
		break;
	default:
		break;
	}
}

void Game::Render()
{
	if (m_gameState == EGameState::MENU)
	{
		if (m_loadData.isRunning)
		{
			if (!m_loadData.loader._Is_ready())
			{
				return;
			}
			m_loadData.loader.get();
			m_loadData.totalToLoad = 0;
			m_loadData.totalLoaded = 0;
			m_loadData.isRunning = false;
			return;
		}

		m_d3d->BeginRender(Vector4(0.39f, 0.58f, 0.93f, 1.0f));
		m_spriteBatch->Begin();

		RenderControlsText();

		m_d3d->GetFX().SetPerFrameConsts(m_d3d->GetDeviceCtx(), m_cameraPosition);

		CreateViewMatrix(m_d3d->GetFX().GetViewMatrix(), m_cameraPosition, Vector3::Up * 3.0f, Vector3::Up);
		CreateProjectionMatrix(m_d3d->GetFX().GetProjectionMatrix(), PI * 0.25f, m_winUtil.GetAspectRatio(), 1.0f, 1000.0f);
		Matrix worldMatrix{ Matrix::CreateRotationY(m_lightAngle) };
		m_d3d->GetFX().SetPerObjConsts(m_d3d->GetDeviceCtx(), worldMatrix);

		m_d3d->GetFX().SetupPointLight(1, true, Vector3(0.0f, 5.0f, -5.0f), Vector3::One * 0.1f, Vector3::One * 0.3f, Vector3::Zero, 25000.0f);

		Vector3 direction{ Vector3::Right };
		direction = direction.TransformNormal(direction, Matrix::CreateRotationY(m_lightAngle));
		for (unsigned i = 0; i < NUM_SPOTLIGHTS; i++)
		{
			m_d3d->GetFX().SetupSpotLight(i + 2, true, Vector3::Up * 7.5f, direction, Vector3(Utilities::GetRandomRange(0.1f, 0.9f), 0.0f, 0.0f),
				Vector3(0.01f, 0.01f, 0.01f), Vector3(0.01f, 0.01f, 0.01f), 50.0f, 0.05f, 0.15f, 0.45f);

			// Add an equal angle to direction based on the amount of lights
			direction = direction.TransformNormal(direction, Matrix::CreateRotationY(LuaHelper::Get().CallDeg2Rad(360.0f / NUM_SPOTLIGHTS)));
		}

		for (auto& model : m_models)
		{
			m_d3d->GetFX().Render(model);
		}

		m_spriteBatch->End();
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
		else
		{
			RenderControlsText();
		}

		m_hud->Render(m_spriteBatch);

		m_spriteBatch->End();
		m_d3d->EndRender();
	}
}

void Game::RenderControlsText()
{
	m_spriteFont->DrawString(m_spriteBatch, m_startText.c_str(), Vector2(m_winUtil.GetWindowSize().x * 0.25f, m_winUtil.GetWindowSize().y * 0.95f), Vector4::One, 0.0f, m_spriteFont->MeasureString(m_startText.c_str()) * 0.5f);
	m_spriteFont->DrawString(m_spriteBatch, m_quitText.c_str(), Vector2(m_winUtil.GetWindowSize().x * 0.75f, m_winUtil.GetWindowSize().y * 0.95f), Vector4::One, 0.0f, m_spriteFont->MeasureString(m_quitText.c_str()) * 0.5f);
}

void Game::ReleaseMenuModels()
{
	m_models.clear();
	m_models.shrink_to_fit();
}

void Game::CheckCollisions(int gameObjIndex, float deltaTime)
{
	for (size_t i = 0; i < m_gameObjects.size(); i++)
	{
		Unit* unitA{ dynamic_cast<Unit*>(m_gameObjects[gameObjIndex]) };
		assert(unitA);
		Unit* unitB{ dynamic_cast<Unit*>(m_gameObjects[i]) };

		if (!unitB || !unitA || !unitB->IsActive() || unitB == unitA)
		{
			continue;
		}

		// Bullets may require special handling due to their speed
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
	//m_score += amount * SCORE_MULTIPLIER;
	LuaHelper::Get().CallVoidVoidCfunc("IncreasePlayerScore");
}

void Game::DecreaseScore(float amount)
{
	m_score -= amount;
}

AudioEngine* Game::GetAudioEngine() const
{
	return m_audioEngine;
}
