#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/EngineCommon.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h> // must #include Windows.h before #including Xinput.h
#include <Xinput.h> // include the Xinput API header file (interface)
#pragma comment( lib, "xinput9_1_0" )

XboxController::XboxController()
{
	Reset();
}

XboxController::~XboxController()
{

}

bool XboxController::IsConnected() const
{
	return m_isConnected;
}

bool XboxController::IsButtonDown(XboxButtonID buttonID) const
{
	return m_buttons[buttonID].m_isKeyDown;
}

bool XboxController::WasButtonJustPressed(XboxButtonID buttonID) const
{
	return m_buttons[buttonID].m_isKeyDown && !m_buttons[buttonID].m_wasKeyDownLastFrame;
}

bool XboxController::WasButtonJustReleased(XboxButtonID buttonID) const
{
	KeyButtonState const& Key = m_buttons[buttonID];
	return Key.m_wasKeyDownLastFrame && !Key.m_wasKeyDownLastFrame;
}

int XboxController::GetControllerID() const
{
	return m_id;
}

float XboxController::GetLeftTrigger() const
{
	return m_leftTrigger;
}

float XboxController::GetRightTrigger() const
{
	return m_rightTrigger;
}

AnalogJoystick const& XboxController::GetLeftStick() const
{
	return m_leftStick;
}

AnalogJoystick const& XboxController::GetRightStick() const
{
	return m_rightStick;
}

KeyButtonState const& XboxController::GetButton(XboxButtonID buttonID) const
{
	return m_buttons[buttonID];
}

void XboxController::Update()
{
	XINPUT_STATE xboxControllerState;
	memset( &xboxControllerState, 0, sizeof( xboxControllerState ) );
	DWORD error_status = XInputGetState( m_id, &xboxControllerState);

	if (error_status == ERROR_DEVICE_NOT_CONNECTED)
	{
		Reset();
		return;
	}
	else if (error_status == ERROR_SUCCESS)
	{
		m_isConnected = true;
	}
	else
	{
		return;
	}

	XINPUT_GAMEPAD& gamepad = xboxControllerState.Gamepad;

	UpdateButton(XBOX_A_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_A);
	UpdateButton(XBOX_B_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_B);
	UpdateButton(XBOX_Y_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_Y);
	UpdateButton(XBOX_X_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_X);
	UpdateButton(XBOX_RIGHTSTICK_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_THUMB );
	UpdateButton(XBOX_LEFTSTICK_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_LEFT_THUMB);
	UpdateButton(XBOX_START_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_START);
	UpdateButton(XBOX_BACK_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_BACK);
	UpdateButton(XBOX_RIGHT_DPAD_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_DPAD_RIGHT);
	UpdateButton(XBOX_LEFT_DPAD_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_DPAD_LEFT);
	UpdateButton(XBOX_UP_DPAD_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_DPAD_UP);
	UpdateButton(XBOX_RIGHT_DPAD_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_DPAD_RIGHT);
	UpdateButton(XBOX_DOWN_DPAD_BUTTON, gamepad.wButtons, XINPUT_GAMEPAD_DPAD_DOWN);
	UpdateButton(XBOX_LEFT_BUMPER, gamepad.wButtons, XINPUT_GAMEPAD_LEFT_SHOULDER);
	UpdateButton(XBOX_RIGHT_BUMPER, gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_SHOULDER);

	UpdateTrigger(m_leftTrigger, gamepad.bLeftTrigger);
	UpdateTrigger(m_rightTrigger, gamepad.bRightTrigger);

	UpdateJoystick(m_leftStick,gamepad.sThumbLX,gamepad.sThumbLY);
	UpdateJoystick(m_rightStick,gamepad.sThumbRX,gamepad.sThumbRY);
}

void XboxController::Reset()
{
	m_isConnected = false;
	for (int buttonidx = 0; buttonidx < XBOX_NUM_BUTTONS; ++buttonidx)
	{
		KeyButtonState& button = m_buttons[buttonidx];
		button.m_isKeyDown = false;
		button.m_wasKeyDownLastFrame = false;
	}

	m_rightStick.Reset();
	m_leftStick.Reset();
	m_leftTrigger = 0.f;
	m_rightTrigger = 0.f;
}

void XboxController::UpdateJoystick(AnalogJoystick& out_joystick, short rawX, short rawY)
{
	float normalizedRawX = RangeMap((float)rawX, -32768.f,32767.f,-1.f,1.f);
	float normalizedRawY = RangeMap((float)rawY, -32768.f,32767.f,-1.f,1.f);

	out_joystick.UpdatePosition(normalizedRawX, normalizedRawY);
}

void XboxController::UpdateTrigger(float& out_triggerValue, unsigned char rawValue)
{
	out_triggerValue = RangeMap(rawValue, 0.f, 255.f, 0.f, 1.f);
}

void XboxController::UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag)
{
	KeyButtonState& button = m_buttons[buttonID];
	button.m_isKeyDown = (buttonFlags & buttonFlag) == buttonFlag;
}
