#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

//--------------------------------------------------------------------------------------------
//essentially a line segment
struct TriangleEdge
{
	Vec2 startPoint;
	Vec2 endPoint;

	bool operator==(TriangleEdge const& compare) const;
};

//--------------------------------------------------------------------------------------------
struct Triangle
{
	Vec2 pointA;
	Vec2 pointB;
	Vec2 pointC;

	Triangle() {};
	explicit Triangle(Vec2 a, Vec2 b, Vec2 c);
	explicit Triangle(Vec2 a, TriangleEdge edge);

	Vec3 ClampBarycentricCoord(Vec3 baryCoord) const;
	Vec2 GetPointAtBarycentricCoord(Vec3 baryCoord) const;
	bool SharesVertexWith(Triangle const& triangle) const;

	TriangleEdge GetEdge(int edgeIndex) const;
	bool SharesEdge(TriangleEdge const& triangle) const;
};