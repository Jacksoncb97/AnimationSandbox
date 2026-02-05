#pragma once
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Animation/MorphTarget.hpp"

//--------------------------------------------------------------------------------------------
struct Skeleton;

class VertexBuffer;
class IndexBuffer;

//--------------------------------------------------------------------------------------------
class SkeletalMesh
{
public:
	SkeletalMesh() = delete;
	SkeletalMesh(char const* name, Skeleton const& skeleton);
	~SkeletalMesh();

	bool ImportFromFbxFile(char const* fileName, float scale, bool withMorphTargets);

	void AddMorphTarget(MorphTarget const& morphTarget);
	void TransformMorphTargets(Mat44 const& transformation);
	void ComputeMorphTargetOffsets();
	void ConvertVertsToMorphFormat();
	void SetAllVertWeightsForJoint(float weight, int jointIndex);

	Skeleton const*		GetSkeleton() const;
	size_t				GetNumVerts() const;
	MorphTarget*		GetMorphTarget(int morphTargetIndex);
	int					GetNumMorphTargets() const;
	char const*			GetName() const;

	//possibly temporary
	void DisplayJointHierarchy() const;

public:
	std::string m_name;
	Skeleton const* m_skeleton = nullptr;

	VertexBuffer* m_meshVBO = nullptr;
	IndexBuffer* m_meshIBO  = nullptr;

	std::vector<Vertex_Skinned> m_verts;
	std::vector<Vertex_Skinned_Morph> m_morphVerts;

	IndexArray m_indices;

private:
	void DisplayJointAndChildren(int index, int depth) const;

private:
	std::vector<MorphTarget> m_morphTargets;
};
