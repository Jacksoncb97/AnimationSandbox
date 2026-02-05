#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Renderer/Window.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/AABB2.hpp"

#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>			// #include this (massive, platform-specific) header in very few places

unsigned char const KEYCODE_F1			= VK_F1;
unsigned char const KEYCODE_F2			= VK_F2;
unsigned char const KEYCODE_F3			= VK_F3;
unsigned char const KEYCODE_F4			= VK_F4;
unsigned char const KEYCODE_F5			= VK_F5;
unsigned char const KEYCODE_F6			= VK_F6;
unsigned char const KEYCODE_F7			= VK_F7;
unsigned char const KEYCODE_F8			= VK_F8;
unsigned char const KEYCODE_F9			= VK_F9;
unsigned char const KEYCODE_F10			= VK_F10;
unsigned char const KEYCODE_F11			= VK_F11;
unsigned char const KEYCODE_F12			= VK_F12;
unsigned char const KEYCODE_ESC			= VK_ESCAPE;
unsigned char const KEYCODE_SPACE		= VK_SPACE;
unsigned char const KEYCODE_ENTER		= VK_RETURN;
unsigned char const KEYCODE_UPARROW		= VK_UP;
unsigned char const KEYCODE_DOWNARROW	= VK_DOWN;
unsigned char const KEYCODE_RIGHTARROW	= VK_RIGHT;
unsigned char const KEYCODE_LEFTARROW	= VK_LEFT;
unsigned char const KEYCODE_LEFT_MOUSE	= VK_LBUTTON;
unsigned char const KEYCODE_RIGHT_MOUSE	= VK_RBUTTON;
unsigned char const KEYCODE_TILDE		= VK_OEM_3;
unsigned char const KEYCODE_HOME		= VK_HOME;
unsigned char const KEYCODE_END			= VK_END;
unsigned char const KEYCODE_DELETE		= VK_DELETE;
unsigned char const KEYCODE_BACKSPACE	= VK_BACK;
unsigned char const KEYCODE_SHIFT		= VK_SHIFT;
unsigned char const KEYCODE_PERIOD		= VK_OEM_PERIOD;
unsigned char const KEYCODE_COMMA		= VK_OEM_COMMA;

InputSystem::InputSystem( InputSystemConfig const& config )
	: m_config(config)
{
}

//--------------------------------------------------------------------------------------------
InputSystem::~InputSystem()
{
}

//--------------------------------------------------------------------------------------------
void InputSystem::Startup()
{
	for (int controlleridx = 0; controlleridx < NUM_XBOX_CONTROLLERS; ++controlleridx)
	{
		m_controllers[controlleridx].m_id = controlleridx;
	}
}

//--------------------------------------------------------------------------------------------
void InputSystem::Shutdown()
{

}

//--------------------------------------------------------------------------------------------
void InputSystem::BeginFrame()
{
	for (int controlleridx = 0; controlleridx < NUM_XBOX_CONTROLLERS; ++controlleridx)
	{
		m_controllers[controlleridx].Update();
	}
	
	CalculateMousePositions();
}

//--------------------------------------------------------------------------------------------
void InputSystem::EndFrame()
{
	for (int keyIdx = 0; keyIdx < NUM_KEYCODES; ++keyIdx)
	{
		KeyButtonState& Key = m_keyStates[ keyIdx ];
		Key.m_wasKeyDownLastFrame = Key.m_isKeyDown;
	}
	
	for (int controlleridx = 0; controlleridx < NUM_XBOX_CONTROLLERS; ++controlleridx)
	{
		XboxController& controller = m_controllers[controlleridx];
		for(int buttonIdx = 0; buttonIdx < XBOX_NUM_BUTTONS; buttonIdx++)
		{
			controller.m_buttons[buttonIdx].m_wasKeyDownLastFrame = controller.m_buttons[buttonIdx].m_isKeyDown;
		}
	}

	m_mouseScrollDelta = 0.f;
}

//--------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustPressed(unsigned char keyCode)
{
	KeyButtonState& Key = m_keyStates[ keyCode ];
	return Key.m_isKeyDown && !(Key.m_wasKeyDownLastFrame);
}

//--------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustReleased(unsigned char keyCode)
{
	KeyButtonState& Key = m_keyStates[ keyCode ];
	return Key.m_wasKeyDownLastFrame && !(Key.m_isKeyDown);
}

//--------------------------------------------------------------------------------------------
bool InputSystem::IsKeyDown(unsigned char keyCode)
{
	return m_keyStates[keyCode].m_isKeyDown;
}

//--------------------------------------------------------------------------------------------
bool InputSystem::HandleKeyPressed(unsigned char keyCode)
{
	//TODO return false if we can't handle the keycode
	m_keyStates[ keyCode ].m_isKeyDown = true;
	EventArgs args;
	args.SetValue("keyCode", std::to_string(keyCode));
	FireEvent("keyPressed", args);
	return true;
}

//--------------------------------------------------------------------------------------------
bool InputSystem::HandleKeyReleased(unsigned char keyCode)
{
	//TODO return false if we can't handle the keycode
	m_keyStates[ keyCode ].m_isKeyDown = false;
	return true;
}

//--------------------------------------------------------------------------------------------
bool InputSystem::HandleCharInput(int charCode)
{
	if ( (charCode >= 32) && ( charCode <= 126 ) && ( charCode != '`' ) && ( charCode != '~' ) )
	{
		EventArgs args;
		args.SetValue("charCode", std::to_string(charCode));
		FireEvent("charInput", args);
	}
	return true;
}

//--------------------------------------------------------------------------------------------
bool InputSystem::HandleMouseWheelScroll(short scrollVal)
{
	float scrollValAsFloat = (float)scrollVal;
	m_mouseScrollDelta += RangeMap(scrollValAsFloat, -120.f, 120.f, -1.f, 1.f);

	return true;
}

//--------------------------------------------------------------------------------------------s
bool InputSystem::HandleWindowActivated()
{
	return false; //#ToDo this does nothing yet.
}

//--------------------------------------------------------------------------------------------
void InputSystem::ConsumeKeyJustPressed(unsigned char keyCode)
{
	m_keyStates[ keyCode ].m_isKeyDown = false;
}

//--------------------------------------------------------------------------------------------
void InputSystem::ClearKeyInput()
{
	for (int keyNum = 0; keyNum < NUM_KEYCODES; keyNum++)
	{
		m_keyStates[keyNum].m_isKeyDown = false;
	}
}

//--------------------------------------------------------------------------------------------
XboxController const& InputSystem::GetController(int controllerID)
{
	return m_controllers[controllerID];
}

//--------------------------------------------------------------------------------------------
void InputSystem::SetMouseMode(bool hidden, bool clipped, bool relative)
{
	UNUSED(clipped);
	SetMouseHidden( hidden );
	SetMouseRelative( relative);
}

//--------------------------------------------------------------------------------------------
Vec2 InputSystem::GetMouseClientPosition() const
{
	return m_currentMousePosition;
}

//--------------------------------------------------------------------------------------------
Vec2 InputSystem::GetMouseClientDelta() const
{
	Window* windowContext = Window::GetWindowContext();
	if ( !windowContext->HasFocus() )
	{
		return Vec2::ZERO;
	}

	if (!m_isMouseRelative)
	{
		return m_previousMousePosition - m_currentMousePosition;
	}
	else
	{
		return m_currentMousePosition - m_previousMousePosition;
	}
}

//--------------------------------------------------------------------------------------------
float InputSystem::GetScrollWheelDelta() const
{
	return m_mouseScrollDelta;
}

//--------------------------------------------------------------------------------------------
void InputSystem::SetMouseHidden(bool hidden)
{
	if(hidden != m_isMouseHidden)
	{
		m_isMouseHidden = hidden;
		if(m_isMouseHidden == true)
		{
			while(::ShowCursor(FALSE) >= 0)	{};
		} else
		{
			while(::ShowCursor(TRUE) < 0) {};
		}
	}
}

//--------------------------------------------------------------------------------------------
void InputSystem::SetMouseRelative(bool relative)
{
	if (m_isMouseRelative != relative && relative)
	{
		Window* windowContext = Window::GetWindowContext();
		HWND windowHandle = HWND(windowContext->GetOSWindowHandle());

		POINT cursorPos;
		::SetCursorPos(m_clientCenter.x, m_clientCenter.y);
		::GetCursorPos(&cursorPos);
		::ScreenToClient(windowHandle, &cursorPos);

		m_currentMousePosition = Vec2(float(cursorPos.x), float(cursorPos.y));
		m_previousMousePosition = m_currentMousePosition;
	}

	m_isMouseRelative = relative;
}

//--------------------------------------------------------------------------------------------
void InputSystem::CalculateMousePositions()
{	
	Window* windowContext = Window::GetWindowContext();
	HWND windowHandle = HWND(windowContext->GetOSWindowHandle());

	POINT cursorPos;
	::GetCursorPos(&cursorPos);
	::ScreenToClient(windowHandle, &cursorPos);

	m_previousMousePosition =  m_currentMousePosition;
	m_currentMousePosition = Vec2( (float)cursorPos.x, (float)cursorPos.y );

	RECT clientRect;
	::GetClientRect( windowHandle, &clientRect );

	POINT clientCenter;
	clientCenter.x = clientRect.right / 2;
	clientCenter.y = clientRect.bottom / 2; 

	m_clientCenter = IntVec2( clientCenter.x, clientCenter.y );

	//clientCenter is now actually screenCenter after this line
	::ClientToScreen(windowHandle, &clientCenter);

	if (m_isMouseRelative)
	{
		::SetCursorPos(clientCenter.x, clientCenter.y);

		m_previousMousePosition = m_currentMousePosition;
		m_currentMousePosition = Vec2((float)m_clientCenter.x,(float)m_clientCenter.y);
	}
}
