#pragma once
#include "Engine/Math/Mat44.hpp"
#include "Engine/Animation/AnimationClip.hpp"
#include "Engine/Animation/SkeletalMesh.hpp"

//--------------------------------------------------------------------------------------------
bool ImportSkeleton(char const* fileName, Skeleton& out_Skeleton);
bool ImportSkeletalMesh(char const* fileName, SkeletalMesh& out_Mesh, float scale, bool withMorphTargets);
bool ImportAnimationClips(char const* fileName, std::vector<AnimationClip*>& out_AnimClips, Skeleton const& skeleton);
