#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
//--------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::ZERO = EulerAngles(0, 0, 0);

//--------------------------------------------------------------------------------------------
EulerAngles::EulerAngles(float yawDegrees, float pitchDegrees, float rollDegrees)
	: m_yawDegrees(yawDegrees)
	, m_pitchDegrees(pitchDegrees)
	, m_rollDegrees(rollDegrees)
{

}

//--------------------------------------------------------------------------------------------
void EulerAngles::GetVectors_XFwd_YLeft_ZUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const
{
	/*
	* Can also create matricies for each rotation...zRot, yRot, xRot and then multiply them
	* the resulting matrix is the correct iBasis, jbasis, kBasis
	* the code below is exactly that but without the unnecessary operations that would
	* take place if you did the full multiplication.
	*/
	float Cy = CosDegrees( m_yawDegrees );
	float Sy = SinDegrees( m_yawDegrees );
	float Cp = CosDegrees( m_pitchDegrees );
	float Sp = SinDegrees( m_pitchDegrees );
	float Cr = CosDegrees( m_rollDegrees );
	float Sr = SinDegrees( m_rollDegrees );

	out_forwardIBasis.x = Cy * Cp;
	out_forwardIBasis.y = Sy * Cp;
	out_forwardIBasis.z = -Sp;

	out_leftJBasis.x = ( Cy * Sp * Sr ) - ( Sy * Cr );
	out_leftJBasis.y = ( Sy * Sp * Sr ) + ( Cr * Cy );
	out_leftJBasis.z = Cp * Sr;

	out_upKBasis.x = ( Sy * Sr ) + ( Cy * Sp * Cr );
	out_upKBasis.y = ( Sy * Sp * Cr ) - ( Cy * Sr );
	out_upKBasis.z = Cp * Cr;
}

//--------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetVector_XFwd() const
{
	Vec3 iBasis;

	float Cy = CosDegrees(m_yawDegrees);
	float Sy = SinDegrees(m_yawDegrees);
	float Cp = CosDegrees(m_pitchDegrees);
	float Sp = SinDegrees(m_pitchDegrees);

	iBasis.x = Cy * Cp;
	iBasis.y = Sy * Cp;
	iBasis.z = -Sp;

	return iBasis;
}

//--------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetVector_YLeft() const
{
	Vec3 out_leftJBasis;
	float Cy = CosDegrees(m_yawDegrees);
	float Sy = SinDegrees(m_yawDegrees);
	float Cp = CosDegrees(m_pitchDegrees);
	float Sp = SinDegrees(m_pitchDegrees);
	float Cr = CosDegrees(m_rollDegrees);
	float Sr = SinDegrees(m_rollDegrees);

	out_leftJBasis.x = (Cy * Sp * Sr) - (Sy * Cr);
	out_leftJBasis.y = (Sy * Sp * Sr) + (Cr * Cy);
	out_leftJBasis.z = Cp * Sr;

	return out_leftJBasis;
}

Vec3 EulerAngles::GetVector_ZUp() const
{
	Vec3 out_upKBasis;
	float Cy = CosDegrees(m_yawDegrees);
	float Sy = SinDegrees(m_yawDegrees);
	float Cp = CosDegrees(m_pitchDegrees);
	float Sp = SinDegrees(m_pitchDegrees);
	float Cr = CosDegrees(m_rollDegrees);
	float Sr = SinDegrees(m_rollDegrees);

	out_upKBasis.x = (Sy * Sr) + (Cy * Sp * Cr);
	out_upKBasis.y = (Sy * Sp * Cr) - (Cy * Sr);
	out_upKBasis.z = Cp * Cr;

	return out_upKBasis;
}

//--------------------------------------------------------------------------------------------
void EulerAngles::SetFromText(char const* text)
{
	Strings angleValues = SplitStringOnDelimiter( text, ',' );
	if ((int)angleValues.size() != 3)
	{
		ERROR_RECOVERABLE("WARNING: incorrect number of values for EulerAngles set from text");
		return;
	}
	m_yawDegrees = static_cast<float>(atof(angleValues[0].c_str()));
	m_pitchDegrees = static_cast<float>(atof(angleValues[1].c_str()));
	m_rollDegrees = static_cast<float>(atof(angleValues[2].c_str()));
}

//--------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetMatrix_XFwd_YLeft_ZUp() const
{
	Vec3 iBasis;
	Vec3 jBasis;
	Vec3 kBasis;
	GetVectors_XFwd_YLeft_ZUp( iBasis, jBasis, kBasis );
	Mat44 marix_XFwd_Yleft_ZUp;
	marix_XFwd_Yleft_ZUp.SetIJK3D( iBasis, jBasis, kBasis );
	return marix_XFwd_Yleft_ZUp;
}

//--------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator*(float uniformScale) const
{
	float yawDegrees = m_yawDegrees * uniformScale;
	float pitchDegrees = m_pitchDegrees * uniformScale;
	float rollDegrees = m_rollDegrees * uniformScale;
	return EulerAngles( yawDegrees, pitchDegrees, rollDegrees );
}

//--------------------------------------------------------------------------------------------
void EulerAngles::operator+=(EulerAngles const& anglesToAdd)
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

