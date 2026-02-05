#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/AnalogJoystick.hpp"

struct KeyButtonState;

enum XboxButtonID
{
	XBOX_A_BUTTON,
	XBOX_B_BUTTON,
	XBOX_Y_BUTTON,
	XBOX_X_BUTTON,
	XBOX_RIGHTSTICK_BUTTON,
	XBOX_LEFTSTICK_BUTTON,
	XBOX_RIGHT_DPAD_BUTTON,
	XBOX_LEFT_DPAD_BUTTON,
	XBOX_UP_DPAD_BUTTON,
	XBOX_DOWN_DPAD_BUTTON,
	XBOX_LEFT_BUMPER,
	XBOX_RIGHT_BUMPER,
	XBOX_START_BUTTON,
	XBOX_BACK_BUTTON,

	XBOX_NUM_BUTTONS
};

class XboxController
{
	friend class InputSystem;
public:
	XboxController();
	~XboxController();
	bool	IsConnected() const;
	bool	IsButtonDown( XboxButtonID buttonID ) const;
	bool	WasButtonJustPressed( XboxButtonID buttonID ) const;
	bool	WasButtonJustReleased( XboxButtonID buttonID ) const;
	int		GetControllerID() const;
	float	GetLeftTrigger() const;
	float	GetRightTrigger() const;
	AnalogJoystick const&	GetLeftStick() const;
	AnalogJoystick const&	GetRightStick() const;
	KeyButtonState const&	GetButton( XboxButtonID buttonID) const;

private:
	void Update();
	void Reset();
	void UpdateJoystick( AnalogJoystick& out_joystick, short rawX, short rawY );
	void UpdateTrigger( float& out_triggerValue, unsigned char rawValue );
	void UpdateButton( XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag );

private:
	int		m_id = -1;
	bool	m_isConnected = false;
	float	m_leftTrigger = 0.0f;
	float	m_rightTrigger = 0.0f;

	KeyButtonState m_buttons[(int) XBOX_NUM_BUTTONS];
	AnalogJoystick m_leftStick;
	AnalogJoystick m_rightStick;
};