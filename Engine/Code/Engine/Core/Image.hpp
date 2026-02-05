#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include <Engine/Core/EngineCommon.hpp>

class Image
{
public:
	Image( char const* imageFilePath );
	Image( IntVec2 size, Rgba8 color );
	Image() {};
	~Image() {};

	std::string const&	GetImageFilePath() const;
	IntVec2				GetDimensions() const;
	Rgba8				GetTexelColor( IntVec2 const& texelCoords ) const;
	void				SetTexelColor( IntVec2 const& texelCoords, Rgba8 const& newColor);
	void const*			GetRawData() const;

private:
	int					GetTexelIndexForCoords( IntVec2 const& texelCoords ) const;

private:
	std::string			m_imageFilePath;
	IntVec2				m_dimensions = IntVec2::ZERO;
	std::vector<Rgba8>	m_rgbaTexels;
};
