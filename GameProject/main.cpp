#include <cassert>
#include <SimpleMath.h>

#include "WindowUtils.h"
#include "D3D.h"
#include "Game.h"
#include "Input.h"
#include "LuaHelper.h"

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
	Vector2 windowSize{ LuaHelper::Get().GetVector2Int("WindowSize") };
	if (!winUtil.InitMainWindow(windowSize.x, windowSize.y, hInstance, "Window", MainWndProc, true))
	{
		assert(false);
	}

	MyD3D d3d;
	if (!d3d.InitDirect3D())
	{
		assert(false);
	}

	winUtil.SetD3D(d3d);

	Dispatcher dispatcher;
	dispatcher.Init(LuaHelper::Get().GetState());
	Game::Get().Initialise(d3d, dispatcher);

#ifdef _DEBUG
	d3d.ReleaseD3D(true);
#else
	d3d.ReleaseD3D(false);
#endif
	return 0;
}