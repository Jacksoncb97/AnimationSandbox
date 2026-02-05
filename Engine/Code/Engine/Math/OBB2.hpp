#pragma once
#include "Engine/Math/Vec2.hpp"

struct OBB2
{
public:
	Vec2 m_center = Vec2::ZERO;
	Vec2 m_iBasisNormal = Vec2(1.f,0.f);
	Vec2 m_halfDimensions = Vec2::ONE;

public:
	~OBB2() {}
	OBB2() {}
	OBB2( OBB2 const& copyFrom );
	explicit OBB2( Vec2 const& center, Vec2 const& iBasisNormal, Vec2 const& halfDimensions);
	//Constructors/Destructor

	void	operator=( OBB2 const& copyFrom );
};