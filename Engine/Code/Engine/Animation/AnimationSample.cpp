#include "Engine/Animation/AnimationSample.hpp"

//--------------------------------------------------------------------------------------------
// 
// Regular animation keyframe samples
// 
//--------------------------------------------------------------------------------------------
AnimationSample::AnimationSample(int numJoints)
{
	m_skeletonPose.resize(numJoints);
}

//--------------------------------------------------------------------------------------------
AnimationSample::AnimationSample(CompressedSample const& compressedSample)
{
	m_skeletonPose.resize(compressedSample.m_compressedPose.size());

	for (int i = 0; i < GetNumJointPoses(); i++)
	{
		m_skeletonPose[i] = compressedSample.m_compressedPose[i].GetDecompressed();
	}
	m_socketPoses.resize(0);
}

//--------------------------------------------------------------------------------------------
CompressedSample AnimationSample::GetCompressedSample() const
{
	return CompressedSample(*this);
}

//--------------------------------------------------------------------------------------------
// 
// Compressed data struct logic
// 
//--------------------------------------------------------------------------------------------
CompressedSample::CompressedSample(int numJoints)
{
	m_compressedPose.resize(numJoints);
}

//--------------------------------------------------------------------------------------------
CompressedSample::CompressedSample(AnimationSample const& uncompressedSample)
{
	m_compressedPose.resize(uncompressedSample.GetNumJointPoses());

	for (int i = 0; i < uncompressedSample.GetNumJointPoses(); i++)
	{
		JointPose const& pose = uncompressedSample.m_skeletonPose[i];
		m_compressedPose[i] = pose.GetCompressed();
	}
}

//--------------------------------------------------------------------------------------------
AnimationSample CompressedSample::GetDecompressed() const
{
	return AnimationSample(*this);
}
