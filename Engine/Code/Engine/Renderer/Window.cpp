#include "Engine/Renderer/Window.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Math/Vec2.hpp"
#include "ThirdParty/ImGUI/imgui_impl_win32.h"

#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>			// #include this (massive, platform-specific) header in very few places

//imgui message handler for imgui inputs
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WindowsMessageHandlingProcedure(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam);
Window* Window::s_mainWindow = nullptr;

Window::Window(WindowConfig const& config)
	: m_config (config)
{
	s_mainWindow = this;
}

Window::~Window() {}

void Window::Startup()
{
	CreateOSWindow();
}

void Window::CreateOSWindow()
{
	// Define a window style/class
	HMODULE applicationInstanceHandle = ::GetModuleHandle(NULL);
	WNDCLASSEX windowClassDescription;
	memset(&windowClassDescription,0,sizeof(windowClassDescription));
	windowClassDescription.cbSize = sizeof(windowClassDescription);
	windowClassDescription.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDescription.lpfnWndProc = static_cast<WNDPROC>(WindowsMessageHandlingProcedure); // Register our Windows message-handling function
	windowClassDescription.hInstance = GetModuleHandle(NULL);
	windowClassDescription.hIcon = NULL;
	windowClassDescription.hCursor = NULL;
	windowClassDescription.lpszClassName = TEXT("Simple Window Class");
	RegisterClassEx(&windowClassDescription);

	// #SD1ToDo: Add support for fullscreen mode (requires different window style flags than windowed mode)
	// Note this used to have WS_THICKFRAME for resizing but was told to take it out
	const DWORD windowStyleFlags = WS_CAPTION | WS_BORDER | WS_SYSMENU | WS_OVERLAPPED;
	const DWORD windowStyleExFlags = WS_EX_APPWINDOW;

	// Get desktop rect, dimensions, aspect
	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
	GetClientRect(desktopWindowHandle,&desktopRect);
	float desktopWidth = (float)(desktopRect.right - desktopRect.left);
	float desktopHeight = (float)(desktopRect.bottom - desktopRect.top);
	float desktopAspect = desktopWidth / desktopHeight;

	// Calculate maximum client size (as some % of desktop size)
	float maxClientFractionOfDesktop = m_config.m_clientFraction;
	float clientWidth = desktopWidth * maxClientFractionOfDesktop;
	float clientHeight = desktopHeight * maxClientFractionOfDesktop;
	if(m_config.m_clientAspect > desktopAspect)
	{
		// Client window has a wider aspect than desktop; shrink client height to match its width
		clientHeight = clientWidth / m_config.m_clientAspect;
	}
	else
	{
		// Client window has a taller aspect than desktop; shrink client width to match its height
		clientWidth = clientHeight * m_config.m_clientAspect;
	}

	// Calculate client rect bounds by centering the client area
	float clientMarginX = 0.5f * (desktopWidth - clientWidth);
	float clientMarginY = 0.5f * (desktopHeight - clientHeight);
	RECT clientRect;
	clientRect.left = (int)clientMarginX;
	clientRect.right = clientRect.left + (int)clientWidth;
	clientRect.top = (int)clientMarginY;
	clientRect.bottom = clientRect.top + (int)clientHeight;

	// Calculate the outer dimensions of the physical window, including frame et. al.
	RECT windowRect = clientRect;
	AdjustWindowRectEx(&windowRect,windowStyleFlags,FALSE,windowStyleExFlags);

	WCHAR windowTitle[1024];
	MultiByteToWideChar(GetACP(),0,m_config.m_windowTitle.c_str(),-1,windowTitle,sizeof(windowTitle) / sizeof(windowTitle[0]));
	HWND hwnd = CreateWindowEx(
		windowStyleExFlags,
		windowClassDescription.lpszClassName,
		windowTitle,
		windowStyleFlags,
		windowRect.left,
		windowRect.top,
		windowRect.right - windowRect.left,
		windowRect.bottom - windowRect.top,
		NULL,
		NULL,
		(HINSTANCE)applicationInstanceHandle,
		NULL);

	m_osWindowHandle = hwnd;
	m_clientDimensions = IntVec2( int(clientWidth), int(clientHeight) );

	ShowWindow(hwnd,SW_SHOW);
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	//HDC displayDeviceContext = GetDC(g_hWnd);

	HCURSOR cursor = LoadCursor(NULL,IDC_ARROW);
	SetCursor(cursor);
}

void Window::BeginFrame()
{
	RunMessagePump();
}

void Window::RunMessagePump()
{
	//-----------------------------------------------------------------------------------------------
	// Processes all Windows messages (WM_xxx) for this app that have queued up since last frame.
	// For each message in the queue, our WindowsMessageHandlingProcedure (or "WinProc") function
	//	is called, telling us what happened (key up/down, minimized/restored, gained/lost focus, etc.)
	MSG queuedMessage;
	for(;; )
	{
		const BOOL wasMessagePresent = PeekMessage(&queuedMessage,NULL,0,0,PM_REMOVE);
		if(!wasMessagePresent)
		{
			break;
		}

		TranslateMessage(&queuedMessage);
		DispatchMessage(&queuedMessage); // This tells Windows to call our "WindowsMessageHandlingProcedure" (a.k.a. "WinProc") function
	}
}

void Window::EndFrame()
{

}

//--------------------------------------------------------------------------------------------
void Window::Shutdown()
{
	//is this correct?
	s_mainWindow = nullptr;
}

//--------------------------------------------------------------------------------------------
WindowConfig const& Window::GetWindowConfig() const
{
	return m_config;
}

//--------------------------------------------------------------------------------------------
Window* Window::GetWindowContext()
{
	return s_mainWindow;
}

//--------------------------------------------------------------------------------------------
Vec2 Window::GetNormalizedCursorPos() const
{
	HWND windowHandle = HWND( m_osWindowHandle );
	POINT cursorCoords;
	RECT clientRect;
	::GetCursorPos( &cursorCoords ); // in screen coordinates 0,0 is top left
	::ScreenToClient( windowHandle, &cursorCoords ); //relative to window interior
	::GetClientRect( windowHandle, &clientRect );
	float cursorX = float(cursorCoords.x) / float(clientRect.right); //normalized x position
	float cursorY = float(cursorCoords.y) / float(clientRect.bottom);
	return Vec2(cursorX, 1.f - cursorY); // we want 0,0 in the bottom left
}

//--------------------------------------------------------------------------------------------
bool Window::HasFocus() const
{
	return HWND(m_osWindowHandle) == ::GetActiveWindow();
}

//-----------------------------------------------------------------------------------------------
// Handles Windows (Win32) messages/events; i.e. the OS is trying to tell us something happened.
// This function is called by Windows whenever we ask it for notifications
LRESULT CALLBACK WindowsMessageHandlingProcedure(HWND windowHandle,UINT wmMessageCode,WPARAM wParam,LPARAM lParam)
{
	Window* windowContext = Window::GetWindowContext();
	InputSystem* inputSystem = windowContext->GetWindowConfig().m_inputSystem;

	//should we block input to the rest of the handler if the imgui handles it?
	ImGui_ImplWin32_WndProcHandler(windowHandle, wmMessageCode, wParam, lParam);

	switch(wmMessageCode)
	{
		// App close requested via "X" button, or right-click "Close Window" on task bar, or "Close" from system menu, or Alt-F4
		case WM_CLOSE:
		{
			FireEvent("closeApp");
		}

		case WM_CHAR:
		{
			int charCode = (int) wParam;
			if (inputSystem)
			{
				if (inputSystem->HandleCharInput(charCode))
				{
					return 0;
				}
			}
		}

		//MouseButtons down
		case WM_LBUTTONDOWN:
		{
			unsigned char keyCode = KEYCODE_LEFT_MOUSE;
			if (inputSystem)
			{
				if (inputSystem->HandleKeyPressed(keyCode))
				{
					return 0;
				}
			}
		}

		case WM_RBUTTONDOWN:
		{
			unsigned char keyCode = KEYCODE_RIGHT_MOUSE;
			if(inputSystem)
			{
				if(inputSystem->HandleKeyPressed(keyCode))
				{
					return 0;
				}
			}
		}

		//Mouse buttons up
		case WM_LBUTTONUP:
		{
			unsigned char keyCode = KEYCODE_LEFT_MOUSE;
			if(inputSystem)
			{
				if(inputSystem->HandleKeyReleased(keyCode))
				{
					return 0;
				}
			}
		}

		case WM_RBUTTONUP:
		{
			unsigned char keyCode = KEYCODE_RIGHT_MOUSE;
			if(inputSystem)
			{
				if(inputSystem->HandleKeyReleased(keyCode))
				{
					return 0;
				}
			}
		}

		// Raw physical keyboard "key-was-just-depressed" event (case-insensitive, not translated)
		case WM_KEYDOWN:
		{
			unsigned char asKey = (unsigned char)wParam;

			if(inputSystem)
			{
				if(inputSystem->HandleKeyPressed(asKey))
				{
					return 0;
				}
			}

			break;
		}

		// Raw physical keyboard "key-was-just-released" event (case-insensitive, not translated)
		case WM_KEYUP:
		{
			unsigned char asKey = (unsigned char)wParam;

			if(inputSystem)
			{
				if(inputSystem->HandleKeyReleased(asKey))
				{
					return 0;
				}

			}
			break;
		}

		case WM_MOUSEWHEEL:
		{
			if (inputSystem)
			{
				short wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
				if (inputSystem->HandleMouseWheelScroll(wheelDelta))
				{
					return 0;
				}
			}
			break;
		}

		case WM_ACTIVATE:
		{
			if (wParam != WA_INACTIVE) //we're switching this to the active window
			{
				if (inputSystem)
				{
					if (inputSystem->HandleWindowActivated())
					{
						return 0;
					}
				}
			}
			break;
		}
	}

	// Send back to Windows any unhandled/unconsumed messages we want other apps to see (e.g. play/pause in music apps, etc.)
	return DefWindowProc(windowHandle,wmMessageCode,wParam,lParam);
}
