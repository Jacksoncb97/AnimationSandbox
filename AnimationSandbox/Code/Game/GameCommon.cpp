#include "Game/GameCommon.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/StringUtils.hpp"

SoundID g_gameSounds[NUM_SOUNDS];

//--------------------------------------------------------------------------------------------
void LoadSounds()
{
	g_gameSounds[TEST_SOUND]	= g_theAudioSystem->CreateOrGetSound("Data/Audio/TestSound.mp3");
	g_gameSounds[RELOAD_SOUND]	= g_theAudioSystem->CreateOrGetSound("Data/Audio/rifle-or-shotgun-reload-6787.mp3");
}

//--------------------------------------------------------------------------------------------
SoundPlayBackID PlaySound(SOUND sound)
{
	return g_theAudioSystem->StartSound(g_gameSounds[sound]);
}

//--------------------------------------------------------------------------------------------
void AddVertsForPosedSkeleton(VertexArray& verts, Skeleton const& skeleton, std::vector<Mat44>& modelJointTransforms)
{
	constexpr float jointRadius = 0.015f;
	std::vector<Joint> const& joints = skeleton.m_joints;

	for (int i = 0; i < joints.size(); i++)
	{
		AddVertsForSphere3D(verts, modelJointTransforms[i].GetTranslation3D(), jointRadius, 4, 4);
		if (joints[i].m_parentIndex != INVALID_JOINT_INDEX)
		{
			AddVertsForOrientedCone3D(verts, modelJointTransforms[joints[i].m_parentIndex].GetTranslation3D(), modelJointTransforms[i].GetTranslation3D(), jointRadius);
		}
	}
}

//--------------------------------------------------------------------------------------------
std::string GetSimplifiedAnimName(std::string const& animName)
{
	Strings splitStrings = SplitStringOnDelimiter(animName, '/');
	std::string returnVal = splitStrings.back();
	return returnVal;
}
