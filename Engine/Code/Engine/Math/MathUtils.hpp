#pragma once
#include <vector>

//
// Forward type declarations for function signatures
//
struct Vec2;
struct Vec3;
struct Vec4;
struct IntVec2;
struct AABB2;
struct OBB2;
struct AABB3;
struct FloatRange;
struct Quaternion;
struct Triangle;

//constant for PI
constexpr float PI = 3.141592f;

//wrapper functions
float	AbsoluteValue( float inValue );
float	SquareRoot( float inValue );

//
//Angle Utilities
float	ConvertDegreesToRadians( float degrees );
float	ConvertRadiansToDegrees(float radians);
float	CosDegrees( float degrees );
float	SinDegrees( float degrees );
float	Atan2Degrees( float y, float x );
float	ACosDegrees( float degrees );
float	GetShortestAngularDispDegrees (float fromDegrees, float toDegrees);
float	GetTurnedTowardDegrees( float fromDegrees, float towardDegrees, float maxDeltaDegrees);

//Basic 2D utilities
float		GetDistance2D( Vec2 const& positionA, Vec2 const& positionB );
float		GetDistanceSquared2D( Vec2 const& PositionA, Vec2 const& PositionB );
Vec2		GetMidpoint(Vec2 positionA, Vec2 positionB);
float		GetDistance3D( Vec3 const& positionA, Vec3 const& positionB );
float		GetDistanceSquared3D( Vec3 const& positionA, Vec3 const& positionB );
float		GetDistanceXY3D( Vec3 const& positionA, Vec3 const& positionB);
float		GetDistanceXYSquared3D( Vec3 const& positionA, Vec3 const& positionB );
float		GetAngleDegreesBetweenVectors2D( Vec2 const& A, Vec2 const& B );
float		GetAngleDegreesBetweenVectors3D( Vec3 const& A, Vec3 const& B );
int			GetTaxicabDistance2D( IntVec2 const& pointA, IntVec2 const& pointB );
float		GetProjectedLength2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );
Vec2 const	GetProjectedOnto2D( Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto );
Vec3 const	GetProjectedOnto3D( Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto );
float		GetProjectedLength3D(Vec3 const& vectorToProject, Vec3 const& vectorToProjectOnto );

// Geometric Query utilities
bool		IsPointInsideDisc( Vec2 const& point, Vec2 const& discCenter, float discRadius );
bool		IsPointInsideAABB2D( Vec2 const& point, AABB2 const& box );
bool		IsPointInsideOBB2D( Vec2 const& point, OBB2 const& box );
bool		IsPointInsideTriangle(Vec2 const& point, Triangle const& triangle);
//TODO make capsule a struct and pass into this??
bool		IsPointInsideCapsule( Vec2 const& point, Vec2 const& boneStartPos, Vec2 const& boneEndPos, float capsuleRadius );
bool		IsPointInsideOrientedSector2D( Vec2 const& point, Vec2 const& sectorCenter, float sectorForwardDegrees, float sectorApertureDegrees, float sectorRadius);
bool		IsPointInsideDirectedSector2D( Vec2 const& point, Vec2 const& sectorCenter, Vec2 const& sectorForwardNormal, float sectorAperatureDegrees, float sectorRadius);
bool		IsPointInsideZCylinder( Vec3 const& point, Vec2 const& cylCenterXY, float cylRadiusXY, FloatRange zRange );
bool		IsPointInsideSphere( Vec3 const& point, Vec3 const& center, float radius );
bool		DoDiscsOverlap( Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB );
bool		DoesDiscOverlapAABB2( Vec2 const& discCenter, float discRadius, AABB2 const& box );
bool		DoSpheresOverlap( Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB );
bool		DoAABB3sOverlap3D( AABB3 const& box1, AABB3 const& box2 );
bool		DoesOrientedSectorOverlapAABB2( Vec2 const& sectorCenter, Vec2 const& sectorForwardNormal, float sectorAperatureDegrees, float sectorRadius, AABB2 const& box );
bool		DoesSphereOverlapAABB3( Vec3 const& sphereCenter, float sphereRadius, AABB3 const& box );
bool		DoesSphereOverlapZCylinder( Vec3 const& sphereCenter, float sphereRadius, Vec2 const& cylCenterXY, float cylRadius, FloatRange cylZRange );
bool		DoZCylindersOverlap( Vec2 const& cylCenter1XY, float cyl1Radius, FloatRange cyl1ZRange, Vec2 const& cylCenter2XY, float cyl2Radius, FloatRange cyl2Zrange );
bool		DoesZCylinderOverlapAABB3( Vec2 const& cylCenterXY, float cylRadius, FloatRange cylZRange, AABB3 const& box );
Vec2 const  GetNearestPointOnDisc2D( Vec2 const& point, Vec2 const& discCenter, float discRadius );
Vec2 const  GetNearestPointOnLineSegment2D( Vec2 const& point, Vec2 const& lineStartPos, Vec2 const& lineEndPos );
Vec2 const	GetNearestPointOnInfiniteLine2D( Vec2 const& point, Vec2 const& pointOnLine, Vec2 const& anotherPointOnLine);
Vec2 const	GetNearestPointOnAABB2D( Vec2 const& point, AABB2 const& box );
Vec2 const  GetNearestPointOnCapsule2D( Vec2 const& point, Vec2 const& boneStartPos, Vec2 const& boneEndPos, float capsuleRadius );
Vec2 const	GetNearestPointOnOBB2D( Vec2 const& point, OBB2 const& box );
Vec2 const	GetNearestPointOnTriangle(Vec2 const& point, Triangle const& triangle);
Vec3 const	GetNearestPointOnAABB3D( Vec3 const& point, AABB3 const& box );
Vec3 const	GetNearestPointOnSphere3D( Vec3 const& point, Vec3 const& sphereCenter, float sphereRadius );
Vec3 const	GetNearestPointOnZCylinder( Vec3 const& point, Vec2 const& cylCenterXY, float cylRadius, FloatRange zRange );
bool		PushDiscOutOfPoint2D( Vec2& discCenter, float discRadius, Vec2 const& fixedPoint );
bool		PushDiscOutOfDisc2D( Vec2& mobileDiscCenter, float mobileRadius, Vec2 const& fixedDiscCenter, float fixedRadius );
bool		PushDiscsOutOfEachOther2D( Vec2& centerA, float radiusA, Vec2& centerB, float radiusB );
bool		PushDiscOutOfAABB2D( Vec2& discCenter, float discRadius, AABB2 const& fixedBox );
bool		BounceDiscsOffOfEachother2D( Vec2& discCenterA, float radiusA, Vec2& discVelocityA, Vec2& discCenterB, float radiusB, Vec2& discVelocityB, float elasticity );
bool		BounceDiscOffOfDisc2D( Vec2& mobileDiscCenter, float mobileRadius, Vec2& mobileDiscVelocity, Vec2 const& fixedDiscCenter, float fixedRadius, float elasticity );
bool		BounceDiscOffOfPoint2D( Vec2& discCenter, float discRadius, Vec2& discVelocity, Vec2 const& fixedPoint, float elasticity );
bool		BounceDiscOffOfOBB2D( Vec2& discCenter, float discRadius, Vec2& discVelocity, OBB2 const& box, float elasticity );
bool		BounceDiscOffOfCapsule2D( Vec2& discCenter, float discRadius, Vec2& discVelocity, Vec2 const& boneStart, Vec2 const& boneEnd, float capsuleRadius, float elasticity );

//Triangle functions
Vec3		GetBarycentricCoordinateAtPoint( Vec2 const& pointA, Vec2 const& pointB, Vec2 const& pointC, Vec2 const& interiorPoint);
Triangle	CalculateSuperTriangle(std::vector<Vec2> const& points);
Vec2		CalculateCircumcenter(Triangle const& triangle);
float		CalculateCircumradius(Triangle const& triangle, Vec2 circumcenter);

std::vector<Triangle> Triangulate_BowerWatson(std::vector<Vec2> const& points);


//Transform Utilities
void	TransformPosition2D( Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation );
void	TransformPosition2D( Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation );
void	TransformPositionXY3D( Vec3& posToTransform, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY );
void	TransformPositionXY3D( Vec3& posToTransform, Vec2 const& temp,Vec2 const& tempj,Vec2 const& translation );

//Vector 2 utilities
float	DotProduct2D(Vec2 const& vectorA, Vec2 const& vectorB);
float	DotProduct3D( Vec3 const& vectorA, Vec3 const& vectorB );
float	DotProduct4D( Vec4 const& vectorA, Vec4 const& vectorB );
float	DotProductQuaternion(Quaternion const& quatA, Quaternion const& quatB);
float	CrossProduct2D( Vec2 const& vectorA, Vec2 const& vectorB );
Vec3	CrossProduct3D( Vec3 const& vectorA, Vec3 const& vectorB );


//Other utilities
Vec2 const GetLocalPointPosOnGrid(Vec2 const& worldPosition, Vec2 const& gridWorldCenter, Vec2 const& iBasis);
float	GetFractionWithin(float inStart, float inEnd, float inValue);
float	MaxFloat(float a, float b);
float	MinFloat(float a, float b);

//--------------------------------------------------------------------------------------------
float		Interpolate(float from, float to, float fraction);
Vec2		Interpolate(Vec2 const& from, Vec2 const& to, float fraction);
Vec3		Interpolate(Vec3 const& from, Vec3 const& to, float fraction);
Vec4		Interpolate(Vec4 const& from, Vec4 const& to, float fraction);
Quaternion	Interpolate(Quaternion const& from, Quaternion const& to, float fraction); //broken?
Quaternion	SphericalInterpolate(Quaternion const& from, Quaternion const& to, float fraction);
Quaternion	CalculateWeightedAverage(std::vector<Quaternion> const& rotations, std::vector<float> const& weights);

//--------------------------------------------------------------------------------------------
float	RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd);
float	RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd);
float	Clamp(float inValue, float startRange, float endRange);
int		ClampInt( int inValue, int startRange, int endRange );
float	ClampZeroToOne(float inValue);
int		RoundDownToInt(float inValue);
int		RoundUpToInt( float inValue );
float			NormalizeByte( unsigned char byteValue );
unsigned char	DenormalizeByte( float zeroToOne );

//1D Bezier utility functions
float ComputeCubicBezier1D( float A, float B, float C, float D, float t );
float ComputeQuinticBezier1D( float A, float B, float C, float D, float E, float F, float t );

//Easing Functions
float SmoothStart2( float t );
float SmoothStart3( float t );
float SmoothStart4( float t );
float SmoothStart5( float t );
float SmoothStart6( float t );
float SmoothStop2( float t );
float SmoothStop3( float t);
float SmoothStop4( float t );
float SmoothStop5( float t );
float SmoothStop6( float t );
float SmoothStep3( float t );
float SmoothStep5( float t );
float Hesitate3( float t );
float Hesitate5( float t );
