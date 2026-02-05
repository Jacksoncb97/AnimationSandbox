#include "Game/AnimViewer.hpp"
#include "Game/Game.hpp"
#include "Game/ViewerConfig.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Animation/AnimResourceManager.hpp"
#include "Engine/Animation/FbxImportUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "ThirdParty/ImGUI/imgui.h"

//--------------------------------------------------------------------------------------------
AnimViewer::AnimViewer()
{
	m_skinningBuffer = g_theRenderer->CreateConstantBuffer(sizeof(SkinConstants));
	m_debugBuffer = g_theRenderer->CreateConstantBuffer(sizeof(DebugConstants));
	m_skinningShader = g_theRenderer->CreateOrGetShader("Data/Shaders/DefaultSkinned");
	AddVertsForSphere3D(m_ikTargetVerts, Vec3::ZERO, IK_TARGET_COSMETIC_RADIUS, 4,4, IK_TARGET_COLOR);
	g_theEventSystem->SubscribeMethodCallback("changeConfig", *this, &AnimViewer::ChangeConfig);
	m_ikAlphaStopwatch.Start(IK_EASE_TIME);
}

//--------------------------------------------------------------------------------------------
AnimViewer::~AnimViewer()
{
	delete m_skinningBuffer;
	delete m_debugBuffer;

	for (int i = 0; i < (int)m_loadedClips.size(); i++)
	{
		delete m_loadedClips[i];
		m_loadedClips[i] = nullptr;
	}

	g_theEventSystem->UnsubscribeAllMethodsForObject(*this);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::LoadResources(char const* dataFile)
{
	XmlDocument doc;
	doc.LoadFile(dataFile);
	XmlElement const* rootElement = doc.RootElement();

	//import meshes
	XmlElement const* meshesElement = rootElement->FirstChildElement("Meshes");
	if (meshesElement)
	{
		ParseMeshes(meshesElement);
	}

	XmlElement const* animsElement = rootElement->FirstChildElement("Animations");
	if (animsElement)
	{
		ParseAnims(animsElement);
	}

	XmlElement const* additiveElement = rootElement->FirstChildElement("AdditiveAnims");
	if (additiveElement)
	{
		ParseAdditiveAnims(additiveElement);
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Update(float deltaSeconds)
{
	ViewerConfig::UpdateConfigSelect(); 
	UpdateByInput(deltaSeconds);
	UpdateTransitions(deltaSeconds);
	UpdateCurrentAnimation(deltaSeconds);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Render() const
{
	RenderMesh();
	RenderIKTarget();
	RenderSkeleton();
}

//--------------------------------------------------------------------------------------------
bool AnimViewer::ChangeConfig(EventArgs& args)
{
	std::string configName = args.GetValue("configName", "");
	LoadConfig(configName.c_str());
	return true;
}

//--------------------------------------------------------------------------------------------
void AnimViewer::LoadConfig(char const* configName)
{
	ViewerConfig* config = ViewerConfig::FindConfig(configName);
	SetCurrentMesh(config->m_meshName.c_str());

	int clipIndex = GetIndexForClipName(config->m_baseClipName.c_str());
	if (clipIndex != INVALID_ANIMATION_INDEX)
	{
		m_currentClipIndex = clipIndex;
	}

	m_enableRootMotion = config->m_enableRootMotion;
	ApplyRootMotionOptionToAnims();

	m_enable1DBlending = config->m_enable1DBlendSpec;
	if (m_enable1DBlending)
	{
		HashedCaseInsensitiveString& blendSpec1D = config->m_blendSpec1D;
		Set1DBlendSpec(blendSpec1D.c_str());
	}

	m_enable2DBlending = config->m_enable2DBlendSpec;
	if (m_enable2DBlending)
	{
		HashedCaseInsensitiveString& blendSpec2D = config->m_blendSpec2D;
		Set2DBlendSpec(blendSpec2D.c_str());
	}

	m_enablePartialBlending = config->m_enablePartialBlending;
	if (m_enablePartialBlending)
	{
		HashedCaseInsensitiveString& partialClip = config->m_partialClipName;
		m_partialBlendClip = GetIndexForClipName(partialClip.c_str());
		m_partialBlendJoint = config->m_partialJoint;
	}

	m_enableAdditiveBlending = config->m_enableAdditiveBlending;
	if (m_enableAdditiveBlending)
	{
		HashedCaseInsensitiveString& additiveClip = config->m_additiveClipName;
		m_additiveBlendClip = GetIndexForClipName(additiveClip.c_str());
	}

	m_enableIK = config->m_enableIK;
	if (m_enableIK)
	{
		m_renderIKTarget = true;
		m_IkJointIndex = config->m_ikJoint;
	}

	ResetAnimations();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ResetAllOptions()
{
	m_enable1DBlending = false;
	m_enable2DBlending = false;
	m_enablePartialBlending = false; 
	m_enableAdditiveBlending = false;
	m_current1DBlendSpec = nullptr;
	m_current2DBlendSpec = nullptr;
	m_enableIK = false;
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ParseMeshes(XmlElement const* meshesElement)
{
	XmlElement const* meshElement = meshesElement->FirstChildElement();
	while (meshElement)
	{
		std::string filePath = ParseXmlAttribute(*meshElement, "filePath", "");
		Skeleton* skeleton = ImportSkeleton(filePath.c_str());
		ImportMesh(filePath.c_str(), skeleton);
		meshElement = meshElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ParseAnims(XmlElement const* animsElement)
{
	XmlElement const* animElement = animsElement->FirstChildElement();
	while (animElement)
	{
		std::string filePath = ParseXmlAttribute(*animElement, "filePath", "");
		std::string meshName = ParseXmlAttribute(*animElement, "mesh", "");

		SkeletalMesh* mesh = GetMeshForName(meshName.c_str());
		ImportAnimations(filePath.c_str(), mesh->GetSkeleton());
		animElement = animElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ParseAdditiveAnims(XmlElement const* additiveAnimsElement)
{
	XmlElement const* additiveElement = additiveAnimsElement->FirstChildElement();
	while (additiveElement)
	{
		std::string sourceClipName = ParseXmlAttribute(*additiveElement, "source", "");
		std::string referenceName = ParseXmlAttribute(*additiveElement, "reference", "");
		std::string clipName = ParseXmlAttribute(*additiveElement, "name", "");

		AnimationClip* sourceClip = GetClipForName(sourceClipName.c_str());
		AnimationClip* refClip = GetClipForName(referenceName.c_str());

		AnimationClip* differenceClip = AnimationClip::CalculateDifferenceClip(*sourceClip, *refClip, clipName.c_str());
		m_loadedClips.push_back(differenceClip);
		additiveElement = additiveElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimViewer::EvaulateCurrent1DBlendSpec(float currentTime)
{
	m_current1DBlendSpec->SyncClips(m_clipsToBlend1D, m_blendParameter1D);

	std::vector<AnimationSample> extractedSamples;
	for (int i = 0; i < (int)m_clipsToBlend1D.size(); i++)
	{
		AnimationClip* clip = m_clipsToBlend1D[i];
		extractedSamples.push_back(clip->EvaluateAnimationAtTime(currentTime));
	}

	return BlendPoses1D(extractedSamples, m_current1DBlendSpec->m_blendPositions, m_blendParameter1D);
}

//--------------------------------------------------------------------------------------------
AnimationSample AnimViewer::EvaluateCurrent2DBlendSpec(float currentTime)
{
	m_current2DBlendSpec->SyncClips(m_clipsToBlend2D, m_blendParameter2D);

	std::vector<AnimationSample> extractedSamples;
	for (int i = 0; i < (int)m_clipsToBlend2D.size(); i++)
	{
		AnimationClip* clip = m_clipsToBlend2D[i];
		extractedSamples.push_back(clip->EvaluateAnimationAtTime(currentTime));
	}

	return BlendPoses2D(extractedSamples, m_current2DBlendSpec->m_blendPositions, m_blendParameter2D);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateByInput(float deltaSeconds)
{
	ImGui::Begin("Details");

	UpdateFPSText(deltaSeconds);

	UpdateControlsText();

	if (ImGui::CollapsingHeader("Viewer Options", ImGuiTreeNodeFlags_DefaultOpen))
	{
		UpdateViewerOptions();
	}

	if (ImGui::CollapsingHeader("Playback Options", ImGuiTreeNodeFlags_DefaultOpen))
	{
		UpdatePlaybackOptions();
	}

	if (ImGui::CollapsingHeader("Rendering Options", ImGuiTreeNodeFlags_DefaultOpen))
	{
		UpdateRenderingOptions();
	}

	if (ImGui::CollapsingHeader("Blending Options", ImGuiTreeNodeFlags_DefaultOpen))
	{
		UpdateBlendingOptions();
	}

	if (ImGui::CollapsingHeader("Inverse Kinematics Options", ImGuiTreeNodeFlags_DefaultOpen))
	{
		UpdateIKOptions();
	}

	ImGui::Separator();
	if (ImGui::Button("Import"))
	{
		ImGui::OpenPopup("Import Fbx File");
	}

	UpdateImportDataPopup();

	ImGui::End();

	UpdateIKPosition(deltaSeconds);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateFPSText(float deltaSeconds)
{
	std::string fpsText = Stringf("FPS: %.2f | Time: %.2f ms | Scale: %.2f",
		1.f / deltaSeconds, deltaSeconds * 1000.f, g_theGame->m_clock.GetTimeDilation());
	ImGui::Text(fpsText.c_str());
	ImGui::Separator();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateTransitions(float deltaSeconds)
{
	UNUSED(deltaSeconds);
	if (m_enableIK)
	{
		if (!m_ikAlphaStopwatch.HasDurationElapsed())
		{
			m_ikAlphaStopwatch.CheckDurationElapsedAndDecrement();
		}
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateImportDataPopup()
{
	static bool importAnimations = false;
	static bool importSkeleton = false;
	static bool importMesh = false;

	static char filePath[255] = "";
	static Skeleton* skeletonToUse = nullptr;

	if (ImGui::BeginPopupModal("Import Fbx File"))
	{
		ImGui::InputText("File Path", filePath, 255);
		ImGui::Checkbox("Import Animations", &importAnimations);
		ImGui::Checkbox("Import skeleton",&importSkeleton);
		ImGui::Checkbox("Import mesh",&importMesh);

		if (ImGui::Button("Cancel"))
		{
			ImGui::CloseCurrentPopup();
		}

		ImGui::SameLine();

		if (ImGui::Button("Confirm"))
		{
			//import skeleton and add to list
			if (importSkeleton)
			{
				skeletonToUse = ImportSkeleton(filePath);
			}

			//import mesh and add to list
			if (importMesh)
			{
				ImportMesh(filePath, skeletonToUse);
			}

			//import animations from the filepath
			if(importAnimations)
			{
				ImportAnimations(filePath, skeletonToUse);
			}

			importAnimations = false;
			importSkeleton = false;
			importMesh = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateViewerOptions()
{
	UpdateMeshDropdown();
	UpdateAnimationClipDropdown("Animation Select", m_currentClipIndex);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateMeshDropdown()
{
	static char const* currentName = GetNameForCurrentMesh();
	currentName = GetNameForCurrentMesh();
	if (ImGui::BeginCombo("Current Mesh", currentName))
	{
		for (size_t i = 0; i < m_meshes.size(); i++)
		{
			SkeletalMesh* mesh = m_meshes[i];
			bool is_selected = (mesh == GetMeshForName(currentName));
			if (ImGui::Selectable(mesh->GetName(), is_selected))
			{
				currentName = mesh->GetName();
				SetCurrentMesh(currentName);
			}

			if (is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateAnimationClipDropdown( char const* name, int& clipIndex)
{
	char const* currentClipName = m_clipsForCurrentSkeleton[clipIndex]->GetName().c_str();
	if (ImGui::BeginCombo(name, currentClipName))
	{
		for (size_t i = 0; i < m_clipsForCurrentSkeleton.size(); i++)
		{
			AnimationClip* clip = m_clipsForCurrentSkeleton[i];
			bool is_selected = (i == clipIndex);
			if (ImGui::Selectable(clip->GetName().c_str(), is_selected))
			{
				clipIndex = int(i);
			}

			if (is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdatePlaybackOptions()
{
	ImGui::SliderFloat("Playback Rate", &m_playbackRate, MIN_PLAYBACK_RATE, MAX_PLAYBACK_RATE, "%.2f");
	bool enableRootMotion = m_enableRootMotion;
	ImGui::Checkbox("Enable Root Motion", &m_enableRootMotion);

	if (enableRootMotion != m_enableRootMotion)
	{
		ApplyRootMotionOptionToAnims();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ApplyRootMotionOptionToAnims()
{
	for (int i = 0; i < (int)m_loadedClips.size(); i++)
	{
		m_loadedClips[i]->SetRootTranslationDisabled(!m_enableRootMotion);
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateRenderingOptions()
{
	ImGui::Checkbox("Render Mesh", &m_renderMesh);
	ImGui::SameLine();
	ImGui::Checkbox("Skip Skinning", &m_skipSkinning);

	ImGui::Checkbox("Render Skeleton", &m_renderSkeleton);
	ImGui::SameLine();
	ImGui::Checkbox("X-Ray", &m_xraySkeleton);

	ImGui::Checkbox("Render IK Target", &m_renderIKTarget);

	ImGui::Checkbox("Enable Debug Rendering", &m_enableDebugRender);

	m_debugConstants.enabledFlag = int(m_enableDebugRender);

	if (m_enableDebugRender)
	{
		UpdateJointSelectDropdown("Debug Joint", m_debugConstants.jointIndex);
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateIKOptions()
{
	bool ikEnabled = m_enableIK;
	ImGui::Checkbox("Enable Inverse Kinematics", &m_enableIK);

	if (ikEnabled != m_enableIK && m_enableIK)
	{
		m_ikAlphaStopwatch.Restart();
	}

	if (m_enableIK)
	{
		ImGui::Checkbox("Use Two Joint Solver", &m_twoJointSolver);
		UpdateJointSelectDropdown("IK Joint", m_IkJointIndex);
	}

	ImGui::Checkbox("Enable look-at", &m_enableLookAt);

	if (m_enableLookAt)
	{
		UpdateJointSelectDropdown("Look-at joint", m_lookAtJoint);
	}

	ImGui::InputInt("Chain Length", &m_chainLength);
	ImGui::InputInt("Max FABRIK iterations", &m_maxFABRIKIterations);
	ImGui::InputFloat("FABRIK distance threshold", &m_distFABRIKThreshold, 0.f, 0.f, "%.8f");
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateBlendingOptions()
{
	//1D blending options
	Update1DBlendingOptions();

	ImGui::Separator();

	//2D blending options
	Update2DBlendingOptions();

	ImGui::Separator();

	//partial blending options
	UpdatePartialBlendingOptions();

	ImGui::Separator();

	//additive blending options
	UpdateAdditiveBlendingOptions();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdatePartialBlendingOptions()
{
	ImGui::Checkbox("Enable Partial Blending", &m_enablePartialBlending);
	if (m_enablePartialBlending)
	{
		UpdateAnimationClipDropdown("Partial Blend Clip", m_partialBlendClip);
		UpdateJointSelectDropdown("Partial Blend Joint", m_partialBlendJoint);
		ImGui::SliderFloat("Blend Mask Start Weight", &m_blendMaskStartWeight, 0.f, 1.f);
		ImGui::SliderFloat("Blend Mask Weight Step", &m_weightStep, 0.f, 1.f);

		ComputeBlendMask();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateAdditiveBlendingOptions()
{
	ImGui::Checkbox("Enable addtive blending", &m_enableAdditiveBlending);

	if (m_enableAdditiveBlending)
	{
		UpdateAnimationClipDropdown("Additive Blend Clip", m_additiveBlendClip);
	}

	static char animName[255] = "";
	if (ImGui::Button("Create Difference Clip"))
	{
		ImGui::OpenPopup("Difference Clip");
	}

	if (ImGui::BeginPopupModal("Difference Clip"))
	{
		UpdateAnimationClipDropdown("Reference Clip", m_referenceClip);
		UpdateAnimationClipDropdown("Source Clip", m_sourceClip);
		ImGui::InputText("Clip Name", animName, 255);

		if (ImGui::Button("Cancel"))
		{
			ImGui::CloseCurrentPopup();
		}

		ImGui::SameLine();

		if (ImGui::Button("Confirm"))
		{
			m_loadedClips.push_back(AnimationClip::CalculateDifferenceClip(*m_clipsForCurrentSkeleton[m_sourceClip], *m_clipsForCurrentSkeleton[m_referenceClip], animName));
			SetClipsForCurrentMesh();
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Update1DBlendingOptions()
{
	if (ImGui::Checkbox("Enable 1D Blending", &m_enable1DBlending))
	{
		ResetAnimations();
	}

	if (m_enable1DBlending)
	{
		//blend spec selection
		HashedCaseInsensitiveString currentSpecName = GetNameForCurrent1DBlendSpec();
		if (ImGui::BeginCombo("1D Blend Specification", currentSpecName.c_str()))
		{
			for (size_t i = 0; i < m_current1DBlendSpecs.size(); i++)
			{
				BlendSpecification1D* spec = m_current1DBlendSpecs[i];
				bool is_selected = (spec == m_current1DBlendSpec);
				if (ImGui::Selectable(spec->m_name.c_str(), is_selected))
				{
					Set1DBlendSpec(spec->m_name.c_str());
				}

				if (is_selected)
					ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}
		if (m_current1DBlendSpec)
		{
			//blend parameter control
			ImGui::SliderFloat(m_current1DBlendSpec->GetBlendName(), &m_blendParameter1D, m_current1DBlendSpec->GetMin(), m_current1DBlendSpec->GetMax(), "%.2f");
		}
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Update2DBlendingOptions()
{
	if (ImGui::Checkbox("Enable 2D Blending", &m_enable2DBlending))
	{
		ResetAnimations();
	}

	if (m_enable2DBlending)
	{
		//blend spec selection
		HashedCaseInsensitiveString currentSpecName = GetNameForCurrent2DBlendSpec();
		if (ImGui::BeginCombo("2D Blend Specification", currentSpecName.c_str()))
		{
			for (size_t i = 0; i < m_current2DBlendSpecs.size(); i++)
			{
				BlendSpecification2D* spec = m_current2DBlendSpecs[i];
				bool is_selected = (spec == m_current2DBlendSpec);
				if (ImGui::Selectable(spec->m_name.c_str(), is_selected))
				{
					Set2DBlendSpec(spec->m_name.c_str());
				}

				if (is_selected)
					ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}
		if (m_current2DBlendSpec)
		{
			//blend parameter control
			ImGui::SliderFloat(m_current2DBlendSpec->GetParam1Name(), &m_blendParameter2D.x, m_current2DBlendSpec->GetParam1Min(), m_current2DBlendSpec->GetParam1Max(), "%.2f");
			ImGui::SliderFloat(m_current2DBlendSpec->GetParam2Name(), &m_blendParameter2D.y, m_current2DBlendSpec->GetParam2Min(), m_current2DBlendSpec->GetParam2Max(), "%.2f");
		}
	}

}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateControlsText()
{
	if (ImGui::CollapsingHeader("Controls"))
	{
		ImGui::Text("~ - toggle dev console");
		ImGui::Text("M - change to free mouse mode");
		ImGui::Text("V - change to 'view' (locked mouse) mode");
		ImGui::Text("O - change to Orbit Camera mode");
		ImGui::Text("R - reset orbit camera");
		ImGui::Text("F - change to FreeFly Camera mode");
		ImGui::Text("WASD - move camera Horizontally ('view mode' only)");
		ImGui::Text("Q/E - move camera Up/down ('view mode' only)");
		ImGui::Text("Mouse movement - control camera yaw/pitch");
		ImGui::Text("Mouse scroll wheel - zoom in/out (orbit mode)");
		ImGui::Text("IJKL - move IK target position horizontally");
		ImGui::Text("U/O - move IK target position vertically");
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateIKPosition(float deltaSeconds)
{
	if (g_theInputSystem->IsKeyDown('I'))
	{
		m_targetPosition.x -= deltaSeconds * IK_MOVE_SPEED;
	}

	if (g_theInputSystem->IsKeyDown('K'))
	{
		m_targetPosition.x += deltaSeconds * IK_MOVE_SPEED;
	}

	if (g_theInputSystem->IsKeyDown('J'))
	{
		m_targetPosition.y -= deltaSeconds * IK_MOVE_SPEED;
	}

	if (g_theInputSystem->IsKeyDown('L'))
	{
		m_targetPosition.y += deltaSeconds * IK_MOVE_SPEED;
	}

	if (g_theInputSystem->IsKeyDown('U'))
	{
		m_targetPosition.z += deltaSeconds * IK_MOVE_SPEED;
	}

	if (g_theInputSystem->IsKeyDown('O'))
	{
		m_targetPosition.z -= deltaSeconds * IK_MOVE_SPEED;
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateCurrentAnimation(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	if (m_currentClipIndex == INVALID_ANIMATION_INDEX)
		return;

	AnimationClip* currentClip = m_clipsForCurrentSkeleton[m_currentClipIndex];
	currentClip->SetPlaybackRate(m_playbackRate);
	float currentTime = (float)g_theGame->m_clock.GetTotalTime();

	//extract "local" pose at this time for the current playing clip
	AnimationSample clipSample;
	
	if (m_enable1DBlending && m_current1DBlendSpec)
	{
		clipSample = EvaulateCurrent1DBlendSpec(currentTime);
	}
	else if (m_enable2DBlending && m_current2DBlendSpec)
	{
		clipSample = EvaluateCurrent2DBlendSpec(currentTime);
	}
	else
	{
		clipSample = currentClip->EvaluateAnimationAtTime(currentTime);
	}

	if (m_enablePartialBlending)
	{
		AnimationSample partialSample = m_clipsForCurrentSkeleton[m_partialBlendClip]->EvaluateAnimationAtTime(currentTime);

		clipSample = BlendPosesPartial(clipSample, partialSample, m_blendMask);
	}

	if (m_enableAdditiveBlending)
	{
		AnimationSample additiveSample = m_clipsForCurrentSkeleton[m_additiveBlendClip]->EvaluateAnimationAtTime(currentTime);
		clipSample = BlendPosesAdditive(clipSample, additiveSample);
	}

	//calculate model joint transforms based on the local pose
	ModelPose modelPose = CalculateModelJointTransforms(clipSample, *m_currentMesh->GetSkeleton());

	if (m_enableIK)
	{
		if (m_twoJointSolver)
		{
			TwoJointIK(m_currentMesh->GetSkeleton()->GetNameForJoint(m_IkJointIndex), *m_currentMesh->GetSkeleton(), clipSample, modelPose, m_targetPosition);
		}
		else
		{
			float alpha = SmoothStop3(m_ikAlphaStopwatch.GetElapsedFraction());
			SolveIK_FABRIK(m_currentMesh->GetSkeleton()->GetNameForJoint(m_IkJointIndex), *currentClip->GetSkeleton(), clipSample, modelPose, m_targetPosition, m_chainLength, m_distFABRIKThreshold, m_maxFABRIKIterations, alpha);
		}

		modelPose = CalculateModelJointTransforms(clipSample, *m_currentMesh->GetSkeleton());
	}

	if (m_enableLookAt)
	{
		ApplyLookAtOnJoint(m_currentMesh->GetSkeleton()->GetNameForJoint(m_lookAtJoint), *m_currentMesh->GetSkeleton(), clipSample, modelPose, m_targetPosition, m_basis);
	}

	if (m_skipSkinning)
	{
		ClearSkinningPallete();
	}
	else
	{
		GenerateSkinningPallete(modelPose, *m_currentMesh->GetSkeleton(), m_skinningPallete.m_matrixPallette);
	}

	m_skeletonVerts.clear();
	AddVertsForPosedSkeleton(m_skeletonVerts, *m_currentMesh->GetSkeleton(), modelPose);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ComputeBlendMask()
{
	Skeleton const* currentSkeleton = m_currentMesh->GetSkeleton();
	m_blendMask.clear();
	m_blendMask.resize(currentSkeleton->GetNumJoints());

	float weight = m_blendMaskStartWeight;
	for (int i = 0; i < currentSkeleton->GetNumJoints(); i++)
	{
		if (currentSkeleton->IsJointAChildOf(i, m_partialBlendJoint, true))
		{
			m_blendMask[i] = weight;
			weight += m_weightStep;
			weight = Clamp(weight, 0.f, 1.f);
		}
		else
		{
			m_blendMask[i] = 0.f;
		}
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::UpdateJointSelectDropdown(char const* name, int& jointIndex)
{
	if (!m_currentMesh)
		return;

	Skeleton const* currentSkeleton = m_currentMesh->GetSkeleton();
	if (ImGui::BeginCombo(name, currentSkeleton->GetNameForJoint(jointIndex)))
	{
		for (int i = 0; i < currentSkeleton->GetNumJoints(); i++)
		{
			char const* jointName = currentSkeleton->GetNameForJoint(i);
			bool is_selected = (i == jointIndex);
			std::string displayName = Stringf("%i ", i);
			displayName += jointName;
			if (ImGui::Selectable(displayName.c_str(), is_selected))
			{
				jointIndex = i;
			}

			if (is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::SetCurrentMesh(char const* meshName)
{
	SkeletalMesh* mesh = GetMeshForName(meshName);
	if (!mesh)
	{
		g_theConsole->SetMode(DevConsoleMode::OPEN_FULL);
		g_theConsole->AddLine(DevConsole::WARNING, "Tried to set current mesh to a mesh that does no exist or is not loaded.");
	}
	m_currentMesh = mesh;
	SetClipsForCurrentMesh();
	Set1DBlendSpecsForCurrentMesh();
	Set2DBlendSpecsForCurrentMesh();
	ResetAllOptions();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::SetClipsForCurrentMesh()
{
	m_clipsForCurrentSkeleton.clear();
	for (size_t i = 0; i < m_loadedClips.size(); i++)
	{
		AnimationClip* clip = m_loadedClips[i];
		//set clips for current skeleton
		if (clip->GetSkeleton() == m_currentMesh->GetSkeleton())
		{
			m_clipsForCurrentSkeleton.push_back(clip);
		}
	}

	if (m_clipsForCurrentSkeleton.size() != 0)
	{
		m_currentClipIndex = 0;
	}
	else
	{
		m_currentClipIndex = INVALID_ANIMATION_INDEX;
		ClearSkinningPallete();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Set1DBlendSpecsForCurrentMesh()
{
	BlendSpecification1D::Get1DBlendSpecsForMesh(m_current1DBlendSpecs, m_currentMesh->GetName());
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Set2DBlendSpecsForCurrentMesh()
{
	BlendSpecification2D::Get2DBlendSpecsForMesh(m_current2DBlendSpecs, m_currentMesh->GetName());
}

//--------------------------------------------------------------------------------------------
void AnimViewer::SetClipsForCurrent1DBlendSpec()
{
	m_clipsToBlend1D.clear();
	std::vector<HashedCaseInsensitiveString> const& animNames = m_current1DBlendSpec->m_anims;
	float syncDuration = 0.f;
	for (int i = 0; i < animNames.size(); i++)
	{
		AnimationClip* clip = GetClipForName(animNames[i].c_str());
		if (i == 0)
		{
			syncDuration = clip->GetDuration();
		}

		clip->SetPlaybackRate(clip->GetDuration() / syncDuration);
		m_clipsToBlend1D.push_back(clip);
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::SetClipsForCurrent2DBlendSpec()
{
	m_clipsToBlend2D.clear();
	std::vector<HashedCaseInsensitiveString> const& animNames = m_current2DBlendSpec->m_anims;
	//#Todo syncing clips
	for (int i = 0; i < animNames.size(); i++)
	{
		AnimationClip* clip = GetClipForName(animNames[i].c_str());
		m_clipsToBlend2D.push_back(clip);
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Set1DBlendSpec(char const* blendSpecName)
{
	m_current1DBlendSpec = BlendSpecification1D::FindSpec(blendSpecName);
	m_blendParameter1D = m_current1DBlendSpec->m_defaultValue;
	SetClipsForCurrent1DBlendSpec();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::Set2DBlendSpec(char const* blendSpecName)
{
	m_current2DBlendSpec = BlendSpecification2D::FindSpec(blendSpecName);
	m_blendParameter2D = m_current2DBlendSpec->m_defaultValue;
	SetClipsForCurrent2DBlendSpec();
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ClearSkinningPallete()
{
	for (int i = 0; i < MAX_NUM_BONES; i++)
	{
		m_skinningPallete.m_matrixPallette[i] = Mat44();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ImportMesh(char const* fileName, Skeleton const* skeletonToUse)
{
	SkeletalMesh* mesh = g_animResources->CreateOrGetSkeletalMesh(fileName, skeletonToUse->GetName());
	if (!IsMeshLoaded(mesh->GetName()))
	{
		//create vbo and ibo because it's the first time bringing this mesh in
		mesh->m_meshVBO = g_theRenderer->CreateVertexBuffer(mesh->GetNumVerts(), sizeof(Vertex_Skinned));
		mesh->m_meshIBO = g_theRenderer->CreateIndexBuffer(mesh->m_indices.size());

		g_theRenderer->CopyCPUToGPU(mesh->m_verts.data(), mesh->GetNumVerts(), mesh->m_meshVBO);
		g_theRenderer->CopyCPUToGPU(mesh->m_indices.data(), mesh->m_indices.size(), mesh->m_meshIBO);

		m_meshes.push_back(mesh);
	}
	SetCurrentMesh(mesh->GetName());
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ImportAnimations(char const* fileName, Skeleton const* skeletonToUse)
{
	bool success = ImportAnimationClips(fileName, m_loadedClips, *skeletonToUse);
	//#ToDo error checking
	if (!success)
	{
		g_theConsole->SetMode(DevConsoleMode::OPEN_FULL);
		g_theConsole->AddLine(DevConsole::ERROR, Stringf("Failed to import animations from file: %s", fileName));
	}
	else
	{
		SetClipsForCurrentMesh();
	}
}

//--------------------------------------------------------------------------------------------
Skeleton* AnimViewer::ImportSkeleton(char const* fileName)
{
	Skeleton* skeletonToUse = g_animResources->CreateOrGetSkeleton(fileName);
	if (!IsSkeletonLoaded(skeletonToUse->GetName()))
	{
		m_skeletons.push_back(skeletonToUse);
	}

	return skeletonToUse;
}

//--------------------------------------------------------------------------------------------
void AnimViewer::ResetAnimations()
{
	for (int i = 0; i < (int)m_loadedClips.size(); i++)
	{
		m_loadedClips[i]->Reset();
	}
}

//--------------------------------------------------------------------------------------------
void AnimViewer::RenderMesh() const
{
	if (!m_renderMesh)
		return;

	if (!m_currentMesh)
		return;

	g_theRenderer->SetDepthStencilState(DepthTest::LESSEQUAL, true);

	g_theRenderer->CopyCPUToGPU(&m_skinningPallete, sizeof(SkinConstants), m_skinningBuffer);
	g_theRenderer->BindConstantBuffer(SKINNED_CONSTANTS_SLOT, m_skinningBuffer);

	//only really have to do this if the data in the buffer on the CPU side changes
	//but placing here for now for simplicity
	g_theRenderer->CopyCPUToGPU(&m_debugConstants, sizeof(DebugConstants), m_debugBuffer);
	g_theRenderer->BindConstantBuffer(DEBUG_CONSTANTS_SLOT, m_debugBuffer);

	g_theRenderer->SetModelMatrix(Mat44());
	g_theRenderer->BindShader(m_skinningShader);
	g_theRenderer->BindTexture(nullptr);
	g_theRenderer->SetModelColor(Rgba8::LIGHT_GREY);
	g_theRenderer->DrawIndexedVertexBuffer(m_currentMesh->m_meshVBO, m_currentMesh->m_meshIBO);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::RenderSkeleton() const
{
	if (!m_currentMesh)
		return;

	if (!m_renderSkeleton)
		return;

	if (m_xraySkeleton)
	{
		g_theRenderer->SetDepthStencilState(DepthTest::ALWAYS, false);
	}
	else
	{
		g_theRenderer->SetDepthStencilState(DepthTest::LESSEQUAL, true);
	}

	g_theRenderer->SetModelMatrix(Mat44());
	g_theRenderer->BindShader(nullptr);
	g_theRenderer->BindTexture(nullptr);
	g_theRenderer->SetModelColor(Rgba8::WHITE);
	g_theRenderer->DrawVertexArray(m_skeletonVerts);
}

//--------------------------------------------------------------------------------------------
void AnimViewer::RenderIKTarget() const
{
	if (!m_renderIKTarget)
		return;

	g_theRenderer->SetModelMatrix(Mat44::CreateTranslation3D(m_targetPosition));
	g_theRenderer->BindShader(nullptr);
	g_theRenderer->BindTexture(nullptr);
	g_theRenderer->SetModelColor(Rgba8::WHITE);
	g_theRenderer->DrawVertexArray(m_ikTargetVerts);
}

//--------------------------------------------------------------------------------------------
bool AnimViewer::IsSkeletonLoaded(char const* skeletonName) const
{
	for (size_t i = 0; i < m_skeletons.size(); i++)
	{
		if (strcmp(m_skeletons[i]->m_name.c_str(), skeletonName) == 0)
		{
			return true;
		}
	}
	return false;
}

//--------------------------------------------------------------------------------------------
bool AnimViewer::IsMeshLoaded(char const* meshName) const
{
	for (size_t i = 0; i < m_meshes.size(); i++)
	{
		if (strcmp(m_skeletons[i]->GetName(), meshName) == 0)
		{
			return true;
		}
	}
	return false;
}

//--------------------------------------------------------------------------------------------
SkeletalMesh* AnimViewer::GetMeshForName(char const* meshName) const
{
	for (size_t i = 0; i < m_meshes.size(); i++)
	{
		if (strcmp(meshName, m_meshes[i]->GetName()) == 0)
		{
			return m_meshes[i];
		}
	}
	return nullptr;
}

//--------------------------------------------------------------------------------------------
char const* AnimViewer::GetNameForCurrentMesh() const
{
	if (!m_currentMesh)
		return "None";

	return m_currentMesh->GetName();
}

//--------------------------------------------------------------------------------------------
AnimationClip* AnimViewer::GetClipForName(char const* animName)
{
	for (size_t i = 0; i < m_loadedClips.size(); i++)
	{
		if (strcmp(animName, m_loadedClips[i]->GetName().c_str()) == 0)
		{
			return m_loadedClips[i];
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
char const* AnimViewer::GetNameForCurrentAnimation() const
{
	if (m_currentClipIndex == INVALID_ANIMATION_INDEX)
		return "None";

	return m_clipsForCurrentSkeleton[m_currentClipIndex]->GetName().c_str();
}

//--------------------------------------------------------------------------------------------
int AnimViewer::GetIndexForClipName(char const* animName)
{
	for (int i = 0; i < (int)m_clipsForCurrentSkeleton.size(); i++)
	{
		AnimationClip* clip = m_clipsForCurrentSkeleton[i];
		if (strcmp(animName, clip->GetName().c_str()) == 0)
		{
			return i;
		}
	}

	return INVALID_ANIMATION_INDEX;
}

//--------------------------------------------------------------------------------------------
HashedCaseInsensitiveString AnimViewer::GetNameForCurrent1DBlendSpec() const
{
	if (!m_current1DBlendSpec)
		return "None";

	return m_current1DBlendSpec->m_name;
}

//--------------------------------------------------------------------------------------------
HashedCaseInsensitiveString AnimViewer::GetNameForCurrent2DBlendSpec() const
{
	if (!m_current2DBlendSpec)
		return "None";

	return m_current2DBlendSpec->m_name;
}

