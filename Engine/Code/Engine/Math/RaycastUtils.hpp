#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

struct FloatRange;
struct AABB2;
struct AABB3;
struct OBB2;
struct Plane2D;
struct ConvexHull2D;

//--------------------------------------------------------------------------------------------
// 3D raycast result
//--------------------------------------------------------------------------------------------
struct RaycastResult3D
{
public:
	bool m_didImpact = false;
	float m_impactDistance = 0.f;
	float m_impactFraction = 0.f;
	float m_rayMaxLength = 1.f;
	Vec3 m_impactPosition = Vec3::ZERO;
	Vec3 m_impactNormal = Vec3::ZERO;
	Vec3 m_rayFwdNormal = Vec3::ZERO;
	Vec3 m_rayStartPos = Vec3::ZERO;

public:
	Vec3 GetEndPosition() const;
	void	operator=( RaycastResult3D const& copyFrom );
};

//--------------------------------------------------------------------------------------------
// 2D raycast result
//--------------------------------------------------------------------------------------------
struct RaycastResult2D
{
public:
	bool m_didImpact = false;
	float m_impactFraction = 0.f;
	float m_impactDistance = 0.f;
	Vec2 m_impactPosition;
	Vec2 m_impactNormal;

	Vec2 m_rayFwdNormal;
	Vec2 m_rayStartPos;
	float m_rayMaxLength = 1.f;

public:
	void	operator=( RaycastResult2D const& copyFrom );
};

//--------------------------------------------------------------------------------------------
// 2D utils
//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D( Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, Vec2 const& discCenter, float discRadius );
RaycastResult2D RaycastVsAABB2( Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, AABB2 const& box );
RaycastResult2D RaycastVsLineSegment2D( Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, Vec2 const& lineStart, Vec2 const& lineEnd );
RaycastResult2D RaycastVSOBB2( Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, OBB2 const& box );
RaycastResult2D RaycastVsPlane2D( Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, Plane2D const& plane );
RaycastResult2D RaycastVsConvexHull2D(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, ConvexHull2D const& hull);

//--------------------------------------------------------------------------------------------
// 3D utils
//--------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsZCylinder3D( Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, Vec2 const& discCenterXY, float cylRadiusXY, FloatRange zRange );
RaycastResult3D RaycastVsSphere3D( Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, Vec3 const& sphereCenter, float sphereRadius );
RaycastResult3D RaycastVsAABB3D( Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, AABB3 const& box );
