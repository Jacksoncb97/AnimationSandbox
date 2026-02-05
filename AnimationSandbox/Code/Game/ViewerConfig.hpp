#pragma once
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
class ViewerConfig
{
public:
	ViewerConfig( XmlElement const& configElement );
	~ViewerConfig() {};

	static void LoadConfigs(char const* configsFile);
	static ViewerConfig* FindConfig(char const* name);
	static void UpdateConfigSelect();

public:
	HashedCaseInsensitiveString m_name;
	HashedCaseInsensitiveString m_meshName;
	HashedCaseInsensitiveString m_baseClipName;
	bool m_enableRootMotion = false;

	HashedCaseInsensitiveString m_blendSpec1D;
	bool m_enable1DBlendSpec = false;

	bool m_enablePartialBlending = false;
	HashedCaseInsensitiveString m_partialClipName;
	int m_partialJoint = 0;

	bool m_enable2DBlendSpec = false;
	HashedCaseInsensitiveString m_blendSpec2D;

	bool m_enableAdditiveBlending = false;
	HashedCaseInsensitiveString m_additiveClipName;

	bool m_enableIK = false;
	int m_ikJoint = 0;

private:
	static std::vector<ViewerConfig> s_configs;
};
