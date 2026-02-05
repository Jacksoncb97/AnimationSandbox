#pragma once
#include <d3d11.h>
#include "Engine/Renderer/Texture.hpp"

//--------------------------------------------------------------------------------------------
DXGI_FORMAT LocalToD3D11(TextureFormat format)
{
	switch (format)
	{
	case TextureFormat::R24G8_TYPELESS: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
	case TextureFormat::R8G8B8A8_UNORM: return DXGI_FORMAT_R8G8B8A8_UNORM;
	case TextureFormat::D24_UNORM_S8_UINT: return DXGI_FORMAT_D24_UNORM_S8_UINT;
	default: ERROR_AND_DIE("Invalid texture format");
	}
}

//--------------------------------------------------------------------------------------------
D3D11_USAGE LocalToD3D11(MemoryHint hint)
{
	switch(hint)
	{
		case MemoryHint::STATIC:	return D3D11_USAGE_IMMUTABLE;
		case MemoryHint::GPU:		return D3D11_USAGE_DEFAULT;
		case MemoryHint::DYNAMIC:	return D3D11_USAGE_DYNAMIC;
		default: ERROR_AND_DIE("Unsupported Format!");	break;
	}
}

//--------------------------------------------------------------------------------------------
UINT LocalToD3D11BindFlags(TextureBindFlags const flags)
{
	UINT result = 0;
	if (flags & TEXTURE_BIND_SHADER_RESOURCE_BIT)
	{
		result |= D3D11_BIND_SHADER_RESOURCE;
	}

	if (flags & TEXTURE_BIND_RENDER_TARGET_BIT)
	{
		result |= D3D11_BIND_RENDER_TARGET;
	}

	if (flags & TEXTURE_BIND_DEPTH_STENCIL_BIT)
	{
		result |= D3D11_BIND_DEPTH_STENCIL;
	}

	return result;
}