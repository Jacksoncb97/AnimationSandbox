#pragma once
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Animation/JointPose.hpp"
#include "Engine/Animation/AnimationSample.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Math/Vec2.hpp"


//--------------------------------------------------------------------------------------------
struct Skeleton;

//--------------------------------------------------------------------------------------------
struct AnimationEvent
{
	int m_activationFrame = -1;
	std::string m_name;
	EventCallbackFunction m_eventFunction = nullptr;
};

//--------------------------------------------------------------------------------------------
class AnimationClip
{
public:
	AnimationClip() { }; //idk about this tbh
	AnimationClip(Skeleton const& skeleton, float framesPerSecond, int numSamples, float duration, char const* name);
	~AnimationClip();
	AnimationClip( AnimationClip const& copyFrom ) = delete;

	static void ImportFromFbxFile(char const* fileName, std::vector<AnimationClip*>& out_clips, Skeleton const& skeletonToUse);
	static AnimationClip* CalculateDifferenceClip(AnimationClip const& sourceClip, AnimationClip& refernceClip, char const* name);
	static AnimationClip* CreateRetargetedAnimation(AnimationClip const& sourceClip, Skeleton const& targetSkeleton, char const* name);

	int					GetNumSamples() const;
	Skeleton const*		GetSkeleton() const;
	std::string	const&	GetName() const;
	float				GetNormalizedTimeUnit( float timeSeconds ) const;
	float				GetDuration() const;
	Vec2				GetExtractedRootMotion() const;

	void				Reset();
	void				SetDuration(float duration);
	void				SetPlaybackRate(float newRate);
	void				SetRootTranslationDisabled(bool disabled);
	void				ReduceSamplingRate(float newFramesPerSecond);

	AnimationSample			EvaluateAnimationAtTime(float timeSeconds);
	AnimationSample			EvaluateAnimationAtNormalizedTime( float normalizedTime );

	int				GetKeyForTime(float timeSeconds) const;

	void			AddAnimationEvent(int keyframe, std::string const& name, EventCallbackFunction functionptr);
	void			InsertSampleAtKeyFrame(AnimationSample const& sample, int keyIndex);

private:
	JointPose		EvaluateJointPose(float fractionIntoAnim, int jointIndex) const;
	AnimationSample GetSampleAtKeyframe(int keyFrame) const;
	float			GetFractionIntoAnim(float timeSeconds) const;
	void			FireAnimEventsForFrame(int frameNum);
	static AnimationSample ComputeBindPose(Skeleton const& skeleton);
	static AnimationSample RetargetKeyframe(AnimationSample& targetPose, AnimationSample const& sourceSample, Skeleton const& targetSkeleton, Skeleton const& sourceSkeleton);

private:
	std::string		m_name;
	Skeleton const*	m_skeleton = nullptr;
	float			m_framesPerSecond = 30.f; //default 30fps
	float			m_duration = 0.f;
	Clock			m_localClock;

	//#ToDo move into some other class that keeps track of clip state
	int m_currentFrame = 0;
	int m_previousFrame = 0;

	bool m_disableRootTranslation = false;

	//array of discrete poses for this animation clip -- key frames
	std::vector<CompressedSample> m_samples;

	//Meta channels
	std::vector<AnimationEvent> m_events;
	mutable Vec2 m_extractedForwardMotion = Vec2::ZERO;
	mutable Vec2 m_localOriginXY = Vec2::ZERO;
};
