#pragma once

#include <d3d11.h>
#include <string>
#include <SimpleMath.h>

#include "TextureManager.h"

class TextureManager;

// Wrap up DirectX11 - the minimum bits we need to render
class MyD3D
{
public:
	MyD3D() = default;

	//main start up function
	bool InitDirect3D();

	//default minimum behaviour when ALT+ENTER or drag or resize
	//parameters are new width and height of window
	void OnResize_Default(int clientWidth, int clientHeight);

	//main shutdown function, don't forget to call it
	//extraReporting gives a bit more information about any objects
	//that we haven't released properly
	void ReleaseD3D(bool extraReporting = true);

	//don't display anything unless it's between a BeginRender() and an EndRender()
	//there should only be ONE of each in your program
	void BeginRender(const DirectX::SimpleMath::Vector4& colour);
	void EndRender();

	//is everything setup OK?
	bool GetDeviceReady() const
	{
		return m_d3dDevice != nullptr;
	}
	ID3D11Device& GetDevice()
	{
		assert(GetDeviceReady());
		return *m_d3dDevice;
	}
	ID3D11DeviceContext& GetDeviceCtx()
	{
		assert(GetDeviceReady());
		return *m_d3dImmediateContext;
	}
	//see m_onResize
	void OnResize(int sw, int sh, MyD3D& d3d)
	{
		if (m_onResize)
		{
			m_onResize(sw, sh, d3d);
		}
		else
		{
			OnResize_Default(sw, sh);
		}
	}
	const std::wstring& GetGPUDesc() const
	{
		return m_gpuDesc;
	}

	TextureManager* GetTextureManager();

private:
	TextureManager* m_textureManager{ nullptr };

	//what type of gpu have we got - hopefully a hardware one
	D3D_DRIVER_TYPE m_d3dDriverType = D3D_DRIVER_TYPE_UNKNOWN;
	//texture multisampling quality level supported
	UINT m_4xMsaaQuality = 0;
	//depth buffer for sorting pixels by distance from camera
	ID3D11Texture2D* m_depthStencilBuffer = nullptr;
	bool m_enable4xMsaa = true;
	//running in a window?
	bool m_windowed = false;
	//main handle used to create resources and access D3D
	ID3D11Device* m_d3dDevice = nullptr;
	//a handle off the device we can use to give rendering commands
	ID3D11DeviceContext* m_d3dImmediateContext = nullptr;
	//a number of surfaces we can render onto and then display
	IDXGISwapChain* m_swapChain = nullptr;
	//when we render things, where do the go?
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	//when rendering we can test the depth of pixels, usually so we
	//avoid rendering anything that is behind something else
	ID3D11DepthStencilView* m_depthStencilView = nullptr;
	//position, height, width, min+max depth of the view we are rendering
	D3D11_VIEWPORT m_screenViewport;
	//a function to call when we ALT+ENTER or drag the window
	//two parameters are width/height of the new window and this
	void(*m_onResize)(int, int, MyD3D&) = nullptr;
	//gpu description
	std::wstring m_gpuDesc;

	//heavy lifting to start D3D11
	void CreateD3D(D3D_FEATURE_LEVEL desiredFeatureLevel = D3D_FEATURE_LEVEL_11_0);
	//buffers in the swap chain must match the screen resolution
	void ResizeSwapChain(int screenWidth, int screenHeight);
	//the kind of depth stencil we want
	void CreateDepthStencilDescription(D3D11_TEXTURE2D_DESC& dsd, int screenWidth, int screenHeight, bool msaa4X, int maxQuality);
	//create all render buffers
	void CreateDepthStencilBufferAndView(D3D11_TEXTURE2D_DESC& dsd);
	// Bind the render target view and depth/stencil view to the pipeline.
	void BindRenderTargetViewAndDepthStencilView();
	//viewport dimensions need updating when the window changes size
	void SetViewportDimensions(int screenWidth, int screenHeight);
	//can this gpu support 4x sampling
	void CheckMultiSamplingSupport(UINT& quality4xMsaa);
	//specify the type of swapchain needed
	void CreateSwapChainDescription(DXGI_SWAP_CHAIN_DESC& sd, HWND hMainWnd, bool windowed, int screenWidth, int screenHeight);
	//once you have a description you can create the swapchain needed
	void CreateSwapChain(DXGI_SWAP_CHAIN_DESC& sd);
};
