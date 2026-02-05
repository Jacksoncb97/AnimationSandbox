#pragma once
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/VertexUtils.hpp"

//--------------------------------------------------------------------------------------------
constexpr uint8_t INVALID_JOINT_INDEX = 0xFF;
extern char const* DEFAULT_JOINT_NAME;

//--------------------------------------------------------------------------------------------
struct Joint
{
	std::string m_name;
	Mat44 m_invBindPose;
	int m_parentIndex = INVALID_JOINT_INDEX;
};

//--------------------------------------------------------------------------------------------
struct JointSocket
{
	std::string m_name;
	int m_parentIndex = INVALID_JOINT_INDEX;
};

//--------------------------------------------------------------------------------------------
struct Skeleton
{
public:
	Skeleton(char const* name);

	bool ImportFromFbxFile(char const* fileName);
	int FindJointIndexByName(char const* name) const;
	char const* GetNameForJoint(int jointIndex) const;
	bool IsJointAChildOf(int jointIndex, int parentIndex, bool recursive = false) const;
	int GetNumJoints() const;
	char const* GetName() const;

	void AddJointSocket(char const* jointName, char const* socketName);
	int FindJointSocketIndexByName(char const* socketName) const;
	int GetParentIndex(int jointIndex) const;
	Vec3 GetJointBindPoseTranslation(int jointIndex) const;

public:
	std::string m_name;
	std::vector<Joint> m_joints;
	std::vector<JointSocket> m_jointSockets;
};
