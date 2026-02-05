#pragma once
#include "Engine/Core/StringUtils.hpp"

//--------------------------------------------------------------------------------------------
struct Vec2;

//--------------------------------------------------------------------------------------------
struct Vec3
{
public:
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	static Vec3 const ZERO;

public:
	Vec3() = default;
	explicit Vec3( float initialX, float initialY, float InitialZ );
	explicit Vec3(Vec2 initialXandY, float initialZ );

	void		Normalize();
	void		SetLength( float newLength );
	void		ClampLength( float maxLength );
	void		SetFromText( char const* text );
	void		SetFromStrings( Strings const& strings );

	//Accessors
	float		GetLength() const;
	float		GetLengthXY() const;
	float		GetLengthSquared() const;
	float		GetLengthXYSquared() const;
	float		GetAngleAboutZRadians() const;
	float		GetAngleAboutZDegrees() const;
	Vec3 const	GetRotatedAboutZRadians( float deltaRadians ) const;
	Vec3 const	GetRotatedAboutZDegrees( float deltaDegrees ) const;
	Vec3 const	GetClamped( float maxLength ) const;
	Vec3 const	GetNormalized() const;

	//Operators (const)
	bool		operator==( Vec3 const& compare ) const;		// vec3 == vec3
	bool		operator!=( Vec3 const& compare ) const;		// vec3 != vec3
	Vec3 const	operator+( Vec3 const& vecToAdd ) const;		// vec3 + vec3	
	Vec3 const	operator-( const Vec3& vecToSubtract ) const;	// vec3 - vec3
	Vec3 const	operator*( float uniformScale ) const;			// vec3 * float
	Vec3 const	operator/( float inverseScale ) const;			// vec3 / float
	Vec3 const	operator-() const;								// -vec3, i.e. "unary negation"


	//Operators (self mutating/non-const)
	void		operator+=( Vec3 const& vecToAdd);
	void		operator+=( Vec2 const& vec2ToAdd);
	void		operator-=( Vec3 const& vecToSubtract);
	void		operator*=( float uniformScale );
	void		operator/=( float inverseScale );
	void		operator=( Vec3 const& copyFrom);
	void		operator=( Vec2 const& copyFromXY);

	// Standalone "friend" functions that are conceptually, but not actually part of Vec3

	friend Vec3 const operator*( float uniformScale, Vec3 const& vecToScale );
};