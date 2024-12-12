#include <cassert>
#include <SimpleMath.h>

#include "WindowUtils.h"
#include "D3D.h"
#include "D3DUtil.h"

LRESULT WinUtil::DefaultMssgHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
		// WM_ACTIVATE is sent when the window is activated or deactivated.  
		// We pause the game when the window is deactivated and unpause it 
		// when it becomes active.  
	case WM_ACTIVATE:
		if (LOWORD(wParam) == WA_INACTIVE)
		{
			m_winData.appPaused = true;
		}
		else
		{
			m_winData.appPaused = false;
		}
		return 0;

		// WM_SIZE is sent when the user resizes the window.  
	case WM_SIZE:
		// Save the new client area dimensions.
		m_winData.clientWidth = LOWORD(lParam);
		m_winData.clientHeight = HIWORD(lParam);
		if (m_d3d && m_d3d->GetDeviceReady())
		{
			if (wParam == SIZE_MINIMIZED)
			{
				m_winData.appPaused = true;
				m_winData.minimized = true;
				m_winData.maximized = false;
			}
			else if (wParam == SIZE_MAXIMIZED)
			{
				m_winData.appPaused = false;
				m_winData.minimized = false;
				m_winData.maximized = true;
				m_d3d->OnResize(m_winData.clientWidth, m_winData.clientHeight, *m_d3d);
			}
			else if (wParam == SIZE_RESTORED)
			{

				// Restoring from minimized state?
				if (m_winData.minimized)
				{
					m_winData.appPaused = false;
					m_winData.minimized = false;
					m_d3d->OnResize(m_winData.clientWidth, m_winData.clientHeight, *m_d3d);
				}

				// Restoring from maximized state?
				else if (m_winData.maximized)
				{
					m_winData.appPaused = false;
					m_winData.maximized = false;
					m_d3d->OnResize(m_winData.clientWidth, m_winData.clientHeight, *m_d3d);
				}
				else if (m_winData.resizing)
				{
					// If user is dragging the resize bars, we do not resize 
					// the buffers here because as the user continuously 
					// drags the resize bars, a stream of WM_SIZE messages are
					// sent to the window, and it would be pointless (and slow)
					// to resize for each WM_SIZE message received from dragging
					// the resize bars.  So instead, we reset after the user is 
					// done resizing the window and releases the resize bars, which 
					// sends a WM_EXITSIZEMOVE message.
				}
				else // API call such as SetWindowPos or mSwapChain->SetFullscreenState.
				{
					m_d3d->OnResize(m_winData.clientWidth, m_winData.clientHeight, *m_d3d);
				}
			}
		}
		return 0;

		// WM_EXITSIZEMOVE is sent when the user grabs the resize bars.
	case WM_ENTERSIZEMOVE:
		m_winData.appPaused = true;
		m_winData.resizing = true;
		return 0;

		// WM_EXITSIZEMOVE is sent when the user releases the resize bars.
		// Here we reset everything based on the new window dimensions.
	case WM_EXITSIZEMOVE:
		m_winData.appPaused = false;
		m_winData.resizing = false;
		if (m_d3d)
			m_d3d->OnResize(m_winData.clientWidth, m_winData.clientHeight, *m_d3d);
		return 0;

		// WM_DESTROY is sent when the window is being destroyed.
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;

		// The WM_MENUCHAR message is sent when a menu is active and the user presses 
		// a key that does not correspond to any mnemonic or accelerator key. 
	case WM_MENUCHAR:
		// Don't beep when we alt-enter.
		return MAKELRESULT(0, MNC_CLOSE);

		// Catch this message so to prevent the window from becoming too small.
	case WM_GETMINMAXINFO:
		((MINMAXINFO*)lParam)->ptMinTrackSize.x = m_winData.minClientWidth;
		((MINMAXINFO*)lParam)->ptMinTrackSize.y = m_winData.minClientHeight;
		return 0;

	}

	return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool WinUtil::InitMainWindow(int width, int height, HINSTANCE hInstance, const std::string& appName, WNDPROC mssgHandler, bool centred)
{
	// Enable run-time memory check for debug builds.
#if defined(DEBUG) | defined(_DEBUG)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	assert(mssgHandler);
	m_winData.mainWndCaption = appName;
	m_winData.hAppInst = hInstance;
	m_winData.clientWidth = width;
	m_winData.clientHeight = height;

	WNDCLASS wc;
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = mssgHandler;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = m_winData.hAppInst;
	wc.hIcon = LoadIcon(0, IDI_APPLICATION);
	wc.hCursor = LoadCursor(0, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
	wc.lpszMenuName = 0;
	wc.lpszClassName = "D3DWndClassName";

	if (!RegisterClass(&wc))
	{
		MessageBox(0, "RegisterClass Failed.", 0, 0);
		return false;
	}

	// Compute window rectangle dimensions based on requested client area dimensions.
	RECT R = { 0, 0, m_winData.clientWidth, m_winData.clientHeight };
	AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, false);
	int w = R.right - R.left;
	int h = R.bottom - R.top;

	int offsetX = CW_USEDEFAULT, offsetY = CW_USEDEFAULT;
	if (centred)
	{
		offsetY = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
		offsetX = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
	}
	m_winData.hMainWnd = CreateWindow("D3DWndClassName", m_winData.mainWndCaption.c_str(),
		WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, offsetX, offsetY, w, h, 0, 0, m_winData.hAppInst, 0);
	if (!m_winData.hMainWnd)
	{
		MessageBox(0, "CreateWindow Failed.", 0, 0);
		return false;
	}

	ShowWindow(m_winData.hMainWnd, SW_SHOW);
	UpdateWindow(m_winData.hMainWnd);

	return true;
}

void WinUtil::SetD3D(MyD3D& d3d)
{
	assert(m_d3d == nullptr);
	m_d3d = &d3d;
}

bool WinUtil::BeginLoop(bool& canUpdateRender) const
{
	MSG msg = { 0 };
	canUpdateRender = false;

	// If there are Window messages then process all of them.
	// A single if loop won't process all of the messages and
	// will "cancel" any other messages that are waiting.
	while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
		if (msg.message == WM_QUIT)
		{
			return false;
		}
	}

	if (!m_winData.appPaused)
	{
		canUpdateRender = true;
	}

	return true;
}

float WinUtil::EndLoop(bool didUpdateRender) const
{
	if (!didUpdateRender)
		return 0;
	float deltaTime = 0;
	if (!m_winData.appPaused)
	{
		__int64 countsPerSec;
		QueryPerformanceFrequency((LARGE_INTEGER*)&countsPerSec);
		double secondsPerCount = 1.0 / (double)countsPerSec;
		__int64 time2;
		QueryPerformanceCounter((LARGE_INTEGER*)&time2);
		static __int64 sTime1 = time2;
		deltaTime = (float)((time2 - sTime1) * secondsPerCount);
		AddSecToClock(deltaTime);
		sTime1 = time2;
	}
	else
	{
		Sleep(100);
	}
	return deltaTime;
}

MyD3D& WinUtil::GetD3D() const
{
	assert(m_d3d);
	return *m_d3d;
}

HINSTANCE WinUtil::GetAppInstance() const
{
	return m_winData.hAppInst;
}
HWND WinUtil::GetMainWnd() const
{
	return m_winData.hMainWnd;
}
float WinUtil::GetAspectRatio() const
{
	return static_cast<float>(m_winData.clientWidth) / static_cast<float>(m_winData.clientHeight);
}

int WinUtil::GetClientWidth() const
{
	return m_winData.clientWidth;
}
int WinUtil::GetClientHeight() const
{
	return m_winData.clientHeight;
}

DirectX::SimpleMath::Vector2 WinUtil::GetWindowSize() const
{
	return DirectX::SimpleMath::Vector2(static_cast<float>(m_winData.clientWidth), static_cast<float>(m_winData.clientHeight));
}
