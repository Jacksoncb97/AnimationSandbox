#pragma once
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
struct Skeleton;
class AnimationClip;
class SkeletalMesh;

//--------------------------------------------------------------------------------------------
class AnimResourceManager
{
public:
	AnimResourceManager();
	~AnimResourceManager();

	Skeleton* CreateOrGetSkeleton(char const* skeletonName);
	SkeletalMesh* CreateOrGetSkeletalMesh(char const* meshName, char const* skeletonName, float scale = 0.01f, bool withMorphTargets = false);
	AnimationClip* CreateOrGetAnimationClip(char const* clipName);

private:
	Skeleton* GetSkeleton(char const* skeletonName);
	Skeleton* CreateSkeleton(char const* skeletonName);

	SkeletalMesh* GetSkeletalMesh(char const* meshName);
	SkeletalMesh* CreateSkeletalMesh(char const* meshName, char const* skeletonName, float scale = 0.01f, bool withMorphTargets = false);

	//shutdown functions
	void DestroyLoadedAnimationClips();
	void DestroyLoadedSkeletons();
	void DestroyLoadedMeshes();

private:
	std::vector<Skeleton*>		m_loadedSkeletons;
	std::vector<SkeletalMesh*>	m_loadedSkeletalMeshes;
	std::vector<AnimationClip*> m_loadedAnimClips;
};
