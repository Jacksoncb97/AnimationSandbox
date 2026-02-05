#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include <vector>

struct Vec3;
struct OBB2;
struct AABB3;
struct Mat44;
struct Triangle;
struct ConvexPoly2D;
struct Plane2D;
struct Skeleton;

//--------------------------------------------------------------------------------------------
typedef std::vector<Vertex_PCU> VertexArray;
typedef std::vector<unsigned int> IndexArray;

//--------------------------------------------------------------------------------------------
// 2D shapes
//--------------------------------------------------------------------------------------------
void AddVertsForAABB2D(VertexArray& verts, AABB2 const& bounds, Rgba8 const& color,
						Vec2 const& uvAtMins = Vec2::ZERO, Vec2 const& uvAtMaxs = Vec2::ONE);
void AddVertsForDisc2D(VertexArray& verts, Vec2 const& center, float radius, Rgba8 const& color);
void AddVertsForOBB2D(VertexArray& verts, OBB2 const& orientedBox, Rgba8 const& color, 
						Vec2 const& uvAtMins = Vec2::ZERO, Vec2 const& uvAtMaxs = Vec2::ONE);
void AddVertsForCapsule2D(VertexArray& verts, Vec2 const& boneStart, Vec2 const& boneEnd, float radius ,Rgba8 const& color);
void AddVertsForLineSegment2D(VertexArray& verts, Vec2 const& start, Vec2 const& end, float thickness, Rgba8 const& color);
void AddVertsForArrow2D(VertexArray& verts, Vec2 const& start, Vec2 const& end, float arrowSize, float thickness, Rgba8 const& color);
void AddVertsForTriangle2D(VertexArray& verts, Triangle const& triangle, Rgba8 const& color = Rgba8::WHITE); //#ToDo UVs
void AddVertsForConvexPoly2D(VertexArray& verts, ConvexPoly2D const& shape, Rgba8 const& color = Rgba8::WHITE); //#ToDo UVs
void AddVertsForConvexPoly2DOutline(VertexArray& verts, ConvexPoly2D const& shape, float thickness, Rgba8 const& color = Rgba8::WHITE);
void AddVertsForPlane2D(VertexArray& verts, Plane2D const& plane, float thickness, float length, Rgba8 const& color = Rgba8::WHITE);
void AddVertsForWireTriangle2D(VertexArray& verts, Triangle const& triangle, float thickness, Rgba8 const& color);


//--------------------------------------------------------------------------------------------
//3D shapes
//--------------------------------------------------------------------------------------------
//#ToDo add function for linesegment3D
void AddVertsForQuad3D( VertexArray& verts, Vec3 const& topLeft, Vec3 const& bottomLeft,
						Vec3 const& bottomRight, Vec3 const& topRight, Rgba8 const& color = Rgba8::WHITE,
						AABB2 const& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForRoundedQuad3D( std::vector<Vertex_PNCU>& vertexes, const Vec3& topLeft, const Vec3& bottomLeft, 
								const Vec3& bottomRight, const Vec3& topRight, const Rgba8& color = Rgba8::WHITE,
								const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForQuad3D( std::vector<Vertex_PNCU>& vertexes, std::vector<unsigned int>& indexes, const Vec3& topLeft,
						const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Rgba8& color = Rgba8::WHITE,
						const AABB2& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForIndexedQuad3D( VertexArray& verts, IndexArray& indices, Vec3 const& topLeft, Vec3 const& bottomLeft,
						Vec3 const& bottomRight, Vec3 const& topRight, Rgba8 const& color = Rgba8::WHITE,
						AABB2 const& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForAABB3D( VertexArray& verts, AABB3 const& bounds, Rgba8 const& color = Rgba8::WHITE,
						AABB2 const& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForLitAABB3D( std::vector<Vertex_PNCU>& verts,std::vector<unsigned int>& indices, AABB3 const& bounds, Rgba8 const& color = Rgba8::WHITE );
void AddVertsForWireAABB3D( VertexArray& verts, AABB3 const& bounds, Rgba8 const& color = Rgba8::WHITE);
void AddVertsForSphere3D( VertexArray& verts, Vec3 const& center, float radius, int numSlices, int numStacks,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE );
void AddVertsForLitSphere3D(std::vector<Vertex_PNCU>& verts, Vec3 const& center, float radius, int numSlices, int numStacks, 
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertsForZCylinder( VertexArray& verts, float radius, float height, Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 16 );
void AddVertsForOrientedCylinder( VertexArray& verts, Vec3 const& from, Vec3 const& to, float radius,
									Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE,  int numSides = 16 );
void AddVertsForArrow3D( VertexArray& verts, Vec3 const& from, Vec3 const& to, float arrowSize, float thickness, Rgba8 const& color = Rgba8::WHITE );
void AddVertsForZCone3D( VertexArray& verts, float radius, float height, Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 16 ); //#ToDo support texturing
void AddVertsForXCone3D( VertexArray& verts, float radius, float height, Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 16 );
void AddVertsForOrientedCone3D( VertexArray& verts,  Vec3 const& from, Vec3 const& to, float radius, Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 16 );
void AddVertsForSkeleton(VertexArray& verts, Skeleton& skeleton, float jointRadius);

//--------------------------------------------------------------------------------------------
// Transform functions
//--------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex_PCU* verts, float uniformScaleXY,
	float rotationDegreesAboutZ, Vec2 const& translationXY);
void TransformVertexArray3D( VertexArray& verts, Mat44 const& transformation );
void TransformVertexArray3D( std::vector<Vertex_PNCU>& verts, Mat44 const& transformation );
void TransformVertexArray3D(std::vector<Vertex_Skinned>& verts, Mat44 const& transformation);
void TransformVertexArray3D(std::vector<Vertex_Skinned_Morph>& verts, Mat44 const& transformation);
void TransformVertexArray3D( VertexArray& verts, int startIndex, int endIndex, Mat44 const& transformation );