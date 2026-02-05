#include "Engine/Math/Curves.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
CubicBezierCurve2D::CubicBezierCurve2D(Vec2 startPos, Vec2 guidePos1, Vec2 guidePos2, Vec2 endPos)
	:m_A(startPos)
	,m_B(guidePos1)
	,m_C(guidePos2)
	,m_D(endPos)
{
}

//--------------------------------------------------------------------------------------------
CubicBezierCurve2D::CubicBezierCurve2D(CubicHermiteCurve2D const& fromHermite)
{
	m_A = fromHermite.m_startPos;
	m_B = m_A + (1.f / 3.f) * fromHermite.m_startVelocity;
	m_D = fromHermite.m_endPos;
	m_C = m_D - (1.f / 3.f) * fromHermite.m_endVelocity;
}

//--------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2D::EvaluateAtParametric(float zeroToOne) const
{
	Vec2 E = Interpolate(m_A, m_B, zeroToOne);
	Vec2 F = Interpolate(m_B, m_C, zeroToOne);
	Vec2 G = Interpolate(m_C, m_D, zeroToOne);

	Vec2 H = Interpolate(E, F, zeroToOne);
	Vec2 I = Interpolate(F, G, zeroToOne);

	return Interpolate(H, I, zeroToOne);
}

//--------------------------------------------------------------------------------------------
float CubicBezierCurve2D::GetApproximateLength(int numSubdivisions /*= 64 */) const
{
	Vec2 startPos = m_A;
	float approxLength = 0.f;
	float tStep = 1.f / (float)numSubdivisions;
	for ( int i = 1; i <= numSubdivisions; i++ )
	{
		float t = (float)i * tStep;
		Vec2 nextPos = EvaluateAtParametric( t );
		approxLength += GetDistance2D( startPos, nextPos );
		startPos = nextPos;
	}

	return approxLength;
}

//--------------------------------------------------------------------------------------------
Vec2 CubicBezierCurve2D::EvaluateApproximateDistance(float distanceAlongCurve, int numSubdivisions /*= 64 */) const
{
	Vec2 startPos = m_A;
	float currentDistance = 0.f;
	float tStep = 1.f / (float)numSubdivisions;
	Vec2 returnVal = startPos;
	for (int i = 1; i <= numSubdivisions; i++)
	{
		float t = (float)i * tStep;
		Vec2 nextPos = EvaluateAtParametric( t );
		currentDistance += GetDistance2D( startPos, nextPos );
		if ( currentDistance >= distanceAlongCurve) //not sure if this is correct
		{	
			float distDiff = currentDistance - distanceAlongCurve;
			Vec2 displacementDir = (nextPos - startPos).GetNormalized();
			returnVal = nextPos - (displacementDir * distDiff);
			break;
		}
		startPos = nextPos;
	}

	return returnVal;
}

//--------------------------------------------------------------------------------------------
CubicHermiteCurve2D::CubicHermiteCurve2D(Vec2 startPos,Vec2 startVelocity,Vec2 endPos,Vec2 endVelocity)
	:m_startPos(startPos)
	,m_startVelocity(startVelocity)
	,m_endPos(endPos)
	,m_endVelocity(endVelocity)
{

}

//--------------------------------------------------------------------------------------------
CubicHermiteCurve2D::CubicHermiteCurve2D(CubicBezierCurve2D const& fromBezier)
{
	m_startPos = fromBezier.m_A;
	m_startVelocity = 3.f * ( fromBezier.m_B - fromBezier.m_A );
	m_endPos = fromBezier.m_D;
	m_endVelocity = 3.f * ( fromBezier.m_D - fromBezier.m_C );
}

//--------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2D::EvaluateAtParametric(float zeroToOne) const
{
	CubicBezierCurve2D bezierCurve(*this);
	return bezierCurve.EvaluateAtParametric(zeroToOne);
}

//--------------------------------------------------------------------------------------------
float CubicHermiteCurve2D::GetApproximateLength(int numSubdivisions /*= 64 */) const
{
	CubicBezierCurve2D bezierCurve(*this);
	return bezierCurve.GetApproximateLength(numSubdivisions);
}

//--------------------------------------------------------------------------------------------
Vec2 CubicHermiteCurve2D::EvaluateApproximateDistance(float distanceAlongCurve,int numSubdivisions /*= 64*/) const
{
	CubicBezierCurve2D bezierCurve(*this);
	return bezierCurve.EvaluateApproximateDistance(distanceAlongCurve, numSubdivisions);
}

//--------------------------------------------------------------------------------------------
CatmullRomSpline2D::CatmullRomSpline2D(std::vector<Vec2> const& positions)
{
	if ((int)positions.size() < 2)
	{
		return;
	}
	m_positions.resize(positions.size());
	m_velocities.resize(positions.size());
	for (int i = 0; i < (int)positions.size(); i++)
	{
		m_positions[i] = positions[i];
		//beginning and end velocities should be zero
		if ( i == 0 || i == (int)positions.size() - 1)
		{
			m_velocities[i] = Vec2::ZERO;
		}
		else
		{
			m_velocities[i] = (positions[(size_t)i + 1] - positions[(size_t)i - 1]) * 0.5f;
		}
	}
}

//--------------------------------------------------------------------------------------------
int CatmullRomSpline2D::GetNumSections() const
{
	return (int)m_positions.size() - 1;
}

//--------------------------------------------------------------------------------------------
Vec2 const& CatmullRomSpline2D::GetPositionAtIndex(int index)
{
	return m_positions[index];
}

//--------------------------------------------------------------------------------------------
Vec2 const& CatmullRomSpline2D::GetVelocityAtIndex(int index)
{
	return m_velocities[index];
}

//--------------------------------------------------------------------------------------------
float CatmullRomSpline2D::GetApproximateLength(int numSubdivisions /*= 64*/) const
{
	//#ToDo optimize
	float approximateLength = 0.f;
	int numSections = GetNumSections();
	for (int i = 0; i < numSections; i++)
	{
		CubicHermiteCurve2D hermiteSection(m_positions[i], m_velocities[i], m_positions[(size_t)i + 1], m_velocities[(size_t)i + 1]);
		approximateLength += hermiteSection.GetApproximateLength(numSubdivisions);
	}

	return approximateLength;
}

//--------------------------------------------------------------------------------------------
Vec2 CatmullRomSpline2D::EvaluateApproximateDistance(float distanceAlongSpline, int numSubdivisions /*= 64 */) const
{
	//#ToDo optimize
	float currentLength = 0.f;
	int numSections = GetNumSections();
	Vec2 returnVal;
	for (int i = 0; i < numSections; i++)
	{
		CubicHermiteCurve2D hermiteSection(m_positions[i], m_velocities[i], m_positions[(size_t)i + 1], m_velocities[(size_t)i + 1]);
		float sectionLength = hermiteSection.GetApproximateLength(numSubdivisions);
		currentLength += sectionLength;
		if (currentLength > distanceAlongSpline)
		{
			float lengthDiff = currentLength - distanceAlongSpline;
			returnVal = hermiteSection.EvaluateApproximateDistance(sectionLength - lengthDiff, numSubdivisions);
			break;
		}
	}
	return returnVal;
}

//--------------------------------------------------------------------------------------------
Vec2 CatmullRomSpline2D::EvaluateSectionAtTime( int splineSection, float parametricTime) const
{
	CubicHermiteCurve2D hermiteSection(m_positions[splineSection], m_velocities[splineSection],
		m_positions[(size_t)splineSection + 1], m_velocities[(size_t)splineSection + 1]);

	return hermiteSection.EvaluateAtParametric(parametricTime);
}
