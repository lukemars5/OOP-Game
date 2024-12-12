#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <sstream>
#include <assert.h>
#include <SimpleMath.h>

class MyD3D;

// Manage the Microsoft Windows side of the game app
class WinUtil
{
public:
	WinUtil(WinUtil const&) = delete;
	void operator=(WinUtil const&) = delete;

	static WinUtil& Get()
	{
		static WinUtil instance;
		return instance;
	}

	bool InitMainWindow(int width, int height, HINSTANCE hInstance, const std::string& appName, WNDPROC mssgHandler, bool centred = true);
	void SetD3D(MyD3D& d3d);

	/// <summary>Call this before your Update/Render, and only call Update/Render if the bool canUpdateRender is true.</summary>
	/// <param name="canUpdateRender"></param>
	/// <returns>false if Windows asks us to quit</returns>
	bool BeginLoop(bool& canUpdateRender) const;

	/// <summary>Call this after your Update/Render</summary>
	/// <param name="canUpdateRender"></param>
	/// <returns>the delta time in seconds</returns>
	float EndLoop(bool didUpdateRender) const;

	// Handle messages from Windows
	LRESULT DefaultMssgHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

	MyD3D& GetD3D() const;
	HINSTANCE GetAppInstance() const;
	HWND GetMainWnd() const;
	float GetAspectRatio() const;
	int GetClientWidth() const;
	int GetClientHeight() const;
	DirectX::SimpleMath::Vector2 GetWindowSize() const;

private:
	struct WinData
	{
		//all windows apps have these handles
		HINSTANCE hAppInst = 0;
		HWND hMainWnd = 0;
		bool appPaused = false;
		bool minimized = false;
		bool maximized = false;
		bool resizing = false;
		std::string mainWndCaption;
		int clientWidth{};
		int clientHeight{};
		const int minClientWidth = 200;
		const int minClientHeight = 200;
	};
	WinData m_winData;
	MyD3D* m_d3d{ nullptr };

	WinUtil() {}
};
