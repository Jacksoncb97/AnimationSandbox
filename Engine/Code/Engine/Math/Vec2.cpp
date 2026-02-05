#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/Vec3.hpp"
#include <math.h>
//#include "Engine/Core/EngineCommon.hpp"


Vec2 Vec2::ONE		= Vec2( 1.f, 1.f );
Vec2 Vec2::ZERO		= Vec2( 0.f, 0.f );
Vec2 Vec2::RIGHT	= Vec2( 1.f, 0.f );
Vec2 Vec2::UP		= Vec2( 0.f, 1.f );
Vec2 Vec2::LEFT		= Vec2( -1.f, 0.f );
Vec2 Vec2::DOWN		= Vec2( 0.f, -1.f );

//-----------------------------------------------------------------------------------------------
Vec2::Vec2( const Vec2& copy )
	: x( copy.x )
	, y( copy.y )
{
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( float initialX, float initialY )
	: x( initialX )
	, y( initialY )
{
}

Vec2::Vec2(IntVec2 const& intVec2ToConvert)
{
	x = static_cast<float>(intVec2ToConvert.x);
	y = static_cast<float>(intVec2ToConvert.y);
}

//--------------------------------------------------------------------------------------------
Vec2::Vec2(Vec3 const& vec3XY)
{
	x = vec3XY.x;
	y = vec3XY.y;
}

Vec2 const Vec2::MakeFromPolarRadians(float orientationRadians, float length)
{
	return Vec2( length * cosf( orientationRadians ), length * sinf( orientationRadians ) );
}

Vec2 const Vec2::MakeFromPolarDegrees(float orientationDegrees, float length /*= 1.0f */)
{
	return Vec2(  length * CosDegrees( orientationDegrees ), length * SinDegrees( orientationDegrees ) );
}

float Vec2::GetLength() const
{
	return sqrtf((x*x) + (y*y));
}

float Vec2::GetLengthSquared() const
{
	return (( x * x ) + ( y * y));
}

float Vec2::GetOrientationRadians() const
{
	return atan2f( y, x );
}

float Vec2::GetOrientationDegrees() const
{
	return Atan2Degrees( y , x );
}

Vec2 const Vec2::GetRotatedMinus90Degrees() const
{
	return Vec2( y, -x);
}

Vec2 const Vec2::GetRotatedRadians(float deltaRadians) const
{
	float length = GetLength();
	float orientationRadians = GetOrientationRadians() + deltaRadians;
	return Vec2( length * cosf(orientationRadians), length * sinf(orientationRadians) );
}

Vec2 const Vec2::GetRotatedDegrees(float deltaDegrees) const
{
	float length = GetLength();
	float orientationDegrees = GetOrientationDegrees() + deltaDegrees;
	return Vec2( length * CosDegrees(orientationDegrees), length * SinDegrees(orientationDegrees) );
}

Vec2 const Vec2::GetClamped(float maxLength) const
{
	if (GetLength() < maxLength)
	{
		return Vec2( x ,y );
	}
	float orientationDegrees = GetOrientationDegrees();
	return Vec2( maxLength * CosDegrees( orientationDegrees ), maxLength * SinDegrees( orientationDegrees ) );
}

void Vec2::Normalize()
{
	float length = GetLength();
	x = x / length;
	y = y / length;
}

float Vec2::NormalizeAndGetPreviousLength()
{
	float previousLength = GetLength();
	Normalize();
	return previousLength;
}


void Vec2::Reflect(Vec2 const& surfaceNormal)
{
	Vec2 reflected = GetReflected(surfaceNormal);
	x = reflected.x;
	y = reflected.y;
}

//--------------------------------------------------------------------------------------------
void Vec2::Bounce(Vec2 const& surfaceNormal,float elasticity)
{
	float magnitudeinNormal = DotProduct2D((*this),surfaceNormal);
	Vec2 vectorComponentInN = magnitudeinNormal * surfaceNormal;
	Vec2 vectorComponentInT = (*this) - vectorComponentInN;
	Vec2 reflected = vectorComponentInT - (vectorComponentInN * elasticity);
	x = reflected.x;
	y = reflected.y;
}

void Vec2::SetFromText(const char* text)
{
	Strings vectorValues = SplitStringOnDelimiter(text, ',');
	if (vectorValues.size() != 2)
	{
		ERROR_RECOVERABLE("WARNING: Incorrect number of commas to set vector values from text");
	}
	x = static_cast<float>( atof(vectorValues[0].c_str()) );
	y = static_cast<float>( atof(vectorValues[1].c_str()) );
}

//--------------------------------------------------------------------------------------------
void Vec2::SetFromStrings(Strings const& asStrings)
{
	//#ToDo error checking
	x = static_cast<float>(atof(asStrings[0].c_str()));
	y = static_cast<float>(atof(asStrings[1].c_str()));
}

Vec2 const Vec2::GetNormalized() const
{
	float length = GetLength();
	return Vec2(x/length, y/ length);
}

Vec2 const Vec2::GetReflected(Vec2 const& surfaceNormal) const
{
	float magnitudeinNormal = DotProduct2D((*this), surfaceNormal);
	Vec2 vectorComponentInN = magnitudeinNormal * surfaceNormal;
	Vec2 vectorComponentInT = (*this) - vectorComponentInN;
	Vec2 reflected = vectorComponentInT - vectorComponentInN;
	return reflected;
}

void Vec2::SetOrientationRadians(float newOrientationRadians)
{
	float length = GetLength();
	x = length * cosf( newOrientationRadians );
	y = length * sinf( newOrientationRadians );
}

void Vec2::SetOrientationDegrees(float newOrientationDegrees)
{
	float length = GetLength();
	x = length * CosDegrees( newOrientationDegrees );
	y = length * SinDegrees( newOrientationDegrees );
}

void Vec2::SetPolarRadians(float newOrientationRadians, float newLength)
{
	x = newLength * cosf( newOrientationRadians );
	y = newLength * sinf( newOrientationRadians );
}

void Vec2::SetPolarDegrees(float newOrientationDegrees, float newLength)
{
	x = newLength * CosDegrees( newOrientationDegrees );
	y = newLength * SinDegrees( newOrientationDegrees );
}

void Vec2::Rotate90Degrees()
{
	float temp = x;
	x = -y;
	y = temp;
}

void Vec2::RotateMinus90Degrees()
{
	float temp = x;
	x = y;
	y = -temp;
}

void Vec2::RotateRadians(float deltaRadians)
{
	float length = GetLength();
	float orientationRadians = GetOrientationRadians() + deltaRadians;
	x = length * cosf( orientationRadians );
	y = length * sinf( orientationRadians );
}

void Vec2::RotateDegrees(float deltaDegrees)
{
	float length = GetLength();
	float orientationDegrees = GetOrientationDegrees() + deltaDegrees;
	x = length * CosDegrees(orientationDegrees);
	y = length * SinDegrees(orientationDegrees);
}

void Vec2::SetLength(float newLength)
{
	Vec2 directionVector = GetNormalized();
	x = directionVector.x * newLength;
	y = directionVector.y * newLength;
}

void Vec2::ClampLength(float maxLength)
{
	//#ToDo optimize without trig
	if (GetLength() < maxLength)
	{
		return;
	}
	float orientationdegrees = GetOrientationDegrees();
	x = maxLength * CosDegrees(orientationdegrees);
	y = maxLength * SinDegrees(orientationdegrees);
}

Vec2 const Vec2::GetRotated90Degrees() const
{
	return Vec2(-y,x);
}

//-----------------------------------------------------------------------------------------------
const Vec2 Vec2::operator + ( const Vec2& vecToAdd ) const
{
	return Vec2( x + vecToAdd.x, y + vecToAdd.y );
}


//-----------------------------------------------------------------------------------------------
const Vec2 Vec2::operator-( const Vec2& vecToSubtract ) const
{
	return Vec2( x - vecToSubtract.x, y - vecToSubtract.y );
}


//------------------------------------------------------------------------------------------------
const Vec2 Vec2::operator-() const
{
	return Vec2( -x, -y );
}


//-----------------------------------------------------------------------------------------------
const Vec2 Vec2::operator*( float uniformScale ) const
{
	return Vec2( x * uniformScale, y * uniformScale );
}


//------------------------------------------------------------------------------------------------
const Vec2 Vec2::operator*( const Vec2& vecToMultiply ) const
{
	return Vec2( x * vecToMultiply.x, y * vecToMultiply.y );
}


//-----------------------------------------------------------------------------------------------
const Vec2 Vec2::operator/( float inverseScale ) const
{
	return Vec2( x / inverseScale, y / inverseScale );
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator+=( const Vec2& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator-=( const Vec2& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator/=( const float uniformDivisor )
{
	x /= uniformDivisor;
	y /= uniformDivisor;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator=( const Vec2& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}


//-----------------------------------------------------------------------------------------------
const Vec2 operator*( float uniformScale, const Vec2& vecToScale )
{
	return Vec2( vecToScale.x * uniformScale, vecToScale.y * uniformScale );
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator==( const Vec2& compare ) const
{
	if (x == compare.x && y == compare.y)
	{
		return true;
	}
	return false;
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator!=( const Vec2& compare ) const
{
	if (x != compare.x || y != compare.y)
	{
		return true;
	}
	return false;
}


