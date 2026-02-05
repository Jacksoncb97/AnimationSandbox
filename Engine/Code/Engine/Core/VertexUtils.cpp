#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Triangle.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/ConvexPoly2D.hpp"
#include "Engine/Math/Plane2D.hpp"
#include "Engine/Animation/Skeleton.hpp"

//--------------------------------------------------------------------------------------------
void AddVertsForAABB2D(VertexArray& verts, AABB2 const& bounds, Rgba8 const& color,
						Vec2 const& uvAtMins /*= Vec2::ZERO*/, Vec2 const& uvAtMaxs /*= Vec2::ONE*/)
{
	float xMin = bounds.m_mins.x;
	float yMin = bounds.m_mins.y;
	float xMax = bounds.m_maxs.x;
	float yMax = bounds.m_maxs.y;

	Vec2 uvAtTopLeft = Vec2(uvAtMins.x, uvAtMaxs.y);
	Vec2 uvAtBottomRight = Vec2(uvAtMaxs.x, uvAtMins.y);

	//first triangle
	Vertex_PCU vert1(Vec3(xMin,yMax,0.f), color, uvAtTopLeft);
	Vertex_PCU vert2(Vec3(xMin,yMin,0.f), color, uvAtMins);
	Vertex_PCU vert3(Vec3(xMax,yMin,0.f), color, uvAtBottomRight);
	//second triangle
	Vertex_PCU vert4(Vec3(xMin,yMax,0.f), color, uvAtTopLeft);
	Vertex_PCU vert5(Vec3(xMax,yMin,0.f), color, uvAtBottomRight);
	Vertex_PCU vert6(Vec3(xMax,yMax,0.f), color, uvAtMaxs);
	 
	verts.push_back(vert1);
	verts.push_back(vert2);
	verts.push_back(vert3);
	verts.push_back(vert4);
	verts.push_back(vert5);
	verts.push_back(vert6);
}

void AddVertsForDisc2D(VertexArray& verts,Vec2 const& center, float radius, Rgba8 const& color)
{
	constexpr int NUM_VERTS = 54;
	constexpr int NUM_SIDES = NUM_VERTS/3;
	constexpr float ANGLE_STEP = 360.f / NUM_SIDES;

	float currentAngle = 0.0f;
	for(int sideNum = 0; sideNum < NUM_SIDES; sideNum++)
	{
		Vec3 centerVertPosition = Vec3(center.x, center.y, 0);
		Vec3 bottomVertPosition =  centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);
		currentAngle += ANGLE_STEP;
		Vec3 topVertPosition = centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);

		//temporary, will have to pass in actual UVs later

		Vertex_PCU vert1(centerVertPosition,color,Vec2(RangeMap(centerVertPosition.x, -radius, radius, 0.f, 1.f),RangeMap(centerVertPosition.y, -radius, radius, 0.f, 1.f)));
		Vertex_PCU vert2(bottomVertPosition,color,Vec2(RangeMap(bottomVertPosition.x, -radius, radius, 0.f, 1.f),RangeMap(bottomVertPosition.y, -radius, radius, 0.f, 1.f)));
		Vertex_PCU vert3(topVertPosition,color,Vec2(RangeMap(topVertPosition.x, -radius, radius, 0.f, 1.f),RangeMap(topVertPosition.y, -radius, radius, 0.f, 1.f)));

		verts.push_back(vert1);
		verts.push_back(vert2);
		verts.push_back(vert3);
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForOBB2D( VertexArray& verts,OBB2 const& orientedBox,Rgba8 const& color, Vec2 const& uvAtMins, Vec2 const& uvAtMaxs )
{
	//TODO add a function to OBB2 to get it's corner points
	Vec2 jBasis = orientedBox.m_iBasisNormal.GetRotated90Degrees();
	Vec2 iBasis = orientedBox.m_iBasisNormal;

	Vec2 bottomLeftCorner = orientedBox.m_center - (iBasis * orientedBox.m_halfDimensions.x) - (jBasis * orientedBox.m_halfDimensions.y);
	Vec2 topLeftCorner = orientedBox.m_center - (iBasis * orientedBox.m_halfDimensions.x) + (jBasis * orientedBox.m_halfDimensions.y);
	Vec2 bottomRightCorner = orientedBox.m_center + (iBasis * orientedBox.m_halfDimensions.x) - (jBasis * orientedBox.m_halfDimensions.y);
	Vec2 topRightCorner = orientedBox.m_center + (iBasis * orientedBox.m_halfDimensions.x) + (jBasis * orientedBox.m_halfDimensions.y);

	Vec2 uvAtTopLeft =		Vec2(uvAtMins.x, uvAtMaxs.y);
	Vec2 uvAtBottomRight =	Vec2(uvAtMaxs.x, uvAtMins.y);

	//first triangle
	Vertex_PCU vert1(Vec3(bottomLeftCorner, 0.f),	color,	uvAtMins);
	Vertex_PCU vert2(Vec3(topLeftCorner, 0.f),		color,	uvAtTopLeft);
	Vertex_PCU vert3(Vec3(bottomRightCorner, 0.f),	color,	uvAtBottomRight);
	//second triangle										
	Vertex_PCU vert4(Vec3(topLeftCorner, 0.f),		color,	uvAtTopLeft);
	Vertex_PCU vert5(Vec3(bottomRightCorner, 0.f),	color,	uvAtBottomRight);
	Vertex_PCU vert6(Vec3(topRightCorner, 0.f),		color,	uvAtMaxs);

	verts.push_back(vert1);
	verts.push_back(vert2);
	verts.push_back(vert3);
	verts.push_back(vert4);
	verts.push_back(vert5);
	verts.push_back(vert6);
}

//--------------------------------------------------------------------------------------------
void AddVertsForCapsuleBone2D(std::vector<Vertex_PCU>& verts,Vec2 const& boneStart,Vec2 const& boneEnd,float radius,Rgba8 const& color)
{
	//Add verts for inner 'Bone'
	Vec2 LineForward = (boneEnd - boneStart).GetNormalized();
	Vec2 LeftRotated90 = LineForward.GetRotated90Degrees();

	Vec3 LeftStartPos = Vec3(boneStart,0) + radius * Vec3(LeftRotated90,0);
	Vec3 RightStartPos = Vec3(boneStart,0) - radius * Vec3(LeftRotated90,0);
	Vec3 LeftEndPos = Vec3(boneEnd,0) + radius * Vec3(LeftRotated90,0);
	Vec3 RightEndPos = Vec3(boneEnd,0) - radius * Vec3(LeftRotated90,0);

	Vertex_PCU boxVert1(LeftStartPos,color,Vec2::ZERO);
	Vertex_PCU boxVert2(RightStartPos,color,Vec2::ZERO);
	Vertex_PCU boxVert3(LeftEndPos,color,Vec2::ZERO);

	Vertex_PCU boxVert4(RightStartPos,color,Vec2::ZERO);
	Vertex_PCU boxVert5(LeftEndPos,color,Vec2::ZERO);
	Vertex_PCU boxVert6(RightEndPos,color,Vec2::ZERO);

	verts.push_back(boxVert1);
	verts.push_back(boxVert2);
	verts.push_back(boxVert3);

	verts.push_back(boxVert4);
	verts.push_back(boxVert5);
	verts.push_back(boxVert6);
}

void AddVertsForCapsule2D(VertexArray& verts,Vec2 const& boneStart,Vec2 const& boneEnd,float radius,Rgba8 const& color)
{
	AddVertsForCapsuleBone2D(verts, boneStart, boneEnd, radius, color);
	//Add verts for outer semi-circles
	Vec2 LineForward = (boneEnd - boneStart).GetNormalized();
	Vec2 LeftRotated90 = LineForward.GetRotated90Degrees();

	constexpr int NUM_VERTS = 54;
	constexpr int NUM_SIDES = NUM_VERTS/3;
	constexpr float ANGLE_STEP = 180.f / NUM_SIDES;
	float startingAngle = LeftRotated90.GetOrientationDegrees();
	float currentAngle = startingAngle;

	for (int sideNum = 0; sideNum < NUM_SIDES; sideNum++)
	{
		Vec3 centerVertPosition = Vec3(boneStart, 0);
		Vec3 bottomVertPosition =  centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);
		currentAngle += ANGLE_STEP;
		Vec3 topVertPosition = centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);

		Vertex_PCU vert1(centerVertPosition,color,Vec2::ZERO);
		Vertex_PCU vert2(bottomVertPosition,color,Vec2::ZERO);
		Vertex_PCU vert3(topVertPosition,color,Vec2::ZERO);

		verts.push_back(vert1);
		verts.push_back(vert2);
		verts.push_back(vert3);
	}

	for(int sideNum = 0; sideNum < NUM_SIDES; sideNum++)
	{
		Vec3 centerVertPosition = Vec3(boneEnd,0);
		Vec3 bottomVertPosition =  centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);
		currentAngle += ANGLE_STEP;
		Vec3 topVertPosition = centerVertPosition + Vec3(radius*CosDegrees(currentAngle),radius*SinDegrees(currentAngle),0.f);

		Vertex_PCU vert1(centerVertPosition,color,Vec2::ZERO);
		Vertex_PCU vert2(bottomVertPosition,color,Vec2::ZERO);
		Vertex_PCU vert3(topVertPosition,color,Vec2::ZERO);

		verts.push_back(vert1);
		verts.push_back(vert2);
		verts.push_back(vert3);
	}
}

void AddVertsForLineSegment2D(VertexArray& verts,Vec2 const& start,Vec2 const& end,float thickness,Rgba8 const& color)
{
	Vec2 LineForward = (end - start).GetNormalized();
	float LineHeight = thickness * 0.5f;
	Vec2 LeftRotated90 = LineForward.GetRotated90Degrees();
	Vec2 RightRotated90 = LineForward.GetRotatedMinus90Degrees();

	Vec3 StartingLeft(start.x + (LineHeight * LeftRotated90.x) - (LineHeight * LineForward.x),
		start.y + (LineHeight * LeftRotated90.y) - (LineHeight * LineForward.y),
		0.f);

	Vec3 StartingRight(start.x - (LineHeight * LeftRotated90.x) - (LineHeight * LineForward.x),
		start.y - (LineHeight * LeftRotated90.y) - (LineHeight * LineForward.y),
		0.f);

	Vec3 EndingLeft(end.x + (LineHeight * LeftRotated90.x) + (LineHeight * LineForward.x),
		end.y + (LineHeight * LeftRotated90.y) + (LineHeight * LineForward.y),
		0.f);

	Vec3 EndingRight(end.x - (LineHeight * LeftRotated90.x) + (LineHeight * LineForward.x),
		end.y - (LineHeight * LeftRotated90.y) + (LineHeight * LineForward.y),
		0.f);

	Vertex_PCU vert1(StartingLeft, color, Vec2::ZERO);
	Vertex_PCU vert2(StartingRight, color, Vec2::ZERO);
	Vertex_PCU vert3(EndingLeft, color, Vec2::ZERO);

	Vertex_PCU vert4(StartingRight, color, Vec2::ZERO);
	Vertex_PCU vert5(EndingLeft, color, Vec2::ZERO);
	Vertex_PCU vert6(EndingRight, color, Vec2::ZERO);

	verts.push_back(vert1);
	verts.push_back(vert2);
	verts.push_back(vert3);

	verts.push_back(vert4);
	verts.push_back(vert5);
	verts.push_back(vert6);
}

void AddVertsForArrow2D(VertexArray& verts, Vec2 const& start, Vec2 const& end, float arrowSize, float thickness, Rgba8 const& color)
{
	Vec2 arrowDir = (end - start).GetNormalized();
	Vec2 arrowSideOffset = arrowDir.GetRotated90Degrees() * (arrowSize / 2.f);
	//Draw line segment for arrow
	Vec2 lineEnd = end - (arrowDir * arrowSize);
	AddVertsForLineSegment2D( verts, start, lineEnd, thickness, color );

	Vec3 arrowLeftVertPos( lineEnd.x + arrowSideOffset.x, lineEnd.y + arrowSideOffset.y , 0.f );
	Vec3 arrowPointVertPos( lineEnd.x + arrowDir.x * arrowSize, lineEnd.y + arrowDir.y * arrowSize, 0.f );
	Vec3 arrowRightVertPos( lineEnd.x - arrowSideOffset.x , lineEnd.y - arrowSideOffset.y , 0.f );
	//do we want to be able to use a texture on the arrowhead?
	//TODO in the future?
	Vertex_PCU arrow1( arrowLeftVertPos,  color, Vec2::ZERO );
	Vertex_PCU arrow2( arrowPointVertPos, color, Vec2::ZERO );
	Vertex_PCU arrow3( arrowRightVertPos, color, Vec2::ZERO );

	verts.push_back( arrow1 );
	verts.push_back( arrow2 );
	verts.push_back( arrow3 );
}

//--------------------------------------------------------------------------------------------
void AddVertsForTriangle2D(VertexArray& verts, Triangle const& triangle, Rgba8 const& color /*= Rgba8::WHITE*/)
{
	Vertex_PCU vert1;
	Vertex_PCU vert2;
	Vertex_PCU vert3;

	vert1.m_position = Vec3(triangle.pointA, 0.f);
	vert2.m_position = Vec3(triangle.pointB, 0.f);
	vert3.m_position = Vec3(triangle.pointC, 0.f);

	vert1.m_color = color;
	vert2.m_color = color;
	vert3.m_color = color;

	verts.push_back(vert1);
	verts.push_back(vert2);
	verts.push_back(vert3);
}

//--------------------------------------------------------------------------------------------
void AddVertsForConvexPoly2D(VertexArray& verts, ConvexPoly2D const& shape, Rgba8 const& color /*= Rgba8::WHITE*/)
{
	Vec2 firstVertPos = shape.GetPoint(0);
	Vertex_PCU vert1(Vec3(firstVertPos, 0.f), color, Vec2(0.f, 0.f));

	for (int i = 1; i < shape.GetNumPoints() - 1; i++)
	{
		Vec2 currentPoint = shape.GetPoint(i);
		Vec2 nextPoint = shape.GetPoint(i + 1);

		Vertex_PCU currentVert(Vec3(currentPoint, 0.f), color, Vec2());
		Vertex_PCU nextVert(Vec3(nextPoint, 0.f), color, Vec2());

		verts.push_back(vert1);
		verts.push_back(currentVert);
		verts.push_back(nextVert);
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForConvexPoly2DOutline(VertexArray& verts, ConvexPoly2D const& shape, float thickness, Rgba8 const& color /*= Rgba8::WHITE*/)
{
	for (int i = 0; i < shape.GetNumPoints(); i++)
	{
		int nextPoint = i + 1;
		if (i == shape.GetNumPoints() - 1)
		{
			nextPoint = 0;
		}

		Vec2 startPoint = shape.GetPoint(i);
		Vec2 endPoint = shape.GetPoint(nextPoint);
		AddVertsForLineSegment2D(verts, startPoint, endPoint, thickness, color);
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForPlane2D(VertexArray& verts, Plane2D const& plane, float thickness, float length, Rgba8 const& color /*= Rgba8::WHITE*/)
{
	Vec2 planeStartPoint = plane.m_distFromOrigin * plane.m_planeNormal;
	Vec2 lineDir = plane.m_planeNormal.GetRotated90Degrees();
	Vec2 lineStart = planeStartPoint - ( length * lineDir );
	Vec2 lineEnd = planeStartPoint + (length * lineDir);

	AddVertsForLineSegment2D(verts, lineStart, lineEnd, thickness, color);
}

//--------------------------------------------------------------------------------------------
void AddVertsForWireTriangle2D(VertexArray& verts, Triangle const& triangle, float thickness, Rgba8 const& color)
{
	TriangleEdge e1 = triangle.GetEdge(0);
	TriangleEdge e2 = triangle.GetEdge(1);
	TriangleEdge e3 = triangle.GetEdge(2);

	AddVertsForLineSegment2D(verts, e1.startPoint, e1.endPoint, thickness, color);
	AddVertsForLineSegment2D(verts, e2.startPoint, e2.endPoint, thickness, color);
	AddVertsForLineSegment2D(verts, e3.startPoint, e3.endPoint, thickness, color);
}

//--------------------------------------------------------------------------------------------
void AddVertsForQuad3D(VertexArray& verts, Vec3 const& topLeft, Vec3 const& bottomLeft, Vec3 const& bottomRight,
		Vec3 const& topRight, Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs /*= AABB2::ZERO_TO_ONE*/)
{
	Vec2 uvAtTopLeft = Vec2( UVs.m_mins.x, UVs.m_maxs.y );
	Vec2 uvAtBottomRight = Vec2(UVs.m_maxs.x, UVs.m_mins.y);

	//first triangle
	Vertex_PCU vert1( topLeft,		color, uvAtTopLeft );
	Vertex_PCU vert2( bottomLeft,	color, UVs.m_mins );
	Vertex_PCU vert3( bottomRight,	color, uvAtBottomRight );

	//second triangle
	Vertex_PCU vert4( topLeft,		color, uvAtTopLeft );
	Vertex_PCU vert5( bottomRight,	color, uvAtBottomRight );
	Vertex_PCU vert6( topRight,		color, UVs.m_maxs );

	verts.push_back( vert1 );
	verts.push_back( vert2 );
	verts.push_back( vert3 );
	verts.push_back( vert4 );
	verts.push_back( vert5 );
	verts.push_back( vert6 );
}

//--------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<Vertex_PNCU>& vertexes,std::vector<unsigned int>& indexes,const Vec3& topLeft,const Vec3& bottomLeft,
				const Vec3& bottomRight,const Vec3& topRight,const Rgba8& color /*= Rgba8::WHITE*/,const AABB2& UVs /*= AABB2::ZERO_TO_ONE */)
{
	Vec3 u = bottomRight - bottomLeft;
	Vec3 v = topLeft - bottomLeft;
	Vec3 facingNormal = CrossProduct3D( u, v ).GetNormalized();

	unsigned int startIndex = (int)vertexes.size();
	Vec2 uvAtTopLeft = Vec2( UVs.m_mins.x, UVs.m_maxs.y );
	Vec2 uvAtBottomRight = Vec2(UVs.m_maxs.x, UVs.m_mins.y);

	//first triangle
	Vertex_PNCU vert1( topLeft,		facingNormal, color, uvAtTopLeft );
	Vertex_PNCU vert2( bottomLeft,	facingNormal, color, UVs.m_mins );
	Vertex_PNCU vert3( bottomRight,	facingNormal, color, uvAtBottomRight );
	Vertex_PNCU vert4( topRight,	facingNormal, color, UVs.m_maxs );

	vertexes.push_back( vert1 );
	vertexes.push_back( vert2 );
	vertexes.push_back( vert3 );
	vertexes.push_back( vert4 );

	//first triangle indices of the vertex array
	indexes.push_back( startIndex );
	indexes.push_back( startIndex + 1 );
	indexes.push_back( startIndex + 2 );
	//second triangle indeces of the vertex array
	indexes.push_back( startIndex );
	indexes.push_back( startIndex + 2 );
	indexes.push_back( startIndex + 3 );
}

//--------------------------------------------------------------------------------------------
void AddVertsForRoundedQuad3D(std::vector<Vertex_PNCU>& vertexes, const Vec3& topLeft, const Vec3& bottomLeft, 
				const Vec3& bottomRight,const Vec3& topRight,const Rgba8& color /*= Rgba8::WHITE*/,const AABB2& UVs /*= AABB2::ZERO_TO_ONE */)
{
	Vec3 u = bottomRight - bottomLeft;
	Vec3 v = topLeft - bottomLeft;
	Vec3 facingNormal = CrossProduct3D( u, v ).GetNormalized();

	u.Normalize();

	Vec2 uvAtTopLeft = Vec2( UVs.m_mins.x, UVs.m_maxs.y );
	Vec2 uvAtBottomRight = Vec2(UVs.m_maxs.x, UVs.m_mins.y);
	float midUVX = Interpolate(UVs.m_mins.x, UVs.m_maxs.x, 0.5f);
	Vec2 uvAtTopMiddle = Vec2( midUVX , UVs.m_maxs.y);
	Vec2 uvAtBottomMiddle = Vec2(midUVX, UVs.m_mins.y);

	Vec3 bottomMiddle = Interpolate(bottomLeft, bottomRight, .5f);
	Vec3 topMiddle = Interpolate(topLeft, topRight, .5f);

	//first triangle
	Vertex_PNCU vert1( topLeft,		-u , color, uvAtTopLeft );
	Vertex_PNCU vert2( bottomLeft,	-u ,color, UVs.m_mins );
	Vertex_PNCU vert3( bottomMiddle, facingNormal,color, uvAtBottomMiddle );

	//second triangle
	Vertex_PNCU vert4( topLeft,		-u, color, uvAtTopLeft );
	Vertex_PNCU vert5( bottomMiddle,facingNormal,color, uvAtBottomMiddle );
	Vertex_PNCU vert6( topMiddle,	facingNormal,color, uvAtTopMiddle );

	//third triangle
	Vertex_PNCU vert7( topMiddle,	facingNormal, color, uvAtTopMiddle);
	Vertex_PNCU vert8( bottomMiddle,facingNormal,color, uvAtBottomMiddle );
	Vertex_PNCU vert9( bottomRight,	u,color, uvAtBottomRight );

	//fourth triangle
	Vertex_PNCU vert10( topMiddle,	facingNormal, color, uvAtTopMiddle);
	Vertex_PNCU vert11( bottomRight, u,color, uvAtBottomRight );
	Vertex_PNCU vert12( topRight,	u,color, UVs.m_maxs );

	vertexes.push_back( vert1 );
	vertexes.push_back( vert2 );
	vertexes.push_back( vert3 );
	vertexes.push_back( vert4 );
	vertexes.push_back( vert5 );
	vertexes.push_back( vert6 );
	vertexes.push_back( vert7 );
	vertexes.push_back( vert8 );
	vertexes.push_back( vert9 );
	vertexes.push_back( vert10 );
	vertexes.push_back( vert11 );
	vertexes.push_back( vert12 );
}

//--------------------------------------------------------------------------------------------
void AddVertsForIndexedQuad3D( VertexArray& verts, IndexArray& indices, Vec3 const& topLeft,Vec3 const& bottomLeft,
				Vec3 const& bottomRight, Vec3 const& topRight, Rgba8 const& color /*= Rgba8::WHITE*/,AABB2 const& UVs /*= AABB2::ZERO_TO_ONE */ )
{
	unsigned int startIndex = (int)verts.size();
	Vec2 uvAtTopLeft = Vec2( UVs.m_mins.x, UVs.m_maxs.y );
	Vec2 uvAtBottomRight = Vec2(UVs.m_maxs.x, UVs.m_mins.y);

	//first triangle
	Vertex_PCU vert1( topLeft,		color, uvAtTopLeft );
	Vertex_PCU vert2( bottomLeft,	color, UVs.m_mins );
	Vertex_PCU vert3( bottomRight,	color, uvAtBottomRight );
	Vertex_PCU vert4( topRight,		color, UVs.m_maxs );

	verts.push_back( vert1 );
	verts.push_back( vert2 );
	verts.push_back( vert3 );
	verts.push_back( vert4 );

	//first triangle indices of the vertex array
	indices.push_back( startIndex );
	indices.push_back( startIndex + 1 );
	indices.push_back( startIndex + 2 );
	//second triangle indeces of the vertex array
	indices.push_back( startIndex );
	indices.push_back( startIndex + 2 );
	indices.push_back( startIndex + 3 );
}

//--------------------------------------------------------------------------------------------
void AddVertsForAABB3D(VertexArray& verts, AABB3 const& bounds, Rgba8 const& color /*= Rgba8::WHITE*/,
						AABB2 const& UVs /*= AABB2::ZERO_TO_ONE */)
{
	// 8 corner positions on a Cube
	Vec3 frontTopLeft =		Vec3(bounds.m_mins.x,bounds.m_mins.y,bounds.m_maxs.z);
	Vec3 frontBottomLeft =	bounds.m_mins;
	Vec3 frontBottomRight =	Vec3(bounds.m_maxs.x,bounds.m_mins.y,bounds.m_mins.z);
	Vec3 frontTopRight =	Vec3(bounds.m_maxs.x,bounds.m_mins.y,bounds.m_maxs.z);

	Vec3 backTopLeft =		Vec3(bounds.m_mins.x,bounds.m_maxs.y,bounds.m_maxs.z);
	Vec3 backBottomLeft =	Vec3(bounds.m_mins.x,bounds.m_maxs.y,bounds.m_mins.z);
	Vec3 backBottomRight =	Vec3(bounds.m_maxs.x,bounds.m_maxs.y,bounds.m_mins.z);
	Vec3 backTopRight =		bounds.m_maxs;

	//right  face
	AddVertsForQuad3D(verts,frontTopRight,frontBottomRight,backBottomRight,backTopRight,color,UVs);
	//left	 face
	AddVertsForQuad3D(verts,backTopLeft,backBottomLeft,frontBottomLeft,frontTopLeft,color,UVs);
	//back	 face
	AddVertsForQuad3D(verts,backTopRight,backBottomRight,backBottomLeft,backTopLeft,color,UVs);
	//front	 face
	AddVertsForQuad3D(verts,frontTopLeft,frontBottomLeft,frontBottomRight,frontTopRight,color,UVs);
	//top	 face
	AddVertsForQuad3D(verts,backTopLeft,frontTopLeft,frontTopRight,backTopRight,color,UVs);
	//bottom face
	AddVertsForQuad3D(verts,frontBottomLeft,backBottomLeft,backBottomRight,frontBottomRight,color,UVs);
}

//--------------------------------------------------------------------------------------------
void AddVertsForLitAABB3D(std::vector<Vertex_PNCU>& verts, std::vector<unsigned int>& indices, AABB3 const& bounds, Rgba8 const& color /*= Rgba8::WHITE */)
{
	// 8 corner positions on a Cube
	Vec3 frontTopLeft = Vec3(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 frontBottomLeft = bounds.m_mins;
	Vec3 frontBottomRight = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 frontTopRight = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);

	Vec3 backTopLeft = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);
	Vec3 backBottomLeft = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 backBottomRight = Vec3(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 backTopRight = bounds.m_maxs;

	//right  face
	AddVertsForQuad3D(verts, indices, frontTopRight, frontBottomRight, backBottomRight, backTopRight, color);
	//left	 face
	AddVertsForQuad3D(verts, indices, backTopLeft, backBottomLeft, frontBottomLeft, frontTopLeft, color);
	//back	 face
	AddVertsForQuad3D(verts, indices, backTopRight, backBottomRight, backBottomLeft, backTopLeft, color);
	//front	 face
	AddVertsForQuad3D(verts, indices, frontTopLeft, frontBottomLeft, frontBottomRight, frontTopRight, color);
	//top	 face
	AddVertsForQuad3D(verts, indices, backTopLeft, frontTopLeft, frontTopRight, backTopRight, color);
	//bottom face
	AddVertsForQuad3D(verts, indices, frontBottomLeft, backBottomLeft, backBottomRight, frontBottomRight, color);
}

//--------------------------------------------------------------------------------------------
void AddVertsForWireAABB3D(VertexArray& verts,AABB3 const& bounds,Rgba8 const& color /*= Rgba8::WHITE*/)
{
	// 8 corner positions on a Cube
	Vec3 frontTopLeft =		Vec3(bounds.m_mins.x,bounds.m_mins.y,bounds.m_maxs.z);
	Vec3 frontBottomLeft =	bounds.m_mins;
	Vec3 frontBottomRight =	Vec3(bounds.m_maxs.x,bounds.m_mins.y,bounds.m_mins.z);
	Vec3 frontTopRight =	Vec3(bounds.m_maxs.x,bounds.m_mins.y,bounds.m_maxs.z);

	Vec3 backTopLeft =		Vec3(bounds.m_mins.x,bounds.m_maxs.y,bounds.m_maxs.z);
	Vec3 backBottomLeft =	Vec3(bounds.m_mins.x,bounds.m_maxs.y,bounds.m_mins.z);
	Vec3 backBottomRight =	Vec3(bounds.m_maxs.x,bounds.m_maxs.y,bounds.m_mins.z);
	Vec3 backTopRight =		bounds.m_maxs;

	//we probably don't want to use cylinders for drawing the 'wires' but this is fine for now
	constexpr int numSides = 3;
	constexpr float radius = 0.02f;
	//vertical edges
	AddVertsForOrientedCylinder(verts, frontBottomLeft,	frontTopLeft,	radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, frontBottomRight, frontTopRight, radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backBottomLeft, backTopLeft,		radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backBottomRight, backTopRight,	radius, color, AABB2::ZERO_TO_ONE, numSides);

	//horizontal edges top
	AddVertsForOrientedCylinder(verts, frontBottomLeft,	frontBottomRight,	radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, frontBottomRight, backBottomRight,	radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backBottomRight, backBottomLeft,		radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backBottomLeft, frontBottomLeft,		radius, color, AABB2::ZERO_TO_ONE, numSides);

	//horizontal edges bottom
	AddVertsForOrientedCylinder(verts, frontTopLeft,	frontTopRight,	radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, frontTopRight,	backTopRight,	radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backTopRight, backTopLeft,		radius, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForOrientedCylinder(verts, backTopLeft, frontTopLeft,		radius, color, AABB2::ZERO_TO_ONE, numSides);
}

//--------------------------------------------------------------------------------------------
void AddVertsForSphere3D(VertexArray& verts, Vec3 const& center, float radius, int numSlices, int numStacks,
						Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs /*= AABB2::ZERO_TO_ONE */)
{
	float yawAngleStep = 360.f / numSlices;
	float pitchAngleStep = 180.f / numStacks;

	for (float yawAngle = 0.f; yawAngle <= 360.f - yawAngleStep; yawAngle += yawAngleStep)
	{
		float cy = CosDegrees( yawAngle );
		float sy = SinDegrees( yawAngle );
		float nextYawDegrees = yawAngle + yawAngleStep;
		float cy2 = CosDegrees( nextYawDegrees );
		float sy2 = SinDegrees( nextYawDegrees );

		float minU = RangeMap( yawAngle, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x);
		float maxU = RangeMap( nextYawDegrees, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x );
		for (float pitchAngle = 90.f; pitchAngle >= -90.f + pitchAngleStep; pitchAngle -= pitchAngleStep)
		{
			float cp = CosDegrees( pitchAngle );
			float sp = SinDegrees( pitchAngle );
			float nextPitchDegrees = pitchAngle - pitchAngleStep;
			float cp2 = CosDegrees( nextPitchDegrees );
			float sp2 = SinDegrees( nextPitchDegrees );

			float minV = RangeMap(pitchAngle,90.f,-90.f,UVs.m_mins.y,UVs.m_maxs.y);
			float maxV = RangeMap(nextPitchDegrees,90.f,-90.f,UVs.m_mins.y,UVs.m_maxs.y);
			//these are not actually correct names for the positions in the quad
			Vec3 bottomLeft = center + Vec3( cy * cp, sy * cp, -sp ) * radius;
			Vec3 bottomRight = center + Vec3( cy2 * cp, sy2 * cp, -sp) * radius;
			Vec3 topLeft = center + Vec3( cy * cp2, sy * cp2, -sp2 ) * radius;
			Vec3 topRight = center + Vec3( cy2 * cp2, sy2 * cp2, -sp2 ) * radius;

			Vertex_PCU vert1( topLeft, color, Vec2(minU, maxV) );
			Vertex_PCU vert2( bottomLeft, color, Vec2(minU, minV) );
			Vertex_PCU vert3( bottomRight, color, Vec2(maxU, minV) );
			
			Vertex_PCU vert4( topLeft, color, Vec2(minU, maxV) );
			Vertex_PCU vert5( bottomRight, color, Vec2(maxU, minV));
			Vertex_PCU vert6( topRight, color, Vec2(maxU, maxV) );

			verts.push_back(vert1);
			verts.push_back(vert2);
			verts.push_back(vert3);
			verts.push_back(vert4);
			verts.push_back(vert5);
			verts.push_back(vert6);
		}
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForLitSphere3D(std::vector<Vertex_PNCU>& verts,Vec3 const& center,float radius,int numSlices,int numStacks,Rgba8 const& color /*= Rgba8::WHITE*/,AABB2 const& UVs /*= AABB2::ZERO_TO_ONE*/)
{
	float yawAngleStep = 360.f / numSlices;
	float pitchAngleStep = 180.f / numStacks;

	for (float yawAngle = 0.f; yawAngle <= 360.f - yawAngleStep; yawAngle += yawAngleStep)
	{
		float cy = CosDegrees( yawAngle );
		float sy = SinDegrees( yawAngle );
		float nextYawDegrees = yawAngle + yawAngleStep;
		float cy2 = CosDegrees( nextYawDegrees );
		float sy2 = SinDegrees( nextYawDegrees );

		float minU = RangeMap( yawAngle, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x);
		float maxU = RangeMap( nextYawDegrees, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x );
		for (float pitchAngle = 90.f; pitchAngle >= -90.f + pitchAngleStep; pitchAngle -= pitchAngleStep)
		{
			float cp = CosDegrees( pitchAngle );
			float sp = SinDegrees( pitchAngle );
			float nextPitchDegrees = pitchAngle - pitchAngleStep;
			float cp2 = CosDegrees( nextPitchDegrees );
			float sp2 = SinDegrees( nextPitchDegrees );

			float minV = RangeMap(pitchAngle,90.f,-90.f,UVs.m_mins.y,UVs.m_maxs.y);
			float maxV = RangeMap(nextPitchDegrees,90.f,-90.f,UVs.m_mins.y,UVs.m_maxs.y);
			//these are not actually correct names for the positions in the quad
			Vec3 bottomLeft = center + Vec3( cy * cp, sy * cp, -sp ) * radius;
			Vec3 bottomRight = center + Vec3( cy2 * cp, sy2 * cp, -sp) * radius;
			Vec3 topLeft = center + Vec3( cy * cp2, sy * cp2, -sp2 ) * radius;
			Vec3 topRight = center + Vec3( cy2 * cp2, sy2 * cp2, -sp2 ) * radius;

			Vertex_PNCU vert1( topLeft,		(topLeft - center).GetNormalized(), color, Vec2(minU, maxV) );
			Vertex_PNCU vert2( bottomLeft,	(bottomLeft - center).GetNormalized(), color, Vec2(minU, minV) );
			Vertex_PNCU vert3( bottomRight,	(bottomRight - center).GetNormalized(),color, Vec2(maxU, minV) );
			
			Vertex_PNCU vert4( topLeft,		(topLeft - center).GetNormalized(),color, Vec2(minU, maxV) );
			Vertex_PNCU vert5( bottomRight, (bottomRight - center).GetNormalized(),color, Vec2(maxU, minV));
			Vertex_PNCU vert6( topRight,	(topRight - center).GetNormalized(),color, Vec2(maxU, maxV) );

			verts.push_back(vert1);
			verts.push_back(vert2);
			verts.push_back(vert3);
			verts.push_back(vert4);
			verts.push_back(vert5);
			verts.push_back(vert6);
		}
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForZCylinder(VertexArray& verts, float radius, float height, Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs /*= AABB2::ZERO_TO_ONE */, int numSides /*= 16 */)
{
	float angleStep = 360.f / numSides;
	Vec3 cylinderBottomMiddle = Vec3::ZERO;
	Vec3 cylinderTopMiddle = Vec3(0.f, 0.f, height);

	//#ToDo UVs for cylinder
	for (float yawAngleDegrees = 0.f; yawAngleDegrees <= 360.f - angleStep; yawAngleDegrees += angleStep)
	{
		float cy = CosDegrees( yawAngleDegrees );
		float sy = SinDegrees( yawAngleDegrees );
		float cy2 = CosDegrees( yawAngleDegrees + angleStep );
		float sy2 = SinDegrees( yawAngleDegrees + angleStep );

		Vec3 bottomLeft = Vec3( cy, sy, 0.f ) * radius;
		Vec3 bottomRight = Vec3( cy2, sy2, 0.f ) * radius;
		Vec3 topLeft = bottomLeft + Vec3(0.f, 0.f, height);
		Vec3 topRight = bottomRight + Vec3(0.f, 0.f, height);

		AABB2 sideUVs;
		sideUVs.m_maxs = UVs.m_maxs;
		sideUVs.m_mins.x = RangeMap( yawAngleDegrees, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x );
		sideUVs.m_maxs.x = RangeMap( yawAngleDegrees + angleStep, 0.f, 360.f, UVs.m_mins.x, UVs.m_maxs.x );
		//add verts for side of 'tube'
		AddVertsForQuad3D( verts, topLeft, bottomLeft, bottomRight, topRight, color, sideUVs );

		//verts for bottom circle
		Vec2 bottomLeftUV;
		bottomLeftUV.x = RangeMap(bottomLeft.x,-radius,radius,UVs.m_mins.x, UVs.m_maxs.x);
		bottomLeftUV.y = RangeMap(bottomLeft.y,radius,-radius,UVs.m_mins.y, UVs.m_maxs.y);
		Vec2 bottomRightUV;
		bottomRightUV.x = RangeMap(bottomRight.x,-radius,radius,UVs.m_mins.x, UVs.m_maxs.x);
		bottomRightUV.y = RangeMap(bottomRight.y,radius,-radius,UVs.m_mins.y, UVs.m_maxs.y);

		Vertex_PCU centerBottom( cylinderBottomMiddle, color, UVs.GetCenter() );
		Vertex_PCU secondPointBottom( bottomRight, color, bottomRightUV );
		Vertex_PCU thirdPointBottom( bottomLeft, color, bottomLeftUV );

		//verts for top circle
		Vec2 topLeftUV;
		topLeftUV.x = RangeMap( topLeft.x, -radius, radius, UVs.m_mins.x, UVs.m_maxs.x );
		topLeftUV.y = RangeMap( topLeft.y, -radius, radius, UVs.m_mins.y, UVs.m_maxs.y );
		Vec2 topRightUV;
		topRightUV.x = RangeMap(topRight.x,-radius,radius,UVs.m_mins.x, UVs.m_maxs.x);
		topRightUV.y = RangeMap(topRight.y,-radius,radius,UVs.m_mins.y, UVs.m_maxs.y);

		Vertex_PCU centerTop(cylinderTopMiddle,color,UVs.GetCenter());
		Vertex_PCU secondPointTop(topLeft,color,topLeftUV);
		Vertex_PCU thirdPointTop(topRight,color,topRightUV);

		//bottom circle
		verts.push_back( centerBottom );
		verts.push_back( secondPointBottom );
		verts.push_back( thirdPointBottom ); 

		//top circle
		verts.push_back( centerTop );
		verts.push_back( secondPointTop );
		verts.push_back( thirdPointTop );
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForOrientedCylinder(VertexArray& verts, Vec3 const& from, Vec3 const& to, float radius,
								Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs /*= AABB2::ZERO_TO_ONE */,  int numSides)
{
	Vec3 worldXBasis = Vec3(1.f, 0.f, 0.f);
	Vec3 worldYBasis = Vec3( 0.f, 1.f, 0.f );
	int startIndex = (int)verts.size();
	Vec3 kBasis = ( to - from ).GetNormalized();
	Vec3 iBasis, jBasis;
	if (AbsoluteValue(DotProduct3D(kBasis, worldXBasis)) <= 0.9f)
	{
		jBasis = CrossProduct3D( kBasis, worldXBasis ).GetNormalized();
		iBasis = CrossProduct3D( jBasis, kBasis ).GetNormalized();
	}
	else
	{
		jBasis = CrossProduct3D( kBasis, worldYBasis ).GetNormalized();
		iBasis = CrossProduct3D( jBasis, kBasis ).GetNormalized();
	}

	float height = (to - from).GetLength();

	AddVertsForZCylinder( verts, radius, height, color, UVs, numSides);
	int endIndex = (int)verts.size() - 1;
	Mat44 transformMat;
	transformMat.SetIJKT3D(iBasis, jBasis, kBasis, from);
	TransformVertexArray3D(verts,startIndex, endIndex, transformMat);
}

//--------------------------------------------------------------------------------------------
void AddVertsForArrow3D(VertexArray& verts, Vec3 const& from, Vec3 const& to, float arrowSize, float thickness, Rgba8 const& color /*= Rgba8::WHITE */)
{
	Vec3 arrowDir = (to - from).GetNormalized();
	Vec3 lineEnd = to - (arrowDir * arrowSize);
	float lineRadius = thickness * 0.5f;
	float arrowRadius = arrowSize * 0.5f;
	
	AddVertsForOrientedCylinder( verts, from, lineEnd, lineRadius, color );
	AddVertsForOrientedCone3D(verts, lineEnd, to, arrowRadius, color);
}

//--------------------------------------------------------------------------------------------
void AddVertsForZCone3D(VertexArray& verts, float radius, float height, Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs /*= AABB2::ZERO_TO_ONE*/, int numSides /*= 16 */)
{
	//#ToDo support Uvs and add bottom base 'disc'
	float angleStep = 360.f / numSides;
	Vec3 topPoint = Vec3 (0.f, 0.f, height);
	Vertex_PCU vert1 (topPoint, color, UVs.m_maxs);

	for ( float yawAngleDegrees = 0.f; yawAngleDegrees <= 360.f - angleStep; yawAngleDegrees += angleStep)
	{
		float cy = CosDegrees( yawAngleDegrees );
		float sy = SinDegrees( yawAngleDegrees );
		float cy2 = CosDegrees( yawAngleDegrees + angleStep );
		float sy2 = SinDegrees( yawAngleDegrees + angleStep );
		Vec3 bottomLeft = Vec3( cy, sy ,0.f ) * radius;
		Vec3 bottomRight = Vec3(cy2, sy2, 0.f) * radius;

		Vertex_PCU vert2 (bottomLeft, color, UVs.m_mins);
		Vertex_PCU vert3 (bottomRight, color, UVs.m_mins);

		verts.push_back( vert1 );
		verts.push_back( vert2 );
		verts.push_back( vert3 );
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForXCone3D(VertexArray& verts,float radius,float height,Rgba8 const& color /*= Rgba8::WHITE*/,AABB2 const& UVs /*= AABB2::ZERO_TO_ONE*/,int numSides /*= 16 */)
{
	//#ToDo support Uvs
	float angleStep = 360.f / numSides;
	Vec3 topPoint = Vec3 (height,0.f,0.f);
	Vec3 middleBottomPoint (0.f, 0.f, 0.f);
	Vertex_PCU vert1 (topPoint, color, UVs.m_maxs);
	Vertex_PCU vertMiddleBottom (middleBottomPoint, color, UVs.m_mins);

	for(float rollAngleDegrees = 0.f; rollAngleDegrees <= 360.f - angleStep; rollAngleDegrees += angleStep)
	{
		float cr = CosDegrees(rollAngleDegrees);
		float sr = SinDegrees(rollAngleDegrees);
		float cr2 = CosDegrees(rollAngleDegrees + angleStep);
		float sr2 = SinDegrees(rollAngleDegrees + angleStep);
		Vec3 bottomLeft = Vec3(0.f,cr,sr) * radius;
		Vec3 bottomRight = Vec3(0.f,cr2,sr2) * radius;

		Vertex_PCU vert2 (bottomLeft,color,UVs.m_mins);
		Vertex_PCU vert3 (bottomRight,color,UVs.m_mins);
		//cone side face somehow got my order wrong here??
		verts.push_back(vert1);
		verts.push_back(vert3);
		verts.push_back(vert2);

		//base triangle for this angle
		verts.push_back( vertMiddleBottom );
		verts.push_back( vert2 );
		verts.push_back( vert3 );
	}
}

//--------------------------------------------------------------------------------------------
void AddVertsForOrientedCone3D(VertexArray& verts,Vec3 const& from, Vec3 const& to, float radius, Rgba8 const& color /*= Rgba8::WHITE*/, AABB2 const& UVs, int numSides /*= 16 */)
{
	float height = (to - from).GetLength();
	int startIndex = (int)verts.size();

	//add verts for X oriented cone
	AddVertsForXCone3D( verts, radius, height, color, UVs, numSides );

	//create a transform to mode the x oriented cone where it should be
	Vec3 iBasis = (to - from).GetNormalized();
	Vec3 worldZBasis = Vec3(0.f, 0.f, 1.f);
	Vec3 worldYBasis = Vec3(0.f, 1.f, 0.f);
	Vec3 kBasis, jBasis;
	if (AbsoluteValue(DotProduct3D(iBasis, worldZBasis)) >= .9f)
	{
		kBasis = CrossProduct3D( worldYBasis, iBasis ).GetNormalized();
		jBasis = CrossProduct3D( kBasis, iBasis ).GetNormalized();
	}
	else
	{
		jBasis = CrossProduct3D( worldZBasis, iBasis ).GetNormalized();
		kBasis = CrossProduct3D( jBasis, iBasis ).GetNormalized();
	}

	int endIndex = (int) verts.size() - 1;
	Mat44 transformMat;
	transformMat.SetIJKT3D(iBasis, jBasis, kBasis, from);
	TransformVertexArray3D(verts, startIndex, endIndex, transformMat);
}

//--------------------------------------------------------------------------------------------
void AddVertsForSkeleton(VertexArray& verts, Skeleton& skeleton, float jointRadius)
{
	UNUSED(verts);
	UNUSED(skeleton);
	UNUSED(jointRadius);
	std::vector<Joint> const& joints = skeleton.m_joints;
	for (int i = 0; i < (int)skeleton.m_joints.size(); i++)
	{
		Joint const& joint = joints[i];
		Mat44 localToWorld = joint.m_invBindPose.GetOrthonormalInverse();
		AddVertsForSphere3D(verts, localToWorld.GetTranslation3D(),jointRadius, 4,4);
		if (joints[i].m_parentIndex != INVALID_JOINT_INDEX)
		{
			Joint const& parentJoint = joints[joint.m_parentIndex];
			Mat44 parentTransform = parentJoint.m_invBindPose.GetOrthonormalInverse();
			AddVertsForOrientedCone3D(verts, parentTransform.GetTranslation3D(), localToWorld.GetTranslation3D(), jointRadius);
		}
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex_PCU* verts, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	for (int vertIdx = 0; vertIdx < numVerts; ++vertIdx)
	{
		Vertex_PCU& vert = verts[vertIdx];
		TransformPositionXY3D(vert.m_position, uniformScaleXY, rotationDegreesAboutZ, translationXY);
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArray3D(VertexArray& verts, Mat44 const& transformation)
{
	for (int vertIdx = 0; vertIdx < verts.size(); vertIdx++)
	{
		Vertex_PCU& vert = verts[vertIdx];
		vert.m_position = transformation.TransformPosition3D(vert.m_position);
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArray3D(VertexArray& verts, int startIndex, int endIndex, Mat44 const& transformation)
{
	for (int vertIdx = startIndex; vertIdx <= endIndex; vertIdx++)
	{
		Vertex_PCU& vert = verts[vertIdx];
		vert.m_position = transformation.TransformPosition3D(vert.m_position);
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex_PNCU>& verts,Mat44 const& transformation)
{
	for (int vertIdx = 0; vertIdx < verts.size(); vertIdx++)
	{
		Vertex_PNCU& vert = verts[vertIdx];
		vert.m_position = transformation.TransformPosition3D(vert.m_position);
		vert.m_normal = transformation.TransformVectorQuantity3D(vert.m_normal); //think this should be here, don't remove it it causes a problem
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex_Skinned>& verts,Mat44 const& transformation)
{
	for (int vertIdx = 0; vertIdx < verts.size(); vertIdx++)
	{
		Vertex_Skinned& vert = verts[vertIdx];
		vert.m_position = transformation.TransformPosition3D(vert.m_position);
		vert.m_normal = transformation.TransformVectorQuantity3D(vert.m_normal); //think this should be here, don't remove it it causes a problem
	}
}

//--------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex_Skinned_Morph>& verts, Mat44 const& transformation)
{
	for (int vertIdx = 0; vertIdx < verts.size(); vertIdx++)
	{
		Vertex_Skinned_Morph& vert = verts[vertIdx];
		vert.m_position = transformation.TransformPosition3D(vert.m_position);
		vert.m_normal = transformation.TransformVectorQuantity3D(vert.m_normal); //think this should be here, don't remove it it causes a problem
		vert.m_morphOffset = transformation.TransformVectorQuantity3D(vert.m_morphOffset);
	}
}
