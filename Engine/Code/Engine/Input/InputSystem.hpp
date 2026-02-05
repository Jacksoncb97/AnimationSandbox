#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/IntVec2.hpp"

struct AABB2;

extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F2;
extern unsigned char const KEYCODE_F3;
extern unsigned char const KEYCODE_F4;
extern unsigned char const KEYCODE_F5;
extern unsigned char const KEYCODE_F6;
extern unsigned char const KEYCODE_F7;
extern unsigned char const KEYCODE_F8;
extern unsigned char const KEYCODE_F9;
extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_ESC;
extern unsigned char const KEYCODE_SPACE;
extern unsigned char const KEYCODE_ENTER;
extern unsigned char const KEYCODE_UPARROW; 
extern unsigned char const KEYCODE_DOWNARROW;
extern unsigned char const KEYCODE_RIGHTARROW;
extern unsigned char const KEYCODE_LEFTARROW;
extern unsigned char const KEYCODE_LEFT_MOUSE;
extern unsigned char const KEYCODE_RIGHT_MOUSE;
extern unsigned char const KEYCODE_TILDE;
extern unsigned char const KEYCODE_HOME;
extern unsigned char const KEYCODE_END;
extern unsigned char const KEYCODE_DELETE;
extern unsigned char const KEYCODE_BACKSPACE;
extern unsigned char const KEYCODE_SHIFT;
extern unsigned char const KEYCODE_COMMA;
extern unsigned char const KEYCODE_PERIOD;

constexpr int NUM_KEYCODES = 256;
constexpr int NUM_XBOX_CONTROLLERS = 4;

//--------------------------------------------------------------------------------------------
struct InputSystemConfig
{
};

class InputSystem
{
public:
	InputSystem( InputSystemConfig const& config );
	~InputSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();
	bool WasKeyJustPressed( unsigned char keyCode );
	bool WasKeyJustReleased( unsigned char keyCode );
	bool IsKeyDown( unsigned char keyCode );
	bool HandleKeyPressed( unsigned char keyCode );
	bool HandleKeyReleased( unsigned char keyCode );
	bool HandleCharInput( int charCode );
	bool HandleMouseWheelScroll(short scrollVal);
	bool HandleWindowActivated();
	void ConsumeKeyJustPressed( unsigned char keyCode );
	void ClearKeyInput();
	XboxController const& GetController( int controllerID );
	void SetMouseMode( bool hidden, bool clipped, bool relative );

	Vec2 GetMouseClientPosition() const;
	Vec2 GetMouseClientDelta() const;
	float GetScrollWheelDelta() const;

private:
	void SetMouseHidden( bool hidden );
	void SetMouseRelative( bool relative );

	void CalculateMousePositions();

protected:
	KeyButtonState	m_keyStates[ NUM_KEYCODES ];
	XboxController	m_controllers[ NUM_XBOX_CONTROLLERS ];
	InputSystemConfig m_config;
	bool m_isMouseHidden = false;
	bool m_isMouseClipped = false;
	bool m_isMouseRelative = false;
	Vec2 m_currentMousePosition;
	Vec2 m_previousMousePosition;
	float m_mouseScrollDelta = 0.f;
	IntVec2 m_clientCenter;
};