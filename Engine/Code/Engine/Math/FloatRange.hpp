#pragma once

struct FloatRange
{
public:
	float m_min = 0.f;
	float m_max = 0.f;

	static const FloatRange ZERO;
	static const FloatRange ONE;
	static const FloatRange ZERO_TO_ONE;

public:
	FloatRange() {};
	~FloatRange() {};
	FloatRange( FloatRange const& copyFrom );
	explicit FloatRange( float min, float max );

	//General methods
	bool IsOnRange( float value ) const;
	bool IsWithinRange( float value ) const;
	bool IsOverlappingWith( FloatRange comparisonRange ) const;
	float GetRandomValueInRange() const;

	void SetFromText( char const* text );

	//Operators (const)
	bool operator==( FloatRange const& comparisonRange );
	bool operator!=( FloatRange const& comparisonRange );

	//Operators (non-const)
	void operator=( FloatRange const& copyFrom );
};
