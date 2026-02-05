#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/TextureView.hpp"
#include "Engine/Renderer/Window.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/DefaultShader.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Game/EngineBuildPreferences.hpp"

#include "ThirdParty/ImGUI/imgui.h"
#include "ThirdParty/ImGUI/imgui_impl_dx11.h"
#include "ThirdParty/ImGUI/imgui_impl_win32.h"
#include "ThirdParty/ImGUI/implot.h"

//--------------------------------------------------------------------------------------------
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d11.lib" )
#pragma comment(lib, "dxgi.lib" )
#pragma comment(lib, "d3dcompiler.lib" )

#if defined( ENGINE_DEBUG_RENDER )
	#include <dxgidebug.h>
	#pragma comment(lib, "dxguid.lib")
#endif

//--------------------------------------------------------------------------------------------
struct CameraConstants
{
	Mat44 projectionMatrix;
	Mat44 viewMatrix;
};

constexpr int cameraConstantBufferSlot = 2;

//--------------------------------------------------------------------------------------------
struct LightConstants
{
	Vec3 SunDirection;
	float SunIntensity;
	float AmbientIntensity;
	Vec3 packingValue;
};

constexpr int lightConstantBufferSlot = 1;

//--------------------------------------------------------------------------------------------
Renderer::Renderer(RenderConfig const& config)
	: m_renderConfig( config )
{
}

//--------------------------------------------------------------------------------------------
Renderer::~Renderer()
{
}

//--------------------------------------------------------------------------------------------
void Renderer::Startup()
{
#if defined( ENGINE_DEBUG_RENDER )
	m_dxgiDebugModule = (void*) ::LoadLibraryA("dxgidebug.dll");
	typedef HRESULT(WINAPI* GetDebugModuleCB)(REFIID,void**);
	((GetDebugModuleCB) ::GetProcAddress((HMODULE)m_dxgiDebugModule,"DXGIGetDebugInterface"))(__uuidof(IDXGIDebug), &m_dxgiDebug);
#endif

	CreateRenderContext();
	CreateDX11DeviceAndSwapChain();
	//Save view of back buffer so we can clear and present it
	CreateBackBuffer();
	SetViewport();
	CreateDepthStencil();

	//create and bind "default" shader -- is this temporary?
	m_defaultShader = CreateShader("Default", g_defaultShaderSource);

	m_immediateVBO_PCU = CreateVertexBuffer( 100 );
	m_immediateVBO_PNCU = CreateVertexBuffer( 100, sizeof(Vertex_PNCU));
	m_cameraCBO = CreateConstantBuffer( sizeof(CameraConstants) );
	m_modelCBO = CreateConstantBuffer( sizeof(ModelConstants) );
	m_lightCBO = CreateConstantBuffer( sizeof(LightConstants) );

	Image defaultTextureImage( IntVec2(1,1), Rgba8::WHITE );
	m_defaultTexture = CreateTextureFromImage(defaultTextureImage);

	DebugRenderConfig debugConfig;
	debugConfig.m_renderer = this;
	DebugRenderSystemStartup( debugConfig );

	ImGui::CreateContext();
	ImPlot::CreateContext();
	ImGui_ImplWin32_Init(m_renderConfig.m_window->GetOSWindowHandle());
	ImGui_ImplDX11_Init(m_device, m_deviceContext);
}

//------------------------------------------------------------------------------------------------
// Given an existing OS Window, create a Rendering Context (RC) for, say, OpenGL to draw to it.
//
void Renderer::CreateRenderContext()
{
	//// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	//PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	//memset(&pixelFormatDescriptor,0,sizeof(pixelFormatDescriptor));
	//pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	//pixelFormatDescriptor.nVersion = 1;
	//pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	//pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	//pixelFormatDescriptor.cColorBits = 24;
	//pixelFormatDescriptor.cDepthBits = 24;
	//pixelFormatDescriptor.cAccumBits = 0;
	//pixelFormatDescriptor.cStencilBits = 8;

	//HWND windowHandle = HWND (m_renderConfig.m_window->GetOSWindowHandle());
	//HDC displayDeviceContext = ::GetDC(windowHandle);

	//int pixelFormatCode = ChoosePixelFormat(displayDeviceContext,&pixelFormatDescriptor);
	//SetPixelFormat(displayDeviceContext,pixelFormatCode,&pixelFormatDescriptor);
	//HGLRC openGLRenderingContext = wglCreateContext(displayDeviceContext);
	//wglMakeCurrent(displayDeviceContext,openGLRenderingContext);
}

//--------------------------------------------------------------------------------------------
void Renderer::CreateDX11DeviceAndSwapChain()
{
	IntVec2 clientDimensions = m_renderConfig.m_window->GetClientDimensions();

	DXGI_SWAP_CHAIN_DESC pSwapChainDesc = {0};
	pSwapChainDesc.BufferDesc.Width = clientDimensions.x;
	pSwapChainDesc.BufferDesc.Height = clientDimensions.y;
	pSwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	pSwapChainDesc.SampleDesc.Count = 1;
	pSwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	pSwapChainDesc.BufferCount = 2;
	pSwapChainDesc.OutputWindow = HWND(m_renderConfig.m_window->GetOSWindowHandle());
	pSwapChainDesc.Windowed = true;
	pSwapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	UINT flags = 0;
#if defined (ENGINE_DEBUG_RENDER)
	flags = D3D11_CREATE_DEVICE_DEBUG;
#endif

	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		NULL,
		D3D_DRIVER_TYPE_HARDWARE,
		NULL,
		flags,
		NULL,
		NULL,
		D3D11_SDK_VERSION,
		&pSwapChainDesc,
		&m_swapChain,
		&m_device,
		NULL,
		&m_deviceContext);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("DirectX failed to create device and swap chain");
	}
}

//--------------------------------------------------------------------------------------------
void Renderer::CreateBackBuffer()
{
	ID3D11Texture2D* texture2D = nullptr;
	HRESULT hr = m_swapChain->GetBuffer(0,__uuidof(ID3D11Texture2D), (void**)&texture2D);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to get back buffer from the swap chain.");
	}


	D3D11_TEXTURE2D_DESC desc;
	texture2D->GetDesc(&desc);

	TextureCreateInfo info;
	info.m_name = "BackBuffer";
	info.m_dimensions = IntVec2( desc.Width, desc.Height );
	info.m_format = TextureFormat::R8G8B8A8_UNORM;
	info.m_bindFlags = TEXTURE_BIND_RENDER_TARGET_BIT;
	info.m_memoryHint = MemoryHint::GPU;
	info.m_handle = texture2D;

	m_backBuffer = CreateTexture(info);

	info.m_name = "DefaultColor1";
	info.m_handle = nullptr;
	info.m_bindFlags |= TEXTURE_BIND_SHADER_RESOURCE_BIT;
	m_colorTargets[0] = CreateTexture(info);

	info.m_name = "DefaultColor2";
	m_colorTargets[1] = CreateTexture(info);

	DX_SAFE_RELEASE(texture2D);
}

//--------------------------------------------------------------------------------------------
void Renderer::SetViewport()
{
	IntVec2 clientDimensions = m_renderConfig.m_window->GetClientDimensions();
	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = (float)clientDimensions.x;
	viewport.Height = (float)clientDimensions.y;
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports(1, &viewport);
}

//--------------------------------------------------------------------------------------------
void Renderer::SetViewportFromCamera()
{
	IntVec2 clientDimensions = m_renderConfig.m_window->GetClientDimensions();
	AABB2 cameraViewport = m_currentCamera->GetViewport();
	float viewWidth = RangeMap(cameraViewport.m_maxs.x - cameraViewport.m_mins.x, 0.f, 1.f, 0.f, (float)clientDimensions.x);
	float viewHeight = RangeMap(cameraViewport.m_maxs.y - cameraViewport.m_mins.y, 0.f, 1.f, 0.f, (float)clientDimensions.y);
	float topLeftX = RangeMap( cameraViewport.m_mins.x, 0.f, 1.f, 0.f, (float)clientDimensions.x );
	float topLeftY = RangeMap( cameraViewport.m_maxs.y, 1.f, 0.f, 0.f,  (float)clientDimensions.y );
	D3D11_VIEWPORT pViewport = {0};
	pViewport.TopLeftX = topLeftX;
	pViewport.TopLeftY = topLeftY;
	pViewport.Width = viewWidth;
	pViewport.Height = viewHeight;
	pViewport.MinDepth = 0;
	pViewport.MaxDepth = 1;

	m_deviceContext->RSSetViewports(1, &pViewport);
}

//--------------------------------------------------------------------------------------------
static DXGI_FORMAT LocalToD3D11(TextureFormat format)
{
	switch (format)
	{
		case TextureFormat::R24G8_TYPELESS: return DXGI_FORMAT_R24G8_TYPELESS;
		case TextureFormat::R8G8B8A8_UNORM: return DXGI_FORMAT_R8G8B8A8_UNORM;
		case TextureFormat::D24_UNORM_S8_UINT: return DXGI_FORMAT_D24_UNORM_S8_UINT;
		default: ERROR_AND_DIE("Invalid texture format");
	}
}

//--------------------------------------------------------------------------------------------
static D3D11_USAGE LocalToD3D11(MemoryHint hint)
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
static UINT LocalToD3D11BindFlags(TextureBindFlags const flags)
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

//--------------------------------------------------------------------------------------------
void Renderer::CreateDepthStencil()
{
	TextureCreateInfo info;
	info.m_dimensions = m_renderConfig.m_window->GetClientDimensions();
	info.m_name = "Default Depth";
	info.m_format = TextureFormat::R24G8_TYPELESS;
	info.m_bindFlags = TEXTURE_BIND_DEPTH_STENCIL_BIT | TEXTURE_BIND_SHADER_RESOURCE_BIT;
	info.m_memoryHint = MemoryHint::GPU;

	m_depthBuffer = CreateTexture(info);
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::GetCurrentColorTarget() const
{
	if (!m_currentCamera)
	{
		return GetActiveColorTarget();
	}

	Texture* color = m_currentCamera->GetColorTarget();
	if (!color)
	{
		color = GetActiveColorTarget();
	}

	return color;
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::GetCurrentDepthTarget() const
{
	if (!m_currentCamera)
	{
		return m_depthBuffer;
	}

	Texture* depth = m_currentCamera->GetDepthTarget();
	if (!depth)
	{
		depth = m_depthBuffer;
	}
	return depth;
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::GetActiveColorTarget() const
{
	return m_colorTargets[m_activeColorIndex];
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::GetBackupColorTarget() const
{
	int backUpIndex = (m_activeColorIndex + 1) % 2;
	return m_colorTargets[backUpIndex];
}

//--------------------------------------------------------------------------------------------
void Renderer::CopyTextureWithShader(Texture* src,Texture* dst,Shader* effect)
{
	BindShader(effect);

	//SetColorTarget(dst);
	TextureView* rtv = dst->GetRenderTargetView();
	m_deviceContext->OMSetRenderTargets(1, &rtv->m_rtv, nullptr);
	SetRasterizerState(CullMode::NONE, FillMode::SOLID, WindingOrder::COUNTERCLOCKWISE);
	SetSamplerMode(SamplerMode::POINT_CLAMP);

	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	SetViewport();
	
	BindTexture(src);
	BindTexture(m_depthBuffer, 1);

	m_deviceContext->Draw(3,0);

	m_deviceContext->ClearState();
}

//--------------------------------------------------------------------------------------------
void Renderer::CopyTexture(Texture* dst,Texture* src)
{
	m_deviceContext->CopyResource(dst->m_texture, src->m_texture);
}

//--------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	DebugRenderBeginFrame();
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	m_wasImguiRendered = false;
}

void Renderer::EndFrame()
{
	CopyTexture(m_backBuffer, GetCurrentColorTarget());

	if (!m_wasImguiRendered)
	{
		DrawIMGUIWindows();
	}

	m_swapChain->Present( 0, 0 );
	DebugRenderEndFrame();
}

//--------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
	DebugRenderSystemShutDown();
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImPlot::DestroyContext();
	ImGui::DestroyContext();

	for(int textureIdx = 0; textureIdx < m_loadedTextures.size(); textureIdx++)
	{
		delete m_loadedTextures[textureIdx];
		m_loadedTextures[textureIdx] = nullptr;
	}

	for(int fontIdx = 0; fontIdx < m_loadedFonts.size(); fontIdx++)
	{
		delete m_loadedFonts[fontIdx];
		m_loadedFonts[fontIdx] = nullptr;
	}

	for (int shaderIdx = 0; shaderIdx < m_loadedShaders.size(); shaderIdx++)
	{
		delete m_loadedShaders[shaderIdx];
		m_loadedShaders[shaderIdx] = nullptr;
	}

	m_defaultShader = nullptr;

	delete m_immediateVBO_PCU;
	m_immediateVBO_PCU = nullptr;

	delete m_immediateVBO_PNCU;
	m_immediateVBO_PNCU = nullptr;

	delete m_lightCBO;
	m_lightCBO = nullptr;

	delete m_cameraCBO;
	m_cameraCBO = nullptr;

	delete m_modelCBO;
	m_modelCBO = nullptr;

	delete m_defaultTexture;
	m_defaultTexture = nullptr;

	DX_SAFE_RELEASE( m_samplerState );
	DX_SAFE_RELEASE( m_blendState );
	DX_SAFE_RELEASE( m_deviceContext );
	DX_SAFE_RELEASE( m_device );
	DX_SAFE_RELEASE( m_swapChain );
	DX_SAFE_RELEASE( m_rasterizerState );
	DX_SAFE_RELEASE(m_depthStencilState);

	DestroyTexture(m_depthBuffer);
	DestroyTexture(m_backBuffer);
	DestroyTexture(m_colorTargets[0]);
	DestroyTexture(m_colorTargets[1]);
	
	m_depthBuffer = nullptr;
	m_backBuffer = nullptr;
	m_colorTargets[0] = nullptr;
	m_colorTargets[1] = nullptr;

#if defined(ENGINE_DEBUG_RENDER)
	((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(DXGI_DEBUG_ALL,(DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL));
	((IDXGIDebug*)m_dxgiDebug)->Release();
	m_dxgiDebug = nullptr;
	::FreeLibrary((HMODULE)m_dxgiDebugModule);
	m_dxgiDebugModule = nullptr;
#endif
}

//--------------------------------------------------------------------------------------------
ID3D11Device* Renderer::GetDevice() const
{
	return m_device;
}

//--------------------------------------------------------------------------------------------
void Renderer::ClearScreen(const Rgba8& clearColor)
{
	float clearColorAsFloats[4];
	clearColor.GetAsFloats( clearColorAsFloats );
	Texture* texture = GetCurrentColorTarget();
	if (texture)
	{
		TextureView* rtv = texture->GetRenderTargetView();
		m_deviceContext->ClearRenderTargetView(rtv->m_rtv, clearColorAsFloats);
	}
	ClearDepth();
}

void Renderer::BeginCamera(const Camera& camera)
{
	GUARANTEE_OR_DIE(m_currentCamera == nullptr, "Forgot to end previous camera!");
	m_currentCamera = &camera;
	CameraConstants cameraConsts;
	cameraConsts.projectionMatrix = camera.GetProjectionMatrix();
	cameraConsts.viewMatrix = camera.GetViewMatrix();
	SetViewportFromCamera();

	m_currentModelConstants.modelMatrix = Mat44();
	Rgba8::WHITE.GetAsFloats(m_currentModelConstants.modelColor);

	//Could maybe do this in begin frame?
	LightConstants lightconstants;
	lightconstants.AmbientIntensity = m_ambientIntensity;
	lightconstants.SunDirection = m_sunDirection;
	lightconstants.SunIntensity = m_sunIntensity;

	CopyCPUToGPU(&lightconstants, sizeof(LightConstants), m_lightCBO);
	BindConstantBuffer(lightConstantBufferSlot, m_lightCBO);

	CopyCPUToGPU(&cameraConsts, sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer( cameraConstantBufferSlot, m_cameraCBO );

	//#Todo eventually color comes from camera
	Texture* color = GetCurrentColorTarget();
	TextureView* rtv = color->GetRenderTargetView();

	//#Todo eventually depth target comes from camera
	Texture* depth = GetCurrentDepthTarget();
	if (depth != nullptr)
	{
		TextureView* dsv = depth->GetDepthStencilView();
		m_deviceContext->OMSetRenderTargets(1, &rtv->m_rtv, dsv->m_dsv);
	}

	BindShaderByName(m_defaultShader->GetName().c_str());
	BindTexture(m_defaultTexture);
	SetSamplerMode( SamplerMode::POINT_CLAMP );
	SetRasterizerState( CullMode::NONE, FillMode::SOLID, WindingOrder::COUNTERCLOCKWISE );
	SetBlendMode(BlendMode::ALPHA);
	SetDepthStencilState(DepthTest::ALWAYS, false);
}

void Renderer::EndCamera(const Camera& camera)
{
	GUARANTEE_OR_DIE(m_currentCamera == &camera, "Unbinding unmatched camera!");
	m_currentCamera = nullptr;
	m_deviceContext->ClearState();
}

//--------------------------------------------------------------------------------------------
void Renderer::ApplyEffect(Shader* effect)
{
	Texture* active = GetActiveColorTarget();
	Texture* backup = GetBackupColorTarget();

	CopyTextureWithShader(active, backup, effect);

	m_activeColorIndex = (m_activeColorIndex + 1) % 2;
}

void Renderer::DrawVertexArray(int numvertexes, const Vertex_PCU* vertexes)
{
	DrawVertexArray(vertexes, numvertexes, 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex_PCU> const& vertexes)
{
	DrawVertexArray(vertexes.data(), (int)vertexes.size(), 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(Vertex_PCU const* verticies, int numVerticies, int vertexOffset /*= 0 */)
{
	CopyCPUToGPU(verticies, numVerticies, m_immediateVBO_PCU );
	DrawVertexBuffer(m_immediateVBO_PCU, numVerticies, vertexOffset);
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex_PNCU const* vertexes)
{
	CopyCPUToGPU(vertexes, numVertexes, m_immediateVBO_PNCU);
	DrawVertexBuffer(m_immediateVBO_PNCU, numVertexes, 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex_PNCU> const& vertexes)
{
	DrawVertexArray((int)vertexes.size(), vertexes.data());
}

//--------------------------------------------------------------------------------------------
void Renderer::SetSunDirection(Vec3 const& direction)
{
	m_sunDirection = direction;
	m_sunDirection.Normalize();
}

//--------------------------------------------------------------------------------------------
void Renderer::SetSunIntensity(float intensity)
{
	m_sunIntensity = intensity;
}

//--------------------------------------------------------------------------------------------
void Renderer::SetAmbientIntensity(float intensity)
{
	m_ambientIntensity = intensity;
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::CreateOrGetTextureFromFile(char const* imageFilePath)
{ 
	// See if we already have this texture previously loaded
	Texture* existingTexture = GetTextureForFileName(imageFilePath);
	if(existingTexture)
	{
		return existingTexture;
	}

	// Never seen this texture before!  Let's load it.
	Texture* newTexture = CreateTextureFromFile(imageFilePath);
	return newTexture;
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::CreateTexture(TextureCreateInfo const& createInfo)
{
	ID3D11Texture2D* handle = createInfo.m_handle;
	if (handle == nullptr)
	{
		D3D11_TEXTURE2D_DESC textureDesc = {0};
		textureDesc.Width = createInfo.m_dimensions.x;
		textureDesc.Height = createInfo.m_dimensions.y;
		textureDesc.MipLevels = 1;
		textureDesc.ArraySize = 1;
		textureDesc.Format = LocalToD3D11(createInfo.m_format);
		textureDesc.SampleDesc.Count = 1;
		textureDesc.Usage = LocalToD3D11(createInfo.m_memoryHint);
		textureDesc.BindFlags = LocalToD3D11BindFlags(createInfo.m_bindFlags);

		D3D11_SUBRESOURCE_DATA textureData = {0};
		D3D11_SUBRESOURCE_DATA* initialDataPtr = nullptr;
		if (createInfo.m_initialData != nullptr)
		{
			textureData.pSysMem = createInfo.m_initialData;
			textureData.SysMemPitch = UINT(createInfo.m_initialDataByteSize / createInfo.m_dimensions.y);
			initialDataPtr = &textureData;
		}

		HRESULT hr = m_device->CreateTexture2D( &textureDesc,  initialDataPtr, &handle);

		if (!SUCCEEDED(hr))
		{
			ERROR_AND_DIE("Failed to create texture!");
		}
	}
	else
	{
		handle->AddRef();
	}

	Texture* newTexture = new Texture(createInfo.m_name.c_str(), createInfo.m_dimensions);
	newTexture->m_texture = handle;
	newTexture->m_owner = this;
	newTexture->m_bindFlags = createInfo.m_bindFlags;
	newTexture->m_format = createInfo.m_format;

	return newTexture;
}

//--------------------------------------------------------------------------------------------
void Renderer::DestroyTexture(Texture* texture)
{
	if (texture)
	{
		delete texture;
	}
}

//--------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateOrGetBitmapFont(char const* bitmapFontFileWithNoExtension)
{
	BitmapFont* existingBitmapFont = GetBitmapFontForFileName(bitmapFontFileWithNoExtension);
	if (existingBitmapFont)
	{
		return existingBitmapFont;
	}

	BitmapFont* newBitmapFont = CreateBitmapFont(bitmapFontFileWithNoExtension);
	return newBitmapFont;
}

void Renderer::BindTexture(const Texture* texture, int slot/* = 0*/)
{
	Texture* textureToBind = const_cast<Texture*>(texture);
	if (!textureToBind)
	{
		textureToBind = m_defaultTexture;
	}

	TextureView* view = textureToBind->GetShaderResourceView();

	m_deviceContext->PSSetShaderResources( slot, 1, &view->m_srv );
}

//--------------------------------------------------------------------------------------------
void Renderer::SetBlendMode(BlendMode blendMode)
{
	DX_SAFE_RELEASE(m_blendState);
	D3D11_BLEND_DESC pBlendModeDesc = {0};
	pBlendModeDesc.RenderTarget[0].BlendEnable = true;
	pBlendModeDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	pBlendModeDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	pBlendModeDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	pBlendModeDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
	pBlendModeDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

	if (blendMode == BlendMode::ALPHA)
	{
		//glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );
		pBlendModeDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		pBlendModeDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	}
	else if (blendMode == BlendMode::ADDITIVE)
	{
		//glBlendFunc( GL_SRC_ALPHA, GL_ONE );
		pBlendModeDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		pBlendModeDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	}
	else if ( blendMode == BlendMode::BLENDMODE_OPAQUE )
	{
		pBlendModeDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		pBlendModeDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
	}
	else
	{
		ERROR_AND_DIE( Stringf("Unknown / Unsupported blend mode #%i", blendMode) );
	}

	m_device->CreateBlendState(&pBlendModeDesc, &m_blendState);
	float blendFactor[4] = {0};
	m_deviceContext->OMSetBlendState( m_blendState, blendFactor, 0xFFFFFFFF );
}

//--------------------------------------------------------------------------------------------
void Renderer::ClearDepth(float value /*= 1.0f */)
{
	//#ToDo: from the camera
	Texture* depth = GetCurrentDepthTarget();
	if (depth)
	{
		TextureView* dsv = depth->GetDepthStencilView();
		m_deviceContext->ClearDepthStencilView(dsv->m_dsv, D3D11_CLEAR_DEPTH, value, 0);
	}
}

//--------------------------------------------------------------------------------------------
void Renderer::SetDepthStencilState(DepthTest depthTest, bool writeDepth)
{
	// Create and set depth stencil state
	D3D11_DEPTH_STENCIL_DESC pDepthStencilDesc = { 0 };
	pDepthStencilDesc.DepthEnable = true;

	if (writeDepth)
	{
		pDepthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	}
	else
	{
		pDepthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	}

	switch(depthTest)
	{
		case DepthTest::ALWAYS:			pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;		break;
		case DepthTest::NEVER:			pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_NEVER;		break;
		case DepthTest::EQUAL:			pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_EQUAL;		break;
		case DepthTest::NOTEQUAL:		pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_NOT_EQUAL;	break;
		case DepthTest::LESS:			pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;		break;
		case DepthTest::LESSEQUAL:		pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;	break;
		case DepthTest::GREATER:		pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_GREATER;		break;
		case DepthTest::GREATEREQUAL:	pDepthStencilDesc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL; break;
	}

	DX_SAFE_RELEASE(m_depthStencilState);

	HRESULT hr = m_device->CreateDepthStencilState(&pDepthStencilDesc, &m_depthStencilState);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create rasterizer state");
	}

	m_deviceContext->OMSetDepthStencilState(m_depthStencilState, 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::SetRasterizerState(CullMode cullMode, FillMode fillMode, WindingOrder windingOrder)
{
	// Create and set rasterizer state
	D3D11_RASTERIZER_DESC pRastDesc{};

	switch(fillMode)
	{
		case FillMode::SOLID:		pRastDesc.FillMode = D3D11_FILL_SOLID; break;
		case FillMode::WIREFRAME:	pRastDesc.FillMode = D3D11_FILL_WIREFRAME; break;
	}

	switch(cullMode)
	{
		case CullMode::NONE:	pRastDesc.CullMode = D3D11_CULL_NONE; break;
		case CullMode::FRONT:	pRastDesc.CullMode = D3D11_CULL_FRONT; break;
		case CullMode::BACK:	pRastDesc.CullMode = D3D11_CULL_BACK; break;
	}

	switch(windingOrder)
	{
		case WindingOrder::CLOCKWISE: pRastDesc.FrontCounterClockwise = false;		break;
		case WindingOrder::COUNTERCLOCKWISE: pRastDesc.FrontCounterClockwise = true; break;
	}

	pRastDesc.DepthClipEnable = true;
	pRastDesc.AntialiasedLineEnable = true;

	DX_SAFE_RELEASE(m_rasterizerState);
	HRESULT hr = m_device->CreateRasterizerState(&pRastDesc, &m_rasterizerState);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create rasterizer state");
	}

	m_deviceContext->RSSetState(m_rasterizerState);
}

//--------------------------------------------------------------------------------------------
void Renderer::SetModelMatrix(Mat44 const& modelMatrix)
{
	m_currentModelConstants.modelMatrix = modelMatrix;
}

//--------------------------------------------------------------------------------------------
void Renderer::SetModelColor(Rgba8 const& color)
{
	color.GetAsFloats(m_currentModelConstants.modelColor);
}

//--------------------------------------------------------------------------------------------
void Renderer::SetSamplerMode(SamplerMode samplerMode)
{
	DX_SAFE_RELEASE(m_samplerState);

	D3D11_SAMPLER_DESC samplerDesc = {};

	switch(samplerMode)
	{

		case SamplerMode::POINT_CLAMP:
			samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
			samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
			samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
			samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
			break;

		case SamplerMode::POINT_WRAP:
			samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
			samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
			break;

		case SamplerMode::BILINEAR_CLAMP:
			samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
			samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
			samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
			samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
			break;

		case SamplerMode::BILINEAR_WRAP:
			samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
			samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
			samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
			break;
	}
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	m_device->CreateSamplerState(&samplerDesc, &m_samplerState);

	BindSamplerState();
}

//--------------------------------------------------------------------------------------------
Camera const& Renderer::GetCurrentCamera() const
{
	return *m_currentCamera;
}

//--------------------------------------------------------------------------------------------
void Renderer::BindSamplerState()
{
	m_deviceContext->PSSetSamplers(0,1,&m_samplerState);
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureForFileName(char const* imageFilePath) const
{
	//loop loaded textures and check the path against the m_name
	//TODO, change this function? loop loaded textures differently
	Texture* existingTexture = nullptr;
	for(int textureIdx = 0; textureIdx < m_loadedTextures.size(); textureIdx++)
	{
		if(strcmp(m_loadedTextures[textureIdx]->GetImageFilePath().c_str(),imageFilePath) == 0)
		{
			existingTexture = m_loadedTextures[textureIdx];
		}
	}

	return existingTexture;
}

Texture* Renderer::CreateTextureFromFile( char const* imageFilePath )
{
	//IntVec2 dimensions = IntVec2::ZERO;		// This will be filled in for us to indicate image width & height
	//int bytesPerTexel = 0; // This will be filled in for us to indicate how many color components the image had (e.g. 3=RGB=24bit, 4=RGBA=32bit)
	//int numComponentsRequested = 0; // don't care; we support 3 (24-bit RGB) or 4 (32-bit RGBA)

	//// Load (and decompress) the image RGB(A) bytes from a file on disk into a memory buffer (array of bytes)
	//stbi_set_flip_vertically_on_load(1); // We prefer uvTexCoords has origin (0,0) at BOTTOM LEFT
	//unsigned char* texelData = stbi_load(imageFilePath, &dimensions.x, &dimensions.y, &bytesPerTexel, numComponentsRequested);
	Image newImage(imageFilePath);
	Texture* newTexture = CreateTextureFromImage(newImage);

	SetDebugName( newTexture->m_texture, imageFilePath );

	// Free the raw image texel data now that we've sent a copy of it down to the GPU to be stored in video memory
	//stbi_image_free(texelData);

	m_loadedTextures.push_back(newTexture);
	return newTexture;
}

Texture* Renderer::CreateTextureFromData(char const* name,IntVec2 dimensions,int bytesPerTexel, uint8_t* texelData)
{
	UNUSED(texelData)
	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData,Stringf("CreateTextureFromData failed for \"%s\" - texelData was null!",name));
	GUARANTEE_OR_DIE(bytesPerTexel >= 3 && bytesPerTexel <= 4,Stringf("CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)",name,bytesPerTexel));
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0,Stringf("CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)",name,dimensions.x,dimensions.y));

	Texture* newTexture = new Texture();
	newTexture->m_name = name;
	newTexture->m_dimensions = dimensions;

	// Enable OpenGL texturing
	//glEnable(GL_TEXTURE_2D);

	// Tell OpenGL that our pixel data is single-byte aligned
	//glPixelStorei(GL_UNPACK_ALIGNMENT,1);

	// Ask OpenGL for an unused texName (ID number) to use for this texture
	//glGenTextures(1,(GLuint*)&newTexture->m_openglTextureID);

	// Tell OpenGL to bind (set) this as the currently active texture
	//glBindTexture(GL_TEXTURE_2D,newTexture->m_openglTextureID);

	// Set texture clamp vs. wrap (repeat) default settings
	//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT); // GL_CLAMP or GL_REPEAT
	//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT); // GL_CLAMP or GL_REPEAT

																	// Set magnification (texel > pixel) and minification (texel < pixel) filters
	//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR
	//glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_LINEAR

																		 // Pick the appropriate OpenGL format (RGB or RGBA) for this texel data
	//GLenum bufferFormat = GL_RGBA; // the format our source pixel data is in; any of: GL_RGB, GL_RGBA, GL_LUMINANCE, GL_LUMINANCE_ALPHA, ...
	if(bytesPerTexel == 3)
	{
		//bufferFormat = GL_RGB;
	}
	//GLenum internalFormat = bufferFormat; // the format we want the texture to be on the card; technically allows us to translate into a different texture format as we upload to OpenGL

										  // Upload the image texel data (raw pixels bytes) to OpenGL under this textureID
	//glTexImage2D(			// Upload this pixel data to our new OpenGL texture
	//	GL_TEXTURE_2D,		// Creating this as a 2d texture
	//	0,					// Which mipmap level to use as the "root" (0 = the highest-quality, full-res image), if mipmaps are enabled
	//	internalFormat,		// Type of texel format we want OpenGL to use for this texture internally on the video card
	//	dimensions.x,		// Texel-width of image; for maximum compatibility, use 2^N + 2^B, where N is some integer in the range [3,11], and B is the border thickness [0,1]
	//	dimensions.y,		// Texel-height of image; for maximum compatibility, use 2^M + 2^B, where M is some integer in the range [3,11], and B is the border thickness [0,1]
	//	0,					// Border size, in texels (must be 0 or 1, recommend 0)
	//	bufferFormat,		// Pixel format describing the composition of the pixel data in buffer
	//	GL_UNSIGNED_BYTE,	// Pixel color components are unsigned bytes (one byte per color channel/component)
	//	texelData);		// Address of the actual pixel data bytes/buffer in system memory

	//m_loadedTextures.push_back(newTexture);
	return newTexture;
}

//--------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromImage(Image const& image)
{
	TextureCreateInfo ci;
	ci.m_name = image.GetImageFilePath();
	ci.m_dimensions = image.GetDimensions();
	ci.m_initialData = image.GetRawData();

	IntVec2 dim = image.GetDimensions();
	size_t byteSize = dim.x * dim.y * sizeof(Rgba8);
	ci.m_initialDataByteSize = byteSize;

	Texture* texture = CreateTexture(ci);

	//HRESULT hr = m_device->CreateShaderResourceView( texture->m_texture, NULL, &texture->m_shaderResourceView );

	//if (!SUCCEEDED(hr))
	//{
	//	ERROR_AND_DIE("Faild to create shader resource view for texture");
	//}

	return texture;
}

//--------------------------------------------------------------------------------------------
BitmapFont* Renderer::GetBitmapFontForFileName(char const* bitmapFontFileWithNoExtension)
{
	for (int fontIdx = 0; fontIdx < m_loadedFonts.size(); fontIdx++)
	{
		BitmapFont* bitmapFont = m_loadedFonts[fontIdx];
		if (strcmp(bitmapFont->m_fontFilePathNameWithNoExtension.c_str(), bitmapFontFileWithNoExtension) == 0)
		{
			return bitmapFont;
		}
	}

	return nullptr;
}

BitmapFont* Renderer::CreateBitmapFont(char const* bitmapFontFileWithNoExtension)
{
	std::string bitmapFontPath = bitmapFontFileWithNoExtension;
	bitmapFontPath += ".png";

	Texture* bitmapTexture = CreateOrGetTextureFromFile(bitmapFontPath.c_str());
	BitmapFont* newBitmapFont = new BitmapFont(bitmapFontFileWithNoExtension, *bitmapTexture);

	m_loadedFonts.push_back(newBitmapFont);

	return newBitmapFont;
}

//--------------------------------------------------------------------------------------------
Shader* Renderer::CreateOrGetShader(const char* shaderName)
{
	Shader* existingShader = GetShaderForName( shaderName );
	if (existingShader)
	{
		return existingShader;
	}

	Shader* newShader = CreateShader( shaderName );

	return newShader;
}

//--------------------------------------------------------------------------------------------
void Renderer::BindShaderByName(const char* shaderName)
{
	Shader* shader = GetShaderForName( shaderName );

	if (!shader)
	{
		//log to console, or warning?
		ERROR_RECOVERABLE(Stringf("Tried to bind shader that does not exist. Shader name = %s", shaderName))
	}

	BindShader(shader);
}

//--------------------------------------------------------------------------------------------
void Renderer::BindShader(Shader* shader)
{
	if (shader == nullptr)
	{
		m_currentShader = m_defaultShader;

		m_deviceContext->VSSetShader(m_defaultShader->m_vertexShader, NULL, 0);
		m_deviceContext->PSSetShader(m_defaultShader->m_pixelShader, NULL, 0);
	}
	else
	{
		m_currentShader = shader;

		m_deviceContext->VSSetShader( shader->m_vertexShader, NULL, 0 );
		m_deviceContext->PSSetShader( shader->m_pixelShader, NULL, 0 );
	}
}

//--------------------------------------------------------------------------------------------
Shader* Renderer::GetShaderForName(const char* shaderName) const
{
	Shader* shader = nullptr;
	for (int shaderIdx = 0; shaderIdx < m_loadedShaders.size(); shaderIdx++)
	{
		if(strcmp(m_loadedShaders[shaderIdx]->GetName().c_str(), shaderName) == 0)
		{
			shader = m_loadedShaders[shaderIdx];
		}
	}

	return shader;
}

//--------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(const char* shaderName, char const* shaderSource)
{
	std::vector<uint8_t> vertexShaderByteCode;
	std::vector<uint8_t> pixelShaderByteCode;

	ShaderConfig shaderConfig;
	shaderConfig.m_name = shaderName;
	
	Shader* newShader = new Shader( shaderConfig );
	CompileShaderToByteCode( vertexShaderByteCode, shaderName, shaderSource, newShader->m_config.m_vertexEntryPoint.c_str(), "vs_5_0" );
	CompileShaderToByteCode( pixelShaderByteCode, shaderName, shaderSource, newShader->m_config.m_pixelEntryPoint.c_str(), "ps_5_0" );
	
	//Create vertex shader
	HRESULT hr = m_device->CreateVertexShader( vertexShaderByteCode.data(), vertexShaderByteCode.size(), NULL, &(newShader->m_vertexShader) );
	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create vertex shader");
	}

	//Create input layout
	//#ToDo shader reflection
	D3D11_INPUT_ELEMENT_DESC* inputDesc;
	UINT numElements = 3;
	//PCU input layout
	D3D11_INPUT_ELEMENT_DESC inputElementDescPCU[] =
	{
		{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"COLOR",0,DXGI_FORMAT_R8G8B8A8_UNORM,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
	};

	//PNCU input layout
	D3D11_INPUT_ELEMENT_DESC inputElementDescPNCU[] =
	{
		{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"NORMAL",0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"COLOR",0,DXGI_FORMAT_R8G8B8A8_UNORM,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
	};

	//Skinned vertex input layout
	D3D11_INPUT_ELEMENT_DESC inputElementDescSkinned[] =
	{
		{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"NORMAL",0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"COLOR",0,DXGI_FORMAT_R8G8B8A8_UNORM,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"BLENDINDICES",0,DXGI_FORMAT_R8G8B8A8_UINT, 0,D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"BLENDWEIGHT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
	};

	//skinned morph target input layout
	D3D11_INPUT_ELEMENT_DESC inputElementDescMorph[] =
	{
		{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"NORMAL",0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"COLOR",0,DXGI_FORMAT_R8G8B8A8_UNORM,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,D3D11_APPEND_ALIGNED_ELEMENT,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"BLENDINDICES",0,DXGI_FORMAT_R8G8B8A8_UINT, 0,D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"BLENDWEIGHT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"POSITIONT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
	};


	inputDesc = inputElementDescPCU;
	if ( shaderConfig.m_name.find("Lit") != std::string::npos )
	{
		inputDesc = inputElementDescPNCU;
		numElements = 4;
	}

	if (shaderConfig.m_name.find("Skinned") != std::string::npos)
	{
		inputDesc = inputElementDescSkinned;
		numElements = 6;
	}

	if (shaderConfig.m_name.find("Morph") != std::string::npos)
	{
		inputDesc = inputElementDescMorph;
		numElements = 7;
	}

	hr = m_device->CreateInputLayout(
		inputDesc,
		numElements,/*this should be 3 or 4*/
		vertexShaderByteCode.data(),
		vertexShaderByteCode.size(),
		&(newShader->m_inputLayout)
	);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create input layout");
	}

	//Create pixel shader
	hr = m_device->CreatePixelShader( pixelShaderByteCode.data(), pixelShaderByteCode.size(), NULL, &(newShader->m_pixelShader) );

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create pixel shader");
	}

	//#ToDo give debug names to shaders.

	m_loadedShaders.push_back(newShader);
	return newShader;
}

//--------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(char const* shaderName)
{
	std::string shaderNameWithExension = shaderName;
	shaderNameWithExension += ".hlsl";

	std::string shaderSource;
	FileReadToString(shaderSource, shaderNameWithExension);

	Shader* newShader = CreateShader(shaderName, shaderSource.c_str());

	return newShader;
}

//--------------------------------------------------------------------------------------------
//proper thing here would be to return bool, dump the error message, then handle error in calling function.
void Renderer::CompileShaderToByteCode(std::vector<unsigned char>& outByteCode, char const* name, char const* source, 
										char const* entryPoint, char const* target)
{
	//use name for debug printing information
	UNUSED(name);
	//compile vertex shader
	size_t dataSize = strlen(source);
	UINT shaderFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
	ID3DBlob* shaderBlob = nullptr;
	ID3DBlob* errorMSGBlob = nullptr;

#ifdef ENGINE_DEBUG_RENDER
	shaderFlags = D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	HRESULT hr = D3DCompile(source,	dataSize, NULL, NULL, NULL,	entryPoint, target,	shaderFlags, 0,	&shaderBlob, &errorMSGBlob);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE(Stringf("%s",errorMSGBlob->GetBufferPointer()));
	}

	//copy shader blob over to shader byte code
	outByteCode.resize(shaderBlob->GetBufferSize());
	std::memcpy(outByteCode.data(),shaderBlob->GetBufferPointer(),shaderBlob->GetBufferSize());

	DX_SAFE_RELEASE(shaderBlob);
	DX_SAFE_RELEASE(errorMSGBlob);
}

//--------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer(size_t const size)
{
	VertexBuffer* newBuffer = new VertexBuffer(size);
	AllocateVertexBuffer(size, newBuffer);
	SetDebugName(newBuffer->m_buffer, "vertexBuffer");
	return newBuffer;
}

//--------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer(size_t const size, unsigned int stride)
{
	VertexBuffer* newBuffer = new VertexBuffer(size, stride);
	AllocateVertexBuffer(size, newBuffer);
	SetDebugName(newBuffer->m_buffer, "vertexBuffer with stride");
	return newBuffer;
}

//--------------------------------------------------------------------------------------------
void Renderer::AllocateVertexBuffer(size_t size, VertexBuffer* vbo)
{
	DX_SAFE_RELEASE(vbo->m_buffer)
	//create vertex buffer
	D3D11_BUFFER_DESC pDesc = {0};
	pDesc.Usage = D3D11_USAGE_DYNAMIC;
	pDesc.ByteWidth = UINT(size) * vbo->GetStride();
	pDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	pDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&pDesc, NULL, &(vbo->m_buffer));

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create Vertex Buffer");
	}

	vbo->m_size = size;
}

//--------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(void const* data, size_t size, VertexBuffer* vbo)
{
	if(size > vbo->m_size)
	{
		AllocateVertexBuffer(size,vbo);
	}

	//copy vertex buffer data from the CPU to the GPU
	D3D11_MAPPED_SUBRESOURCE pMappedResource;

	HRESULT hr = m_deviceContext->Map(vbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &pMappedResource);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Device context 'Map' function failed");
	}

	std::memcpy(pMappedResource.pData, data, size * vbo->GetStride());

	m_deviceContext->Unmap(vbo->m_buffer, 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(void const* data, size_t size, ConstantBuffer* cbo)
{
	if(size > cbo->m_size)
	{
		AllocateConstantBuffer(size, cbo);
	}

	//copy vertex buffer data from the CPU to the GPU
	D3D11_MAPPED_SUBRESOURCE pMappedResource;

	HRESULT hr = m_deviceContext->Map(cbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &pMappedResource);

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Device context 'Map' function failed");
	}

	std::memcpy(pMappedResource.pData, data, size);

	m_deviceContext->Unmap(cbo->m_buffer, 0);
}

//--------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU( void const* data, size_t size, IndexBuffer* ibo)
{
	if ( size > ibo->m_size )
	{
		AllocateIndexBuffer(size, ibo);
	}

	//copy index buffer data from CPU to GPU
	D3D11_MAPPED_SUBRESOURCE pMappedResource;

	HRESULT hr = m_deviceContext->Map( ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &pMappedResource);

	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE( "Deviced context 'Map' function failed when copying index buffer data to GPU" );
	}

	std::memcpy(pMappedResource.pData, data, (size * ibo->GetStride()));

	m_deviceContext->Unmap( ibo->m_buffer, 0 );
}

//--------------------------------------------------------------------------------------------
void Renderer::BindIndexBuffer(IndexBuffer* ibo)
{
	m_deviceContext->IASetIndexBuffer( ibo->m_buffer, DXGI_FORMAT_R32_UINT ,0 );
}

//--------------------------------------------------------------------------------------------
void Renderer::BindConstantBuffer(int slot, ConstantBuffer* cbo)
{
	m_deviceContext->VSSetConstantBuffers( slot, 1, &(cbo->m_buffer) );
	m_deviceContext->PSSetConstantBuffers( slot, 1, &(cbo->m_buffer) );
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawIMGUIWindows()
{
	m_wasImguiRendered = true;
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

//--------------------------------------------------------------------------------------------
void Renderer::SetDebugName(ID3D11DeviceChild* object, char const* name)
{
#if defined(ENGINE_DEBUG_RENDER)
	HRESULT hr = object->SetPrivateData( WKPDID_D3DDebugObjectName, (UINT) strlen( name ) , name );

	if (!SUCCEEDED(hr))
	{
		ERROR_RECOVERABLE(Stringf("Failed to set debug name for %s", name));
	}
#else
	UNUSED(object);
	UNUSED(name);
#endif
}

//--------------------------------------------------------------------------------------------
void Renderer::BindVertexBuffer(VertexBuffer* vbo)
{
	UINT stride = vbo->GetStride();
	UINT pOffsets = 0;
	m_deviceContext->IASetVertexBuffers(0, 1, &(vbo->m_buffer), &stride, &pOffsets); // bind array of vertex buffers to input assembler stage
	m_deviceContext->IASetInputLayout(m_currentShader->m_inputLayout);
	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer(VertexBuffer* vbo, int vertexCount, int vertexOffset /*= 0 */)
{
	CopyCPUToGPU(&m_currentModelConstants, sizeof(ModelConstants), m_modelCBO);
	BindConstantBuffer(modelConstantBufferSlot, m_modelCBO);

	BindVertexBuffer( vbo );

	m_deviceContext->Draw( vertexCount, vertexOffset );
}

//--------------------------------------------------------------------------------------------
IndexBuffer* Renderer::CreateIndexBuffer(size_t const size)
{
	IndexBuffer* newIBO = new IndexBuffer(size);
	AllocateIndexBuffer( size, newIBO );
	SetDebugName(newIBO->m_buffer, "Index buffer");
	return newIBO;
}

//--------------------------------------------------------------------------------------------
void Renderer::DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo)
{
	//this assumes the vbo and ibo data have already been sent to the GPU
	BindVertexBuffer( vbo );
	BindIndexBuffer( ibo );
	//note we could save a constant buffer of the model matrix in game code and copy and bind it there instead of every draw call.
	CopyCPUToGPU(&m_currentModelConstants, sizeof(ModelConstants), m_modelCBO);
	BindConstantBuffer(modelConstantBufferSlot, m_modelCBO);

	m_deviceContext->DrawIndexed( UINT(ibo->m_size ), UINT(0) ,INT(0) );
}

//--------------------------------------------------------------------------------------------
void Renderer::AllocateIndexBuffer( size_t size, IndexBuffer* ibo )
{
	DX_SAFE_RELEASE(ibo->m_buffer);
	D3D11_BUFFER_DESC pDesc = {0};
	pDesc.Usage = D3D11_USAGE_DYNAMIC;
	pDesc.ByteWidth = ibo->GetStride() * UINT(size);
	pDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	pDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer( &pDesc, NULL, &(ibo->m_buffer) );

	if (!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create Index Buffer");
	}

	ibo->m_size = size;
}

//--------------------------------------------------------------------------------------------
ConstantBuffer* Renderer::CreateConstantBuffer(size_t const size)
{
	ConstantBuffer* newCBO = new ConstantBuffer(size);
	AllocateConstantBuffer(size, newCBO);
	SetDebugName(newCBO->m_buffer, "constant buffer");
	return newCBO;
}

//--------------------------------------------------------------------------------------------
void Renderer::AllocateConstantBuffer(size_t const size, ConstantBuffer* cbo)
{
	DX_SAFE_RELEASE(cbo->m_buffer);
	D3D11_BUFFER_DESC pDesc ={0};
	pDesc.Usage = D3D11_USAGE_DYNAMIC;
	//is this right?
	pDesc.ByteWidth = UINT(size);
	pDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	pDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&pDesc, NULL, &(cbo->m_buffer));

	if(!SUCCEEDED(hr))
	{
		ERROR_AND_DIE("Failed to create Constant Buffer");
	}

	cbo->m_size = size;
}
