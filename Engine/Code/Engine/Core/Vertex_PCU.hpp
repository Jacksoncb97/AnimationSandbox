#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"

constexpr int MAX_BOUND_JOINTS = 4; //typical number of joints to influence a vertex
constexpr int MAX_MORPH_TARGETS = 5;

//--------------------------------------------------------------------------------------------
struct Vertex_PCU
{
public:
	Vec3 m_position;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;

	Vertex_PCU() {}
	explicit Vertex_PCU(Vec3 const& position, const Rgba8& tint, Vec2 const& uvTexCoords);
};

//--------------------------------------------------------------------------------------------
struct Vertex_PNCU
{
	Vec3 m_position;
	Vec3 m_normal;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;

	Vertex_PNCU() {}
	explicit Vertex_PNCU( Vec3 const& position, Vec3 const& normal, Rgba8 const& tint, Vec2 const& uvTexCoords );
};

//--------------------------------------------------------------------------------------------
struct Vertex_Skinned
{
	Vec3 m_position;
	Vec3 m_normal;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;

	uint8_t m_jointIndex[MAX_BOUND_JOINTS] = {0xFF, 0xFF, 0xFF, 0xFF}; //uint8_t only supports 2^8 number of bones in a skeleton
	float m_jointWeights[MAX_BOUND_JOINTS] = {0.f, 0.f, 0.f, 0.f}; //joint weights sum to 1, so last weight CAN be omitted and calculated based on the other 3 but for now just send all down

	Vertex_Skinned() {};
	explicit Vertex_Skinned(Vec3 const& position, Vec3 const& normal, Rgba8 const& tint, Vec2 const& uvTexCoords);
};

//--------------------------------------------------------------------------------------------
struct Vertex_Skinned_Morph
{
	Vec3 m_position;
	Vec3 m_normal;
	Rgba8 m_color;
	Vec2 m_uvTextCoords;

	uint8_t m_jointIndex[MAX_BOUND_JOINTS] = { 0xFF, 0xFF, 0xFF, 0xFF }; //uint8_t only supports 2^8 number of bones in a skeleton
	float m_jointWeights[MAX_BOUND_JOINTS] = { 0.f, 0.f, 0.f, 0.f }; //joint weights sum to 1, so last weight CAN be omitted and calculated based on the other 3 but for now just send all down
	Vec3 m_morphOffset;

	Vertex_Skinned_Morph() {};
	explicit Vertex_Skinned_Morph(Vertex_Skinned const& skinnedVert);
};