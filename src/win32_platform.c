#include <Windows.h>

#include "app_typedef.h"
#include "renderbuffer.h"

// https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-bitmapinfo
// https://youtu.be/cTwh9oHcs1w?t=2725

global_varible bool32 running = true;
RenderBuffer g_renderbuffer;

LRESULT CALLBACK winProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT result = 0;
	switch(msg)
	{
	case WM_SIZE:
	{
		RECT rect;
		GetWindowRect(hWnd, &rect);

		g_renderbuffer.width = rect.right - rect.left;
		g_renderbuffer.height = rect.bottom - rect.top;

	} break;
	case WM_CLOSE:
	case WM_DESTROY:
	{
			running = false;
	} break;
	}
	return DefWindowProcA(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR szCmdLine, int showCommand)
{
	const char* className = "Window_Class";
	const char* mainWindowTitle = "Breakout";

	int targetWidth = 1920, targetHeight = 1080;

	WNDCLASSA winClass;
	winClass.style = CS_VREDRAW | CS_HREDRAW;
	winClass.lpfnWndProc = winProc;
	winClass.cbClsExtra = 0;
	winClass.cbWndExtra = 0;
	winClass.hInstance = hInstance;
	winClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	winClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	winClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	winClass.lpszMenuName = NULL;
	winClass.lpszClassName = className;

	RegisterClassA(&winClass);

	HWND hWnd = CreateWindowExA(
	  0,
	  winClass.lpszClassName,
	  mainWindowTitle,
	  WS_VISIBLE | WS_OVERLAPPEDWINDOW,
	  CW_USEDEFAULT,
	  CW_USEDEFAULT,
	  1920 / 4, 
	  1080 / 4,
	  NULL,
	  NULL,
	  hInstance,
	  NULL
	);	
	HDC hDC = GetDC(hWnd);

	while (running)
	{
		MSG msg;
		while (PeekMessageA(&msg, hWnd, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		void* memory;
		BITMAPINFO bitmapInfo;
	
		StretchDIBits(
				hDC,
				0,
				0,
				g_renderbuffer.width,
				g_renderbuffer.height,
				0,
				0,
				g_renderbuffer.width,	
				g_renderbuffer.height,
				g_renderbuffer.pixels,
				&g_renderbuffer.bitmapInfo,
				DIB_RGB_COLORS,
				SRCCOPY
		);
	}
}
