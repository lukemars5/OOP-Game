#include "Input.h"
#include "WindowUtils.h"
#include <Mouse.h>
#include <Keyboard.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

Input::~Input()
{
	delete m_gamepad;
	m_gamepad = nullptr;
}

void Input::Initialise()
{
	m_keyboard = std::make_unique<DirectX::Keyboard>();
	m_mouse = std::make_unique<DirectX::Mouse>();
	m_mouse->SetWindow(WinUtil::Get().GetMainWnd());
	m_gamepad = new Gamepad(0);
}

void Input::Update()
{
	auto kb = m_keyboard->GetState();
	m_keyboardTracker.Update(kb);

	auto mouse = m_mouse->GetState();
	m_mouseTracker.Update(mouse);

	if (m_gamepad->CheckConnection())
	{
		m_gamepad->Update();
	}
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

Gamepad* Input::GetGamepad() const
{
	return m_gamepad;
}

Gamepad::Gamepad(int controllerIndex) : m_controllerIndex(controllerIndex) {}

bool Gamepad::Update()
{
	if (m_controllerIndex == -1)
	{
		CheckConnection();
	}


	ZeroMemory(&m_state, sizeof(XINPUT_STATE));
	if (XInputGetState(m_controllerIndex, &m_state) != ERROR_SUCCESS)
	{
		m_controllerIndex = -1;
		return false;
	}

	float normLX = fmaxf(-1, (float)m_state.Gamepad.sThumbLX / 32767);
	float normLY = fmaxf(-1, (float)m_state.Gamepad.sThumbLY / 32767);

	m_leftStick.x = (abs(normLX) < DEADZONE.x ? 0.0f : (abs(normLX) - DEADZONE.x) * (normLX / abs(normLX)));
	m_leftStick.y = (abs(normLY) < DEADZONE.y ? 0.0f : (abs(normLY) - DEADZONE.y) * (normLY / abs(normLY)));

	float normRX = fmaxf(-1, (float)m_state.Gamepad.sThumbRX / 32767);
	float normRY = fmaxf(-1, (float)m_state.Gamepad.sThumbRY / 32767);

	m_rightStick.x = (abs(normRX) < DEADZONE.x ? 0.0f : (abs(normRX) - DEADZONE.x) * (normRX / abs(normRX)));
	m_rightStick.y = (abs(normRY) < DEADZONE.y ? 0.0f : (abs(normRY) - DEADZONE.y) * (normRY / abs(normRY)));

	if (DEADZONE.x > 0)
	{
		m_leftStick.x *= 1 / (1 - DEADZONE.x);
		m_rightStick.x *= 1 / (1 - DEADZONE.x);
	}
	if (DEADZONE.y > 0)
	{
		m_leftStick.y *= 1 / (1 - DEADZONE.y);
		m_rightStick.y *= 1 / (1 - DEADZONE.y);
	}

	m_rightTrigger = (float)m_state.Gamepad.bRightTrigger / 255;

	return true;
}

bool Gamepad::RightTriggerPressed()
{
	if (m_rightTriggerPressed)
	{
		if (m_state.Gamepad.bRightTrigger == 0)
		{
			m_rightTriggerPressed = false;
		}
		return false;
	}

	m_rightTriggerPressed = m_state.Gamepad.bRightTrigger > 0;
	return m_rightTriggerPressed;
}

bool Gamepad::RightTriggerHeld() const
{
	return m_state.Gamepad.bRightTrigger > 0;
}

DirectX::SimpleMath::Vector2 Gamepad::GetLeftStick() const
{
	return m_leftStick;
}

DirectX::SimpleMath::Vector2 Gamepad::GetRightStick() const
{
	return m_rightStick;
}

int Gamepad::GetPort() const
{
	return m_controllerIndex + 1;
}

bool Gamepad::CheckConnection()
{
	int controllerIndex = -1;

	for (DWORD i = 0; i < XUSER_MAX_COUNT && controllerIndex == -1; i++)
	{
		XINPUT_STATE state;
		ZeroMemory(&state, sizeof(XINPUT_STATE));

		if (XInputGetState(i, &state) == ERROR_SUCCESS)
		{
			controllerIndex = i;
		}
	}

	m_controllerIndex = controllerIndex;
	return controllerIndex != -1;
}

bool Gamepad::IsPressed(WORD button) const
{
	return (m_state.Gamepad.wButtons & button) != 0;
}
