#pragma once
#include "Engine/Math/Vec2.hpp"

struct Plane2D
{
public:
	Vec2 m_planeNormal;
	float m_distFromOrigin;

public:
	bool IsPointBehind(Vec2 point) const;
};
