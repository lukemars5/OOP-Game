#pragma once
#include "SpriteBatch.h"
#include "WindowUtils.h"
#include "Player.h"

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
	void Update(const float& deltaTime);
	void Render(float deltaTime);

private:
	Game() : m_d3d(nullptr) {}

	WinUtil& m_winUtil{ WinUtil::Get() };
	MyD3D* m_d3d;

	float deltaTime{};
	Vector2 m_currentScreenSize{};

	SpriteBatch* m_spriteBatch{ nullptr };
	Player* m_player{ nullptr };
};