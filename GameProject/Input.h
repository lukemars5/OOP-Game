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
	
	void SetMouseVisible(bool visible) { m_mouse->SetVisible(visible); }

	Mouse::State GetMouseState() const { return m_mouse->GetState(); }
	Keyboard::State GetKeyboardState() const { return m_keyboard->GetState(); }
	Mouse::ButtonStateTracker GetMouseTracker() const { return m_mouseTracker; }
	Keyboard::KeyboardStateTracker GetKeyboardTracker() const { return m_keyboardTracker; }
	Vector2 GetMousePosition() const { return Vector2(static_cast<float>(m_mouse->GetState().x), static_cast<float>(m_mouse->GetState().y)); }

private:
	Input() = default;

	std::unique_ptr<Keyboard> m_keyboard;
	Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<Mouse> m_mouse;
	Mouse::ButtonStateTracker m_mouseTracker;
};
