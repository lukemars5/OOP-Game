#pragma once
#include <Windows.h>
#include <Mouse.h>
#include <Keyboard.h>
#include <SimpleMath.h>

using namespace DirectX;
using namespace DirectX::SimpleMath;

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
	
	// Mouse
	Mouse::State GetMouseState() const { return m_mouse->GetState(); }
	Mouse::ButtonStateTracker GetMouseTracker() const { return m_mouseTracker; }
	Vector2 GetMousePosition() const { return Vector2(static_cast<float>(m_mouse->GetState().x), static_cast<float>(m_mouse->GetState().y)); }
	void SetMouseVisible(bool visible) { m_mouse->SetVisible(visible); }

	// Keyboard
	Keyboard::State GetKeyboardState() const { return m_keyboard->GetState(); }
	Keyboard::KeyboardStateTracker GetKeyboardTracker() const { return m_keyboardTracker; }

private:
	Input() = default;

	std::unique_ptr<Keyboard> m_keyboard;
	Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<Mouse> m_mouse;
	Mouse::ButtonStateTracker m_mouseTracker;
};
