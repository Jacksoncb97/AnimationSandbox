#pragma once
#include "Engine/Core/EngineCommon.hpp"

struct ConvexHull2D;

//--------------------------------------------------------------------------------------------
struct ConvexPoly2D
{
public:
	ConvexPoly2D() {};
	~ConvexPoly2D() {};

	void AddPoint(Vec2 newPoint);
	void SetPoint(int index, Vec2 position);

	ConvexHull2D CalculateHull() const;
	Vec2 GetPoint(int pointIndex) const;
	float GetMinX() const;
	float GetMaxX() const;
	float GetMinY() const;
	float GetMaxY() const;
	int	GetNumPoints() const;

private:
	std::vector<Vec2> m_pointsCounterclockwise;
};
