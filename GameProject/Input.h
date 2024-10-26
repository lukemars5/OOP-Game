#pragma once
#include <Windows.h>
#include <Mouse.h>
#include <Keyboard.h>

using namespace DirectX;

class Input
{
public:
	Input(Input const&) = delete;
	void operator=(Input const&) = delete;

	static Input& Get()
	{
		static Input instance;
		return instance;
	}

	void Initialise();
	void Update();
	void HandleInput(UINT message, WPARAM wParam, LPARAM lParam);
	Keyboard::State GetKeyboardState() const { return m_keyboard->GetState(); }
	Keyboard::KeyboardStateTracker GetKeyboardTracker() const { return m_keyboardTracker; }
	Mouse::State GetMouseState() const { return m_mouse->GetState(); }
	Mouse::ButtonStateTracker GetMouseTracker() const { return m_mouseTracker; }

private:
	Input() = default;

	std::unique_ptr<Keyboard> m_keyboard;
	Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<Mouse> m_mouse;
	Mouse::ButtonStateTracker m_mouseTracker;
};
