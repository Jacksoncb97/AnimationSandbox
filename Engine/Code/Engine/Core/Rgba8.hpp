#pragma once

//--------------------------------------------------------------------------------------------
struct Vec4;

//--------------------------------------------------------------------------------------------
struct Rgba8
{
public:
	unsigned char r = 255;
	unsigned char g = 255;
	unsigned char b = 255;
	unsigned char a = 255;

	Rgba8() {}            //default constructor that does nothing
	~Rgba8() {}
	explicit Rgba8(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
	explicit Rgba8( unsigned char red, unsigned char green, unsigned char blue );

	static const Rgba8 WHITE;
	static const Rgba8 BLACK;
	static const Rgba8 TRANSLUCENT_BLACK;
	static const Rgba8 RED;
	static const Rgba8 CYAN;
	static const Rgba8 GREEN;
	static const Rgba8 YELLOW;
	static const Rgba8 PURPLE;
	static const Rgba8 BLUE;
	static const Rgba8 GREY;
	static const Rgba8 LIGHT_GREY;
	static const Rgba8 DARK_RED;
	static const Rgba8 DARK_GREEN;

	static Rgba8 const InterpolateColor(Rgba8 from, Rgba8 to, float fraction);
	static Rgba8 const MakeFromFloats(float r, float g, float b, float a = 1.f);
	static Rgba8 const MakeFromFloats(Vec4 const& rgba8AsFloats);

	//const functions
	void GetAsFloats( float* colorAsFloats ) const;
	Vec4 GetAsFloats() const;
	bool operator==( Rgba8 const& otherColor ) const;

	//mutators
	void SetFromText( const char* text );

	//Self mutating operators
	void	operator*=(Rgba8 const& tintColor); //Rgba8 * Rgba8
	void	operator=(Rgba8 const& otherColor);
};