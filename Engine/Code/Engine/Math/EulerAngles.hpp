#pragma once
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
struct EulerAngles
{
public:
	EulerAngles() = default;
	EulerAngles( float yawDegrees, float pitchDegrees, float rollDegrees );

	void GetVectors_XFwd_YLeft_ZUp( Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis ) const;
	Mat44 GetMatrix_XFwd_YLeft_ZUp() const;
	Vec3 GetVector_XFwd() const;
	Vec3 GetVector_YLeft() const;
	Vec3 GetVector_ZUp() const;

	void SetFromText( char const* text );

	//operators (const)
	EulerAngles const operator*( float uniformScale ) const;

	//Operators (self-mutating)
	void operator+=( EulerAngles const& anglesToAdd );

public:
	static EulerAngles const ZERO;

	float m_yawDegrees =	0.f;
	float m_pitchDegrees =	0.f;
	float m_rollDegrees =	0.f;
};
