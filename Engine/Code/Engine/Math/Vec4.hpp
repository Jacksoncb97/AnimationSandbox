#pragma once

struct Vec2;
struct Vec3;

struct Vec4
{
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;

public:
	//Constructors
	Vec4() = default;
	explicit Vec4( float initialX, float initialY, float initialZ, float initialW );
	explicit Vec4( Vec2 const& initialXY, float initialZ = 0.f, float initialW = 0.f );
	explicit Vec4( Vec3 const& initialXYZ, float initialW = 0.f );

	//Operators (const)
	bool		operator==( Vec4 const& compare ) const;		// vec4 == vec4
	bool		operator!=( Vec4 const& compare ) const;		// vec4 != vec4
	Vec4 const	operator+( Vec4 const& vecToAdd ) const;		// vec4 + vec4	
	Vec4 const	operator-( const Vec4& vecToSubtract ) const;	// vec4 - vec4
	Vec4 const	operator*( float uniformScale ) const;			// vec4 * float
	Vec4 const	operator/( float inverseScale ) const;			// vec4 / float

	//Operators (self mutating/non-const)
	void		operator+=( Vec4 const& vecToAdd );
	void		operator-=( Vec4 const& vecToSubtract );
	void		operator*=( float uniformScale );
	void		operator/=( float inverseScale );
	void		operator=( Vec4 const& copyFrom );

	// Standalone "friend" functions that are conceptually, but not actually part of Vec4

	friend Vec4 const operator*( float uniformScale, Vec4 const& vecToScale );
};