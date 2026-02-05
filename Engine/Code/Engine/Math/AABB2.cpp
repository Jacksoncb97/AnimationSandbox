#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

AABB2 AABB2::ZERO_TO_ONE(Vec2(0.f,0.f), Vec2(1.f,1.f));

AABB2::AABB2(AABB2 const& copyFrom)
{
	m_mins = copyFrom.m_mins;
	m_maxs = copyFrom.m_maxs;
}

AABB2::AABB2(Vec2 mins,Vec2 maxs)
{
	m_mins = mins;
	m_maxs = maxs;
}

AABB2::AABB2(float minX,float minY,float maxX,float maxY)
{
	m_mins = Vec2( minX, minY );
	m_maxs = Vec2( maxX, maxY );
}

//--------------------------------------------------------------------------------------------
AABB2 const AABB2::MakeFromCenterAndDimensions(Vec2 const& centerPos,Vec2 const& dimensions)
{
	AABB2 newBox;
	newBox.SetCenter( centerPos );
	newBox.SetDimensions( dimensions );
	return newBox;
}

//--------------------------------------------------------------------------------------------
bool AABB2::IsPointInside(Vec2 position) const
{
	if(position.x > m_mins.x && position.x < m_maxs.x)
	{
		if(position.y > m_mins.y && position.y < m_maxs.y)
		{
			return true;
		}
	}
	return false;
}

Vec2 AABB2::GetCenter() const
{
	return Vec2( ( m_mins.x + m_maxs.x ) / 2.0f , ( m_mins.y + m_maxs.y ) / 2.0f);
}

Vec2 AABB2::GetDimensions() const
{
	return Vec2( m_maxs.x - m_mins.x, m_maxs.y - m_mins.y );
}

Vec2 AABB2::GetNearestPoint(Vec2 pointPosition) const
{
	return Vec2( Clamp(pointPosition.x, m_mins.x, m_maxs.x), Clamp(pointPosition.y, m_mins.y, m_maxs.y) );
}

Vec2 AABB2::GetPointAtUV(Vec2 const uvPosition) const
{
	float x = RangeMap(uvPosition.x, 0.f, 1.f, m_mins.x, m_maxs.x);
	float y = RangeMap(uvPosition.y, 0.f, 1.f, m_mins.y, m_maxs.y);
	return Vec2( x , y );
}

Vec2 AABB2::GetUVForPoint(Vec2 const pointPosition) const
{
	float u = RangeMap(pointPosition.x, m_mins.x, m_maxs.x, 0.f, 1.f);
	float v = RangeMap(pointPosition.y, m_mins.y, m_maxs.y, 0.f, 1.f);
	return Vec2( u , v );
}

//--------------------------------------------------------------------------------------------
Vec2 AABB2::GetRandomPointInBounds() const
{
	Vec2 point;
	RandomNumberGenerator rng;
	point.x = rng.RollRandomFloatInRange(m_mins.x, m_maxs.x); //should technically not be inclusive
	point.y = rng.RollRandomFloatInRange(m_mins.y, m_maxs.y);
	return point;
}

//--------------------------------------------------------------------------------------------
Vec2 AABB2::GetBottomRight() const
{
	return Vec2( m_maxs.x, m_mins.y );
}

//--------------------------------------------------------------------------------------------
Vec2 AABB2::GetTopLeft() const
{
	return Vec2( m_mins.x , m_maxs.y );
}

//--------------------------------------------------------------------------------------------
AABB2 AABB2::GetBoxWithin(Vec2 const& uvMins, Vec2 const& uvMaxs) const
{
	AABB2 subBox;
	subBox.m_mins = GetPointAtUV( uvMins );
	subBox.m_maxs = GetPointAtUV( uvMaxs );
	return subBox;
}

void AABB2::Translate(Vec2 translation)
{
	//translate mins
	m_mins.x += translation.x;
	m_mins.y += translation.y;
	//translate maxs
	m_maxs.x += translation.x;
	m_maxs.y += translation.y;
}

void AABB2::SetCenter(Vec2 centerPos)
{
	Vec2 translation = centerPos - GetCenter();
	Translate(translation);
}

void AABB2::SetDimensions(Vec2 newDimensions)
{
	Vec2 centerPos = GetCenter();
	//solved system of equations based on bounding box to get the value of m_maxs.x
	m_maxs.x = ((newDimensions.x/2) + centerPos.x);
	m_mins.x = m_maxs.x - newDimensions.x;

	m_maxs.y = ((newDimensions.y/2) + centerPos.y);
	m_mins.y = m_maxs.y - newDimensions.y;
}

void AABB2::StretchToIncludePoint(Vec2 pointToInclude)
{
	if( pointToInclude.x < m_mins.x )
	{
		m_mins.x = pointToInclude.x;
	}

	if ( pointToInclude.x > m_maxs.x )
	{
		m_maxs.x = pointToInclude.x;
	}

	if ( pointToInclude.y < m_mins.y )
	{
		m_mins.y = pointToInclude.y;
	}

	if(pointToInclude.y > m_maxs.y)
	{
		m_maxs.y = pointToInclude.y;
	}
}

void AABB2::AlignWithin(AABB2 const& box, Vec2 const& alignment /*= Vec2(0.5f, 0.5f) */)
{
	Vec2 myDimensions			= GetDimensions();
	Vec2 alignmentBoxDimensions = box.GetDimensions();
	float horzPadding = alignmentBoxDimensions.x - myDimensions.x;
	float vertPadding = alignmentBoxDimensions.y - myDimensions.y;

	m_mins.x = box.m_mins.x + (horzPadding * alignment.x);
	m_mins.y = box.m_mins.y + (vertPadding * alignment.y);

	m_maxs.x = m_mins.x + myDimensions.x;
	m_maxs.y = m_mins.y + myDimensions.y;
}
