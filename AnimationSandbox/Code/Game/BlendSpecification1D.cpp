#include "Game/BlendSpecification1D.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "ThirdParty/ImGUI/imgui.h"
#include "ThirdParty/ImGUI/implot.h"

//--------------------------------------------------------------------------------------------
BlendSpecification1D::BlendSpecification1D(XmlElement const& blendSpecElement)
{
	m_name					= ParseXmlAttribute(blendSpecElement, "name", "");
	m_meshName				= ParseXmlAttribute(blendSpecElement, "mesh", "");
	m_blendParameterName	= ParseXmlAttribute(blendSpecElement, "parameterName", "");
	m_minValue				= ParseXmlAttribute(blendSpecElement, "minVal", m_minValue);
	m_maxValue				= ParseXmlAttribute(blendSpecElement, "maxVal", m_maxValue);
	m_defaultValue			= m_minValue;

	XmlElement const* animElement = blendSpecElement.FirstChildElement();
	while (animElement)
	{
		std::string animName = ParseXmlAttribute(*animElement, "filePath", "");
		float blendPosition = ParseXmlAttribute(*animElement, "mappedVal", 0.f);
		bool syncFlag		= ParseXmlAttribute(*animElement, "synced", false);
		m_anims.push_back(animName);
		m_blendPositions.push_back(blendPosition);
		m_syncFlags.push_back(syncFlag);
		animElement = animElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
char const* BlendSpecification1D::GetBlendName() const
{
	return m_blendParameterName.c_str();
}

//--------------------------------------------------------------------------------------------
float BlendSpecification1D::GetMin()
{
	return m_minValue;
}

//--------------------------------------------------------------------------------------------
float BlendSpecification1D::GetMax()
{
	return m_maxValue;
}

//--------------------------------------------------------------------------------------------
void BlendSpecification1D::LoadBlendSpecifications(char const* filePath)
{
	XmlDocument doc;
	doc.LoadFile(filePath);

	XmlElement const* rootElement = doc.FirstChildElement();
	XmlElement const* specElement = rootElement->FirstChildElement();

	while (specElement)
	{
		BlendSpecification1D blendSpecification(*specElement);
		s_blendSpecs.push_back(blendSpecification);
		specElement = specElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
void BlendSpecification1D::Get1DBlendSpecsForMesh(std::vector<BlendSpecification1D*>& outBlendSpecs, HashedCaseInsensitiveString meshName)
{
	outBlendSpecs.clear();
	for (size_t i = 0; i < s_blendSpecs.size(); i++)
	{
		BlendSpecification1D* blendSpec = &s_blendSpecs[i];
		if (blendSpec->m_meshName == meshName)
		{
			outBlendSpecs.push_back(blendSpec);
		}
	}
}

//--------------------------------------------------------------------------------------------
BlendSpecification1D* BlendSpecification1D::FindSpec(HashedCaseInsensitiveString specName)
{
	for (size_t i = 0; i < s_blendSpecs.size(); i++)
	{
		BlendSpecification1D* blendSpec = &s_blendSpecs[i];
		if (blendSpec->m_name == specName)
		{
			return blendSpec;
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
void BlendSpecification1D::SyncClips(std::vector<AnimationClip*>& clips, float blendParameter)
{
	//find clip samples adjacent to the blend factor
	int sampleIndex1 = 0;
	int sampleIndex2 = 0;
	float blendFraction = 0.f;
	//for now assumes that blend posisions are in order of increasing magnitude
	for (int i = 1; i < (int)m_blendPositions.size(); i++)
	{
		if (m_blendPositions[i] >= blendParameter)
		{
			sampleIndex1 = i - 1;
			sampleIndex2 = i;

			blendFraction = (blendParameter - m_blendPositions[i - 1]) / (m_blendPositions[i] - m_blendPositions[i - 1]);

			break;
		}
	}

	float blendDuration = Interpolate(clips[sampleIndex1]->GetDuration(), clips[sampleIndex2]->GetDuration(), blendFraction);

	for (int i = 0; i < clips.size(); i++)
	{
		clips[i]->SetPlaybackRate( clips[i]->GetDuration() / blendDuration );
	}

	//debug visualize
	ImGui::Begin("1D Blend Visualization");
	std::vector<float> zeroes(m_blendPositions.size(), 0.f);
	if (ImPlot::BeginPlot("1D Blend Space"))
	{
		ImPlot::SetupAxes(GetBlendName(), "", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_NoDecorations);
		ImPlot::PlotScatter("Blend Positions", m_blendPositions.data(), zeroes.data(), (int)m_blendPositions.size());
		ImPlot::PlotScatter("BlendParameter", &blendParameter, &zeroes[0], 1);
		std::string weightText1 = Stringf("%s %.2f", GetSimplifiedAnimName(clips[sampleIndex1]->GetName()).c_str(), 1.f - blendFraction);
		std::string weightText2 = Stringf("%s %.2f", GetSimplifiedAnimName(clips[sampleIndex2]->GetName()).c_str(), blendFraction);
		ImPlot::PlotText(weightText1.c_str(), blendParameter, -0.0025);
		ImPlot::PlotText(weightText2.c_str(), blendParameter, -0.005);
		ImPlot::EndPlot();
	}
	ImGui::End();
}

//--------------------------------------------------------------------------------------------
std::vector<BlendSpecification1D> BlendSpecification1D::s_blendSpecs;
