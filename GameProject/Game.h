#pragma once
#include <vector>
#include "SpriteBatch.h"
#include "WindowUtils.h"
#include "Player.h"
#include "Object.h"
#include "MuzzleFlash.h"
#include "Gun.h"
#include "Crosshair.h"
#include "Pool.h"
#include "Zombie.h"
#include "ZombieSpawner.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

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

	void Initialise(MyD3D& d3d);
	void Start();
	void Update(float deltaTime);
	void Render(float deltaTime);
	void CheckCollisions(int objectIndex);
	void AddObject(Object* object) { m_objects.emplace_back(object); }
	void SetCrosshairOffset(const Vector2& offset);
	Vector2 GetPlayerPosition() { return m_player->GetPosition(); }

private:
	Game() : m_d3d(nullptr) {}

	WinUtil& m_winUtil{ WinUtil::Get() };
	MyD3D* m_d3d;

	float deltaTime{};
	Vector2 m_currentScreenSize{};

	SpriteBatch* m_spriteBatch{ nullptr };
	MuzzleFlash* m_muzzleFlash{ nullptr };
	Gun* m_gun{ nullptr };
	Player* m_player{ nullptr };
	Crosshair* m_crosshair{ nullptr };

	std::vector<Object*> m_objects;
	ZombieSpawner* m_zombieSpawner{ nullptr };
	Pool<Bullet>* m_bulletPool{ nullptr };
	Pool<Zombie>* m_zombiePool{ nullptr };
};