#pragma once
#include <Windows.h>
#include <Mouse.h>
#include <Keyboard.h>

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
	DirectX::Keyboard::State GetKeyboardState() const { return m_keyboard->GetState(); }
	DirectX::Mouse::State GetMouseState() const { return m_mouse->GetState(); }

private:
	Input() = default;

	std::unique_ptr<DirectX::Keyboard> m_keyboard;
	std::unique_ptr<DirectX::Mouse> m_mouse;
};
