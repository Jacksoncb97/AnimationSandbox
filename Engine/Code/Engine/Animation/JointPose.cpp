#include "Engine/Animation/JointPose.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
JointPose::JointPose(CompressedJointPose const& compressedJointPose)
{
	m_translation.x = DecompressTranslationChannel(compressedJointPose.m_translation[0]);
	m_translation.y = DecompressTranslationChannel(compressedJointPose.m_translation[1]);
	m_translation.z = DecompressTranslationChannel(compressedJointPose.m_translation[2]);

	m_rotation.x = DecompressRotationChannel(compressedJointPose.m_compressedRotation[0]);
	m_rotation.y = DecompressRotationChannel(compressedJointPose.m_compressedRotation[1]);
	m_rotation.z = DecompressRotationChannel(compressedJointPose.m_compressedRotation[2]);
	m_rotation.w = DecompressRotationChannel(compressedJointPose.m_compressedRotation[3]);
}

//--------------------------------------------------------------------------------------------
Mat44 JointPose::GetLocalTransform() const
{
	Mat44 transform = m_rotation.GetMatrixRepresentation();
	transform.SetTranslation3D(m_translation);
	return transform;
}

//--------------------------------------------------------------------------------------------
CompressedJointPose JointPose::GetCompressed() const
{
	return CompressedJointPose(*this);
}

//--------------------------------------------------------------------------------------------
JointPose JointPose::InterpolatePose(JointPose const& from, JointPose const& to, float fraction)
{
	JointPose interpolatedPose;

	interpolatedPose.m_translation = Interpolate(from.m_translation, to.m_translation, fraction);
	interpolatedPose.m_rotation = Interpolate(from.m_rotation, to.m_rotation, fraction);

	return interpolatedPose;
}

//--------------------------------------------------------------------------------------------
float JointPose::DecompressRotationChannel(uint16_t val) const
{
	//returns a value from 0.f to 1.f
	float decompressedVal = float(val) / float(UINT16_MAX);
	decompressedVal = RangeMapClamped(decompressedVal, 0.f, 1.f, -1.f, 1.f);
	return decompressedVal;
}

//--------------------------------------------------------------------------------------------
float JointPose::DecompressTranslationChannel(uint16_t val) const
{
	float decompressedVal = float(val) / float(UINT16_MAX);
	decompressedVal = RangeMapClamped(decompressedVal, 0.f, 1.f, MIN_TRANSLATION, MAX_TRANSLATION);
	return decompressedVal;
}

//--------------------------------------------------------------------------------------------
void JointPose::operator=(JointPose const& copyFrom)
{
	this->m_rotation = copyFrom.m_rotation;
	this->m_translation = copyFrom.m_translation;
}

//--------------------------------------------------------------------------------------------
CompressedJointPose::CompressedJointPose(JointPose const& pose)
{
	m_translation[0]		= CompressTranslationChannel(pose.m_translation.x);
	m_translation[1]		= CompressTranslationChannel(pose.m_translation.y);
	m_translation[2]		= CompressTranslationChannel(pose.m_translation.z);
	
	m_compressedRotation[0] = CompressRotationChannel(pose.m_rotation.x);
	m_compressedRotation[1] = CompressRotationChannel(pose.m_rotation.y);
	m_compressedRotation[2] = CompressRotationChannel(pose.m_rotation.z);
	m_compressedRotation[3] = CompressRotationChannel(pose.m_rotation.w);
}

//--------------------------------------------------------------------------------------------
CompressedJointPose::CompressedJointPose()
{
	m_translation[0] = CompressTranslationChannel(0.f);
	m_translation[1] = CompressTranslationChannel(0.f);
	m_translation[2] = CompressTranslationChannel(0.f);

	m_compressedRotation[0] = CompressRotationChannel(0.f);
	m_compressedRotation[1] = CompressRotationChannel(0.f);
	m_compressedRotation[2] = CompressRotationChannel(0.f);
	m_compressedRotation[3] = CompressRotationChannel(1.f);
}

//--------------------------------------------------------------------------------------------
JointPose CompressedJointPose::GetDecompressed() const
{
	return JointPose(*this);
}

//--------------------------------------------------------------------------------------------
uint16_t CompressedJointPose::CompressRotationChannel(float val)
{
	//assumes input value is in the range of -1.f to 1.f
	//scales value from 0 to MAX_UINT16 - 1
	val = RangeMapClamped(val, -1.f, 1.f, 0.f, 1.f);

	float scaledValue = val * float(UINT16_MAX);

	uint16_t rounded = uint16_t(scaledValue + 0.5f);

	if (rounded > UINT16_MAX)
		rounded = UINT16_MAX;

	return rounded;
}

//--------------------------------------------------------------------------------------------
uint16_t CompressedJointPose::CompressTranslationChannel(float val)
{
	val = RangeMapClamped(val, MIN_TRANSLATION, MAX_TRANSLATION, 0.f, 1.f);

	float scaledValue = val * float(UINT16_MAX);

	uint16_t rounded = uint16_t(scaledValue + 0.5f);

	if (rounded > UINT16_MAX)
		rounded = UINT16_MAX;

	return rounded;
}
