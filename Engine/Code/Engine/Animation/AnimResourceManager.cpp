#include "Engine/Animation/AnimResourceManager.hpp"
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Animation/SkeletalMesh.hpp"
#include "Engine/Animation/AnimationClip.hpp"

//--------------------------------------------------------------------------------------------
AnimResourceManager::AnimResourceManager()
{

}

//--------------------------------------------------------------------------------------------
AnimResourceManager::~AnimResourceManager()
{
	DestroyLoadedAnimationClips();
	DestroyLoadedMeshes();
	DestroyLoadedSkeletons();
}

//--------------------------------------------------------------------------------------------
Skeleton* AnimResourceManager::CreateOrGetSkeleton(char const* skeletonName)
{
	Skeleton* skeleton = GetSkeleton(skeletonName);
	if (skeleton)
	{
		return skeleton;
	}

	skeleton = CreateSkeleton(skeletonName);
	if (!skeleton)
	{
		ERROR_RECOVERABLE(Stringf("Unable to create skeleton: %s", skeletonName));
	}
	else
	{
		m_loadedSkeletons.push_back(skeleton);
	}

	return skeleton;
}

//--------------------------------------------------------------------------------------------
SkeletalMesh* AnimResourceManager::CreateOrGetSkeletalMesh(char const* meshName, char const* skeletonName, float scale /*= 0.1f*/, bool withMorphTargets /*=false*/)
{
	SkeletalMesh* skeletalMesh = GetSkeletalMesh(meshName);
	if (skeletalMesh)
	{
		return skeletalMesh;
	}

	skeletalMesh = CreateSkeletalMesh(meshName, skeletonName, scale, withMorphTargets);
	if (!skeletalMesh)
	{
		ERROR_RECOVERABLE(Stringf("Unable to create skeleton: %s", skeletonName));
	}
	else
	{
		m_loadedSkeletalMeshes.push_back(skeletalMesh);
	}

	return skeletalMesh;
}

//--------------------------------------------------------------------------------------------
Skeleton* AnimResourceManager::GetSkeleton(char const* skeletonName)
{
	for (int i = 0; i < (int)m_loadedSkeletons.size(); i++)
	{
		Skeleton* skeleton = m_loadedSkeletons[i];
		if (strcmp(skeletonName, skeleton->m_name.c_str()) == 0)
		{
			return skeleton;
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
Skeleton* AnimResourceManager::CreateSkeleton(char const* skeletonName)
{
	Skeleton* newSkeleton = new Skeleton(skeletonName);
	//#ToDo only import from fbx if we don't have custom file saved
	newSkeleton->ImportFromFbxFile(skeletonName);
	return newSkeleton;
}

//--------------------------------------------------------------------------------------------
SkeletalMesh* AnimResourceManager::GetSkeletalMesh(char const* meshName)
{
	for (int i = 0; i < (int)m_loadedSkeletalMeshes.size(); i++)
	{
		SkeletalMesh* mesh = m_loadedSkeletalMeshes[i];
		if (strcmp(mesh->m_name.c_str(), meshName) == 0)
		{
			return mesh;
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
SkeletalMesh* AnimResourceManager::CreateSkeletalMesh(char const* meshName, char const* skeletonName, float scale /*= 0.01f*/, bool withMorphTargets)
{
	Skeleton* skeleton = CreateOrGetSkeleton(skeletonName);
	SkeletalMesh* newMesh = new SkeletalMesh(meshName, *skeleton);
	newMesh->ImportFromFbxFile(meshName, scale, withMorphTargets);

	return newMesh;
}

//--------------------------------------------------------------------------------------------
void AnimResourceManager::DestroyLoadedAnimationClips()
{
	for (int i = 0; i < (int)m_loadedAnimClips.size(); i++)
	{
		delete m_loadedAnimClips[i];
		m_loadedAnimClips[i] = nullptr;
	}

	m_loadedAnimClips.clear();
}

//--------------------------------------------------------------------------------------------
void AnimResourceManager::DestroyLoadedSkeletons()
{
	for (int i = 0; i < (int)m_loadedSkeletons.size(); i++)
	{
		delete m_loadedSkeletons[i];
		m_loadedSkeletons[i] = nullptr;
	}

	m_loadedSkeletons.clear();
}

//--------------------------------------------------------------------------------------------
void AnimResourceManager::DestroyLoadedMeshes()
{
	for (int i = 0; i < (int)m_loadedSkeletalMeshes.size(); i++)
	{
		delete m_loadedSkeletalMeshes[i];
		m_loadedSkeletalMeshes[i] = nullptr;
	}

	m_loadedSkeletalMeshes.clear();
}

