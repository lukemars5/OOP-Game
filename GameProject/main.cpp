#include "Game.h"
#include "Input.h"
#include "TextureManager.h"

using namespace DirectX;
using namespace DirectX::SimpleMath;

//if ALT+ENTER or resize or drag window we might want do
//something like pause the game perhaps, but we definitely
//need to let D3D know what's happened (OnResize_Default).
void OnResize(int screenWidth, int screenHeight, MyD3D& d3d)
{
	d3d.OnResize_Default(screenWidth, screenHeight);
}

//messages come from windows all the time, should we respond to any specific ones?
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	Input::Get().HandleInput(msg, wParam, lParam);

	//default message handling (resize window, full screen, etc)
	return WinUtil::Get().DefaultMssgHandler(hwnd, msg, wParam, lParam);
}

//main entry point for the game
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE prevInstance, PSTR cmdLine, int showCmd)
{
	WinUtil& winUtil = WinUtil::Get();
	int w(1280), h(960);
	if (!winUtil.InitMainWindow(w, h, hInstance, "Window", MainWndProc, true))
	{
		assert(false);
	}

	MyD3D d3d;
	if (!d3d.InitDirect3D(OnResize))
	{
		assert(false);
	}

	winUtil.Initialise(d3d);

	// No need to cache any singletons because this code is only run once
	TextureManager::Get().LoadTextures(d3d);
#ifdef _DEBUG
	TextureManager::Get().ListTextures();
#endif

	Game::Get().Initialise(d3d);
	Game::Get().Start();

#ifdef _DEBUG
	d3d.ReleaseD3D(true);
#else
	d3d.ReleaseD3D(false);
#endif
	return 0;
}