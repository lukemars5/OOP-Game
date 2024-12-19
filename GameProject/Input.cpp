#include "Input.h"
#include "WindowUtils.h"
#include <Mouse.h>
#include <Keyboard.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

void Input::Initialise()
{
	m_keyboard = std::make_unique<DirectX::Keyboard>();
	m_mouse = std::make_unique<DirectX::Mouse>();
	m_mouse->SetWindow(WinUtil::Get().GetMainWnd());
}

void Input::Update()
{
	auto kb = m_keyboard->GetState();
	m_keyboardTracker.Update(kb);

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
		SetFocus(WinUtil::Get().GetMainWnd());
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

void Input::SetMouseVisible(bool visible)
{
	m_mouse->SetVisible(visible);
}

Mouse::State Input::GetMouseState() const
{
	return m_mouse->GetState();
}

Keyboard::State Input::GetKeyboardState() const
{
	return m_keyboard->GetState();
}

Mouse::ButtonStateTracker Input::GetMouseTracker() const
{
	return m_mouseTracker;
}

Keyboard::KeyboardStateTracker Input::GetKeyboardTracker() const
{
	return m_keyboardTracker;
}

Vector2 Input::GetMousePosition() const
{
	return Vector2(static_cast<float>(m_mouse->GetState().x), static_cast<float>(m_mouse->GetState().y));
}
