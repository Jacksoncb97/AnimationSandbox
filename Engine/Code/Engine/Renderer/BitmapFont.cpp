#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/StringUtils.hpp"

BitmapFont::BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture)
	: m_fontGlyphSpriteSheet( fontTexture, IntVec2(16,16))
{
	m_fontFilePathNameWithNoExtension = std::string(fontFilePathNameWithNoExtension);
}

//--------------------------------------------------------------------------------------------
Texture& BitmapFont::GetTexture()
{
	return m_fontGlyphSpriteSheet.GetTexture();
}

//--------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText2D(std::vector<Vertex_PCU>& vertexArray, Vec2 const& textMins, float cellHeight, std::string const& text, 
									Rgba8 const& tint, float cellAspect, int maxGlyphsToDraw/*=999999*/)
{
	float minsXStep = cellHeight * cellAspect;
	Vec2 maxsOffset = Vec2(cellHeight * cellAspect, cellHeight);
	Vec2 letterMins = textMins;
	Vec2 letterMaxs = textMins + maxsOffset;
	int glyphsAdded = 0;
	for (int letterIdx = 0; letterIdx < text.size(); letterIdx++)
	{
		AABB2 letterBox(letterMins, letterMaxs);
		AABB2 letterUVs = m_fontGlyphSpriteSheet.GetSpriteUVs(text[letterIdx]);
		AddVertsForAABB2D(vertexArray, letterBox, tint, letterUVs.m_mins, letterUVs.m_maxs);
		letterMins.x += minsXStep;
		letterMaxs = letterMins + maxsOffset;
		glyphsAdded++;
		if (glyphsAdded >= maxGlyphsToDraw)
		{
			break;
		}
	}
}

//--------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForTextInBox2D(std::vector<Vertex_PCU>& vertexArray, AABB2 const& box, float cellHeight,
										std::string const& text, Rgba8 const& tint /*= Rgba8::WHITE*/, float cellAspect /*= 1.f*/,
										Vec2 const& alignment/*=Vec2(0.5f, 0.5f)*/, TextBoxMode mode /*= TextBoxMode::SHRINK_TO_FIT*/, int maxGlyphsToDraw/*=999999*/)
{
	Strings separateStrings = SplitStringOnDelimiter( text, '\n' );
	int numStrings = (int)separateStrings.size();
	float textHeight = cellHeight * float(numStrings);
	float longestTextWidth = 0;
	int	numCharsInLongestString = 0;
	//Compute longest Text Width
	for ( int stringNum = 0; stringNum < numStrings; stringNum++ )
	{
		std::string const& currentString = separateStrings[stringNum];
		float currentTextWidth = GetTextWidth( cellHeight, currentString, cellAspect );
		if (currentTextWidth > longestTextWidth)
		{
			longestTextWidth = currentTextWidth;
			numCharsInLongestString = (int)currentString.size();
		}
	}

	//#ToDo clean up this function to better support more text modes
	if ( mode == TextBoxMode::SHRINK_TO_FIT )
	{
		float boxHeight = box.GetDimensions().y;
		float boxWidth = box.GetDimensions().x;

		if(textHeight  >  boxHeight)
		{
			cellHeight = boxHeight / float(numStrings);
		}

		if(longestTextWidth > boxWidth)
		{
			float cellWidth = boxWidth / (float)numCharsInLongestString;
			cellHeight = cellWidth / cellAspect;
		}

		longestTextWidth = (float)numCharsInLongestString * (cellHeight * cellAspect);
		textHeight = cellHeight * (float)numStrings;
	}

	//align all text within the overall box 
	AABB2 textBox(0.f, 0.f, longestTextWidth, textHeight);
	textBox.AlignWithin( box, alignment );


	//align lines of text within that box, and add verts for each line
	int numGlyphsToDraw = maxGlyphsToDraw;
	for ( int stringNum = 0; stringNum < numStrings; stringNum++ )
	{
		std::string const& currentText = separateStrings[stringNum];
		float textWidth = GetTextWidth( cellHeight, currentText, cellAspect );
		AABB2 lineOfTextBox(0.f, 0.f, textWidth, cellHeight);
		lineOfTextBox.AlignWithin(textBox, alignment);
		lineOfTextBox.m_mins.y = textBox.m_maxs.y - (1 + stringNum) * cellHeight;
		AddVertsForText2D( vertexArray, lineOfTextBox.m_mins, cellHeight, currentText, tint, cellAspect, numGlyphsToDraw );
		numGlyphsToDraw -= (int)currentText.size();
		if (numGlyphsToDraw <= 0)
		{
			break;
		}
	}
}

//--------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth(float CellHeight, std::string const& text, float cellAspect/*=1.f */)
{
	int textSize = (int)text.size();
	return textSize * CellHeight * cellAspect;
}

//--------------------------------------------------------------------------------------------
AABB2 BitmapFont::GetUVsForGlyph(int glyphUnicode) const
{
	return m_fontGlyphSpriteSheet.GetSpriteUVs(glyphUnicode);
}

//--------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect(int glyphUnicode) const
{
	UNUSED(glyphUnicode);
	return 1.f;
}
