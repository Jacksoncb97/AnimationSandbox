#pragma once
#include "Engine/Animation/AnimationClip.hpp"

struct Triangle;

//--------------------------------------------------------------------------------------------
enum class LookAtBasis
{
	I_BASIS,
	J_BASIS,
	K_BASIS,
};

Vec3 GetLookAtBasis(Mat44 const& transform, LookAtBasis basis);

//--------------------------------------------------------------------------------------------
// Transform/Matrix calulations
//--------------------------------------------------------------------------------------------
std::vector<Mat44>	CalculateModelJointTransforms(AnimationSample const& sample, Skeleton const& skeleton);
Mat44				CalculateModelJointTransform(AnimationSample const& sample, Skeleton const& skeleton, int jointIndex);
AnimationSample		CalculateLocalPose(std::vector<Mat44> const& modelPose, Skeleton const& skeleton );
void				GenerateSkinningPallete(std::vector<Mat44> const& globalPoseTransforms, Skeleton const& skeleton, Mat44* out_pallette);
Mat44				ExtractGlobalTransformForSocket(char const* jointSocketName, std::vector<Mat44> const& jointGlobalTransforms, Skeleton const& skeleton);
void				ApplyLookAtOnJoint(char const* jointName, Skeleton const& skeleton, AnimationSample const& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition, LookAtBasis basis = LookAtBasis::K_BASIS);
//note that these target positions should be in model space of the skeleton, should probably pass in model matrix and then transform it internally
void				TwoJointIK(char const* jointName, Skeleton const& skeleton, AnimationSample& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition);
void				SolveIK_FABRIK(char const* jointName, Skeleton const& skeleton, AnimationSample& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition, int chainLength,
								float distThreshold = 0.001f, int maxIters = 15, float alpha = 1.f);

//--------------------------------------------------------------------------------------------
// blend utils
//--------------------------------------------------------------------------------------------
AnimationSample		BlendPoses(AnimationSample const& sample1, AnimationSample const& sample2, float fraction);
AnimationSample		BlendPoses1D(std::vector<AnimationSample> const& clipSamples, std::vector<float> const& blendPositions, float blendParameter);
AnimationSample		BlendPosesPartial(AnimationSample const& regularPose, AnimationSample const& partialPose, std::vector<float> const& blendMask);
AnimationSample		TrianglularBlend2D(std::vector<AnimationSample> const& clipSamples, Triangle const& blendPositions, Vec2 blendParameter);
AnimationSample		BlendPosesAdditive(AnimationSample const& targetPose, AnimationSample const& differencePose);
AnimationSample		BlendPoses2D(std::vector<AnimationSample> const& clipSamples, std::vector<Vec2> const& blendPositions, Vec2 blendParameter);
