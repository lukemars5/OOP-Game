#include "Game.h"
#include "WICTextureLoader.h"

//using namespace DirectX::SimpleMath;

Game::Game(MyD3D& d3d) : m_d3d(d3d)
{
	m_currentScreenSize = Vector2(m_winUtil.GetData().clientWidth, m_winUtil.GetData().clientHeight);

	m_spriteBatch = new SpriteBatch(&d3d.GetDeviceCtx());
	assert(m_spriteBatch);
}

Game::~Game()
{
	delete m_spriteBatch;
	m_spriteBatch = nullptr;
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

}

void Game::Render(float deltaTime)
{
	m_d3d.BeginRender(Vector4(0, 0, 0, 0));
	m_spriteBatch->Begin();



	m_spriteBatch->End();
	m_d3d.EndRender();
}

ID3D11ShaderResourceView* Game::LoadTexture(MyD3D& d3d, const std::wstring& filename)
{
	DDS_ALPHA_MODE alpha{};
	ID3D11ShaderResourceView* texture{ nullptr };
	if (CreateDDSTextureFromFile(&d3d.GetDevice(), filename.c_str(), nullptr, &texture, 0U, &alpha) != S_OK)
	{
		WDBOUT(L"Failed to load " << filename << '\n');
		assert(false);
	}

	return texture;
}

