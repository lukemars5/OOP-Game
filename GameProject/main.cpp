#include "Game.h"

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
	//do something game specific here
	switch (msg)
	{
		// Respond to a keyboard event.
	case WM_CHAR:
		switch (wParam)
		{
		case 27: // Escape key ASCII
		case 'q':
		case 'Q':
			PostQuitMessage(0);
			return 0;
		}
	}

	//default message handling (resize window, full screen, etc)
	return WinUtil::Get().DefaultMssgHandler(hwnd, msg, wParam, lParam);
}

//main entry point for the game
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE prevInstance, PSTR cmdLine, int showCmd)
{
	WinUtil& winUtil = WinUtil::Get();
	int w(1024), h(768);
	if (!winUtil.InitMainWindow(w, h, hInstance, "Window", MainWndProc, true))
	{
		assert(false);
	}

	MyD3D d3d;
	if (!d3d.InitDirect3D(OnResize))
	{
		assert(false);
	}

	winUtil.SetD3D(d3d);

	Game game{ d3d };
	game.Start();

#ifdef _DEBUG
	d3d.ReleaseD3D(true);
#else
	d3d.ReleaseD3D(false);
#endif
	return 0;
}