#include "Input.h"
#include "D3DUtil.h"
#include "WindowUtils.h"
#include "WinUser.h"

using namespace DirectX;

void Input::Initialise()
{
	m_keyboard = std::make_unique<DirectX::Keyboard>();
	m_mouse = std::make_unique<DirectX::Mouse>();
	m_mouse->SetWindow(WinUtil::Get().GetData().hMainWnd);
}

void Input::Update()
{
	auto kb = m_keyboard->GetState();
	m_keyboardTracker.Update(kb);

	if (kb.Escape)
	{
		PostQuitMessage(0);

	}
	auto mouse = m_mouse->GetState();
	m_mouseTracker.Update(mouse);
}

void Input::HandleInput(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_ACTIVATEAPP:
		Keyboard::ProcessMessage(message, wParam, lParam);
		Mouse::ProcessMessage(message, wParam, lParam);
		break;
	case WM_MOUSEACTIVATE:
		SetFocus(WinUtil::Get().GetData().hMainWnd);
		break;
	case WM_ACTIVATE:
	case WM_INPUT:
	case WM_MOUSEMOVE:
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
	case WM_MBUTTONDOWN:
	case WM_MBUTTONUP:
	case WM_MOUSEWHEEL:
	case WM_XBUTTONDOWN:
	case WM_XBUTTONUP:
	case WM_MOUSEHOVER:
		Mouse::ProcessMessage(message, wParam, lParam);
		break;
	case WM_KEYDOWN:
	case WM_KEYUP:
	case WM_SYSKEYUP:
		Keyboard::ProcessMessage(message, wParam, lParam);
		break;
	}
}
