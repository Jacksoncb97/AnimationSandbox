#include "Engine/Math/ConvexPoly2D.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/ConvexHull2D.hpp"

//--------------------------------------------------------------------------------------------
void ConvexPoly2D::AddPoint(Vec2 newPoint)
{
	//#ToDo handle adding point to ensure points are still in counter clockwise order
	//for now just assume use is adding points in the right order

	m_pointsCounterclockwise.push_back(newPoint);
}

//--------------------------------------------------------------------------------------------
void ConvexPoly2D::SetPoint(int index, Vec2 position)
{
	m_pointsCounterclockwise[index] = position;
}

//--------------------------------------------------------------------------------------------
ConvexHull2D ConvexPoly2D::CalculateHull() const
{
	ConvexHull2D hull2D;

	for (int i = 0; i < m_pointsCounterclockwise.size(); i++)
	{
		int nextIdx = i + 1;
		if (i == m_pointsCounterclockwise.size() - 1)
		{
			nextIdx = 0;
		}
		
		Plane2D hullPlane;

		Vec2 point1 = GetPoint(i);
		Vec2 point2 = GetPoint(nextIdx);

		hullPlane.m_planeNormal = (point2 - point1).GetNormalized().GetRotatedMinus90Degrees();
		hullPlane.m_distFromOrigin = DotProduct2D(point1, hullPlane.m_planeNormal);

		hull2D.m_boundingPlanes.emplace_back(hullPlane);
	}
	return hull2D;
}

//--------------------------------------------------------------------------------------------
Vec2 ConvexPoly2D::GetPoint(int pointIndex) const
{
	return m_pointsCounterclockwise[pointIndex];
}

//--------------------------------------------------------------------------------------------
float ConvexPoly2D::GetMinX() const
{
	float minX = m_pointsCounterclockwise[0].x;
	for (int i = 0; i < GetNumPoints(); i++)
	{
		minX = MinFloat(minX, GetPoint(i).x);
	}

	return minX;
}

//--------------------------------------------------------------------------------------------
float ConvexPoly2D::GetMaxX() const
{
	float maxX = m_pointsCounterclockwise[0].x;
	for (int i = 0; i < GetNumPoints(); i++)
	{
		maxX = MaxFloat(maxX, GetPoint(i).x);
	}

	return maxX;
}

//--------------------------------------------------------------------------------------------
float ConvexPoly2D::GetMinY() const
{
	float minY = m_pointsCounterclockwise[0].y;
	for (int i = 0; i < GetNumPoints(); i++)
	{
		minY = MinFloat(minY, GetPoint(i).y);
	}

	return minY;
}

//--------------------------------------------------------------------------------------------
float ConvexPoly2D::GetMaxY() const
{
	float maxY = m_pointsCounterclockwise[0].y;
	for (int i = 0; i < GetNumPoints(); i++)
	{
		maxY = MaxFloat(maxY, GetPoint(i).y);
	}

	return maxY;
}

//--------------------------------------------------------------------------------------------
int ConvexPoly2D::GetNumPoints() const
{
	return (int)m_pointsCounterclockwise.size();
}
