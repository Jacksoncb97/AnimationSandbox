#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/IntVec2.hpp"

SpriteDefinition::SpriteDefinition(SpriteSheet const& spriteSheet,int spriteIndex,Vec2 const& uvAtMins,Vec2 const& uvAtMaxs)
	: m_spriteSheet(spriteSheet)
	, m_spriteIndex(spriteIndex)
	, m_uvAtMins(uvAtMins)
	, m_uvAtMaxs(uvAtMaxs)
{

}

void SpriteDefinition::GetUVs(Vec2& out_atUVMins,Vec2& out_atUVMaxs) const
{
	out_atUVMins = m_uvAtMins;
	out_atUVMaxs = m_uvAtMaxs;
}

AABB2 SpriteDefinition::GetUVs() const
{
	return AABB2( m_uvAtMins, m_uvAtMaxs );
}

//--------------------------------------------------------------------------------------------
Vec2 SpriteDefinition::GetMinUVs() const
{
	return m_uvAtMins;
}

//--------------------------------------------------------------------------------------------
Vec2 SpriteDefinition::GetMaxUVs() const
{
	return m_uvAtMaxs;
}

//--------------------------------------------------------------------------------------------
SpriteSheet const& SpriteDefinition::GetSpriteSheet() const
{
	return m_spriteSheet;
}

Texture& SpriteDefinition::GetTexture() const
{
	return m_spriteSheet.GetTexture();
}

float SpriteDefinition::GetAspect() const
{
	Vec2 UVSize = m_uvAtMaxs - m_uvAtMins;
	IntVec2 textureDimensions = m_spriteSheet.GetTexture().GetDimensions();

	int spriteHorzTexels = int( UVSize.x * float(textureDimensions.x) );
	int spriteVertTexels = int( UVSize.y * float(textureDimensions.y) );

	float spriteAspect = float(spriteHorzTexels) / float(spriteVertTexels);
	return spriteAspect;
}
