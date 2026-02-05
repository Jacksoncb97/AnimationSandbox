#pragma once
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/Vec3.hpp"

struct AABB3
{
public:
	Vec3 m_mins = Vec3::ZERO;
	Vec3 m_maxs = Vec3::ZERO;

	static AABB3 const ZERO_TO_ONE;

public:
	~AABB3() {}
	AABB3() {}
	AABB3(AABB3 const& copyFrom);
	explicit AABB3(Vec3 mins,Vec3 maxs);
	explicit AABB3 ( float minX, float minY, float minZ, float maxX, float maxY, float maxZ );

	static AABB3 const MakeFromCenterAndDimensions( Vec3 const& centerPos, float widthY, float heightZ, float legnthX );

	Vec3 GetCenter() const;
	Vec3 GetDimensions() const;
	bool IsPointInside( Vec3 const& point ) const;
	AABB3 GetTranslated(Vec3 const& translation) const;

	void Translate(Vec3 const& translation);
	void SetCenter(Vec3 const& centerPos);
	void SetDimensions( float width, float height, float length );
	void SetFromText( char const* text );

	Vec3 const GetRandomPointInBox() const;
};
