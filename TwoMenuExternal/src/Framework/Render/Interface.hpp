#pragma once

#include <Framework/Framework.hpp>

#include <d3d11.h>
#include <d3dx11.h>

namespace Framework
{
	class Interface
	{
	public:
		Interface() { }
		Interface(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext) { Initialize(Window, TargetWindow, Device, DeviceContext); }
		~Interface() { ShutDown(); }

		void Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext);


		void RenderGui();
		void RenderLogin();


		ID3D11ShaderResourceView* LoginBgTexture = nullptr;

		void WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		void HandleMenuKey();

		void ShutDown();

		bool GetMenuOpen() { return bIsMenuOpen; }
		void SetMenuOpen(bool bState) { bIsMenuOpen = bState; }

		// Assets
		void UpdateStyle();

	private:
		HWND hWindow;
		HWND hTargetWindow;
		ID3D11Device* IDevice;

		bool bIsMenuOpen = false;

	public:
		UINT ResizeWidth;
		UINT ResizeHeight;
	};
}
