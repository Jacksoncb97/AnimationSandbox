#include "Engine/Animation/AnimationClip.hpp"
#include "Engine/Animation/FbxImportUtils.hpp"
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Animation/AnimBlendUtils.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Core/DevConsole.hpp"

//--------------------------------------------------------------------------------------------
AnimationClip::AnimationClip(Skeleton const& skeleton,float framesPerSecond,int numSamples, float duration, char const* name)
	:m_skeleton(&skeleton)
	,m_framesPerSecond(framesPerSecond)
	,m_duration(duration)
{
	m_samples.resize(numSamples);
	m_name = name;
}

//--------------------------------------------------------------------------------------------
AnimationClip::~AnimationClip()
{
}

//--------------------------------------------------------------------------------------------
void AnimationClip::ImportFromFbxFile(char const* fileName,std::vector<AnimationClip*>& out_clips,Skeleton const& skeletonToUse)
{
	ImportAnimationClips(fileName, out_clips, skeletonToUse);
}

//--------------------------------------------------------------------------------------------
AnimationClip* AnimationClip::CalculateDifferenceClip(AnimationClip const& sourceClip, AnimationClip& refernceClip, char const* name)
{
	//for now just calculate a 1 frame animation clip
	AnimationClip* differenceClip = new AnimationClip(*sourceClip.m_skeleton, sourceClip.m_framesPerSecond, sourceClip.GetNumSamples(), sourceClip.m_duration, name);

	//take first frame of animation as the reference pose
	AnimationSample referencePose = refernceClip.EvaluateAnimationAtTime(0.f);

	for (int j = 0; j < sourceClip.GetNumSamples(); j++)
	{
		AnimationSample sourcePose = sourceClip.GetSampleAtKeyframe(j);
		AnimationSample differencePose(sourcePose.GetNumJointPoses());
		for (int i = 0; i < sourcePose.GetNumJointPoses(); i++)
		{
			JointPose const& referenceJointPose = referencePose.m_skeletonPose[i];
			JointPose const& sourceJointPose = sourcePose.m_skeletonPose[i];
			JointPose jointPose;

			jointPose.m_rotation = sourceJointPose.m_rotation * referenceJointPose.m_rotation.GetInverse();
			jointPose.m_translation = sourceJointPose.m_translation - referenceJointPose.m_translation;
			differencePose.m_skeletonPose[i] = jointPose;
		}

		differenceClip->m_samples[j] = CompressedSample(differencePose);
	}

	return differenceClip;
}

//--------------------------------------------------------------------------------------------
AnimationClip* AnimationClip::CreateRetargetedAnimation(AnimationClip const& sourceClip, Skeleton const& targetSkeleton, char const* name)
{
	AnimationClip* retargetClip = new AnimationClip(targetSkeleton, sourceClip.m_framesPerSecond, sourceClip.GetNumSamples(), sourceClip.m_duration, name);

	//create default poses for each keyframe using the bind pose of the target skeleton
	AnimationSample targetBindPose = ComputeBindPose(targetSkeleton);

	//set each keyframe to use those bind pose transforms
	for (int i = 0; i < sourceClip.GetNumSamples(); i++)
	{
		CompressedSample& sample = retargetClip->m_samples[i];
		sample.m_compressedPose.resize(targetSkeleton.GetNumJoints());
		for (int j = 0; j < targetSkeleton.GetNumJoints(); j++)
		{
			sample.m_compressedPose[j] = CompressedJointPose(targetBindPose.m_skeletonPose[j]);
		}
	}

	//compute difference poses from the bind pose for each keyframe for the source clip
	AnimationSample sourceBindPose = ComputeBindPose(*sourceClip.m_skeleton);

	AnimationClip bindSampleClip(*sourceClip.m_skeleton, sourceClip.m_framesPerSecond, sourceClip.GetNumSamples(), sourceClip.m_duration, "Bind sample");

	for (int i = 0; i < bindSampleClip.GetNumSamples(); i++)
	{
		bindSampleClip.m_samples[i] = CompressedSample(sourceBindPose);
	}

	AnimationClip* differenceClip = CalculateDifferenceClip(sourceClip, bindSampleClip, "difference clip");

	//add differences to keyframes for retargeted clip
	for (int i = 0; i < retargetClip->GetNumSamples(); i++)
	{
		retargetClip->m_samples[i] = CompressedSample(RetargetKeyframe(targetBindPose, differenceClip->GetSampleAtKeyframe(i), targetSkeleton, *sourceClip.m_skeleton));
	}

	delete differenceClip;

	return retargetClip;
}

//--------------------------------------------------------------------------------------------
int AnimationClip::GetNumSamples() const
{
	return (int)m_samples.size();
}

//--------------------------------------------------------------------------------------------
Skeleton const* AnimationClip::GetSkeleton() const
{
	return m_skeleton;
}

//--------------------------------------------------------------------------------------------
std::string	const& AnimationClip::GetName() const
{
	return m_name;
}

//--------------------------------------------------------------------------------------------
float AnimationClip::GetNormalizedTimeUnit(float timeSeconds) const
{
	return GetFractionIntoAnim( timeSeconds );
}

//--------------------------------------------------------------------------------------------
float AnimationClip::GetDuration() const
{
	return m_duration;
}

//--------------------------------------------------------------------------------------------
Vec2 AnimationClip::GetExtractedRootMotion() const
{
	return m_extractedForwardMotion;
}

//--------------------------------------------------------------------------------------------
void AnimationClip::Reset()
{
	m_currentFrame = 0;
	m_previousFrame = 0;
	m_localClock.SetTimeDilation(1.f);
	m_localClock.ResetTime();
}

//--------------------------------------------------------------------------------------------
void AnimationClip::SetDuration(float duration)
{
	m_duration = duration;
}

//--------------------------------------------------------------------------------------------
void AnimationClip::SetPlaybackRate(float newRate)
{
	m_localClock.SetTimeDilation(newRate);
}

//--------------------------------------------------------------------------------------------
void AnimationClip::SetRootTranslationDisabled(bool enabled)
{
	m_disableRootTranslation = enabled;
}

//--------------------------------------------------------------------------------------------
void AnimationClip::ReduceSamplingRate(float newFramesPerSecond)
{
	//this function is for compression and we can't recover lost frames
	//dev console warning and out early
	if (newFramesPerSecond > m_framesPerSecond)
	{
		g_theConsole->AddLine(DevConsole::WARNING, Stringf("Tried to expand sampling rate of clip %s", m_name.c_str()));
		return;
	}

	//create new set of keyframes for this animation based on new frames per second
	std::vector<AnimationSample> newSamples;
	float timeStep = 1.f / newFramesPerSecond;
	float totalTime = 0.f;
	while (totalTime <= m_duration)
	{
		newSamples.push_back(EvaluateAnimationAtTime(totalTime));
		totalTime += timeStep;
	}

	m_samples.clear();
	m_samples.resize(newSamples.size());
	for (int i = 0; i < newSamples.size(); i++)
	{
		m_samples[i] = CompressedSample(newSamples[i]);
	}
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimationClip::EvaluateAnimationAtTime(float timeSeconds)
{
	m_previousFrame = m_currentFrame;
	m_currentFrame = GetKeyForTime(timeSeconds);

	if (m_previousFrame != m_currentFrame)
	{
		FireAnimEventsForFrame(m_currentFrame);
	}

	AnimationSample extractedSample(m_skeleton->GetNumJoints());

	float fractionIntoAnim = GetFractionIntoAnim(timeSeconds);

	//skeleton joint poses
	for (int i = 0; i < m_skeleton->GetNumJoints(); i++)
	{
		extractedSample.m_skeletonPose[i] = EvaluateJointPose(fractionIntoAnim, i);
	}

	//joint socket poses
	for (int i = 0; i < extractedSample.m_socketPoses.size(); i++)
	{

	}

	return extractedSample;
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimationClip::EvaluateAnimationAtNormalizedTime(float normalizedTime)
{
	float animTime = normalizedTime * m_duration;
	return EvaluateAnimationAtTime( animTime );
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimationClip::GetSampleAtKeyframe(int keyFrame) const
{
	return AnimationSample(m_samples[keyFrame]);
}

//--------------------------------------------------------------------------------------------
JointPose AnimationClip::EvaluateJointPose(float fractionIntoAnim, int jointIndex) const
{
	JointPose jointPose;
	int numSamples			= GetNumSamples();
	int keyFrame			= RoundDownToInt(fractionIntoAnim * float(numSamples));
	float keyFraction		= float(keyFrame) / float(numSamples);
	int nextKeyFrame		= keyFrame + 1;
	float nextKeyFraction	= float(nextKeyFrame) / float(numSamples);

	float interpFraction = RangeMapClamped(fractionIntoAnim, keyFraction, nextKeyFraction, 0.f, 1.f);

	if (keyFrame >= (int)numSamples - 1)
	{
		//can't interpolate to next frame if there is none
		//should have playback mode for looping/non-looping
		//looping anims should interpolate from last frame to first frame
		nextKeyFrame = 0;
		m_localOriginXY = Vec2::ZERO;
	}

	JointPose const& key1 = m_samples[keyFrame].m_compressedPose[jointIndex];
	JointPose const& key2 = m_samples[nextKeyFrame].m_compressedPose[jointIndex];

	jointPose = JointPose::InterpolatePose(key1, key2, interpFraction);

	if (jointIndex == 0 /*root*/ && m_disableRootTranslation)
	{
		if (nextKeyFrame != 0)
		{
			Vec2 translationXY(jointPose.m_translation);
			m_extractedForwardMotion = (translationXY - m_localOriginXY);
			m_localOriginXY = translationXY;
		}
		jointPose.m_translation.x = 0.f;
		jointPose.m_translation.y = 0.f;
	}

	return jointPose;
}

//--------------------------------------------------------------------------------------------
int AnimationClip::GetKeyForTime(float timeSeconds) const
{
	//play once
	float fractionIntoAnim = GetFractionIntoAnim(timeSeconds);
	int keyIndex = RoundDownToInt(fractionIntoAnim * (float)GetNumSamples());
	return keyIndex;
}

//--------------------------------------------------------------------------------------------
void AnimationClip::AddAnimationEvent(int keyframe, std::string const& name, EventCallbackFunction functionptr)
{
	//#ToDo error checking for adding same event more than once, keyframe within range, functionptr being valid etc..
	AnimationEvent newEvent;
	newEvent.m_activationFrame = keyframe;
	newEvent.m_eventFunction = functionptr;
	newEvent.m_name = name;

	SubscribeEventCallbackFunction(name, functionptr);

	m_events.emplace_back(newEvent);
}

//--------------------------------------------------------------------------------------------
void AnimationClip::InsertSampleAtKeyFrame(AnimationSample const& sample,int keyIndex)
{
	m_samples[keyIndex] = sample.GetCompressedSample();
}

//--------------------------------------------------------------------------------------------
float AnimationClip::GetFractionIntoAnim(float timeSeconds) const
{
	UNUSED(timeSeconds);
	return RangeMapClamped(fmodf(float(m_localClock.GetTotalTime()), m_duration), 0.f, m_duration, 0.f, 1.f);
}

//--------------------------------------------------------------------------------------------
void AnimationClip::FireAnimEventsForFrame(int frameNum)
{
	for (int i = 0; i < (int)m_events.size(); i++)
	{
		AnimationEvent const& animEvent = m_events[i];
		if (animEvent.m_activationFrame == frameNum)
		{
			FireEvent(animEvent.m_name);
		}
	}
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimationClip::ComputeBindPose(Skeleton const& skeleton)
{
	AnimationSample bindPose(skeleton.GetNumJoints());
	for (int jointIndex = 0; jointIndex < skeleton.GetNumJoints(); jointIndex++)
	{
		std::vector<Joint> const& joints = skeleton.m_joints;

		Mat44 parentInv;
		int parentIndex = joints[jointIndex].m_parentIndex;
		if (parentIndex != INVALID_JOINT_INDEX)
		{
			parentInv = joints[parentIndex].m_invBindPose;
		}
		Mat44 const& invBindPose = joints[jointIndex].m_invBindPose;
		Mat44 bindPoseMat = invBindPose.GetOrthonormalInverse();
		parentInv.Append(bindPoseMat);
		bindPose.m_skeletonPose[jointIndex].m_rotation = parentInv.GetRotation();
		bindPose.m_skeletonPose[jointIndex].m_translation = parentInv.GetTranslation3D();
	}

	return bindPose;
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimationClip::RetargetKeyframe(AnimationSample& targetSample, AnimationSample const& sourceSample, Skeleton const& targetSkeleton, Skeleton const& sourceSkeleton)
{
	int numJoints = targetSample.GetNumJointPoses();
	AnimationSample retargetedPose(numJoints);

	for (int targetIndex = 0; targetIndex < targetSkeleton.GetNumJoints(); targetIndex++)
	{
		//for now just match string..since mixamo it should work
		int sourceIndex = sourceSkeleton.FindJointIndexByName(targetSkeleton.m_joints[targetIndex].m_name.c_str());
		JointPose addedPose;
		JointPose const& targetPose = targetSample.m_skeletonPose[targetIndex];
		if (sourceIndex != INVALID_JOINT_INDEX)
		{
			JointPose const& sourcePose = sourceSample.m_skeletonPose[sourceIndex];

			addedPose.m_rotation = sourcePose.m_rotation * targetPose.m_rotation;
			addedPose.m_translation = targetPose.m_translation;

		}
		else
		{
			addedPose.m_rotation	= targetPose.m_rotation;
			addedPose.m_translation = targetPose.m_translation;
		}
		retargetedPose.m_skeletonPose[targetIndex] = addedPose;
	}

	return retargetedPose;
}
