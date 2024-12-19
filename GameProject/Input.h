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
	
	void SetMouseVisible(bool visible);

	DirectX::Mouse::State GetMouseState() const;
	DirectX::Keyboard::State GetKeyboardState() const;
	DirectX::Mouse::ButtonStateTracker GetMouseTracker() const;
	DirectX::Keyboard::KeyboardStateTracker GetKeyboardTracker() const;
	DirectX::SimpleMath::Vector2 GetMousePosition() const;

private:
	Input() = default;

	std::unique_ptr<DirectX::Keyboard> m_keyboard;
	DirectX::Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<DirectX::Mouse> m_mouse;
	DirectX::Mouse::ButtonStateTracker m_mouseTracker;
};
