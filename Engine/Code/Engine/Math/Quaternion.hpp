#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"

//--------------------------------------------------------------------------------------------
struct Quaternion
{
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 1.f;

public:
	Quaternion() {};
	explicit Quaternion(float initialX, float initialY, float initialZ, float initialW);
	explicit Quaternion(Vec3 rotationAxis, float angleDegrees);

	//non const functions
	void Normalize();

	//const functions
	Mat44 const GetMatrixRepresentation() const;
	float		GetMagnitude();
	float		GetAngleDegrees() const;
	Vec3		GetAxis() const;
	Vec3		GetRotatedVector(Vec3 const& a) const;
	Quaternion  GetInverse() const;

	static Mat44 const GetMatrixRepresentation(Quaternion const& quaternion);
	static Quaternion GetRotationTo(Vec3 dirA, Vec3 dirB);

	Quaternion const operator+(Quaternion const& quaternionToAdd) const;
	Quaternion const operator-(Quaternion const& quaternionToSubtract) const;
	Quaternion const operator*(Quaternion const& quaternionB) const;

	void operator=(Quaternion const& copyFrom);

	friend Quaternion const operator*(float scaleFactor, Quaternion const& quaternionToScale);
};
