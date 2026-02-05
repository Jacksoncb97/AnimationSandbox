#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Math/MathUtils.hpp"

Vec2 AnalogJoystick::GetPosition() const
{
	return m_correctedPosition;
}

float AnalogJoystick::GetMagnitude() const
{
	return m_correctedPosition.GetLength();
}

float AnalogJoystick::GetOrientationDegrees() const
{
	return m_correctedAngleDegrees;
}

Vec2 AnalogJoystick::GetRawUncorrectedPosition() const
{
	return m_rawPosition;
}

float AnalogJoystick::GetInnerDeadZoneFraction() const
{
	return m_innerDeadZoneFraction;
}

float AnalogJoystick::GetOuterDeadZoneFraction() const
{
	return m_outerDeadZoneFraction;
}

void AnalogJoystick::Reset()
{
	//TO-DO - create constexpr for inner and outer deadzone radius magnitudes?
	SetDeadZoneFraction(0.3f,0.95f);
	m_correctedMagnitude = 0;
	m_correctedPosition = Vec2(0,0);
	m_correctedAngleDegrees = 0.f;
	m_correctedMagnitude = 0;
	m_rawPosition = Vec2(0,0);
}

void AnalogJoystick::SetDeadZoneFraction(float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold)
{
	m_innerDeadZoneFraction = normalizedInnerDeadzoneThreshold;
	m_outerDeadZoneFraction = normalizedOuterDeadzoneThreshold;
}

void AnalogJoystick::UpdatePosition(float rawNormalizedX, float rawNormalizedY)
{
	m_rawPosition.x = rawNormalizedX;
	m_rawPosition.y = rawNormalizedY;
	float rawRadius = m_rawPosition.GetLength();
	m_correctedAngleDegrees = m_rawPosition.GetOrientationDegrees();
	//map the corrected radius
	m_correctedMagnitude = RangeMapClamped(rawRadius, m_innerDeadZoneFraction, m_outerDeadZoneFraction, 0.f, 1.f);
	if (m_correctedMagnitude == 0.f)
	{
		m_correctedAngleDegrees = 0;
	}
	m_correctedPosition = Vec2::MakeFromPolarDegrees(m_correctedAngleDegrees,m_correctedMagnitude);
}
