#include "Game/ViewerConfig.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "ThirdParty/ImGUI/imgui.h"

//--------------------------------------------------------------------------------------------
ViewerConfig::ViewerConfig(XmlElement const& configElement)
{
	m_name			= ParseXmlAttribute(configElement, "name", "");
	m_baseClipName = ParseXmlAttribute( configElement, "baseClip", "");
	m_meshName		= ParseXmlAttribute(configElement, "mesh", "");

	m_enableRootMotion = ParseXmlAttribute(configElement, "enableRootMotion", m_enableRootMotion);

	m_blendSpec1D		= ParseXmlAttribute(configElement, "BlendSpec1D", "");
	m_enable1DBlendSpec = ParseXmlAttribute(configElement, "enable1DBlending", m_enable1DBlendSpec);

	m_blendSpec2D		= ParseXmlAttribute(configElement, "blendSpec2D", "");
	m_enable2DBlendSpec = ParseXmlAttribute(configElement, "enable2DBlending", m_enable2DBlendSpec);

	m_enablePartialBlending = ParseXmlAttribute( configElement, "enablePartialBlending", m_enablePartialBlending);
	m_partialClipName		= ParseXmlAttribute(configElement, "partialClip", "");
	m_partialJoint			= ParseXmlAttribute(configElement, "partialJoint", m_partialJoint);

	m_enableAdditiveBlending = ParseXmlAttribute(configElement, "enableAdditiveBlending", m_enableAdditiveBlending);
	m_additiveClipName		 = ParseXmlAttribute(configElement, "additiveClip", "");

	m_enableIK = ParseXmlAttribute(configElement, "enableIK", m_enableIK);
	m_ikJoint = ParseXmlAttribute(configElement, "ikJoint", m_ikJoint);
}

//--------------------------------------------------------------------------------------------
void ViewerConfig::LoadConfigs(char const* configsFile)
{
	XmlDocument doc;
	doc.LoadFile(configsFile);

	XmlElement const* rootElement = doc.RootElement();
	XmlElement const* configElement = rootElement->FirstChildElement();

	while (configElement)
	{
		ViewerConfig newConfig(*configElement);
		s_configs.push_back(newConfig);
		configElement = configElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
ViewerConfig* ViewerConfig::FindConfig(char const* name)
{
	for (int i = 0; i < (int)s_configs.size(); i++)
	{
		ViewerConfig* config = &s_configs[i];
		if (config->m_name == name)
		{
			return config;
		}
	}

	return nullptr;
}

//--------------------------------------------------------------------------------------------
void ViewerConfig::UpdateConfigSelect()
{
	ImGui::Begin("Select Config");
	for (int i = 0; i < (int)s_configs.size(); i++)
	{
		if (ImGui::Button(s_configs[i].m_name.c_str()))
		{
			//fire event that the anim viewer will use to swap config
			EventArgs args;
			args.SetValue("configName", s_configs[i].m_name.c_str());
			FireEvent("changeConfig", args);
		}
	}

	ImGui::End();
}

//--------------------------------------------------------------------------------------------
std::vector<ViewerConfig> ViewerConfig::s_configs;

