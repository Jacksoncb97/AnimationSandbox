#pragma once
#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/IntVec2.hpp"

struct	Vec2;
struct	AABB2;
class	Texture;

class SpriteSheet
{
public:
	explicit SpriteSheet( Texture& texture, IntVec2 const& simpleGridLayout);

	Texture&				GetTexture() const;
	int						GetNumSprites() const;
	SpriteDefinition const& GetSpriteDef( int spriteIdx ) const;
	void					GetSpriteUVs( Vec2& out_uvAtMins, Vec2& out_uvAtMaxs, int spriteIndex ) const;
	AABB2					GetSpriteUVs( int spriteIndex ) const;
	AABB2					GetSpriteUVs( IntVec2 spriteCoords ) const;

protected:
	Texture&		m_texture; //reference members must be set in constructors initializer list
	IntVec2			m_gridLayout;
	std::vector<SpriteDefinition> m_spriteDefs;
};
