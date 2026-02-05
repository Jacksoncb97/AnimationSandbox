#pragma once
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/Plane2D.hpp"

//--------------------------------------------------------------------------------------------
struct ConvexHull2D
{
public:
	std::vector<Plane2D> m_boundingPlanes;

public:
	bool IsPointInside(Vec2 point) const;
};
