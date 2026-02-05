#include "Game/BlendSpecification2D.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "ThirdParty/ImGUI/imgui.h"
#include "ThirdParty/ImGUI/implot.h"

//--------------------------------------------------------------------------------------------
BlendSpecification2D::BlendSpecification2D(XmlElement const& blendSpecElement)
{
	m_name			= ParseXmlAttribute(blendSpecElement, "name", "");
	m_meshName		= ParseXmlAttribute(blendSpecElement, "mesh", "");
	m_defaultValue	= ParseXmlAttribute(blendSpecElement, "defaultValue", m_defaultValue);
	m_param1Range	= ParseXmlAttribute(blendSpecElement, "param1Range", m_param1Range);
	m_param1Name	= ParseXmlAttribute(blendSpecElement, "param1Name", "");
	m_param2Range	= ParseXmlAttribute(blendSpecElement, "param2Range", m_param2Range);
	m_param2Name	= ParseXmlAttribute(blendSpecElement, "param2Name", "");

	XmlElement const* animElement = blendSpecElement.FirstChildElement();
	while (animElement)
	{
		HashedCaseInsensitiveString animName = ParseXmlAttribute(*animElement, "filePath", "");
		Vec2 mappedPosition = ParseXmlAttribute(*animElement, "mappedVal", Vec2::ZERO);
		bool isSynced = ParseXmlAttribute(*animElement, "synced", false);

		m_anims.push_back(animName);
		m_blendPositions.push_back(mappedPosition);
		m_xVals.push_back(mappedPosition.x);
		m_yVals.push_back(mappedPosition.y);
		m_syncFlags.push_back(isSynced);
		animElement = animElement->NextSiblingElement();
	}

	m_triangulation = Triangulate_BowerWatson(m_blendPositions);
}

char const* BlendSpecification2D::GetParam1Name() const
{
	return m_param1Name.c_str();
}

char const* BlendSpecification2D::GetParam2Name() const
{
	return m_param2Name.c_str();
}

float BlendSpecification2D::GetParam1Min() const
{
	return m_param1Range.m_min;
}

float BlendSpecification2D::GetParam1Max() const
{
	return m_param1Range.m_max;
}

float BlendSpecification2D::GetParam2Min() const
{
	return m_param2Range.m_min;
}

float BlendSpecification2D::GetParam2Max() const
{
	return m_param2Range.m_max;
}

//--------------------------------------------------------------------------------------------
void BlendSpecification2D::SyncClips(std::vector<AnimationClip*>& clips, Vec2 blendParam)
{
	//determine triangle that we are in
	int triIndex = -1;
	for (int i = 0; i < (int)m_triangulation.size(); i++)
	{
		Triangle const& triangle = m_triangulation[i];
		if (IsPointInsideTriangle(blendParam, triangle))
		{
			triIndex = i;
			break;
		}
	}

	//if our blend parameter is outside our triangulation
	//find nearest one and use that with a clamped blendParam
	if (triIndex == -1)
	{
		float nearestDistSqrd = -1.f;
		for (int i = 0; i < (int)m_triangulation.size(); i++)
		{
			Vec2 nearestPoint = GetNearestPointOnTriangle(blendParam, m_triangulation[i]);
			float distSqFromTriangle = GetDistanceSquared2D(nearestPoint, blendParam);
			if (nearestDistSqrd > distSqFromTriangle || nearestDistSqrd == -1.f)
			{
				triIndex = i;
				nearestDistSqrd = distSqFromTriangle;
			}
		}
	}
	//clamp blend param to the triangle we are blending with
	blendParam = GetNearestPointOnTriangle(blendParam, m_triangulation[triIndex]);

	std::vector<AnimationClip*> clipsToBlend;
	clipsToBlend.resize(3);
	for (int i = 0; i < (int)clips.size(); i++)
	{
		Vec2 blendFactorForClip = m_blendPositions[i];
		if (m_triangulation[triIndex].pointA == blendFactorForClip)
		{
			clipsToBlend[0] = clips[i];
		}
		else if (m_triangulation[triIndex].pointB == blendFactorForClip)
		{
			clipsToBlend[1] = clips[i];
		}
		else if (m_triangulation[triIndex].pointC == blendFactorForClip)
		{
			clipsToBlend[2] = clips[i];
		}
	}

	Vec3 blendFactors = GetBarycentricCoordinateAtPoint(m_triangulation[triIndex].pointA, m_triangulation[triIndex].pointB, m_triangulation[triIndex].pointC, blendParam);
	float blendDuration = blendFactors.x * clipsToBlend[0]->GetDuration() + blendFactors.y * clipsToBlend[1]->GetDuration() + blendFactors.z * clipsToBlend[2]->GetDuration();

	for (int i = 0; i < (int)clips.size(); i++)
	{
		AnimationClip* clip = clips[i];
		clip->SetPlaybackRate(clip->GetDuration() / blendDuration);
	}

	ImGui::Begin("2D Blend Visualization");
	if (ImPlot::BeginPlot("2D Blend Space"))
	{
		ImPlot::SetupAxes(GetParam1Name(), GetParam2Name());
		ImPlot::PlotScatter("Blend Positions", m_xVals.data(), m_yVals.data(), (int)m_xVals.size());

		for (int i = 0; i < m_triangulation.size(); i++)
		{
			float xVals[4] = { m_triangulation[i].pointA.x, m_triangulation[i].pointB.x, m_triangulation[i].pointC.x, m_triangulation[i].pointA.x };
			float yVals[4] = { m_triangulation[i].pointA.y, m_triangulation[i].pointB.y, m_triangulation[i].pointC.y, m_triangulation[i].pointA.y };
			ImPlot::PlotLine("", xVals, yVals, 4);
		}
		ImPlot::PlotScatter("Blend Parameter", &blendParam.x, &blendParam.y, 1);
		std::string weightText1 = Stringf("%s %.2f", GetSimplifiedAnimName(clipsToBlend[0]->GetName()).c_str(), blendFactors.x);
		std::string weightText2 = Stringf("%s %.2f", GetSimplifiedAnimName(clipsToBlend[1]->GetName()).c_str(), blendFactors.y);
		std::string weightText3 = Stringf("%s %.2f", GetSimplifiedAnimName(clipsToBlend[2]->GetName()).c_str(), blendFactors.z);
		ImPlot::PlotText(weightText1.c_str(), blendParam.x, blendParam.y - 1.0);
		ImPlot::PlotText(weightText2.c_str(), blendParam.x, blendParam.y - 1.75);
		ImPlot::PlotText(weightText3.c_str(), blendParam.x, blendParam.y - 2.5);

		ImPlot::EndPlot();
	}

	ImGui::End();
}

//--------------------------------------------------------------------------------------------
BlendSpecification2D* BlendSpecification2D::FindSpec(char const* specName)
{
	for (int i = 0; i < (int)s_blendSpecs.size(); i++)
	{
		BlendSpecification2D* spec = &s_blendSpecs[i];
		if (spec->m_name == specName)
		{
			return spec;
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
void BlendSpecification2D::LoadBlendSpecifications(char const* filePath)
{
	XmlDocument doc;
	doc.LoadFile(filePath);

	XmlElement const* rootElement = doc.RootElement();
	XmlElement const* specElement = rootElement->FirstChildElement();
	while(specElement)
	{
		BlendSpecification2D newSpec(*specElement);
		s_blendSpecs.push_back(newSpec);
		specElement = specElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
void BlendSpecification2D::Get2DBlendSpecsForMesh(std::vector<BlendSpecification2D*>& outBlendSpecs, HashedCaseInsensitiveString meshName)
{
	outBlendSpecs.clear();

	for (int i = 0; i < (int)s_blendSpecs.size(); i++)
	{
		if (s_blendSpecs[i].m_meshName == meshName)
		{
			outBlendSpecs.push_back(&s_blendSpecs[i]);
		}
	}
}

//--------------------------------------------------------------------------------------------
std::vector<BlendSpecification2D> BlendSpecification2D::s_blendSpecs;

