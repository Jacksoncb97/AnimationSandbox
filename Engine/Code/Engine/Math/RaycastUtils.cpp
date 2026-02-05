#include "Engine/Math/RaycastUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Plane2D.hpp"
#include "Engine/Math/ConvexHull2D.hpp"

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, Vec2 const& discCenter, float discRadius)
{
	RaycastResult2D result;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;
	result.m_rayStartPos = startPos;

	Vec2 rayVector = startPos + fwdNormal * maxDist;

	if (IsPointInsideDisc(startPos, discCenter, discRadius))
	{
		result.m_didImpact = true;
		result.m_impactDistance = 0.f;
		result.m_impactNormal = -fwdNormal;
		result.m_impactPosition = startPos;
		return result;
	}

	Vec2 rayEndPos = startPos + ( maxDist * fwdNormal );
	Vec2 nearestPointOnRay = GetNearestPointOnLineSegment2D( discCenter, startPos, rayEndPos );
	result.m_didImpact = IsPointInsideDisc( nearestPointOnRay, discCenter, discRadius );

	if (result.m_didImpact == false)
	{
		return result;
	}

	Vec2 dispToCenter = discCenter - startPos;
	Vec2 jBasis = fwdNormal.GetRotated90Degrees();
	float lengthToNearest = GetProjectedLength2D( dispToCenter, fwdNormal );
	float projectedLengthOntoJ = GetProjectedLength2D( dispToCenter, jBasis);

	//pythagorean theorem
	float lengthFromNearest = SquareRoot( (discRadius * discRadius) - (projectedLengthOntoJ * projectedLengthOntoJ) );
	float lengthToImpact = lengthToNearest - lengthFromNearest;
	Vec2 dispToNearest = (nearestPointOnRay - startPos).GetClamped( lengthToImpact );

	result.m_impactDistance = lengthToImpact;
	result.m_impactPosition = startPos + dispToNearest;
	result.m_impactNormal = (result.m_impactPosition - discCenter).GetNormalized();
	result.m_impactFraction = lengthToImpact / maxDist;

	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsAABB2(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, AABB2 const& box)
{
	RaycastResult2D result;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;
	result.m_rayStartPos = startPos;

	if (box.IsPointInside( startPos ))
	{
		result.m_didImpact = true;
		result.m_impactNormal = -fwdNormal;
		result.m_impactPosition = startPos;
		return result;
	}

	Vec2 boxDisplacement = box.GetCenter() - startPos;
	if ( DotProduct2D( boxDisplacement, fwdNormal ) <= 0.f )
	{
		return result;
	}

	float tLeftX = ( box.m_mins.x - startPos.x ) / fwdNormal.x;
	float tRightX =	( box.m_maxs.x - startPos.x ) / fwdNormal.x;
	float tBottomY = ( box.m_mins.y - startPos.y ) / fwdNormal.y;
	float tTopY =	( box.m_maxs.y - startPos.y ) / fwdNormal.y;

	FloatRange timeImpactX( tLeftX, tRightX );
	FloatRange timeImpactY( tBottomY, tTopY );

	if ( tRightX < tLeftX )
	{
		timeImpactX.m_min = tRightX;
		timeImpactX.m_max = tLeftX;
	}

	if ( tTopY < tBottomY )
	{
		timeImpactY.m_min = tTopY;
		timeImpactY.m_max = tBottomY;
	}
	
	if ( !timeImpactX.IsOverlappingWith( timeImpactY ) ) //never crosses both axis in the same time range
	{
		return result;
	}


	if ( timeImpactX.m_min < timeImpactY.m_min ) //max of the mins is the impact time
	{
		if ( timeImpactY.m_min > maxDist )
		{
			return result;
		}
		result.m_didImpact = true;
		result.m_impactDistance = timeImpactY.m_min;
		result.m_impactPosition = startPos + timeImpactY.m_min * fwdNormal;
		result.m_impactNormal = Vec2( 0.f, -1.f );
		result.m_impactFraction = timeImpactY.m_min / maxDist;
		if ( timeImpactY.m_min == tTopY )
		{
			result.m_impactNormal = Vec2( 0.f, 1.f );
		}
	}
	else
	{
		if ( timeImpactX.m_min > maxDist )
		{
			return result;
		}
		result.m_didImpact = true;
		result.m_impactDistance = timeImpactX.m_min;
		result.m_impactPosition = startPos + timeImpactX.m_min * fwdNormal;
		result.m_impactNormal = Vec2( -1.f, 0.f );
		result.m_impactFraction = timeImpactX.m_min / maxDist;
		if ( timeImpactX.m_min == tRightX )
		{
			result.m_impactNormal = Vec2( 1.f, 0.f );
		}
	}
	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsLineSegment2D(Vec2 const& startPos,Vec2 const& fwdNormal,float maxDist,Vec2 const& lineStart,Vec2 const& lineEnd)
{
	RaycastResult2D result;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayStartPos = startPos;
	result.m_rayMaxLength = maxDist;

	Vec2 j = fwdNormal.GetRotated90Degrees();
	Vec2 rayTolineStart = lineStart - startPos;
	Vec2 rayTolineEnd = lineEnd - startPos;

	float rayToLineStart_j = DotProduct2D( rayTolineStart, j );
	float rayToLineEnd_j = DotProduct2D( rayTolineEnd, j );

	if ( rayToLineStart_j * rayToLineEnd_j > 0 )
	{
		return result; //miss
	}

	float rayToLineStart_i = DotProduct2D( rayTolineStart, fwdNormal );
	float rayToLineEnd_i = DotProduct2D( rayTolineEnd, fwdNormal );

	if ( rayToLineStart_i < 0 && rayToLineEnd_i < 0 )
	{
		return result; //miss
	}

	if ( rayToLineStart_i > maxDist && rayToLineEnd_i > maxDist )
	{
		return result; //miss
	}

	float impactSegmentFraction = rayToLineStart_j / ( rayToLineStart_j - rayToLineEnd_j );

	Vec2 impactPos = lineStart + impactSegmentFraction * ( lineEnd - lineStart );
	Vec2 rayStartToImpact = impactPos - startPos;
	float impactDist = DotProduct2D( rayStartToImpact, fwdNormal );
	if (impactDist < 0.f)
	{
		return result;
	}
	if (impactDist > maxDist)
	{
		return result;
	}
	result.m_didImpact = true;
	result.m_impactFraction = impactDist / maxDist;
	result.m_impactDistance = impactDist;
	result.m_impactPosition = impactPos;
	result.m_impactNormal = (lineEnd - lineStart).GetRotated90Degrees().GetNormalized();
	if ( rayToLineStart_j > 0 )
	{
		result.m_impactNormal = -result.m_impactNormal;
	}
	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVSOBB2(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, OBB2 const& box)
{
	RaycastResult2D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	if (IsPointInsideOBB2D( startPos, box ))
	{
		result.m_didImpact = true;
		result.m_impactPosition = startPos;
		result.m_impactNormal = -fwdNormal;
		return result;
	}

	Vec2 jBasis = box.m_iBasisNormal.GetRotated90Degrees();
	Vec2 startPosInLocalSpace = GetLocalPointPosOnGrid( startPos, box.m_center, box.m_iBasisNormal );
	Vec2 fwdNormalInLocalSpace = Vec2( DotProduct2D(fwdNormal, box.m_iBasisNormal), DotProduct2D( fwdNormal, jBasis) );
	AABB2 boxInLocalSpace = AABB2::MakeFromCenterAndDimensions( Vec2::ZERO, (float)2 * box.m_halfDimensions );

	RaycastResult2D resultInLocal = RaycastVsAABB2( startPosInLocalSpace, fwdNormalInLocalSpace, maxDist, boxInLocalSpace );

	if (!resultInLocal.m_didImpact)
	{
		return result;
	}

	result.m_didImpact = true;
	result.m_impactPosition = resultInLocal.m_impactPosition;
	TransformPosition2D( result.m_impactPosition, box.m_iBasisNormal, jBasis, box.m_center );
	result.m_impactDistance = resultInLocal.m_impactDistance;
	float impactNormalX = (resultInLocal.m_impactNormal.x * box.m_iBasisNormal.x) + (resultInLocal.m_impactNormal.y * jBasis.x);
	float impactNormalY = (resultInLocal.m_impactNormal.x * box.m_iBasisNormal.y) + (resultInLocal.m_impactNormal.y * jBasis.y);
	result.m_impactNormal = Vec2( impactNormalX, impactNormalY );
	result.m_impactFraction = result.m_impactDistance / maxDist;

	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsPlane2D(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, Plane2D const& plane)
{
	RaycastResult2D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	float startAltitude = DotProduct2D(startPos, plane.m_planeNormal) - plane.m_distFromOrigin;
	float fwdLikeness = DotProduct2D(fwdNormal, plane.m_planeNormal);

	//ray is moving away from plane and therefore can't cast into it
	if (startAltitude * fwdLikeness > 0.f)
	{
		return result;
	}

	float impactDist = startAltitude / (-fwdLikeness);
	if (impactDist > maxDist)
	{
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDistance = impactDist;
	// this might not be correct?
	result.m_impactNormal = plane.m_planeNormal;
	//exit
	if (DotProduct2D(fwdNormal, plane.m_planeNormal) > 0.f)
	{
		result.m_impactNormal = -plane.m_planeNormal;
	}
	result.m_impactPosition = startPos + fwdNormal * impactDist;
	result.m_impactFraction = impactDist / maxDist;

	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsConvexHull2D(Vec2 const& startPos, Vec2 const& fwdNormal, float maxDist, ConvexHull2D const& hull)
{
	RaycastResult2D result;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;
	result.m_rayStartPos = startPos;

	if (hull.IsPointInside(startPos))
	{
		result.m_didImpact = true;
		result.m_impactDistance = 0.f;
		result.m_impactNormal = -fwdNormal;
		result.m_impactPosition = startPos;
		result.m_impactFraction = 0.f;
		return result;
	}

	std::vector<RaycastResult2D> planeResults;
	planeResults.resize(hull.m_boundingPlanes.size());

	//raycast vs plans of the hull
	for (int i = 0; i < (int)hull.m_boundingPlanes.size(); i++)
	{
		planeResults[i] = RaycastVsPlane2D(startPos, fwdNormal, maxDist, hull.m_boundingPlanes[i]);
	}

	//find latest 'entry' into a plane
	RaycastResult2D* latestEntry = nullptr;
	float furthestDist = 0.f;
	int planeEntryIndex = 0;
	for (int i = 0; i < (int)planeResults.size(); i++)
	{
		if (!planeResults[i].m_didImpact)
		{
			continue;
		}

		if (planeResults[i].m_impactDistance <= furthestDist)
		{
			continue;
		}

		//not an entry hit
		if (planeResults[i].m_impactNormal != hull.m_boundingPlanes[i].m_planeNormal)
		{
			continue;
		}

		latestEntry = &planeResults[i];
		furthestDist = planeResults[i].m_impactDistance;
		planeEntryIndex = i;
	}

	//there were no entries into the hull planes
	if (latestEntry == nullptr)
	{
		return result;
	}

	//check if the impact point of the latest entry is contained within the other planes
	for (int i = 0; i < (int)hull.m_boundingPlanes.size(); i++)
	{
		if (i == planeEntryIndex)
		{
			continue;
		}
		Plane2D const& currentPlane = hull.m_boundingPlanes[i];
		if (!currentPlane.IsPointBehind(latestEntry->m_impactPosition))
		{
			return result;
		}
	}

	result = *latestEntry;

	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsZCylinder3D(Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, Vec2 const& discCenterXY, float cylRadiusXY, FloatRange zRange)
{
	//#ToDo clean up this function
	//will be used to return if we don't get any valid impact
	RaycastResult3D emptyResult;
	emptyResult.m_rayFwdNormal = fwdNormal;
	emptyResult.m_rayStartPos = startPos;
	emptyResult.m_rayMaxLength = maxDist;

	RaycastResult3D result;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;
	result.m_rayStartPos = startPos;

	Vec3 rayVector = fwdNormal * maxDist;
	Vec2 rayXY( fwdNormal.x, fwdNormal.y );
	RaycastResult2D rayVs2DDisc;
	Vec2 fwdNormalXY = rayXY.GetNormalized();
	rayVs2DDisc = RaycastVsDisc2D( Vec2( startPos.x, startPos.y ), fwdNormalXY, maxDist, discCenterXY, cylRadiusXY );
	if (!rayVs2DDisc.m_didImpact)
	{
		return emptyResult;
	}
	//Note this won't work if I am looking perfectly up/down
	result.m_impactFraction = rayVs2DDisc.m_impactFraction / rayXY.GetLength(); 

	if ( IsPointInsideZCylinder( startPos, discCenterXY, cylRadiusXY, zRange ) )
	{
		result.m_didImpact = true;
		result.m_impactPosition = startPos;
		result.m_impactNormal = - fwdNormal;
	}
	
	result.m_didImpact = true;
	result.m_impactPosition = startPos + rayVector * result.m_impactFraction;
	result.m_impactDistance = maxDist * result.m_impactFraction;
	result.m_impactNormal = rayVs2DDisc.m_impactNormal;

	if ( result.m_impactPosition.z > zRange.m_max ) //our overlap w/ disc is above zRange.m_max
	{
		if ( fwdNormal.z < 0.f ) // aiming down on z
		{
			float maxZIntersectTime = (zRange.m_max - startPos.z) / rayVector.z;
			Vec3 maxZIntersectPoint = startPos + rayVector * maxZIntersectTime;
			if ( (maxZIntersectTime <= 1.f && maxZIntersectTime >= 0.f) 
				&& IsPointInsideDisc( Vec2( maxZIntersectPoint.x, maxZIntersectPoint.y ), discCenterXY, cylRadiusXY ) )
			{
				result.m_impactDistance = maxDist * maxZIntersectTime;
				result.m_impactFraction = maxZIntersectTime;
				result.m_impactPosition = maxZIntersectPoint;
				result.m_impactNormal = Vec3(0.f, 0.f, 1.f);
			}
			else
			{
				return emptyResult;
			}
		}
		else //aiming up on z
		{
			return emptyResult;
		}
	}

	if ( result.m_impactPosition.z < zRange.m_min )//our overlap w/disc is below zRange.min
	{
		if ( fwdNormal.z > 0.f )
		{
			//aiming up on z
			float minZIntersectTime = ( zRange.m_min - startPos.z ) / rayVector.z;
			Vec3 minZIntersectPoint = startPos + rayVector * minZIntersectTime;
			if ( (minZIntersectTime <= 1.f && minZIntersectTime >= 0.f)
				&& IsPointInsideDisc( Vec2( minZIntersectPoint.x, minZIntersectPoint.y ), discCenterXY, cylRadiusXY ))
			{
				result.m_impactDistance = maxDist * minZIntersectTime;
				result.m_impactFraction = minZIntersectTime;
				result.m_impactPosition = minZIntersectPoint;
				result.m_impactNormal = Vec3(0.f, 0.f, -1.f);
			}
			else
			{
				return emptyResult;
			}
		}
		else
		{
			return emptyResult;
		}
	}

	return result;
}
//#ToDo support impact fraction in all these functions
//--------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsSphere3D(Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, Vec3 const& sphereCenter, float sphereRadius)
{
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	if ( IsPointInsideSphere( startPos, sphereCenter, sphereRadius ) )
	{
		result.m_didImpact = true;
		result.m_impactPosition = startPos;
		result.m_impactNormal = -fwdNormal;
		return result;
	}

	Vec3 StartToSphereCenter = sphereCenter - startPos;
	float SCi = DotProduct3D( StartToSphereCenter, fwdNormal );

	if (SCi < 0) //sphere center is behind us no hit
	{
		return result;
	}

	Vec3 SCinI = SCi * fwdNormal;
	Vec3 SCinJ = StartToSphereCenter - SCinI;
	float SCjSquared = SCinJ.GetLengthSquared();
	float sphereRadiusSquared = sphereRadius * sphereRadius;
	if ( SCjSquared < sphereRadiusSquared )
	{
		//hit if our distance is less than our max.
		float penetrationLength = SquareRoot( (sphereRadius * sphereRadius) - (SCjSquared) );
		float impactDist = SCi - penetrationLength;
		if ( impactDist < maxDist )
		{
			result.m_didImpact = true;
			result.m_impactDistance = SCi - penetrationLength;
			result.m_impactPosition = startPos + ( fwdNormal * result.m_impactDistance );
			result.m_impactNormal = ( result.m_impactPosition - sphereCenter ).GetNormalized();
		}
	}

	return result;
}

//--------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsAABB3D( Vec3 const& startPos, Vec3 const& fwdNormal, float maxDist, AABB3 const& box )
{
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	if ( box.IsPointInside( startPos ) )
	{
		result.m_didImpact = true;
		result.m_impactPosition = startPos;
		result.m_impactNormal = - fwdNormal;
		return result;
	}

	AABB2 boxXY( Vec2(box.m_mins.x, box.m_mins.y), Vec2( box.m_maxs.x, box.m_maxs.y ) );
	Vec2 startXY = Vec2( startPos.x, startPos.y );
	Vec2 rayFwdXY = Vec2( fwdNormal.x, fwdNormal.y );
	RaycastResult2D resultXY = RaycastVsAABB2( startXY, rayFwdXY.GetNormalized(), maxDist, boxXY );

	if ( !resultXY.m_didImpact ) //if we don't impact in XY, then we don't hit at all
	{
		return result;
	}

	float tTopZ = (( box.m_maxs.z - startPos.z ) / fwdNormal.z) / maxDist ;
	float tBottomZ = (( box.m_mins.z - startPos.z ) / fwdNormal.z) / maxDist;

	FloatRange overlapZRange(tBottomZ, tTopZ);
	if ( tTopZ < tBottomZ )
	{
		overlapZRange.m_min = tTopZ;
		overlapZRange.m_max = tBottomZ;
	}

	float impactTime = overlapZRange.m_min;
	float impactTimeXY = resultXY.m_impactFraction / rayFwdXY.GetLength();
	if ( overlapZRange.IsWithinRange( impactTimeXY ) || impactTime < 0.f)
	{
		impactTime = impactTimeXY;
	}
	//convert time we intersect on XY to XYZ, may have to have a spectial case if
	//resultXY impact 'time' is zero
	if ( impactTime < 0.f || impactTime > 1.f ) // not sure if this is even needed.
	{
		return result;
	}

	Vec3 impactPos = startPos + (fwdNormal * impactTime * maxDist);

	if ( impactTime == overlapZRange.m_min )
	{
		if (!boxXY.IsPointInside( Vec2(impactPos.x, impactPos.y) ) )
		{
			return result;
		}

		if ( overlapZRange.m_min == tTopZ )
		{
			result.m_impactNormal = Vec3( 0.f, 0.f, 1.f );
		}
		else
		{
			result.m_impactNormal = Vec3( 0.f, 0.f, -1.f );
		}
	}

	if ( impactTime == impactTimeXY )
	{
		if ((impactPos.z > box.m_maxs.z || impactPos.z < box.m_mins.z ))
		{
			return result;
		}

		result.m_impactNormal = Vec3( resultXY.m_impactNormal, 0.f );
	}
	
	result.m_impactDistance = impactTime * maxDist;
	result.m_impactFraction = impactTime;
	result.m_didImpact = true;
	result.m_impactPosition = impactPos;

	return result;
}

void RaycastResult2D::operator=(RaycastResult2D const& copyFrom)
{
	m_didImpact = copyFrom.m_didImpact;
	m_impactDistance = copyFrom.m_impactDistance;
	m_impactPosition = copyFrom.m_impactPosition;
	m_impactNormal = copyFrom.m_impactNormal;

	m_rayFwdNormal = copyFrom.m_rayFwdNormal;
	m_rayStartPos = copyFrom.m_rayStartPos;
	m_rayMaxLength = copyFrom.m_rayMaxLength;
	m_impactFraction = copyFrom.m_impactFraction;
}

//--------------------------------------------------------------------------------------------
void RaycastResult3D::operator=(RaycastResult3D const& copyFrom)
{
	m_didImpact			= copyFrom.m_didImpact;
	m_impactDistance	= copyFrom.m_impactDistance;
	m_impactPosition	= copyFrom.m_impactPosition;
	m_impactNormal		= copyFrom.m_impactNormal;
	m_rayFwdNormal		= copyFrom.m_rayFwdNormal;
	m_rayStartPos		= copyFrom.m_rayStartPos;
	m_impactFraction	= copyFrom.m_impactFraction;
	m_rayMaxLength		= copyFrom.m_rayMaxLength;
}

//--------------------------------------------------------------------------------------------
Vec3 RaycastResult3D::GetEndPosition() const
{
	return m_rayStartPos + (m_rayFwdNormal * m_rayMaxLength);
}
