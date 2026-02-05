#include "Engine/Math/Plane2D.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
bool Plane2D::IsPointBehind(Vec2 point) const
{
	if (DotProduct2D(point, m_planeNormal) > m_distFromOrigin)
	{
		return false;
	}
	else
	{
		return true;
	}
}
