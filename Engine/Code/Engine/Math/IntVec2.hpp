#pragma once

struct Vec2;

struct IntVec2 
{
public:
	int x = 0;
	int y = 0;

	static IntVec2 ONE;
	static IntVec2 ZERO;
	static IntVec2 RIGHT;
	static IntVec2 UP;
	static IntVec2 LEFT;
	static IntVec2 DOWN;

public:
	//Constructors/Destructors
	~IntVec2() {}
	IntVec2() {}
	IntVec2 ( IntVec2 const& copyFrom );
	explicit IntVec2( int initialX, int initialY );
	explicit IntVec2( Vec2 const& vec2ToConvert );

	//Accessors
	float		  GetLength() const;
	int			  GetLengthSquared() const;
	int			  GetTaxicabLength() const;
	float		  GetOrientationRadians() const;
	float		  GetOrientationDegrees() const;
	IntVec2 const GetRotated90Degrees() const;
	IntVec2 const GetRotatedMinus90Degrees() const;
	
	//Mutators
	void Rotate90Degrees();
	void RotateMinus90Degrees();
	void SetFromText(const char* text);

	//operators
	const IntVec2	operator-(const IntVec2& intVecToSubtract) const;	// Intvec2 - Intvec2
	const IntVec2	operator+(const IntVec2& intVecToAdd) const; //IntVec2 + IntVec2
	bool			operator==(IntVec2 const& compare) const;
	bool			operator!=(IntVec2 const& compare) const;
	
	void			operator+=( IntVec2 const& intVecToAdd );
};