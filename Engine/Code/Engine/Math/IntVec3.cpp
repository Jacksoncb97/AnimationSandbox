#include "Engine/Math/IntVec3.hpp"

IntVec3 const IntVec3::ZERO = IntVec3(0,0,0);

//--------------------------------------------------------------------------------------------
IntVec3::IntVec3(int initialX,int initialY,int initialZ)
	:x(initialX)
	,y(initialY)
	,z(initialZ)
{

}

//--------------------------------------------------------------------------------------------
IntVec3::IntVec3(IntVec3 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

//--------------------------------------------------------------------------------------------
IntVec3 IntVec3::operator+(IntVec3 const& intVec3ToAdd)
{
	return IntVec3(x + intVec3ToAdd.x, y + intVec3ToAdd.y, z + intVec3ToAdd.z);
}

//--------------------------------------------------------------------------------------------
IntVec3 IntVec3::operator-(IntVec3 const& intVec3ToSub)
{
	return IntVec3(x - intVec3ToSub.x, y - intVec3ToSub.y, z - intVec3ToSub.z);
}

//--------------------------------------------------------------------------------------------
void IntVec3::operator=(IntVec3 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

