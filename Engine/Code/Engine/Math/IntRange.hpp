#pragma once

//--------------------------------------------------------------------------------------------
struct IntRange
{
public:
	int m_min = 0;
	int m_max = 0;

	static const IntRange ZERO;
	static const IntRange ONE;
	static const IntRange ZERO_TO_ONE;

public:
	//constructors/destructors
	IntRange() {};
	~IntRange() {};
	IntRange( IntRange const& copyRange );
	explicit IntRange( int min, int max );

	//General Functions
	void SetFromText( char const* text );
	bool IsOnRange(int value) const;
	bool IsOverlappingWith( IntRange const& comparisonRange ) const;
	int  GetRandomValueInRange() const;

	//operators (non-const)
	void operator=( IntRange const& copyRange );

	//operators (const)
	bool operator==( IntRange const& comparisonRange );
	bool operator!=( IntRange const& comparisonRange );
};
