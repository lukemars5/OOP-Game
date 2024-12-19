#pragma once

#include <Windows.h>
#include <Xinput.h>
#include <Mouse.h>
#include <Keyboard.h>
#include <SimpleMath.h>

// Only need 1 gamepad for this game, no more
class Gamepad
{
public:
	Gamepad(int controllerIndex);

	bool Update();

	bool RightTriggerPressed();
	bool RightTriggerHeld() const;
	DirectX::SimpleMath::Vector2 GetLeftStick() const;
	DirectX::SimpleMath::Vector2 GetRightStick() const;

	bool CheckConnection();
	bool IsPressed(WORD button) const;

private:
	const DirectX::SimpleMath::Vector2 DEADZONE{ DirectX::SimpleMath::Vector2::One * 0.15f };

	int m_controllerIndex{ -1 };
	float m_leftTrigger{};
	float m_rightTrigger{};
	DirectX::SimpleMath::Vector2 m_leftStick{};
	DirectX::SimpleMath::Vector2 m_rightStick{};
	DirectX::SimpleMath::Vector2 m_leftThumbstick{};
	DirectX::SimpleMath::Vector2 m_rightThumbstick{};
	XINPUT_STATE m_state{};

	bool m_rightTriggerPressed{ false };
};

class Input
{
public:
	Input(Input const&) = delete;
	void operator=(Input const&) = delete;
	~Input();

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
	Gamepad* GetGamepad() const;

private:
	Input() = default;

	std::unique_ptr<DirectX::Keyboard> m_keyboard;
	DirectX::Keyboard::KeyboardStateTracker m_keyboardTracker;
	std::unique_ptr<DirectX::Mouse> m_mouse;
	DirectX::Mouse::ButtonStateTracker m_mouseTracker;
	Gamepad* m_gamepad{ nullptr };
};
