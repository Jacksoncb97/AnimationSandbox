#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

Rgba8 const Rgba8::WHITE				( 255, 255, 255, 255 );
Rgba8 const Rgba8::BLACK				( 0, 0, 0, 255);
Rgba8 const Rgba8::RED					( 255, 0, 0, 255);
Rgba8 const Rgba8::CYAN					( 0, 255, 255, 255);
Rgba8 const Rgba8::GREEN				( 0, 255, 0, 255);
Rgba8 const Rgba8::YELLOW				( 255, 255, 0, 255 );
Rgba8 const Rgba8::PURPLE				( 255, 0, 255, 255 );
Rgba8 const Rgba8::BLUE					( 0,0,255,255);
Rgba8 const Rgba8::GREY					( 127, 127, 127, 255);
Rgba8 const Rgba8::LIGHT_GREY			(217, 217, 217, 255);
Rgba8 const Rgba8::DARK_RED				( 130, 0, 0, 255 );
Rgba8 const Rgba8::DARK_GREEN			(40, 128, 0, 255);


//--------------------------------------------------------------------------------------------
Rgba8 const Rgba8::InterpolateColor(Rgba8 from, Rgba8 to, float fraction)
{
	Rgba8 interpolatedColor;
	float colorFrom[4];
	float colorTo[4];

	from.GetAsFloats( colorFrom );
	to.GetAsFloats( colorTo );

	float r = Interpolate( colorFrom[0], colorTo[0], fraction );
	float g = Interpolate( colorFrom[1], colorTo[1], fraction );
	float b = Interpolate( colorFrom[2], colorTo[2], fraction );
	float a = Interpolate( colorFrom[3], colorTo[3], fraction );

	interpolatedColor.r = DenormalizeByte(r);
	interpolatedColor.g = DenormalizeByte(g);
	interpolatedColor.b = DenormalizeByte(b);
	interpolatedColor.a = DenormalizeByte(a);

	return interpolatedColor;
}

//--------------------------------------------------------------------------------------------
Rgba8 const Rgba8::MakeFromFloats(float r, float g, float b, float a /*= 1.f*/)
{
	unsigned char red = DenormalizeByte(r);
	unsigned char green = DenormalizeByte(g);
	unsigned char blue = DenormalizeByte(b);
	unsigned char alpha = DenormalizeByte(a);

	return Rgba8(red, green, blue, alpha);
}

//--------------------------------------------------------------------------------------------
Rgba8 const Rgba8::MakeFromFloats(Vec4 const& rgba8AsFloats)
{
	unsigned char red = DenormalizeByte(rgba8AsFloats.x);
	unsigned char green = DenormalizeByte(rgba8AsFloats.y);
	unsigned char blue = DenormalizeByte(rgba8AsFloats.z);
	unsigned char alpha = DenormalizeByte(rgba8AsFloats.w);
	
	return Rgba8(red, green, blue, alpha);
}

Rgba8 const Rgba8::TRANSLUCENT_BLACK	(0, 0, 0, 180);

//--------------------------------------------------------------------------------------------
void Rgba8::GetAsFloats(float* colorAsFloats) const
{
	colorAsFloats[0] = NormalizeByte(r);
	colorAsFloats[1] = NormalizeByte(g);
	colorAsFloats[2] = NormalizeByte(b);
	colorAsFloats[3] = NormalizeByte(a);
}

//--------------------------------------------------------------------------------------------
Vec4 Rgba8::GetAsFloats() const
{
	return Vec4(NormalizeByte(r), NormalizeByte(g),NormalizeByte(b),NormalizeByte(a));
}

//--------------------------------------------------------------------------------------------
bool Rgba8::operator==(Rgba8 const& otherColor) const
{
	return ( (r == otherColor.r) && (g == otherColor.g) && (b == otherColor.b) && (a == otherColor.a) );
}

//--------------------------------------------------------------------------------------------

void Rgba8::SetFromText(const char* text)
{
	Strings colorValues = SplitStringOnDelimiter(text,',');
	if(colorValues.size() == 3)
	{
		r = (unsigned char)atoi(colorValues[0].c_str());
		g = (unsigned char)atoi(colorValues[1].c_str());
		b = (unsigned char)atoi(colorValues[2].c_str());
		a = 255;
	}
	else if (colorValues.size() == 4)
	{
		r = (unsigned char)atoi(colorValues[0].c_str());
		g = (unsigned char)atoi(colorValues[1].c_str());
		b = (unsigned char)atoi(colorValues[2].c_str());
		a = (unsigned char)atoi(colorValues[3].c_str());
	}
	else
	{
		//wrong number of commas
		ERROR_RECOVERABLE("WRONG NUMBER OF COMMAS FOR SETTING COLOR");
	}
}

//--------------------------------------------------------------------------------------------
void Rgba8::operator=(Rgba8 const& otherColor)
{
	r = otherColor.r;
	g = otherColor.g;
	b = otherColor.b;
	a = otherColor.a;
}

Rgba8::Rgba8(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha = 255)
	: r( red )
	, g (green)
	, b (blue)
	, a (alpha)
{
}

//--------------------------------------------------------------------------------------------
Rgba8::Rgba8(unsigned char red,unsigned char green,unsigned char blue)
	: r(red)
	, g(green)
	, b(blue)
{
	a = 255;
}

void Rgba8::operator*=(Rgba8 const& tintColor)
{
	float rTintPercent = RangeMap(static_cast<float>(tintColor.r),0.f,255.f,0.f,1.f);
	float gTintPercent = RangeMap(static_cast<float>(tintColor.g),0.f,255.f,0.f,1.f);
	float bTintPercent = RangeMap(static_cast<float>(tintColor.b),0.f,255.f,0.f,1.f);

	float rCurrent = RangeMap(static_cast<float>(r),0.f,255.f,0.f,1.f);
	float gCurrent = RangeMap(static_cast<float>(g),0.f,255.f,0.f,1.f);
	float bCurrent = RangeMap(static_cast<float>(b),0.f,255.f,0.f,1.f);

	float rTinted = rCurrent * rTintPercent;
	float gTinted = gCurrent * gTintPercent;
	float bTinted = bCurrent * bTintPercent;

	r = static_cast<unsigned char>(RangeMap(rTinted, 0.f, 1.f, 0.f,255.f));
	g = static_cast<unsigned char>(RangeMap(gTinted, 0.f, 1.f, 0.f, 255.f));
	b = static_cast<unsigned char>(RangeMap(bTinted, 0.f, 1.f, 0.f, 255.f));

}
