#pragma once
#include "Engine/Math/Vec2.hpp"

struct AABB2
{
public:
	Vec2 m_mins = Vec2(0,0);
	Vec2 m_maxs = Vec2(0,0);

	static AABB2 ZERO_TO_ONE;

public:
	//Constructors/Destructors
	~AABB2() {}
	AABB2() {}
	AABB2( AABB2 const& copyFrom );
	explicit AABB2( Vec2 mins, Vec2 maxs );
	explicit AABB2 ( float minX, float minY, float maxX, float maxY);

	static AABB2 const MakeFromCenterAndDimensions( Vec2 const& centerPos, Vec2 const& dimensions );

	//accessors
	bool	IsPointInside(Vec2 position) const;
	Vec2	GetCenter() const;
	Vec2	GetDimensions() const;
	Vec2	GetNearestPoint( Vec2 pointPosition ) const;
	Vec2	GetPointAtUV( Vec2 const uvPosition ) const;
	Vec2	GetUVForPoint( Vec2 const pointPosition) const;
	Vec2	GetRandomPointInBounds() const;
	Vec2	GetBottomRight() const;
	Vec2	GetTopLeft() const;
	
	AABB2	GetBoxWithin( Vec2 const& uvMins, Vec2 const& uvMaxs ) const;
	
	//Mutators
	void	Translate( Vec2 translation );
	void	SetCenter( Vec2 centerPos );
	void	SetDimensions( Vec2 newDimensions);
	void	StretchToIncludePoint( Vec2 pointToInclude );
	void	AlignWithin( AABB2 const& box, Vec2 const& alignment = Vec2(0.5f, 0.5f) );
};