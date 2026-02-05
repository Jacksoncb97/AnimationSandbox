#pragma once

struct IntVec3
{
public:
	int x = 0;
	int y = 0;
	int z = 0;

	static IntVec3 const ZERO;

public:
	IntVec3() {};
	IntVec3( IntVec3 const& copyFrom );
	explicit IntVec3(int initialX, int initialY, int initialZ);
	~IntVec3() {};

	void operator=(IntVec3 const& copyFrom);
	IntVec3 operator+(IntVec3 const& intVec3ToAdd);
	IntVec3 operator-(IntVec3 const& intVec3ToSub);
};