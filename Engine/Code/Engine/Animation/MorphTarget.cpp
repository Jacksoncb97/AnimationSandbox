#include "Engine/Animation/MorphTarget.hpp"
#include "Engine/Math/Mat44.hpp"

//--------------------------------------------------------------------------------------------
MorphTarget::MorphTarget(char const* name, size_t numVerts)
	:m_name(name)
{
	m_vertexPositions.resize(numVerts);
	m_vertexNormals.resize(numVerts);
}

//--------------------------------------------------------------------------------------------
bool MorphTarget::IsEnabled() const
{
	return (weight != 0.f);
}

//--------------------------------------------------------------------------------------------
char const* MorphTarget::GetName() const
{
	return m_name.c_str();
}

//--------------------------------------------------------------------------------------------
void MorphTarget::TransformPointsAndNormals(Mat44 const& transformation)
{
	for (int i = 0; i < (int)m_vertexPositions.size(); i++)
	{
		m_vertexPositions[i] = transformation.TransformPosition3D(m_vertexPositions[i]);
		m_vertexNormals[i] = transformation.TransformVectorQuantity3D(m_vertexNormals[i]);
	}
}

