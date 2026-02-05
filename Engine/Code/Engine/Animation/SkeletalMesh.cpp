#include "Engine/Animation/SkeletalMesh.hpp"
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Animation/FbxImportUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "ThirdParty/ImGUI/imgui.h"

//--------------------------------------------------------------------------------------------
SkeletalMesh::SkeletalMesh(char const* name, Skeleton const& skeleton)
	:m_name(name)
	,m_skeleton(&skeleton)
{

}

//--------------------------------------------------------------------------------------------
SkeletalMesh::~SkeletalMesh()
{
	if (m_meshVBO) {	delete m_meshVBO;	}
	if (m_meshIBO) {	delete m_meshIBO;	}
}

//--------------------------------------------------------------------------------------------
bool SkeletalMesh::ImportFromFbxFile(char const* fileName, float scale, bool withMorphTargets)
{
	return ImportSkeletalMesh(fileName, *this, scale, withMorphTargets);
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::AddMorphTarget(MorphTarget const& morphTarget)
{
	m_morphTargets.push_back(morphTarget);
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::TransformMorphTargets(Mat44 const& transformation)
{
	for(int i = 0; i < (int)m_morphTargets.size(); i++)
	{
		m_morphTargets[i].TransformPointsAndNormals(transformation);
	}
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::ComputeMorphTargetOffsets()
{
	for (int i = 0; i < (int)m_morphVerts.size(); i++)
	{
		Vec3 positionOffset;
		for (int j = 0; j < (int)m_morphTargets.size(); j++)
		{
			MorphTarget& morphTarget = m_morphTargets[j];
			if (!morphTarget.IsEnabled())
				continue;

			positionOffset += (morphTarget.weight * (morphTarget.m_vertexPositions[i] - m_morphVerts[i].m_position));
		}

		m_morphVerts[i].m_morphOffset = positionOffset;
	}
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::ConvertVertsToMorphFormat()
{
	m_morphVerts.resize(GetNumVerts());
	for (int i = 0; i < (int)m_verts.size(); i++)
	{
		Vertex_Skinned_Morph morphVert(m_verts[i]);
		m_morphVerts[i] = morphVert;
	}
	m_verts.clear();
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::SetAllVertWeightsForJoint(float weight, int jointIndex)
{
	for (int i = 0; i < (int)m_verts.size(); i++)
	{
		m_verts[i].m_jointIndex[0] = uint8_t(jointIndex);
		m_verts[i].m_jointWeights[0] = weight;
	}
}

//--------------------------------------------------------------------------------------------
Skeleton const* SkeletalMesh::GetSkeleton() const
{
	return m_skeleton;
}


//--------------------------------------------------------------------------------------------
size_t SkeletalMesh::GetNumVerts() const
{
	return m_verts.size();
}

//--------------------------------------------------------------------------------------------
MorphTarget* SkeletalMesh::GetMorphTarget(int morphTargetIndex)
{
	return &m_morphTargets[morphTargetIndex];
}

//--------------------------------------------------------------------------------------------
int SkeletalMesh::GetNumMorphTargets() const
{
	return (int)m_morphTargets.size();
}

//--------------------------------------------------------------------------------------------
char const* SkeletalMesh::GetName() const
{
	return m_name.c_str();
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::DisplayJointHierarchy() const
{
	ImGui::Begin("Joint Heirarchy");
	ImGui::Text("Num Joints: %i", m_skeleton->m_joints.size());
	DisplayJointAndChildren(0, 0);
	ImGui::End();
}

//--------------------------------------------------------------------------------------------
void SkeletalMesh::DisplayJointAndChildren(int index, int depth) const
{
	if (index >= (int)m_skeleton->m_joints.size())
	{
		return;
	}

	//text padding
	std::string text;
	for (int i = 0; i < depth; i++)
	{
		text += " ";
	}

	text += m_skeleton->m_joints[index].m_name;

	ImGui::Text((Stringf("%i ", index) + text).c_str());

	//recursively print children of this joint
	for (int i = index; i < (int)m_skeleton->m_joints.size(); i++)
	{
		if (m_skeleton->m_joints[i].m_parentIndex == index)
		{
			DisplayJointAndChildren(i, depth + 1);
		}
	}
}
