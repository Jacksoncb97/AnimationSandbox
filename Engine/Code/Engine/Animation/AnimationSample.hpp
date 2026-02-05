#pragma once
#include "Engine/Animation/JointPose.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
struct AnimationSample;
typedef std::vector<Mat44> ModelPose;

//--------------------------------------------------------------------------------------------
struct CompressedSample
{
public:
	CompressedSample(int numJoints);
	CompressedSample() {};
	explicit CompressedSample(AnimationSample const& uncompressedSample);

	AnimationSample GetDecompressed() const;

public:
	std::vector<CompressedJointPose> m_compressedPose;
};

//--------------------------------------------------------------------------------------------
//array of joint poses -- i.e. key frame pose for a whole skeleton pose
struct AnimationSample
{
	AnimationSample(int numJoints);
	AnimationSample() {};
	explicit AnimationSample(CompressedSample const& compressedSample);

	std::vector<JointPose> m_skeletonPose;
	std::vector<JointPose> m_socketPoses;

	CompressedSample GetCompressedSample() const;

	int GetNumJointPoses() const { return (int)m_skeletonPose.size(); }
};