#include "Engine/Math/Triangle.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
Triangle::Triangle(Vec2 a, Vec2 b, Vec2 c)
	:pointA(a)
	,pointB(b)
	,pointC(c)
{

}

//--------------------------------------------------------------------------------------------
Triangle::Triangle(Vec2 a, TriangleEdge edge)
{
	Vec2 edgeDir = (edge.endPoint - edge.startPoint).GetNormalized();
	Vec2 dirToNewPoint = (a - edge.startPoint).GetNormalized();

	if (DotProduct2D(edgeDir, dirToNewPoint) < 0.f)
	{
		pointA = a;
		pointB = edge.startPoint;
		pointC = edge.endPoint;
	}
	else
	{
		pointA = edge.startPoint;
		pointB = a;
		pointC = edge.endPoint;
	}
}

//--------------------------------------------------------------------------------------------
Vec3 Triangle::ClampBarycentricCoord(Vec3 baryCentricCoord) const
{
	if (baryCentricCoord.x < 0.f)
	{
		float total = baryCentricCoord.y + baryCentricCoord.z;
		baryCentricCoord.x = 0.f;
		baryCentricCoord.y = baryCentricCoord.y / total;
		baryCentricCoord.z = baryCentricCoord.z / total;
	}

	if (baryCentricCoord.y < 0.f)
	{
		float total = baryCentricCoord.x + baryCentricCoord.z;
		baryCentricCoord.x = baryCentricCoord.x / total;
		baryCentricCoord.y = 0.f;
		baryCentricCoord.z = baryCentricCoord.z / total;
	}

	if (baryCentricCoord.z < 0.f)
	{
		float total = baryCentricCoord.x + baryCentricCoord.y;
		baryCentricCoord.x = baryCentricCoord.x / total;
		baryCentricCoord.y = baryCentricCoord.y / total;
		baryCentricCoord.z = 0.f;
	}

	return baryCentricCoord;
}

//--------------------------------------------------------------------------------------------
Vec2 Triangle::GetPointAtBarycentricCoord(Vec3 baryCoord) const
{
	Vec2 point;
	point.x = baryCoord.x * pointA.x + baryCoord.y * pointB.x + baryCoord.z * pointC.x;
	point.y = baryCoord.x * pointA.y + baryCoord.y * pointB.y + baryCoord.z * pointC.y;
	return point;
}

//--------------------------------------------------------------------------------------------
bool Triangle::SharesVertexWith(Triangle const& triangle) const
{
	if (pointA == triangle.pointA || pointA == triangle.pointB || pointA == triangle.pointC)
	{
		return true;
	}

	if (pointB == triangle.pointA || pointB == triangle.pointB || pointB == triangle.pointC)
	{
		return true;
	}

	if (pointC == triangle.pointA || pointC == triangle.pointB || pointC == triangle.pointC)
	{
		return true;
	}

	return false;
}

//--------------------------------------------------------------------------------------------
TriangleEdge Triangle::GetEdge(int edgeIndex) const
{
	TriangleEdge edge;
	if (edgeIndex == 0)
	{
		edge.startPoint = pointA;
		edge.endPoint = pointB;
	}
	else if (edgeIndex == 1)
	{
		edge.startPoint = pointB;
		edge.endPoint = pointC;
	}
	else
	{
		edge.startPoint = pointC;
		edge.endPoint = pointA;
	}
	return edge;
}

//--------------------------------------------------------------------------------------------
bool Triangle::SharesEdge(TriangleEdge const& compareEdge) const
{
	TriangleEdge myEdges[3];

	myEdges[0] = GetEdge(0);
	myEdges[1] = GetEdge(1);
	myEdges[2] = GetEdge(2);

	if (myEdges[0] == compareEdge || myEdges[1] == compareEdge || myEdges[2] == compareEdge)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//--------------------------------------------------------------------------------------------
bool TriangleEdge::operator==(TriangleEdge const& compare) const
{
	return (startPoint == compare.startPoint && endPoint == compare.endPoint) || (startPoint == compare.endPoint && endPoint == compare.startPoint);
}
