#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

//--------------------------------------------------------------------------------------------
AABB3 const AABB3::ZERO_TO_ONE = AABB3(Vec3(0.f, 0.f, 0.f), Vec3(1.f, 1.f, 1.f));

//--------------------------------------------------------------------------------------------
AABB3::AABB3(AABB3 const& copyFrom)
	:m_mins(copyFrom.m_mins)
	,m_maxs(copyFrom.m_maxs)
{
}

//--------------------------------------------------------------------------------------------
AABB3::AABB3(Vec3 mins,Vec3 maxs)
	:m_mins(mins)
	,m_maxs(maxs)
{

}

//--------------------------------------------------------------------------------------------
AABB3::AABB3(float minX, float minY, float minZ, float maxX, float maxY, float maxZ)
	:m_mins(Vec3(minX, minY, minZ))
	,m_maxs(Vec3(maxX, maxY, maxZ))
{
	
}

//--------------------------------------------------------------------------------------------
AABB3 const AABB3::MakeFromCenterAndDimensions(Vec3 const& centerPos,float widthY,float heightZ,float legnthX)
{
	AABB3 newBox;
	newBox.SetCenter( centerPos );
	newBox.SetDimensions( widthY, heightZ, legnthX );
	return newBox;
}

//--------------------------------------------------------------------------------------------
Vec3 AABB3::GetCenter() const
{
	float centerX = (m_mins.x + m_maxs.x) * 0.5f;
	float centerY = (m_mins.y + m_maxs.y) * 0.5f;
	float centerZ = (m_mins.z + m_maxs.z) * 0.5f;

	return Vec3(centerX, centerY, centerZ);
}

//--------------------------------------------------------------------------------------------
Vec3 AABB3::GetDimensions() const
{
	float width = m_maxs.y - m_mins.y;
	float height = m_maxs.z - m_mins.z;
	float length = m_maxs.x - m_mins.x;

	return Vec3( width, height, length );
}

//--------------------------------------------------------------------------------------------
bool AABB3::IsPointInside(Vec3 const& point) const
{
	if ( point.x <= m_mins.x || point.x >= m_maxs.x )
		return false;

	if ( point.y <= m_mins.y || point.y >= m_maxs.y )
		return false;

	if ( point.z <= m_mins.z || point.z >= m_maxs.z )
		return false;

	return true;
}

//--------------------------------------------------------------------------------------------
AABB3 AABB3::GetTranslated(Vec3 const& translation) const
{
	AABB3 translated = *this;
	translated.Translate(translation);
	return translated;
}

//--------------------------------------------------------------------------------------------
void AABB3::Translate(Vec3 const& translation)
{
	m_mins += translation;
	m_maxs += translation;
}

//--------------------------------------------------------------------------------------------
void AABB3::SetCenter(Vec3 const& centerPos)
{
	Vec3 translation = centerPos - GetCenter();
	Translate( centerPos );
}

//--------------------------------------------------------------------------------------------
void AABB3::SetDimensions(float width,float height,float length)
{
	Vec3 centerPos = GetCenter();
	//width
	m_maxs.y = ( width / 2.f ) + centerPos.y;
	m_mins.y = m_maxs.y - width;
	//height
	m_maxs.z = (height / 2.f) + centerPos.z;
	m_mins.z = m_maxs.z - height;
	//length
	m_maxs.x = (length / 2.f) + centerPos.x;
	m_mins.x = m_maxs.x - length;
}

//--------------------------------------------------------------------------------------------
void AABB3::SetFromText(char const* text)
{
	Strings minsAndMaxs = SplitStringOnDelimiter(text, '~');
	if ( minsAndMaxs.size() != 2 )
	{
		ERROR_RECOVERABLE("WARNING: Incorrect number of commas to set AABB3 values from text");
	}

	m_mins.SetFromText( minsAndMaxs[0].c_str() );
	m_maxs.SetFromText( minsAndMaxs[1].c_str() );
}

//--------------------------------------------------------------------------------------------
Vec3 const AABB3::GetRandomPointInBox() const
{
	Vec3 position;
	RandomNumberGenerator rng;
	position.x = rng.RollRandomFloatInRange( m_mins.x, m_maxs.x );
	position.y = rng.RollRandomFloatInRange( m_mins.y, m_maxs.y );
	position.z = rng.RollRandomFloatInRange( m_mins.z, m_maxs.z );

	return position;
}
