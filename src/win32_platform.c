#include <Windows.h>
#include "app_typedef.h"

// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-wndclassa
// https://youtu.be/cTwh9oHcs1w?t=1046

global_varible bool32 running = true;

LRESULT CALLBACK winProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT result = 0;
	switch(msg)
	{
	case WM_CLOSE:
	case WM_DESTROY:
		{
			running = false;
			break;
		}
	}
	return DefWindowProcA(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR szCmdLine, int showCommand)
{
	const char* className = "Window_Class";
	const char* mainWindowTitle = "Breakout";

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
	  1920,
	  1080,
	  NULL,
	  NULL,
	  hInstance,
	  NULL
	);	

	while (running)
	{
		MSG msg;
		while (PeekMessageA(&msg, hWnd, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
}
