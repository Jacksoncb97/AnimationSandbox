#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
Quaternion::Quaternion(float initialX,float initialY,float initialZ,float initialW)
	:x(initialX)
	,y(initialY)
	,z(initialZ)
	,w(initialW)
{

}

//--------------------------------------------------------------------------------------------
Quaternion::Quaternion(Vec3 rotationAxis, float angleDegrees)
{
	float halfAngleDegrees = angleDegrees * 0.5f;
	float sinHalfAngle = SinDegrees(halfAngleDegrees);
	float cosHalfAngle = CosDegrees(halfAngleDegrees);

	x = rotationAxis.x * sinHalfAngle;
	y = rotationAxis.y * sinHalfAngle;
	z = rotationAxis.z * sinHalfAngle;
	w = cosHalfAngle;
}

//--------------------------------------------------------------------------------------------
void Quaternion::Normalize()
{
	float scaleFactor = 1.f / GetMagnitude();

	x *= scaleFactor;
	y *= scaleFactor;
	z *= scaleFactor;
	w *= scaleFactor;
}

//--------------------------------------------------------------------------------------------
Mat44 const Quaternion::GetMatrixRepresentation(Quaternion const& quaternion)
{
	return Mat44::CreateRotationFromQuaternion(quaternion);
}

//--------------------------------------------------------------------------------------------
Mat44 const Quaternion::GetMatrixRepresentation() const
{
	return Mat44::CreateRotationFromQuaternion(*this);
}

Quaternion Quaternion::GetRotationTo(Vec3 dirA, Vec3 dirB)
{
	Vec3 axis = CrossProduct3D(dirA, dirB);
	float angle = GetAngleDegreesBetweenVectors3D(dirA, dirB);

	return Quaternion(axis, angle);
}

//--------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator+(Quaternion const& quaternionToAdd) const
{
	Quaternion result;

	result.x = x + quaternionToAdd.x;
	result.y = y + quaternionToAdd.y;
	result.z = z + quaternionToAdd.z;
	result.w = w + quaternionToAdd.w;

	return result;
}

//--------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator-(Quaternion const& quaternionToAdd) const
{
	Quaternion result;

	result.x = x - quaternionToAdd.x;
	result.y = y - quaternionToAdd.y;
	result.z = z - quaternionToAdd.z;
	result.w = w - quaternionToAdd.w;

	return result;
}

//--------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator*(Quaternion const& quaternionB) const
{
	Vec3 bTerms(quaternionB.x, quaternionB.y, quaternionB.z);
	Vec3 myTerms(x, y, z);
	Vec3 axisTerms = (w * bTerms)
					+ (quaternionB.w * myTerms)
					+ (CrossProduct3D(myTerms, bTerms));

	float scalarTerm = (w * quaternionB.w) - DotProduct3D(myTerms, bTerms);

	Quaternion result(axisTerms.x, axisTerms.y, axisTerms.z, scalarTerm);
	result.Normalize();
	return result;
}

//--------------------------------------------------------------------------------------------
void Quaternion::operator=(Quaternion const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
	w = copyFrom.w;
}

//--------------------------------------------------------------------------------------------
Quaternion const operator*(float scaleFactor,Quaternion const& quaternionToScale)
{
	Quaternion result;

	result.x = quaternionToScale.x * scaleFactor;
	result.y = quaternionToScale.y * scaleFactor;
	result.z = quaternionToScale.z * scaleFactor;
	result.w = quaternionToScale.w * scaleFactor;

	return result;
}

//--------------------------------------------------------------------------------------------
float Quaternion::GetMagnitude()
{
	return sqrtf((x * x) + (y * y) + (z * z) + (w * w));
}

//--------------------------------------------------------------------------------------------
float Quaternion::GetAngleDegrees() const
{
	return ConvertRadiansToDegrees(2.f *acosf(w));
}

//--------------------------------------------------------------------------------------------
Vec3 Quaternion::GetAxis() const
{
	Vec3 axis(x, y, z);
	float halfAngle = .5f * GetAngleDegrees();
	float sinHalfAngle = SinDegrees(halfAngle);

	axis /= sinHalfAngle;

	return axis;
}

//--------------------------------------------------------------------------------------------
Vec3 Quaternion::GetRotatedVector(Vec3 const& a) const
{
	Quaternion inverse = this->GetInverse();
	Quaternion aAsQuaternion(a.x, a.y, a.z, 0.f);

	Quaternion result = *this * aAsQuaternion * inverse;

	return result.GetAxis();
}

//--------------------------------------------------------------------------------------------
Quaternion Quaternion::GetInverse() const
{
	return Quaternion(-x, -y, -z, w);
}
