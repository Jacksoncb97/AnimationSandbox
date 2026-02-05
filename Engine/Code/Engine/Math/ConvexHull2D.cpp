#include "Engine/Math/ConvexHull2D.hpp"

//--------------------------------------------------------------------------------------------
bool ConvexHull2D::IsPointInside(Vec2 point) const
{
	for (int i = 0; i < (int)m_boundingPlanes.size(); i++)
	{
		if (!m_boundingPlanes[i].IsPointBehind(point))
		{
			return false;
		}
	}

	return true;
}
