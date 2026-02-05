#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Renderer/Texture.hpp"

SpriteSheet::SpriteSheet(Texture& texture,IntVec2 const& simpleGridLayout)
	:m_texture(texture)
{
	m_gridLayout = simpleGridLayout;
	float nudgeFactor = 1.f / 100.f;
	IntVec2 textureDimensions = texture.GetDimensions();
	float uNudge = (1.f / float(textureDimensions.x)) * nudgeFactor;
	float vNudge = (1.f / float(textureDimensions.y)) * nudgeFactor;
	Vec2 UVNudge(uNudge, vNudge);
	Vec2 spriteUVDimensions = Vec2(1.f / float(simpleGridLayout.x),1.f / float(simpleGridLayout.y));

	for(int vertIdx = 0; vertIdx < simpleGridLayout.y; vertIdx++)
	{
		for(int horzIdx = 0; horzIdx < simpleGridLayout.x; horzIdx++)
		{
			//computing currentUVMin looks kinda hard to read, but works. consider refactoring later.
			Vec2 currentUVMin = Vec2( horzIdx * spriteUVDimensions.x, 1.f - (1.f + vertIdx) * spriteUVDimensions.y);
			Vec2 currentUVMax = currentUVMin + spriteUVDimensions;
			currentUVMin += UVNudge;
			currentUVMax -= UVNudge;
			int spriteIdx = vertIdx + horzIdx;
			m_spriteDefs.push_back(SpriteDefinition((*this),spriteIdx,currentUVMin,currentUVMax));
		}
	}
}

Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}

int SpriteSheet::GetNumSprites() const
{
	return int(m_spriteDefs.size());
}

SpriteDefinition const& SpriteSheet::GetSpriteDef(int spriteIdx) const
{
	return m_spriteDefs[spriteIdx];
}

void SpriteSheet::GetSpriteUVs(Vec2& out_uvAtMins,Vec2& out_uvAtMaxs,int spriteIndex) const
{
	SpriteDefinition const& spriteDef = m_spriteDefs[spriteIndex];
	spriteDef.GetUVs(out_uvAtMins, out_uvAtMaxs); 
}

AABB2 SpriteSheet::GetSpriteUVs(int spriteIndex) const
{
	SpriteDefinition const& spriteDef = m_spriteDefs[spriteIndex];
	return spriteDef.GetUVs();
}

//--------------------------------------------------------------------------------------------
AABB2 SpriteSheet::GetSpriteUVs(IntVec2 spriteCoords) const
{
	int spriteIndex = spriteCoords.x + m_gridLayout.y * spriteCoords.y;
	return GetSpriteUVs(spriteIndex);
}
