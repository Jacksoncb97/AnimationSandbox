#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Quaternion.hpp"

//--------------------------------------------------------------------------------------------
struct CompressedJointPose;

constexpr float MAX_TRANSLATION = 4.f;
constexpr float MIN_TRANSLATION = -4.f;

//--------------------------------------------------------------------------------------------
struct JointPose
{
public:
	//Rotation Translation -- stored as relative to parent bone
	Vec3		m_translation;
	Quaternion	m_rotation;

	JointPose(CompressedJointPose const& compressedJointPose);
	JointPose() {};

	Mat44				GetLocalTransform() const;
	CompressedJointPose GetCompressed() const;
	static JointPose InterpolatePose(JointPose const& from, JointPose const& to, float fraction);

	void operator=(JointPose const& copyFrom);

private:
	float DecompressRotationChannel(uint16_t val) const;
	float DecompressTranslationChannel(uint16_t val) const;
};

//--------------------------------------------------------------------------------------------
struct CompressedJointPose
{
public:
	uint16_t	m_translation[3];
	uint16_t	m_compressedRotation[4];

	CompressedJointPose();
	explicit CompressedJointPose(JointPose const& pose);

	JointPose	GetDecompressed() const;

private:
	uint16_t CompressRotationChannel(float val);
	uint16_t CompressTranslationChannel(float val);
};