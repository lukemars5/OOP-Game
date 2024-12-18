#pragma once

#include <Windows.h>
#include <Mouse.h>
#include <Keyboard.h>
#include <SimpleMath.h>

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

	DirectX::Mouse::State GetMouseState() const { return m_mouse->GetState(); }
	DirectX::Keyboard::State GetKeyboardState() const { return m_keyboard->GetState(); }
	DirectX::Mouse::ButtonStateTracker GetMouseTracker() const { return m_mouseTracker; }
	DirectX::Keyboard::KeyboardStateTracker GetKeyboardTracker() const { return m_keyboardTracker; }
	DirectX::SimpleMath::Vector2 GetMousePosition() const { return DirectX::SimpleMath::Vector2(static_cast<float>(m_mouse->GetState().x), static_cast<float>(m_mouse->GetState().y)); }

private:
	Input() = default;

	std::unique_ptr<DirectX::Keyboard> m_keyboard;
	DirectX::Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<DirectX::Mouse> m_mouse;
	DirectX::Mouse::ButtonStateTracker m_mouseTracker;
};
