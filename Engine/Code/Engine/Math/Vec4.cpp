#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec2.hpp"

Vec4::Vec4(float initialX,float initialY,float initialZ,float initialW)
{
	x = initialX;
	y = initialY;
	z = initialZ;
	w = initialW;
}

Vec4::Vec4(Vec2 const& initialXY,float initialZ /*= 0.f*/,float initialW /*= 0.f */)
{
	x = initialXY.x;
	y = initialXY.y;
	z = initialZ;
	w = initialW;
}

Vec4::Vec4(Vec3 const& initialXYZ,float initialW /*= 0.f*/)
{
	x = initialXYZ.x;
	y = initialXYZ.y;
	z = initialXYZ.z;
	w = initialW;
}

Vec4 const Vec4::operator+(Vec4 const& vecToAdd) const
{
	return Vec4( x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z, + w + vecToAdd.w );
}

Vec4 const Vec4::operator-(const Vec4& vecToSubtract) const
{
	return Vec4 ( x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z, w - vecToSubtract.w );
}

void Vec4::operator/=(float inverseScale)
{
	x /= inverseScale;
	y /= inverseScale;
	z /= inverseScale;
	w /= inverseScale;
}

void Vec4::operator=(Vec4 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
	w = copyFrom.w;
}

Vec4 const Vec4::operator*(float uniformScale) const
{
	return Vec4 ( uniformScale * x, uniformScale * y, uniformScale * z, uniformScale * w );
}

Vec4 const Vec4::operator/(float inverseScale) const
{
	return Vec4 ( x / inverseScale, y / inverseScale, z / inverseScale, w / inverseScale );
}

void Vec4::operator*=(float uniformScale)
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
	w *= uniformScale;
}

void Vec4::operator-=(Vec4 const& vecToSubtract)
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
	w -= vecToSubtract.w;
}

void Vec4::operator+=(Vec4 const& vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
	w += vecToAdd.w;
}

bool Vec4::operator!=(Vec4 const& compare) const
{
	return (x != compare.x || y != compare.y || z == compare.z || w != compare.w);
}

bool Vec4::operator==(Vec4 const& compare) const
{
	return (x == compare.x && y == compare.y && z == compare.z && w == compare.w);
}

Vec4 const operator*(float uniformScale,Vec4 const& vecToScale)
{
	return vecToScale * uniformScale;
}
