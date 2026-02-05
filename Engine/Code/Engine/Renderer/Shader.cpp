#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/Renderer.hpp"

#include <d3d11.h>

//--------------------------------------------------------------------------------------------
Shader::Shader(ShaderConfig const& config)
	:m_config(config)
{
}

//--------------------------------------------------------------------------------------------
Shader::Shader(Shader const& copy)
{
	m_vertexShader = copy.m_vertexShader;
	m_pixelShader = copy.m_pixelShader;
	m_inputLayout = copy.m_inputLayout;
}

//--------------------------------------------------------------------------------------------
Shader::~Shader()
{
	DX_SAFE_RELEASE(m_vertexShader);
	DX_SAFE_RELEASE(m_pixelShader);
	DX_SAFE_RELEASE(m_inputLayout);
}

//--------------------------------------------------------------------------------------------
std::string const& Shader::GetName() const
{
	return m_config.m_name;
}


