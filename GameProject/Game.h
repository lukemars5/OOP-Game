#pragma once

#include <vector>
#include <future>
#include <string>
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include <SimpleMath.h>
#include <Audio.h>

#include "WindowUtils.h"
#include "Player.h"
#include "GameObject.h"
#include "MuzzleFlash.h"
#include "Gun.h"
#include "Crosshair.h"
#include "Pool.h"
#include "Zombie.h"
#include "ZombieSpawner.h"
#include "Splat.h"
#include "HUD.h"
#include "Upgrade.h"
#include "Model.h"
#include "LuaHelper.h"

enum class EGameState
{
	MENU,
	GAMEPLAY,
	GAME_OVER,
};

class Game
{
public:
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;
	~Game();

	static Game& Get()
	{
		static Game instance;
		return instance;
	}

	void Initialise(MyD3D& d3d, Dispatcher& dispatcher);
	void GameOver();
	void AddObject(GameObject* gameObject) { m_gameObjects.emplace_back(gameObject); }
	// Handles whether to spawn an upgrade or not. Called when a zombie dies.
	void HandleZombieDeath(const DirectX::SimpleMath::Vector2& position);

	void SpawnSplat(const DirectX::SimpleMath::Vector2& position, float rotation);
	void SetCrosshairOffset(const DirectX::SimpleMath::Vector2& offset);
	void IncreaseScore(float amount);
	void DecreaseScore(float amount);

	DirectX::SimpleMath::Vector2 GetPlayerPosition() const { return m_player->GetPosition(); }
	Player* GetPlayer() const { return m_player; }
	float GetScore() const { return m_score; }
	HUD* GetHUD() const { return m_hud; }
	DirectX::AudioEngine* GetAudioEngine() const;

private:
	static constexpr unsigned NUM_SPOTLIGHTS{ 3u };

	Game() : m_d3d(nullptr) {}

	void Update(float deltaTime);
	void Render();
	void CheckCollisions(int objectIndex, float deltaTime);

	void LoadMainMenu();
	void LoadMenuModels();
	void LoadGameplayObjects();
	void StartGame();
	void EndGameplay();
	void RenderControlsText();
	void ReleaseMenuModels();
	void ReleaseGameplayObjects();
	void Restart();

	struct LoadData
	{
		unsigned totalToLoad{};
		unsigned totalLoaded{};
		bool isRunning{};
		std::future<void> loader;
	};

	LoadData m_loadData;
	enum ModelID { ZOMBIE, LEFT_WALL, BACK_WALL, FLOOR, COUNT, };
	std::vector<Model> m_models;
	DirectX::SimpleMath::Vector3 m_cameraPosition{ -2.5f, 4.5f, -10.0f };
	float m_lightAngle{ 0.0f };

	const std::string m_startText{ "Press Space or Gamepad Start to Start" };
	const std::string m_quitText{ "Press Escape or Gamepad Back to Quit" };

	float m_score{};

	WinUtil& m_winUtil{ WinUtil::Get() };
	MyD3D* m_d3d;
	DirectX::AudioEngine* m_audioEngine{ nullptr };

	Dispatcher m_dispatcher;

	DirectX::DX11::SpriteBatch* m_spriteBatch{ nullptr };
	DirectX::DX11::SpriteFont* m_spriteFont{ nullptr };
	MuzzleFlash* m_muzzleFlash{ nullptr };
	Gun* m_gun{ nullptr };
	Player* m_player{ nullptr };
	Crosshair* m_crosshair{ nullptr };
	DirectX::SoundEffect* m_backgroundMusic{ nullptr };
	std::unique_ptr<DirectX::SoundEffectInstance> m_bgMusicInstance{ nullptr };

	std::vector<GameObject*> m_gameObjects;
	ZombieSpawner* m_zombieSpawner{ nullptr };
	Pool<Bullet>* m_bulletPool{ nullptr };
	Pool<Zombie>* m_zombiePool{ nullptr };
	Pool<Splat>* m_splatPool{ nullptr };
	Pool<Upgrade>* m_upgradePool{ nullptr };
	HUD* m_hud{ nullptr };
	EGameState m_gameState{ EGameState::MENU };
};
