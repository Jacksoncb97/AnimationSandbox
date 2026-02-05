#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/Triangle.hpp"
#include "Engine/Math/RaycastUtils.hpp"
#include <math.h>

//--------------------------------------------------------------------------------------------
float ConvertRadiansToDegrees(float radians)
{
	return (radians * (180.0f / PI));
}

float AbsoluteValue(float inValue)
{
	return fabsf(inValue);
}

float SquareRoot(float inValue)
{
	return sqrtf( inValue );
}

float ConvertDegreesToRadians(float degrees)
{
	return (degrees * (PI / 180.0f));
}

float Atan2Degrees(float y, float x)
{
	return ConvertRadiansToDegrees(atan2f(y, x));
}

float ACosDegrees( float x )
{
	return ConvertRadiansToDegrees(acosf(x));
}

float GetShortestAngularDispDegrees(float fromDegrees,float toDegrees)
{
	float angleDispDegrees = toDegrees - fromDegrees;

	while( angleDispDegrees > 180.f )
	{
		angleDispDegrees -= 360.f;
	}

	while( angleDispDegrees < -180.f )
	{
		angleDispDegrees += 360.f;
	}
	return angleDispDegrees;
}

float GetTurnedTowardDegrees(float fromDegrees, float towardDegrees, float maxDeltaDegrees)
{
	float angularDisp = GetShortestAngularDispDegrees(fromDegrees, towardDegrees);
	if ( fabsf(angularDisp) <= maxDeltaDegrees )
	{
		return towardDegrees;
	}
	else if ( angularDisp < 0.f )
	{
		return fromDegrees - maxDeltaDegrees;
	}
	else
	{
		return fromDegrees + maxDeltaDegrees;
	}
}

//--------------------------------------------------------------------------------------------
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB)
{
	return ((positionB - positionA).GetLength());
}

float GetDistanceSquared2D(Vec2 const& PositionA, Vec2 const& PositionB)
{
	Vec2 DisplacementVector = PositionB - PositionA;
	float Distance = (DisplacementVector.x * DisplacementVector.x) + (DisplacementVector.y * DisplacementVector.y);
	return Distance;
}

//--------------------------------------------------------------------------------------------
Vec2 GetMidpoint(Vec2 positionA, Vec2 positionB)
{
	Vec2 midpoint = (positionA + positionB) * 0.5f;
	return midpoint;
}

float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB)
{
	return ((positionB - positionA).GetLength());
}

float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	Vec3 DisplacementVector = positionB - positionA;
	return (( DisplacementVector.x * DisplacementVector.x ) +
			( DisplacementVector.y * DisplacementVector.y ) + 
			( DisplacementVector.z * DisplacementVector.z));
}

float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB)
{
	return GetDistance2D( Vec2( positionA.x, positionA.y ), Vec2( positionB.x, positionB.y ) );
}

float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	return GetDistanceSquared2D( Vec2( positionA.x, positionA.y ), Vec2( positionB.x, positionB.y) );
}

float GetAngleDegreesBetweenVectors2D(Vec2 const& A,Vec2 const& B)
{
	float dotValue = DotProduct2D(A.GetNormalized(), B.GetNormalized());
	//since Acos needs a value between -1,1 to prevent floating point error
	//clamp dotValue to -1,1
	//maybe figure out a better way to do this later?
	dotValue = Clamp(dotValue, -1.f, 1.f);
	return ACosDegrees(dotValue);
}

//--------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors3D(Vec3 const& A, Vec3 const& B)
{
	float dot = DotProduct3D(A.GetNormalized(), B.GetNormalized());
	dot = Clamp(dot, -1.f, 1.f);
	return ACosDegrees(dot);
}

int GetTaxicabDistance2D(IntVec2 const& pointA,IntVec2 const& pointB)
{
	IntVec2 displacement = pointB - pointA;
	return displacement.GetTaxicabLength();
}

float GetProjectedLength2D(Vec2 const& vectorToProject,Vec2 const& vectorToProjectOnto)
{
	return DotProduct2D(vectorToProject, vectorToProjectOnto.GetNormalized());
}

Vec2 const GetProjectedOnto2D(Vec2 const& vectorToProject,Vec2 const& vectorToProjectOnto)
{
	float projectedLength = GetProjectedLength2D(vectorToProject, vectorToProjectOnto);
	Vec2 projectedDirection = vectorToProjectOnto;
	projectedDirection.SetLength(projectedLength);
	return projectedDirection;
}

//--------------------------------------------------------------------------------------------
Vec3 const GetProjectedOnto3D(Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto)
{
	float projectedLength = GetProjectedLength3D(vectorToProject, vectorToProjectOnto);
	Vec3 projectedDirection = vectorToProjectOnto;
	projectedDirection.SetLength( projectedLength );
	return projectedDirection;
}

//--------------------------------------------------------------------------------------------
float GetProjectedLength3D(Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto)
{
	return DotProduct3D( vectorToProject, vectorToProjectOnto.GetNormalized() );
}

//--------------------------------------------------------------------------------------------
bool IsPointInsideDisc(Vec2 const& point,Vec2 const& discCenter,float discRadius)
{
	//note should use distance squared here, not sure why it's not
	float distSquared = GetDistanceSquared2D(point, discCenter);
	return distSquared < (discRadius * discRadius);
}

bool IsPointInsideAABB2D(Vec2 const& point,AABB2 const& box)
{
	//could just do box.isPointInside(point)
	bool isXInBox = (point.x > box.m_mins.x && point.x < box.m_maxs.x);
	bool isYInBox = (point.y > box.m_mins.y && point.y < box.m_maxs.y);
	return isXInBox && isYInBox;
}

bool IsPointInsideOBB2D(Vec2 const& point,OBB2 const& box)
{
	Vec2 localPointPos = GetLocalPointPosOnGrid(point, box.m_center, box.m_iBasisNormal);
	bool isXInBox = (localPointPos.x > -box.m_halfDimensions.x && localPointPos.x < box.m_halfDimensions.x);
	bool isYInBox = (localPointPos.y > -box.m_halfDimensions.y && localPointPos.y < box.m_halfDimensions.y);
	return isXInBox && isYInBox;
}

//--------------------------------------------------------------------------------------------
bool IsPointInsideTriangle(Vec2 const& point, Triangle const& triangle)
{
	Vec3 barycentricCoord = GetBarycentricCoordinateAtPoint(triangle.pointA, triangle.pointB, triangle.pointC, point);

	if (barycentricCoord.x > 1.01f || barycentricCoord.x < -0.01f)
	{
		return false;
	}
	if (barycentricCoord.y > 1.01f || barycentricCoord.y < -0.01f)
	{
		return false;
	}
	if (barycentricCoord.z > 1.01f || barycentricCoord.z < -0.01f)
	{
		return false;
	}

	return true;
}

bool IsPointInsideCapsule(Vec2 const& point,Vec2 const& boneStartPos,Vec2 const& boneEndPos,float capsuleRadius)
{
	Vec2 closestPointToBone = GetNearestPointOnLineSegment2D(point, boneStartPos, boneEndPos);

	float distanceSquaredToBone = GetDistanceSquared2D(closestPointToBone, point);
	float capsuleRadiusSquared = capsuleRadius * capsuleRadius;
	return (distanceSquaredToBone < capsuleRadiusSquared);
}

bool IsPointInsideDirectedSector2D( Vec2 const& point, Vec2 const& sectorCenter, Vec2 const& sectorForwardNormal, float sectorAperatureDegrees, float sectorRadius)
{
	if(!IsPointInsideDisc(point,sectorCenter,sectorRadius))
	{
		return false;
	}
	
	float angBetween = GetAngleDegreesBetweenVectors2D(point - sectorCenter, sectorForwardNormal);

	return angBetween < (sectorAperatureDegrees / 2.f);
}

//--------------------------------------------------------------------------------------------
bool IsPointInsideZCylinder(Vec3 const& point, Vec2 const& cylCenterXY, float cylRadiusXY, FloatRange zRange)
{
	bool isPointInsideDisc = IsPointInsideDisc( Vec2( point.x, point.y ), cylCenterXY, cylRadiusXY );
	bool isZWithinRange = zRange.IsWithinRange( point.z );

	return isPointInsideDisc && isZWithinRange;
}

//--------------------------------------------------------------------------------------------
bool IsPointInsideSphere(Vec3 const& point, Vec3 const& center, float radius)
{
	float distanceSquared = GetDistanceSquared3D( point, center );
	return distanceSquared < ( radius * radius );
}

bool IsPointInsideOrientedSector2D( Vec2 const& point, Vec2 const& sectorCenter, float sectorForwardDegrees, float sectorApertureDegrees, float sectorRadius)
{
	if(!IsPointInsideDisc(point,sectorCenter,sectorRadius))
	{
		return false;
	}

	float angleToP = (point - sectorCenter).GetOrientationDegrees();
	float anglefromPToC = GetShortestAngularDispDegrees(sectorForwardDegrees, angleToP);

	return anglefromPToC > (-sectorApertureDegrees / 2.f) && anglefromPToC < (sectorApertureDegrees / 2.f);
}

bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB)
{
	if (GetDistanceSquared2D(centerA, centerB) < (( radiusA  +  radiusB ) * ( radiusA + radiusB )))
	{
		return true;
	}
	else
	{
		return false;
	}
}

//--------------------------------------------------------------------------------------------
bool DoesDiscOverlapAABB2(Vec2 const& discCenter, float discRadius, AABB2 const& box)
{
	Vec2 nearestPointOnBox = GetNearestPointOnAABB2D( discCenter, box );
	return IsPointInsideDisc( nearestPointOnBox, discCenter, discRadius );
}

//--------------------------------------------------------------------------------------------
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB)
{
	if (GetDistanceSquared3D(centerA, centerB) < (( radiusA + radiusB ) * ( radiusA + radiusB)))
	{
		return true;
	}
	else
	{
		return false;
	}
}

//--------------------------------------------------------------------------------------------
bool DoAABB3sOverlap3D( AABB3 const& box1, AABB3 const& box2 )
{
	if ( box1.m_mins.x >= box2.m_maxs.x || box2.m_mins.x >= box1.m_maxs.x )
		return false;

	if ( box1.m_mins.y >= box2.m_maxs.y || box2.m_mins.y >= box1.m_maxs.y )
		return false;

	if ( box1.m_mins.z >= box2.m_maxs.z || box2.m_mins.z >= box1.m_maxs.z )
		return false;

	return true;
}

//--------------------------------------------------------------------------------------------
bool DoesOrientedSectorOverlapAABB2(Vec2 const& sectorCenter, Vec2 const& sectorForwardNormal, float sectorAperatureDegrees, float sectorRadius, AABB2 const& box)
{
	//check if any of the box points are inside of the sector
	bool bottomLeftIn	= IsPointInsideDirectedSector2D( box.m_mins, sectorCenter, sectorForwardNormal, sectorAperatureDegrees, sectorRadius );
	bool bottomRightIn	= IsPointInsideDirectedSector2D( box.GetBottomRight(), sectorCenter, sectorForwardNormal, sectorAperatureDegrees, sectorRadius );
	bool topLeftIn		= IsPointInsideDirectedSector2D( box.GetTopLeft(), sectorCenter, sectorForwardNormal, sectorAperatureDegrees, sectorRadius );
	bool topRightIin	= IsPointInsideDirectedSector2D( box.m_maxs, sectorCenter, sectorForwardNormal, sectorAperatureDegrees, sectorRadius );

	return bottomLeftIn || bottomRightIn || topLeftIn || topRightIin;
}

//--------------------------------------------------------------------------------------------
bool DoesSphereOverlapAABB3(Vec3 const& sphereCenter, float sphereRadius, AABB3 const& box)
{
	Vec3 nearestPointToSphere = GetNearestPointOnAABB3D( sphereCenter, box );
	return IsPointInsideSphere( nearestPointToSphere, sphereCenter, sphereRadius );
}

//--------------------------------------------------------------------------------------------
bool DoesSphereOverlapZCylinder(Vec3 const& sphereCenter,float sphereRadius,Vec2 const& cylCenterXY,float cylRadius,FloatRange cylZRange)
{
	Vec3 nearestPointOnCylinder = GetNearestPointOnZCylinder( sphereCenter, cylCenterXY, cylRadius, cylZRange );
	return IsPointInsideSphere( nearestPointOnCylinder, sphereCenter, sphereRadius );
}

//--------------------------------------------------------------------------------------------
bool DoZCylindersOverlap(Vec2 const& cylCenter1XY, float cyl1Radius, FloatRange cyl1ZRange, Vec2 const& cylCenter2XY, float cyl2Radius, FloatRange cyl2Zrange)
{
	if ( !DoDiscsOverlap( cylCenter1XY, cyl1Radius, cylCenter2XY, cyl2Radius ) )
	{
		return false;
	}

	if ( !cyl1ZRange.IsOverlappingWith( cyl2Zrange ) )
	{
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------------------
bool DoesZCylinderOverlapAABB3(Vec2 const& cylCenterXY,float cylRadius,FloatRange cylZRange,AABB3 const& box)
{
	FloatRange boxZRange(box.m_mins.z, box.m_maxs.z);
	if ( !DoesDiscOverlapAABB2( cylCenterXY, cylRadius, AABB2( box.m_mins.x, box.m_mins.y, box.m_maxs.x, box.m_maxs.y ) ) )
	{
		return false;
	}

	if ( !boxZRange.IsOverlappingWith( cylZRange ) )
	{
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------------------
Vec2 const GetNearestPointOnDisc2D(Vec2 const& point,Vec2 const& discCenter,float discRadius)
{
	Vec2 displacementFromCenter = point - discCenter;

	displacementFromCenter.ClampLength(discRadius);

	return discCenter + displacementFromCenter;
}

Vec2 const GetNearestPointOnLineSegment2D(Vec2 const& point,Vec2 const& lineStartPos,Vec2 const& lineEndPos)
{
	Vec2 lineSegmentDisplacement = lineEndPos - lineStartPos;
	Vec2 displacementFromEndpoint = point - lineEndPos;

	if(DotProduct2D(lineSegmentDisplacement,displacementFromEndpoint) >= 0)
	{
		return lineEndPos;
	}

	Vec2 displacementFromStartpoint = point - lineStartPos;
	if(DotProduct2D(lineSegmentDisplacement,displacementFromStartpoint) <= 0)
	{
		return lineStartPos;
	}

	Vec2 closestPointOffset = GetProjectedOnto2D(displacementFromStartpoint, lineSegmentDisplacement);
	return lineStartPos + closestPointOffset;
}

Vec2 const GetNearestPointOnInfiniteLine2D(Vec2 const& point,Vec2 const& pointOnLine,Vec2 const& anotherPointOnLine)
{
	Vec2 LineSegmentDisplacement = anotherPointOnLine - pointOnLine;
	Vec2 displacementFromPointOnLine = point - pointOnLine;

	Vec2 closestPointOffset = GetProjectedOnto2D(displacementFromPointOnLine, LineSegmentDisplacement);
	return pointOnLine + closestPointOffset;
}

//--------------------------------------------------------------------------------------------
Vec2 const GetNearestPointOnAABB2D(Vec2 const& point,AABB2 const& box)
{
	return box.GetNearestPoint(point);
}

//--------------------------------------------------------------------------------------------
Vec2 const GetNearestPointOnCapsule2D(Vec2 const& point,Vec2 const& boneStartPos,Vec2 const& boneEndPos,float capsuleRadius)
{
	Vec2 nearestPointOnBone = GetNearestPointOnLineSegment2D(point, boneStartPos, boneEndPos);
	Vec2 dispToPointFromBone = point - nearestPointOnBone;
	
	float distanceToPointSquared = dispToPointFromBone.GetLengthSquared();
	float radiusSquared = capsuleRadius * capsuleRadius;
	
	if(distanceToPointSquared > radiusSquared)
	{
		dispToPointFromBone.ClampLength(capsuleRadius);
	}

	return nearestPointOnBone + dispToPointFromBone;
}

Vec2 const GetNearestPointOnOBB2D(Vec2 const& point,OBB2 const& box)
{
	Vec2 boxjBasisNormal = box.m_iBasisNormal.GetRotated90Degrees();
	Vec2 pointDispFromBox = point - box.m_center;
	Vec2 localPointPosition = Vec2( DotProduct2D(pointDispFromBox, box.m_iBasisNormal), DotProduct2D(pointDispFromBox, boxjBasisNormal ));

	float NearestPointi = Clamp(localPointPosition.x, -box.m_halfDimensions.x, box.m_halfDimensions.x);
	float NearestPointj = Clamp(localPointPosition.y,-box.m_halfDimensions.y,box.m_halfDimensions.y);

	Vec2 closestPoint = Vec2(NearestPointi, NearestPointj);
	TransformPosition2D(closestPoint, box.m_iBasisNormal, boxjBasisNormal, box.m_center);

	return closestPoint;
}

//--------------------------------------------------------------------------------------------
Vec2 const GetNearestPointOnTriangle(Vec2 const& point, Triangle const& triangle)
{
	//I think this is right?
	Vec3 baryCoord = GetBarycentricCoordinateAtPoint(triangle.pointA, triangle.pointB, triangle.pointC, point);
	baryCoord = triangle.ClampBarycentricCoord(baryCoord);

	return triangle.GetPointAtBarycentricCoord(baryCoord);
}

//--------------------------------------------------------------------------------------------
Vec3 const GetNearestPointOnAABB3D(Vec3 const& point, AABB3 const& box)
{
	float nearestX = Clamp( point.x, box.m_mins.x, box.m_maxs.x );
	float nearestY = Clamp( point.y, box.m_mins.y, box.m_maxs.y );
	float nearestZ = Clamp( point.z, box.m_mins.z, box.m_maxs.z );

	return Vec3( nearestX, nearestY, nearestZ );
}

//--------------------------------------------------------------------------------------------
Vec3 const GetNearestPointOnSphere3D(Vec3 const& point, Vec3 const& sphereCenter, float sphereRadius)
{
	Vec3 displacementFromCenter = point - sphereCenter;
	displacementFromCenter.ClampLength( sphereRadius );
	return sphereCenter + displacementFromCenter; 
}

//--------------------------------------------------------------------------------------------
Vec3 const GetNearestPointOnZCylinder(Vec3 const& point,Vec2 const& cylCenterXY,float cylRadius,FloatRange zRange)
{
	Vec2 pointXY = Vec2( point.x, point.y );
	Vec2 dispCenterXY = pointXY - cylCenterXY;

	dispCenterXY.ClampLength( cylRadius );
	Vec3 nearestPoint( cylCenterXY.x + dispCenterXY.x, cylCenterXY.y + dispCenterXY.y, Clamp(point.z, zRange.m_min, zRange.m_max) );

	return nearestPoint;
}

//--------------------------------------------------------------------------------------------
bool PushDiscOutOfPoint2D(Vec2& discCenter,float discRadius,Vec2 const& fixedPoint)
{
	if(!IsPointInsideDisc(fixedPoint,discCenter,discRadius))
	{
		return false;
	}

	float overlapDist = discRadius - GetDistance2D(discCenter,fixedPoint);
	Vec2 pushDisp = discCenter - fixedPoint;
	pushDisp.SetLength(overlapDist);
	discCenter += pushDisp;

	return true;
}

bool PushDiscOutOfDisc2D(Vec2& mobileDiscCenter,float mobileRadius,Vec2 const& fixedDiscCenter,float fixedRadius)
{
	if(!DoDiscsOverlap(mobileDiscCenter,mobileRadius,fixedDiscCenter,fixedRadius))
	{
		return false;
	}

	Vec2 pointToPushFrom = GetNearestPointOnDisc2D(fixedDiscCenter,mobileDiscCenter, mobileRadius + fixedRadius);
	PushDiscOutOfPoint2D(mobileDiscCenter, mobileRadius + fixedRadius, fixedDiscCenter);

	return true;
}

bool PushDiscsOutOfEachOther2D(Vec2& centerA,float radiusA,Vec2& centerB,float radiusB)
{
	if(!DoDiscsOverlap(centerA,radiusA,centerB,radiusB))
	{
		return false;
	}

	float overlapDist = radiusA + radiusB - GetDistance2D(centerA, centerB);
	if (centerA == centerB)
	{
		return true;
	}
	Vec2 ADisplacement = centerA - centerB;
	ADisplacement.SetLength(overlapDist/2.f);
	Vec2 BDisplacement = centerB - centerA;
	BDisplacement.SetLength(overlapDist/2.f);
	
	centerA += ADisplacement;
	centerB += BDisplacement;

	return true;
}

bool PushDiscOutOfAABB2D(Vec2& discCenter,float discRadius,AABB2 const& fixedBox)
{
	Vec2 nearestBoxPoint = fixedBox.GetNearestPoint(discCenter);
	if(!IsPointInsideDisc(nearestBoxPoint, discCenter, discRadius))
	{
		return false;
	}

	PushDiscOutOfPoint2D(discCenter, discRadius, nearestBoxPoint);

	return true;
}

//--------------------------------------------------------------------------------------------
bool BounceDiscsOffOfEachother2D(Vec2& discCenterA,float radiusA,Vec2& discVelocityA,Vec2& discCenterB,float radiusB,Vec2& discVelocityB,float elasticity)
{
	bool wasPushed = PushDiscsOutOfEachOther2D(discCenterA, radiusA, discCenterB, radiusB);
	if (!wasPushed)
	{
		return false;
	}

	Vec2 AToB_Normal = (discCenterB - discCenterA).GetNormalized();
	Vec2 AToB_Tangent = AToB_Normal.GetRotated90Degrees();
	//#ToDo don't use GetProjectedOnto so we don't pay for another Normalize
	if (DotProduct2D( discVelocityA, AToB_Normal ) > DotProduct2D( discVelocityB, AToB_Normal ) )
	{
		float bLengthInT = DotProduct2D( discVelocityB, AToB_Tangent );
		float bLengthInN = DotProduct2D( discVelocityB, AToB_Normal );

		float aLenghtInT = DotProduct2D( discVelocityA, AToB_Tangent );
		float aLenghtInN = DotProduct2D( discVelocityA, AToB_Normal );

		Vec2 velBT = AToB_Tangent * bLengthInT;
		Vec2 velBN = AToB_Normal * bLengthInN;
		Vec2 velAT = AToB_Tangent * aLenghtInT;
		Vec2 velAN = AToB_Normal * aLenghtInN;

		//One way to do it, but has extra cost of Normalizing again
		//Vec2 velBT = GetProjectedOnto2D( discVelocityB, AToB_Tangent );
		//Vec2 velBN = GetProjectedOnto2D( discVelocityB, AToB_Normal );
		//Vec2 velAT = GetProjectedOnto2D( discVelocityA, AToB_Tangent);
		//Vec2 velAN = GetProjectedOnto2D( discVelocityA, AToB_Normal );

		//swap parts of velocity that are in the direction of the normal, and apply elasticity
		discVelocityA = velAT + (velBN * elasticity);
		discVelocityB = velBT + (velAN * elasticity);
	}

	return true;
}

//--------------------------------------------------------------------------------------------
bool BounceDiscOffOfDisc2D(Vec2& mobileDiscCenter,float mobileRadius,Vec2& mobileDiscVelocity,Vec2 const& fixedDiscCenter,float fixedRadius,float elasticity)
{
	bool wasPushed = PushDiscOutOfDisc2D( mobileDiscCenter, mobileRadius, fixedDiscCenter, fixedRadius );
	if (!wasPushed)
	{
		return false;
	}

	Vec2 impactNormal = (mobileDiscCenter - fixedDiscCenter).GetNormalized();
	mobileDiscVelocity.Bounce( impactNormal, elasticity );
	return true;
}

//--------------------------------------------------------------------------------------------
bool BounceDiscOffOfPoint2D(Vec2& discCenter, float discRadius, Vec2& discVelocity, Vec2 const& fixedPoint, float elasticity)
{
	//paying for two Normalize functions using this
	bool wasPushed = PushDiscOutOfPoint2D( discCenter, discRadius, fixedPoint );
	if (!wasPushed)
	{
		return false;
	}

	Vec2 bounceNormal = ( discCenter - fixedPoint ).GetNormalized();
	discVelocity.Bounce( bounceNormal, elasticity );
	return true;
}

//--------------------------------------------------------------------------------------------
bool BounceDiscOffOfOBB2D(Vec2& discCenter, float discRadius, Vec2& discVelocity, OBB2 const& box, float elasticity)
{
	Vec2 nearestPointOnBox = GetNearestPointOnOBB2D( discCenter, box );
	bool wasBounced = BounceDiscOffOfPoint2D( discCenter, discRadius, discVelocity, nearestPointOnBox, elasticity );
	return wasBounced;
}

//--------------------------------------------------------------------------------------------
bool BounceDiscOffOfCapsule2D(Vec2& discCenter,float discRadius,Vec2& discVelocity,Vec2 const& boneStart,Vec2 const& boneEnd,float capsuleRadius,float elasticity)
{
	Vec2 nearestPointOnCapsule = GetNearestPointOnCapsule2D( discCenter, boneStart, boneEnd, capsuleRadius );
	bool wasBounced = BounceDiscOffOfPoint2D( discCenter, discRadius, discVelocity, nearestPointOnCapsule, elasticity );
	return wasBounced;
}

//--------------------------------------------------------------------------------------------
Vec3 GetBarycentricCoordinateAtPoint(Vec2 const& pointA, Vec2 const& pointB, Vec2 const& pointC, Vec2 const& interiorPoint)
{
	Vec3 barycentricCoord;

	Vec2 AC = pointC - pointA;
	Vec2 AB = pointB - pointA;
	Vec2 PB = pointB - interiorPoint;
	Vec2 PC = pointC - interiorPoint;
	Vec2 PA = pointA - interiorPoint;

	float triangleArea	= CrossProduct2D(AB, AC);
	float areaPBC		= CrossProduct2D(PB, PC);
	float areaPCA		= CrossProduct2D(PC, PA);
	float inverseTriangleArea = 1.f / triangleArea;

	barycentricCoord.x	= areaPBC * inverseTriangleArea;
	barycentricCoord.y	= areaPCA * inverseTriangleArea;
	barycentricCoord.z	= 1.f - barycentricCoord.x - barycentricCoord.y;

	return barycentricCoord;
}

//--------------------------------------------------------------------------------------------
Triangle CalculateSuperTriangle(std::vector<Vec2> const& points)
{
	Triangle superTriangle;

	float minX = points[0].x;
	float maxX = points[0].x;
	float minY = points[0].y;
	float maxY = points[0].y;

	for (int i = 1; i < (int)points.size(); i++)
	{
		Vec2 const& point = points[i];
		minX = point.x < minX ? point.x : minX;
		maxX = point.x > maxX ? point.x : maxX;
		minY = point.y < minY ? point.y : minY;
		maxY = point.y > maxY ? point.y : maxY;
	}

	//idk why this works? should have a better solution
	float dx = (maxX - minX);
	float dy = (maxY - minY);

	superTriangle.pointA = Vec2(minX - dx, maxY + dy);
	superTriangle.pointB = Vec2(minX - dx, minY - dy * 3);
	superTriangle.pointC = Vec2(maxX + dx * 3, maxY + dy);

	return superTriangle;
}

//--------------------------------------------------------------------------------------------
void ConstructLineFromPoints(Vec2 point1, Vec2 point2, float& a, float& b, float& c)
{
	//line is ax + by = c
	//solving system of equations
	// c = ax1 + by1
	// c = ax2 + by2
	a = point2.y - point1.y;
	b = point1.x - point2.x;
	c = a * (point1.x) + b * (point1.y);
}

Vec2 GetLineIntersection(float a1, float b1, float c1, float a2, float b2, float c2)
{
	float determinant = a1 * b2 - a2 * b1;
	Vec2 intersect;
	intersect.x = (b2 * c1 - b1 * c2) / determinant;
	intersect.y = (a1 * c2 - a2 * c1) / determinant;
	return intersect;
}

//--------------------------------------------------------------------------------------------
void ConvertLineToPerpendicularBisector(Vec2 point1, Vec2 point2, float& a, float& b, float& c)
{
	//perpendicular bisector of line is -bx + ay = d
	Vec2 midpointOfLine = GetMidpoint(point1, point2);

	c = -b * midpointOfLine.x + a * midpointOfLine.y;

	float temp = a;
	a = -b;
	b = temp;
}

//--------------------------------------------------------------------------------------------
Vec2 CalculateCircumcenter(Triangle const& triangle)
{
	float a1;
	float b1;
	float c1;

	float a2;
	float b2;
	float c2;

	ConstructLineFromPoints(triangle.pointA, triangle.pointB, a1, b1, c1);
	ConstructLineFromPoints(triangle.pointB, triangle.pointC, a2, b2, c2);

	ConvertLineToPerpendicularBisector(triangle.pointA, triangle.pointB, a1, b1, c1);
	ConvertLineToPerpendicularBisector(triangle.pointB, triangle.pointC, a2, b2, c2);

	return GetLineIntersection(a1, b1, c1, a2, b2, c2);
}

//--------------------------------------------------------------------------------------------
float CalculateCircumradius(Triangle const& triangle, Vec2 circumcenter)
{
	return (triangle.pointA - circumcenter).GetLength();
}

//--------------------------------------------------------------------------------------------
std::vector<Triangle> Triangulate_BowerWatson(std::vector<Vec2> const& points)
{
	std::vector<Triangle> triangulation; //empty set of triangles

	Triangle superTriangle = CalculateSuperTriangle(points);
	triangulation.push_back(superTriangle);

	////add each point to triangulation, one at a time
	for (int pIdx = 0; pIdx < (int)points.size(); pIdx++)
	{
		Vec2 const& point = points[pIdx];
		std::vector<Triangle*> badTriangles;

		//for each triangle, mark bad triangles if the point is inside the circumcirle of the triangle
		for (int tIdx = 0; tIdx < (int)triangulation.size(); tIdx++)
		{
			Triangle* triangle = &triangulation[tIdx];

			Vec2 circumCenter = CalculateCircumcenter(*triangle);
			float circumRadius = CalculateCircumradius(*triangle, circumCenter);

			//find triangles that are no longer valid
			if (IsPointInsideDisc(point, circumCenter, circumRadius))
			{
				badTriangles.emplace_back(triangle);
			}
		}

		//find edges that are not shared by other bad triangles
		std::vector<TriangleEdge> uniqueEdges;
		for (int bIdx = 0; bIdx < (int)badTriangles.size(); bIdx++)
		{
			for (int edgeNum = 0; edgeNum < 3; edgeNum++)
			{
				TriangleEdge edge = badTriangles[bIdx]->GetEdge(edgeNum);
				bool uniqueEdge = true;
				for (int bIdx2 = 0; bIdx2 < (int)badTriangles.size(); bIdx2++)
				{
					if (bIdx2 == bIdx)
					{
						continue;
					}

					if (badTriangles[bIdx2]->SharesEdge(edge))
					{
						uniqueEdge = false;
						break;
					}
				}
				if (uniqueEdge)
				{
					uniqueEdges.push_back(edge);
				}
			}
		}

		//remove bad triangles from triangulation
		std::vector<int>indicies;
		for (int j = 0; j <(int)badTriangles.size(); j++)
		{
			for (int i = 0; i < (int)triangulation.size(); i++)
			{
				if (badTriangles[j] == &triangulation[i])
				{
					indicies.push_back(i);
				}
			}
		}

		for (int i = (int)indicies.size() - 1; i >= 0; i--)
		{
			triangulation.erase(triangulation.begin() + indicies[i]);
		}

		//re-triangulate
		for (int eIdx = 0; eIdx < (int)uniqueEdges.size(); eIdx++)
		{
			Triangle newTriangle(point, uniqueEdges[eIdx]);
			triangulation.push_back(newTriangle);
		}
	}

	for (int i = 0; i < (int)triangulation.size(); i++)
	{
		Triangle& triangle = triangulation[i];
		if (triangle.SharesVertexWith(superTriangle))
		{
			triangulation.erase(triangulation.begin() + i);
			i--;
		}
	}

	return triangulation;
}

//--------------------------------------------------------------------------------------------
float CosDegrees(float degrees)
{
	return cosf(ConvertDegreesToRadians(degrees));
}

float SinDegrees(float degrees)
{
	return sinf(ConvertDegreesToRadians(degrees));
}

void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation)
{
	//Scale
	float x = uniformScale * posToTransform.x;
	float y = uniformScale * posToTransform.y;

	//Rotate
	float r = sqrtf((x * x) + (y * y)); 
	float thetaDegrees = Atan2Degrees(y,x);

	thetaDegrees += rotationDegrees;
	x = r * CosDegrees(thetaDegrees);
	y = r * SinDegrees(thetaDegrees);

	//Translate
	x += translation.x;
	y += translation.y;

	posToTransform.x = x;
	posToTransform.y = y;
}

void TransformPosition2D(Vec2& posToTransform,Vec2 const& iBasis,Vec2 const& jBasis,Vec2 const& translation)
{
	posToTransform = translation + iBasis * posToTransform.x + jBasis * posToTransform.y; 
}

void TransformPositionXY3D(Vec3& posToTransform, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	//same code as in TranformPosition2D but with Vec3 with 'z' ignored
	//Scale
	float x = uniformScaleXY * posToTransform.x;
	float y = uniformScaleXY * posToTransform.y;

	//Rotate
	float r = sqrtf((x * x) + (y * y));
	float thetaDegrees = Atan2Degrees(y, x);

	thetaDegrees += rotationDegreesAboutZ;
	x = r * CosDegrees(thetaDegrees);
	y = r * SinDegrees(thetaDegrees);

	//Translate
	x += translationXY.x;
	y += translationXY.y;

	posToTransform.x = x;
	posToTransform.y = y;
}

void TransformPositionXY3D(Vec3& posToTransform,Vec2 const& iBasis,Vec2 const& jBasis,Vec2 const& translation)
{
	posToTransform = translation + iBasis * posToTransform.x + jBasis * posToTransform.y;
}

//--------------------------------------------------------------------------------------------
float DotProduct2D(Vec2 const& vectorA,Vec2 const& vectorB)
{
	return (vectorA.x * vectorB.x) + (vectorA.y * vectorB.y);
}

//--------------------------------------------------------------------------------------------
float DotProduct3D(Vec3 const& vectorA,Vec3 const& vectorB)
{
	return ( vectorA.x * vectorB.x ) + ( vectorA.y * vectorB.y ) + ( vectorA.z * vectorB.z );
}

//--------------------------------------------------------------------------------------------
float DotProduct4D(Vec4 const& vectorA,Vec4 const& vectorB)
{
	return ( vectorA.x * vectorB.x ) + ( vectorA.y * vectorB.y ) + ( vectorA.z * vectorB.z ) + ( vectorA.w * vectorB.w );
}

//--------------------------------------------------------------------------------------------
float DotProductQuaternion(Quaternion const& quatA, Quaternion const& quatB)
{
	float dot = quatA.x * quatB.x + quatA.y * quatB.y + quatA.z * quatB.z + quatA.w * quatB.w;

	return dot;
}

//--------------------------------------------------------------------------------------------
float CrossProduct2D(Vec2 const& vectorA, Vec2 const& vectorB)
{
	return ( vectorA.x * vectorB.y ) - ( vectorA.y * vectorB.x ) ;
}

//--------------------------------------------------------------------------------------------
Vec3 CrossProduct3D(Vec3 const& vectorA, Vec3 const& vectorB)
{
	float iTerm = ( vectorA.y * vectorB.z ) - ( vectorA.z * vectorB.y );
	float jTerm = -( ( vectorA.x * vectorB.z ) - (vectorA.z * vectorB.x) );
	float kTerm = ( vectorA.x * vectorB.y ) - ( vectorA.y * vectorB.x );
	return Vec3( iTerm, jTerm, kTerm );
}

//--------------------------------------------------------------------------------------------
Vec2 const GetLocalPointPosOnGrid(Vec2 const& worldPosition,Vec2 const& gridWorldCenter,Vec2 const& iBasis)
{
	Vec2 jBasis = iBasis.GetRotated90Degrees();
	Vec2 DispFromGridCenter = worldPosition - gridWorldCenter;
	Vec2 localPointPosition = Vec2(DotProduct2D(DispFromGridCenter,iBasis),DotProduct2D(DispFromGridCenter,jBasis));
	return localPointPosition;
}

//--------------------------------------------------------------------------------------------
float GetFractionWithin(float inStart, float inEnd, float inValue)
{
	if (inStart == inEnd)
	{
		return 0.5f;
	}
	float inRange = inEnd - inStart;
	return (inValue - inStart)/inRange;
}

//--------------------------------------------------------------------------------------------
float MaxFloat(float a, float b)
{
	if (a > b)
	{
		return a;
	}
	else
	{
		return b;
	}
}

//--------------------------------------------------------------------------------------------
float MinFloat(float a, float b)
{
	if (a < b)
	{
		return a;
	}
	else
	{
		return b;
	}
}

//--------------------------------------------------------------------------------------------
float Interpolate(float from, float to, float fraction)
{
	return from + fraction * (to - from);
}

//--------------------------------------------------------------------------------------------
Vec2 Interpolate(Vec2 const& from,Vec2 const& to,float fraction)
{
	return from + fraction * (to - from);
}

//--------------------------------------------------------------------------------------------
Vec3 Interpolate(Vec3 const& from, Vec3 const& to, float fraction)
{
	return from + fraction * (to - from);
}

//--------------------------------------------------------------------------------------------
Vec4 Interpolate(Vec4 const& from,Vec4 const& to,float fraction)
{
	return from + fraction * (to-from);
}

//--------------------------------------------------------------------------------------------
Quaternion Interpolate(Quaternion const& from, Quaternion const& to, float fraction)
{
	float dot = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;
	Quaternion bShort;
	bShort.x = to.x;
	bShort.y = to.y;
	bShort.z = to.z;
	bShort.w = to.w;
	if (dot < 0.f)
	{
		dot = -dot;
		bShort.x = -to.x;
		bShort.y = -to.y;
		bShort.z = -to.z;
		bShort.w = -to.w;
	}
	Quaternion returnVal = from + fraction * (bShort - from);
	returnVal.Normalize();

	return returnVal;
}

//--------------------------------------------------------------------------------------------
Quaternion SphericalInterpolate(Quaternion const& from,Quaternion const& to,float fraction)
{
	//#ToDo there is still some special case that is not handled in this function. Causing the return value to be
	Quaternion returnVal;
	float dot = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;

	Quaternion bShort;
	bShort.x = to.x;
	bShort.y = to.y;
	bShort.z = to.z;
	bShort.w = to.w;

	if (dot < 0.f)
	{
		dot = -dot;
		bShort.x = -to.x;
		bShort.y = -to.y;
		bShort.z = -to.z;
		bShort.w = -to.w;
	}

	float theta = acosf(dot);
	float sinTheta = sinf(theta);
	float wFrom = sinf((1.f - fraction) * theta) / sinTheta;
	float wTo = sinf(fraction * theta) / sinTheta;

	returnVal =  (wFrom * from) + (wTo * bShort);

	returnVal.Normalize();
	return returnVal;
}

//--------------------------------------------------------------------------------------------
Quaternion CalculateWeightedAverage(std::vector<Quaternion> const& rotations, std::vector<float> const& weights)
{
	Quaternion average(0.f, 0.f, 0.f,0.f);

	for (int i = 0; i < (int)rotations.size(); i++)
	{
		Quaternion const& rotation = rotations[i];
		float weight = weights[i];

		if (i > 0 && DotProductQuaternion(average, rotation) < 0.f)
		{
			weight *= -1.f;
		}

		average = average + weight * rotation;
	}

	average.Normalize();
	return average;
}

//--------------------------------------------------------------------------------------------
float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd)
{
	float fraction = GetFractionWithin(inStart, inEnd, inValue);
	return Interpolate(outStart, outEnd, fraction);
}

float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd)
{
	float clampedValue = Clamp(inValue, inStart, inEnd);
	float fraction = GetFractionWithin(inStart, inEnd, clampedValue);

	return Interpolate(outStart,outEnd,fraction);
}

float Clamp(float inValue,float startRange,float endRange)
{
	if(inValue < startRange)
	{
		return startRange;
	}
	if(inValue > endRange)
	{
		return endRange;
	}
	return inValue;
}

//--------------------------------------------------------------------------------------------
int ClampInt(int inValue,int startRange,int endRange)
{
	if(inValue < startRange)
	{
		return startRange;
	}
	if(inValue > endRange)
	{
		return endRange;
	}
	return inValue;
}

//--------------------------------------------------------------------------------------------
float ClampZeroToOne(float inValue)
{
	if( inValue < 0.f )
	{
		return 0.f;
	}
	if( inValue > 1.f )
	{
		return 1.f;
	}
	return inValue;
}
//--------------------------------------------------------------------------------------------
int RoundDownToInt(float inValue)
{
	int inValAsInt = static_cast<int>(inValue);
	if (float(inValAsInt) - inValue > 0)
	{
		return inValAsInt - 1;
	}
	else
	{
		return inValAsInt;
	}
}

//--------------------------------------------------------------------------------------------
int RoundUpToInt( float inValue )
{
	int inValAsInt = static_cast<int>(inValue);
	if(float(inValAsInt) - inValue >= 0)
	{
		return inValAsInt;
	} 
	else
	{
		return inValAsInt + 1;
	}
}

//--------------------------------------------------------------------------------------------
float NormalizeByte(unsigned char byteValue)
{
	float valueAsFloat = float(byteValue)/255.f;
	return valueAsFloat;
}

//--------------------------------------------------------------------------------------------
unsigned char DenormalizeByte( float zeroToOne )
{
	//Squirrel's solution:
	//int zeroTo256 = (int) (zeroToOne * 256.f);
	//return (unsigned char) Clamp( zeroTo256, 0, 256 );
	//

	if (zeroToOne == 0.f)
	{
		return 0;
	}
	
	float outValueAsFloat = ( zeroToOne * 256.f ) - 1;
	int outValueAsInt = RoundUpToInt( outValueAsFloat );
	return unsigned char(outValueAsInt);
}

//--------------------------------------------------------------------------------------------
float ComputeCubicBezier1D(float A,float B,float C,float D,float t)
{
	float E = Interpolate( A, B, t );
	float F = Interpolate( B, C, t );
	float G = Interpolate( C, D, t);
	
	float H = Interpolate( E, F, t );
	float I = Interpolate( F, G, t );
	return Interpolate( H, I, t );
}

//--------------------------------------------------------------------------------------------
float ComputeQuinticBezier1D(float A,float B,float C,float D,float E,float F,float t)
{
	float G = Interpolate( A, B, t );
	float H = Interpolate( B, C, t );
	float I = Interpolate( C, D, t );
	float J = Interpolate( D, E, t );
	float K = Interpolate( E, F, t );

	float L = Interpolate( G, H, t );
	float M = Interpolate( H, I, t );
	float N = Interpolate( I, J, t );
	float O = Interpolate( J, K, t );

	return ComputeCubicBezier1D(L, M, N, O, t);
}
//--------------------------------------------------------------------------------------------
float SmoothStart2(float t)
{
	return t * t;
}

//--------------------------------------------------------------------------------------------
float SmoothStart3(float t)
{
	return t * t * t;
}

//--------------------------------------------------------------------------------------------
float SmoothStart4(float t)
{
	return t * t * t * t;
}

//--------------------------------------------------------------------------------------------
float SmoothStart5(float t)
{
	return t * t * t * t * t;
}

//--------------------------------------------------------------------------------------------
float SmoothStart6(float t)
{
	return t * t * t * t * t * t;
}

//--------------------------------------------------------------------------------------------
float SmoothStop2(float t)
{
	float reverse = 1 - t;
	float reverseSqrd = reverse * reverse;
	return 1 - reverseSqrd;
}

//--------------------------------------------------------------------------------------------
float SmoothStop3(float t)
{
	float reverse = 1 - t;
	float reverseCubed = reverse * reverse * reverse;
	return 1 - reverseCubed;
}

//--------------------------------------------------------------------------------------------
float SmoothStop4(float t)
{
	float reverse = 1 - t;
	float reverse_4 = reverse * reverse * reverse * reverse;
	return 1 - reverse_4;
}

//--------------------------------------------------------------------------------------------
float SmoothStop5(float t)
{
	float reverse = 1 - t;
	float reverse_5 = reverse * reverse * reverse * reverse * reverse;
	return 1 - reverse_5;
}

//--------------------------------------------------------------------------------------------
float SmoothStop6(float t)
{
	float reverse = 1 - t;
	float reverse_6 = reverse * reverse * reverse * reverse * reverse * reverse;
	return 1 - reverse_6;
}

//--------------------------------------------------------------------------------------------
float SmoothStep3(float t)
{
	return ( Interpolate( SmoothStart2(t), SmoothStop2(t), 1 ) ); 
	return ( 3 * ( t * t ) ) - ( 2 * ( t * t * t ) ); 
}

//--------------------------------------------------------------------------------------------
float SmoothStep5(float t)
{
	//#ToDo optimize by computing by hand on paper
	return ComputeQuinticBezier1D( 0.f, 0.f, 0.f, 1.f, 1.f, 1.f, t);
}

//--------------------------------------------------------------------------------------------
float Hesitate3(float t)
{
	//#ToDo optimize by computing by hand on paper
	return ComputeCubicBezier1D( 0.f, 1.f, 0.f, 1.f, t);
}

//--------------------------------------------------------------------------------------------
float Hesitate5(float t)
{
	//#ToDo optimize by computing by hand on paper
	return ComputeQuinticBezier1D( 0.f, 1.f, 0.f, 1.f, 0.f, 1.f, t );
}
