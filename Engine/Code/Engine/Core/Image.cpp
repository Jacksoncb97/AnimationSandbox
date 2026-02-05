#include "Engine/Core/Image.hpp"

//--------------------------------------------------------------------------------------------
//only one cpp should define this before including stb_image.h
#define STB_IMAGE_IMPLEMENTATION
#include "ThirdParty/stb/stb_image.h"

//--------------------------------------------------------------------------------------------
Image::Image(char const* imageFilePath)
{
	m_imageFilePath = std::string(imageFilePath);
	int bytesPerTexel = 0;
	//Do I even need this here?
	stbi_set_flip_vertically_on_load(1);
	unsigned char* texelData = stbi_load(imageFilePath, &m_dimensions.x, &m_dimensions.y, &bytesPerTexel, 0);

	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData,Stringf("Failed to load image \"%s\"",imageFilePath));

	int texelIndex = 0;
	for (int y = 0; y < m_dimensions.y; y++)
	{
		for (int x = 0; x < m_dimensions.x; x++)
		{
			//this seems kinda hard to read?
			unsigned char r = texelData[texelIndex];
			unsigned char g = texelData[++texelIndex];
			unsigned char b = texelData[++texelIndex];
			unsigned char a = (bytesPerTexel == 3) ? 255 : texelData[++texelIndex];

			texelIndex++;

			m_rgbaTexels.push_back(Rgba8(r, g, b, a));
		}
	}
	stbi_image_free(texelData);
}

//--------------------------------------------------------------------------------------------
Image::Image(IntVec2 size, Rgba8 color)
{
	m_rgbaTexels.resize( size_t(size.x) * size_t(size.y) );
	m_dimensions = size;

	for (int texelIdx = 0; texelIdx < m_rgbaTexels.size(); texelIdx++)
	{
		m_rgbaTexels[texelIdx] = color;
	}
}

//--------------------------------------------------------------------------------------------
std::string const& Image::GetImageFilePath() const
{
	return m_imageFilePath;
}

//--------------------------------------------------------------------------------------------
IntVec2 Image::GetDimensions() const
{
	return m_dimensions;
}

//--------------------------------------------------------------------------------------------
//TODO: added error checking if passed in texel Coords are out of bounds.
Rgba8 Image::GetTexelColor(IntVec2 const& texelCoords) const
{
	int texelIndex = GetTexelIndexForCoords(texelCoords);
	return m_rgbaTexels[texelIndex];
}

//--------------------------------------------------------------------------------------------
void Image::SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor)
{
	int texelIndex = GetTexelIndexForCoords(texelCoords);
	m_rgbaTexels[texelIndex] = newColor;
}

//--------------------------------------------------------------------------------------------
void const* Image::GetRawData() const
{
	return m_rgbaTexels.data();
}

//--------------------------------------------------------------------------------------------
int Image::GetTexelIndexForCoords(IntVec2 const& texelCoords) const
{
	int texelIndex = texelCoords.x + (texelCoords.y * m_dimensions.x);
	return texelIndex;
}
