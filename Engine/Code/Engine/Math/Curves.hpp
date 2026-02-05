#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Core/EngineCommon.hpp"

class CubicHermiteCurve2D;

//--------------------------------------------------------------------------------------------
class CubicBezierCurve2D
{
public:
	CubicBezierCurve2D( Vec2 startPos, Vec2 guidePos1, Vec2 guidePos2, Vec2 endPos );
	explicit CubicBezierCurve2D(CubicHermiteCurve2D const& fromHermite);
	Vec2 EvaluateAtParametric( float zeroToOne ) const;
	float GetApproximateLength( int numSubdivisions = 64 ) const;
	Vec2 EvaluateApproximateDistance( float distanceAlongCurve, int numSubdivisions = 64 ) const;

public:
	Vec2 m_A;
	Vec2 m_B;
	Vec2 m_C;
	Vec2 m_D;
};

//--------------------------------------------------------------------------------------------
class CubicHermiteCurve2D
{
public:
	CubicHermiteCurve2D( Vec2 startPos, Vec2 startVelocity, Vec2 endPos, Vec2 endVelocity );
	explicit CubicHermiteCurve2D( CubicBezierCurve2D const& fromBezier);
	Vec2 EvaluateAtParametric( float zeroToOne ) const;
	float GetApproximateLength( int numSubdivisions = 64 ) const;
	Vec2 EvaluateApproximateDistance( float distanceAlongCurve, int numSubdivisions = 64) const;

public:
	Vec2 m_startPos;
	Vec2 m_startVelocity;
	Vec2 m_endPos;
	Vec2 m_endVelocity;
};

//--------------------------------------------------------------------------------------------
class CatmullRomSpline2D
{
public:
	CatmullRomSpline2D(std::vector<Vec2> const& positions);
	int GetNumSections() const;
	Vec2 const& GetPositionAtIndex(int index);
	Vec2 const& GetVelocityAtIndex(int index);
	float GetApproximateLength( int numSubdivisions = 64) const;
	Vec2 EvaluateApproximateDistance( float distanceAlongSpline, int numSubdivisions = 64 ) const;
	Vec2 EvaluateSectionAtTime( int splineSection, float zeroToNumSections ) const;


private:
	std::vector<Vec2> m_positions;
	std::vector<Vec2> m_velocities;
};
