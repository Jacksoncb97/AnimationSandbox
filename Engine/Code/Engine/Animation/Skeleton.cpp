#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Animation/FbxImportUtils.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/Renderer.hpp"

//--------------------------------------------------------------------------------------------
char const* DEFAULT_JOINT_NAME = "default";

//--------------------------------------------------------------------------------------------
Skeleton::Skeleton(char const* name)
	:m_name(name)
{

}

//--------------------------------------------------------------------------------------------
bool Skeleton::ImportFromFbxFile(char const* fileName)
{
	bool success = ImportSkeleton(fileName, *this);
	if (GetNumJoints() == 0)
	{
		Joint newJoint;
		newJoint.m_name = DEFAULT_JOINT_NAME;
		m_joints.push_back(newJoint);
	}
	return success;
}

//--------------------------------------------------------------------------------------------
int Skeleton::FindJointIndexByName(char const* name) const
{
	for (int i = 0; i < (int)m_joints.size(); i++)
	{
		if (strcmp(name, m_joints[i].m_name.c_str()) == 0)
		{
			return i;
		}
	}

	return INVALID_JOINT_INDEX;
}

//--------------------------------------------------------------------------------------------
char const* Skeleton::GetNameForJoint(int jointIndex) const
{
	return m_joints[jointIndex].m_name.c_str();
}

//--------------------------------------------------------------------------------------------
bool Skeleton::IsJointAChildOf(int jointIndex, int parentIndex, bool recursive) const
{
	if (parentIndex == INVALID_JOINT_INDEX) {
		return false;
	}

	if (jointIndex < parentIndex) {
		return false;
	}
	if(jointIndex == parentIndex)
	{
		return true;
	}

	Joint const& joint = m_joints[jointIndex];

	if (joint.m_parentIndex == parentIndex)
	{
		return true;
	}
	else if (recursive)
	{
		return IsJointAChildOf(joint.m_parentIndex, parentIndex, recursive);
	}
	else
	{
		return false;
	}
}

//--------------------------------------------------------------------------------------------
int Skeleton::GetNumJoints() const
{
	return (int)m_joints.size();
}

//--------------------------------------------------------------------------------------------
char const* Skeleton::GetName() const
{
	return m_name.c_str();
}

//--------------------------------------------------------------------------------------------
void Skeleton::AddJointSocket(char const* jointName, char const* socketName)
{
	int socketIndex = FindJointSocketIndexByName(socketName);

	if (socketIndex != INVALID_JOINT_INDEX)
	{
		ERROR_RECOVERABLE("Tried to create socket that already exists!");
		return;
	}


	int parentIndex = FindJointIndexByName(jointName);
	if (parentIndex == INVALID_JOINT_INDEX)
	{
		ERROR_RECOVERABLE("Invalid parent joint for joint socket");
		return;
	}

	JointSocket newSocket;
	newSocket.m_name		= socketName;
	newSocket.m_parentIndex = parentIndex;

	m_jointSockets.push_back(newSocket);
}

//--------------------------------------------------------------------------------------------
int Skeleton::FindJointSocketIndexByName(char const* socketName) const
{
	for (int i = 0; i < (int)m_jointSockets.size(); i++)
	{
		JointSocket const& jointSocket = m_jointSockets[i];
		if (strcmp(socketName, jointSocket.m_name.c_str()) == 0)
		{
			return i;
		}
	}

	return INVALID_JOINT_INDEX;
}

//--------------------------------------------------------------------------------------------
int Skeleton::GetParentIndex(int jointIndex) const
{
//#ToDo error checking
	return m_joints[jointIndex].m_parentIndex;
}

//--------------------------------------------------------------------------------------------
Vec3 Skeleton::GetJointBindPoseTranslation(int jointIndex) const
{
	return m_joints[jointIndex].m_invBindPose.GetOrthonormalInverse().GetTranslation3D();
}
