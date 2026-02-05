#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/TextureView.hpp"
#include <d3d11.h>

//--------------------------------------------------------------------------------------------
Texture::Texture(char const* imagefilePath,IntVec2 dimensions)
{
	m_name = imagefilePath;
	m_dimensions = dimensions;
}

//--------------------------------------------------------------------------------------------
Texture::~Texture()
{
	DX_SAFE_RELEASE(m_texture);
	for (TextureView* view : m_views)
	{
		delete view;
	}
	m_views.clear();
}

//--------------------------------------------------------------------------------------------
TextureView* Texture::GetShaderResourceView()
{
	TextureViewInfo info;
	info.type = TEXTURE_BIND_SHADER_RESOURCE_BIT;

	return FindOrCreateView(info);
}

//--------------------------------------------------------------------------------------------
TextureView* Texture::GetDepthStencilView()
{
	TextureViewInfo info;
	info.type = TEXTURE_BIND_DEPTH_STENCIL_BIT;

	return FindOrCreateView(info);
}

//--------------------------------------------------------------------------------------------
TextureView* Texture::GetRenderTargetView()
{
	TextureViewInfo info;
	info.type = TEXTURE_BIND_RENDER_TARGET_BIT;

	return FindOrCreateView(info);
}

static DXGI_FORMAT LocalToDX11(TextureFormat format)
{
	switch(format)
	{
		case TextureFormat::R8G8B8A8_UNORM: return DXGI_FORMAT_R8G8B8A8_UNORM;
		case TextureFormat::R24G8_TYPELESS: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
		default: ERROR_AND_DIE("Invalid texture format") break;
	}
}

//--------------------------------------------------------------------------------------------
TextureView* Texture::FindOrCreateView(TextureViewInfo const& vi)
{
	for (TextureView* view : m_views)
	{
		if (view->m_info == vi)
		{
			return view;
		}
	}

	TextureView* view = new TextureView();
	view->m_handle = nullptr;
	view->m_source = this;
	m_texture->AddRef();
	view->m_sourceHandle = m_texture;
	view->m_info = vi;

	ID3D11Device* dev = m_owner->GetDevice();

	switch(vi.type)
	{
		case TEXTURE_BIND_SHADER_RESOURCE_BIT:
		{
			D3D11_SHADER_RESOURCE_VIEW_DESC desc;
			desc.Format = LocalToDX11(m_format);
			desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			desc.Texture2D.MipLevels = 1;
			desc.Texture2D.MostDetailedMip = 0;
			dev->CreateShaderResourceView(m_texture, &desc, &view->m_srv);
			break;
		}
		case TEXTURE_BIND_DEPTH_STENCIL_BIT:
		{
			D3D11_DEPTH_STENCIL_VIEW_DESC desc;
			desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
			desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
			desc.Flags = 0;
			desc.Texture2D.MipSlice = 0;
			dev->CreateDepthStencilView(m_texture, &desc, &view->m_dsv);
			break;
		}
		case TEXTURE_BIND_RENDER_TARGET_BIT:
		{
			dev->CreateRenderTargetView(m_texture, nullptr, &view->m_rtv);
			break;
		}
		default: ERROR_AND_DIE("Unhandled view type");
	}

	m_views.push_back(view);
	return view;
}
