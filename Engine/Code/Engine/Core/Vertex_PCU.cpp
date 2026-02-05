#include "Vertex_PCU.hpp"

//--------------------------------------------------------------------------------------------
// PCU
//--------------------------------------------------------------------------------------------
Vertex_PCU::Vertex_PCU(Vec3 const& position, const Rgba8& tint, Vec2 const& uvTexCoords)
	:m_position(position)
	,m_color(tint)
	,m_uvTexCoords(uvTexCoords)

{
}

//--------------------------------------------------------------------------------------------
// PNCU
//--------------------------------------------------------------------------------------------
Vertex_PNCU::Vertex_PNCU(Vec3 const& position,Vec3 const& normal,Rgba8 const& tint,Vec2 const& uvTexCoords)
	:m_position(position)
	,m_normal(normal)
	,m_color(tint)
	,m_uvTexCoords(uvTexCoords)
{

}

//--------------------------------------------------------------------------------------------
// Skinned
//--------------------------------------------------------------------------------------------
Vertex_Skinned::Vertex_Skinned(Vec3 const& position,Vec3 const& normal,Rgba8 const& tint,Vec2 const& uvTexCoords)
	:m_position(position)
	,m_normal(normal)
	,m_color(tint)
	,m_uvTexCoords(uvTexCoords)
{

}

//--------------------------------------------------------------------------------------------
Vertex_Skinned_Morph::Vertex_Skinned_Morph(Vertex_Skinned const& skinnedVert)
	:m_position(skinnedVert.m_position)
	,m_normal(skinnedVert.m_normal)
	,m_color(skinnedVert.m_color)
	,m_uvTextCoords(skinnedVert.m_uvTexCoords)
{
	for (int i = 0; i < MAX_BOUND_JOINTS; i++)
	{
		m_jointIndex[i] = skinnedVert.m_jointIndex[i];
		m_jointWeights[i] = skinnedVert.m_jointWeights[i];
	}
}
