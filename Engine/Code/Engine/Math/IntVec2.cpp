#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <math.h>

IntVec2 IntVec2::ZERO	= IntVec2(0,0);
IntVec2 IntVec2::ONE	= IntVec2(1,1);
IntVec2 IntVec2::RIGHT	= IntVec2(1,0);
IntVec2 IntVec2::UP		= IntVec2(0,1);
IntVec2 IntVec2::LEFT	= IntVec2(-1,0);
IntVec2 IntVec2::DOWN	= IntVec2(0,-1);

IntVec2::IntVec2(IntVec2 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
}

IntVec2::IntVec2(int initialX,int initialY)
	:x(initialX)
	,y(initialY)
{
}

IntVec2::IntVec2(Vec2 const& vec2ToConvert)
{
	x = static_cast<int>(vec2ToConvert.x);
	y = static_cast<int>(vec2ToConvert.y);
}

float IntVec2::GetLength() const
{
	return sqrtf(static_cast<float>(GetLengthSquared()));
}

int IntVec2::GetLengthSquared() const
{
	return ( x * x ) + ( y * y );
}

int IntVec2::GetTaxicabLength() const
{
	return abs(x) + abs(y);
}

float IntVec2::GetOrientationRadians() const
{
	return atan2f( float(y), float(x));
}

float IntVec2::GetOrientationDegrees() const
{
	return Atan2Degrees( float(y), float(x) );
}

IntVec2 const IntVec2::GetRotated90Degrees() const
{
	return IntVec2( -y, x );
}

IntVec2 const IntVec2::GetRotatedMinus90Degrees() const
{
	return IntVec2(y,-x);
}

void IntVec2::Rotate90Degrees()
{
	int temp = x;
	x = -y;
	y = temp;
}

void IntVec2::RotateMinus90Degrees()
{
	int temp = x;
	x = y;
	y = -temp;
}

void IntVec2::SetFromText(const char* text)
{
	Strings intVectorValues = SplitStringOnDelimiter(text,',');
	if(intVectorValues.size() != 2)
	{
		ERROR_RECOVERABLE("WARNING: Incorrect number of commas to set vector values from text");
	}
	x = atoi(intVectorValues[0].c_str());
	y = atoi(intVectorValues[1].c_str());
}

const IntVec2 IntVec2::operator-(const IntVec2& intVecToSubtract) const
{
	return IntVec2(x - intVecToSubtract.x, y - intVecToSubtract.y);
}

const IntVec2 IntVec2::operator+(const IntVec2& intVecToAdd) const
{
	return IntVec2(x + intVecToAdd.x, y + intVecToAdd.y);
}

void IntVec2::operator+=(IntVec2 const& intVecToAdd)
{
	x += intVecToAdd.x;
	y += intVecToAdd.y;
}

//--------------------------------------------------------------------------------------------
bool IntVec2::operator!=(IntVec2 const& compare) const
{
	return (x != compare.x) || (y != compare.y);
}

bool IntVec2::operator==(IntVec2 const& compare) const
{
	return (x == compare.x) && (y == compare.y);
}
