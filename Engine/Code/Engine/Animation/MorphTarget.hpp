#pragma once
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/Vec3.hpp"


//--------------------------------------------------------------------------------------------
struct MorphTarget
{
public:
	MorphTarget(char const* name, size_t numVerts);
	//should be limited to 0...1
	std::string m_name;
	float weight = 0.f;
	std::vector<Vec3> m_vertexPositions;
	std::vector<Vec3> m_vertexNormals;

	bool IsEnabled() const;
	char const* GetName() const;
	void TransformPointsAndNormals(Mat44 const& transformation);
};