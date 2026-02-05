#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <math.h>

Vec3 const Vec3::ZERO( 0.f, 0.f, 0.f );

//--------------------------------------------------------------------------------------------
Vec3::Vec3(float initialX, float initialY, float InitialZ)
	:x(initialX)
	,y(initialY)
	,z(InitialZ)
{}

Vec3::Vec3(Vec2 initialXandY,float initialZ)
{
	x = initialXandY.x;
	y = initialXandY.y;
	z = initialZ;
}

//--------------------------------------------------------------------------------------------
void Vec3::Normalize()
{
	float scaleFactor = 1.f / GetLength();

	x *= scaleFactor;
	y *= scaleFactor;
	z *= scaleFactor;
}

//--------------------------------------------------------------------------------------------
void Vec3::SetLength( float newLength )
{
	Vec3 directionVector = GetNormalized();
	x = directionVector.x * newLength;
	y = directionVector.y * newLength;
	z = directionVector.z * newLength;
}

//--------------------------------------------------------------------------------------------
void Vec3::ClampLength(float maxLength)
{
	if (GetLength() < maxLength)
	{
		return;
	}

	SetLength( maxLength );
}

//--------------------------------------------------------------------------------------------
void Vec3::SetFromText(char const* text)
{
	Strings vectorValues = SplitStringOnDelimiter(text, ',');
	if (vectorValues.size() != 3)
	{
		ERROR_RECOVERABLE("WARNING: Incorrect number of commas to set vector values from text");
	}
	x = static_cast<float>( atof(vectorValues[0].c_str()) );
	y = static_cast<float>( atof(vectorValues[1].c_str()) );
	z = static_cast<float>( atof(vectorValues[2].c_str()) );
}

//--------------------------------------------------------------------------------------------
void Vec3::SetFromStrings(Strings const& strings)
{
	//#ToDo error checking
	//size_t numVals = strings.size();

	x = static_cast<float>( atof(strings[0].c_str()) );
	y = static_cast<float>( atof(strings[1].c_str()) );
	z = static_cast<float>( atof(strings[2].c_str()) );
}

//--------------------------------------------------------------------------------------------
float Vec3::GetLength() const
{
	return sqrtf(( x * x ) + ( y * y ) + ( z * z ));
}

float Vec3::GetLengthXY() const
{
	return sqrtf(( x * x ) + ( y * y ));
}

float Vec3::GetLengthSquared() const
{
	return ( x * x ) + ( y * y ) + ( z * z );
}

float Vec3::GetLengthXYSquared() const
{
	return ( x * x ) + ( y * y );
}

float Vec3::GetAngleAboutZRadians() const
{
	return atan2f( y, x );
}

float Vec3::GetAngleAboutZDegrees() const
{
	return Atan2Degrees( y, x );
}

Vec3 const Vec3::GetRotatedAboutZRadians(float deltaRadians) const
{
	float lengthXY = GetLengthXY();
	float orientationRadians = GetAngleAboutZRadians() + deltaRadians;
	return Vec3(lengthXY * cosf(orientationRadians), lengthXY * sinf(orientationRadians), z);
}

Vec3 const Vec3::GetRotatedAboutZDegrees(float deltaDegrees) const
{
	float lengthXY = GetLengthXY();
	float orientationDegrees = GetAngleAboutZDegrees() + deltaDegrees;
	return Vec3(lengthXY * CosDegrees(orientationDegrees), lengthXY * SinDegrees(orientationDegrees), z);	
}

Vec3 const Vec3::GetClamped(float maxLength) const
{
	if (GetLength() < maxLength)
	{
		return Vec3( x, y, z );
	}
	
	return Vec3();
}

Vec3 const Vec3::GetNormalized() const
{
	float length = GetLength();
	if (length == 0.f)
	{
		return Vec3::ZERO;
	}

	float scaleFactor = 1.f / GetLength();
	return Vec3( x*scaleFactor, y*scaleFactor, z*scaleFactor );
}

bool Vec3::operator==(Vec3 const& compare) const
{
	return ( x == compare.x && y == compare.y && z == compare.z );
}

bool Vec3::operator!=(Vec3 const& compare) const
{
	return ( x != compare.x || y != compare.y || z != compare.z );
}

Vec3 const Vec3::operator+(Vec3 const& vecToAdd) const
{
	return Vec3( x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z );
}

const Vec3 Vec3::operator-(const Vec3& vecToSubtract) const
{
	return Vec3( x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z);
}

//--------------------------------------------------------------------------------------------
const Vec3 Vec3::operator-() const
{
	return Vec3( -x, -y, -z );
}

//--------------------------------------------------------------------------------------------
void Vec3::operator+=(Vec2 const& vec2ToAdd)
{
	x += vec2ToAdd.x;
	y += vec2ToAdd.y;
}

//--------------------------------------------------------------------------------------------
void Vec3::operator=(Vec2 const& copyFromXY)
{
	x = copyFromXY.x;
	y = copyFromXY.y;
}

Vec3 const Vec3::operator*(float uniformScale) const
{
	return Vec3( uniformScale * x, uniformScale * y, uniformScale * z );
}

Vec3 const Vec3::operator/(float inverseScale) const
{
	return Vec3( x / inverseScale, y / inverseScale, z / inverseScale );
}

void Vec3::operator+=(Vec3 const& vecToAdd)
{
	x = x + vecToAdd.x;
	y = y + vecToAdd.y;
	z = z + vecToAdd.z;
}

void Vec3::operator-=(Vec3 const& vecToSubtract)
{
	x = x - vecToSubtract.x;
	y = y - vecToSubtract.y;
	z = z - vecToSubtract.z;
}

void Vec3::operator*=(float uniformScale)
{
	x = x * uniformScale;
	y = y * uniformScale;
	z = z * uniformScale;
}

void Vec3::operator/=(float inverseScale)
{
	x = x / inverseScale;
	y = y / inverseScale;
	z = z / inverseScale;
}

void Vec3::operator=(Vec3 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

Vec3 const operator*(float uniformScale, Vec3 const& vecToScale)
{
	return Vec3( vecToScale.x * uniformScale, vecToScale.y * uniformScale, vecToScale.z * uniformScale );
}
