#pragma once
#include "Game/GameCommon.hpp"
#include "Game/BlendSpecification1D.hpp"
#include "Game/BlendSpecification2D.hpp"
#include "Engine/Animation/AnimationClip.hpp"
#include "Engine/Animation/SkeletalMesh.hpp"
#include "Engine/Animation/AnimBlendUtils.hpp"
#include "Engine/Core/Stopwatch.hpp"
#include "Engine/Core/XmlUtils.hpp"

//--------------------------------------------------------------------------------------------
class ConstantBuffer;
class Shader;
class ViewerConfig;

//--------------------------------------------------------------------------------------------
constexpr float MIN_PLAYBACK_RATE = -3.f;
constexpr float MAX_PLAYBACK_RATE = 3.f;
constexpr float IK_TARGET_COSMETIC_RADIUS = 0.05f;
constexpr float IK_MOVE_SPEED = 1.f;
constexpr float IK_EASE_TIME = 0.4f;
const Rgba8 IK_TARGET_COLOR = Rgba8(105, 84, 128, 255);
constexpr int DEBUG_CONSTANTS_SLOT = 7;
constexpr int INVALID_ANIMATION_INDEX = -1;

//--------------------------------------------------------------------------------------------
struct DebugConstants
{
	int jointIndex = 0;
	int enabledFlag = 0;
	Vec2 somePadding;
};

//--------------------------------------------------------------------------------------------
class AnimViewer
{
public:
	AnimViewer();
	~AnimViewer();

	void LoadResources(char const* dataFile);

	void Update(float deltaSeconds);
	void Render() const;

	bool ChangeConfig(EventArgs& args);

	void LoadConfig(char const* configName);
	void ResetAllOptions();

private:
	//config settings parse functions
	void ParseMeshes(XmlElement const* meshesElement);
	void ParseAnims(XmlElement const* animsElement);
	void ParseAdditiveAnims(XmlElement const* additiveAnimsElement);

	AnimationSample EvaulateCurrent1DBlendSpec(float currentTime);
	AnimationSample EvaluateCurrent2DBlendSpec(float currentTime);
	 
	//Update functions
	void UpdateByInput(float deltaSeconds);
	void UpdateFPSText(float deltaSeconds);
	void UpdateTransitions(float deltaSeconds);
	void UpdateImportDataPopup();

	void UpdateViewerOptions();
	void UpdateMeshDropdown();
	void UpdatePlaybackOptions();
	void UpdateRenderingOptions();
	void UpdateIKOptions();
	void UpdateBlendingOptions();
	void UpdatePartialBlendingOptions();
	void UpdateAdditiveBlendingOptions();
	void Update1DBlendingOptions();
	void Update2DBlendingOptions();
	void UpdateControlsText();

	void UpdateIKPosition(float deltaSeconds);
	void UpdateCurrentAnimation(float deltaSeconds);

	void ComputeBlendMask();

	//generic dropdown functions for selecting an index for clip, joint, mesh etc..
	void UpdateAnimationClipDropdown(char const* name, int& clipIndex);
	void UpdateJointSelectDropdown(char const* name, int& jointIndex);

	void SetCurrentMesh(char const* meshName);
	void SetClipsForCurrentMesh();
	void Set1DBlendSpecsForCurrentMesh();
	void Set2DBlendSpecsForCurrentMesh();
	void SetClipsForCurrent1DBlendSpec();
	void SetClipsForCurrent2DBlendSpec();
	void Set1DBlendSpec( char const* blendSpecName );
	void Set2DBlendSpec( char const* blendSpecName );
	void ClearSkinningPallete();

	void ImportMesh(char const* fileName, Skeleton const* skeletonToUse);
	void ImportAnimations(char const* fileName, Skeleton const* skeletonToUse);
	Skeleton* ImportSkeleton(char const* fileName);

	void ResetAnimations();

	//render functions
	void RenderMesh() const;
	void RenderSkeleton() const;
	void RenderIKTarget() const;

	bool IsSkeletonLoaded(char const* skeletonName) const;
	bool IsMeshLoaded( char const* meshName) const;

	SkeletalMesh* GetMeshForName( char const* meshName) const;
	char const* GetNameForCurrentMesh() const;

	AnimationClip* GetClipForName(char const* animName);
	char const* GetNameForCurrentAnimation() const;
	int			GetIndexForClipName(char const* animName);

	HashedCaseInsensitiveString GetNameForCurrent1DBlendSpec() const;
	HashedCaseInsensitiveString GetNameForCurrent2DBlendSpec() const;

	void ApplyRootMotionOptionToAnims();

private:
	SkeletalMesh* m_currentMesh = nullptr;
	int m_currentClipIndex = INVALID_ANIMATION_INDEX;

	//playback options
	float m_playbackRate = 1.f;
	bool  m_enableRootMotion = true;

	//rendering options
	bool m_renderMesh = true;
	bool m_renderSkeleton = true;
	bool m_skipSkinning = false;
	bool m_xraySkeleton = false;
	bool m_renderIKTarget = false;
	bool m_enableDebugRender = false;
	VertexArray m_skeletonVerts;

	//IK options
	bool		m_enableIK = false;
	bool		m_twoJointSolver = false;
	int			m_chainLength = 3;
	int			m_maxFABRIKIterations = 20;
	float		m_distFABRIKThreshold = 0.001f;
	int			m_IkJointIndex = 0;
	Vec3		m_targetPosition;
	bool		m_enableLookAt = false;
	LookAtBasis m_basis = LookAtBasis::K_BASIS;
	int			m_lookAtJoint = 0;
	Stopwatch	m_ikAlphaStopwatch;
	VertexArray m_ikTargetVerts;

	//blending options
	//partial
	bool	m_enablePartialBlending = false;
	int		m_partialBlendClip = 0;
	int		m_partialBlendJoint = 0;
	float	m_blendMaskStartWeight = 1.f;
	float	m_weightStep = 0.3f;
	std::vector<float> m_blendMask;

	//additive
	bool m_enableAdditiveBlending = false;
	int m_sourceClip	= 0;
	int m_referenceClip = 0;
	int m_additiveBlendClip = 0;

	//1D blending
	bool m_enable1DBlending = false;
	BlendSpecification1D* m_current1DBlendSpec = nullptr;
	std::vector<BlendSpecification1D*> m_current1DBlendSpecs;
	std::vector<AnimationClip*> m_clipsToBlend1D;
	float m_blendParameter1D = 0.f;

	//2D blending
	bool m_enable2DBlending = false;
	BlendSpecification2D* m_current2DBlendSpec = nullptr;
	std::vector<BlendSpecification2D*> m_current2DBlendSpecs;
	std::vector<AnimationClip*> m_clipsToBlend2D;
	Vec2 m_blendParameter2D;

	std::vector<AnimationClip*> m_clipsForCurrentSkeleton;

	ConstantBuffer* m_skinningBuffer = nullptr;
	ConstantBuffer* m_debugBuffer = nullptr;
	Shader*			m_skinningShader = nullptr;
	SkinConstants   m_skinningPallete;
	DebugConstants  m_debugConstants;

	std::vector<Skeleton*> m_skeletons;
	std::vector<SkeletalMesh*> m_meshes;
	std::vector<AnimationClip*> m_loadedClips;
};
