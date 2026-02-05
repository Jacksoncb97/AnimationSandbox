 #pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
class Window;
struct TextureCreateInfo;
class Texture;
class BitmapFont;
class Shader;
class VertexBuffer;
class ConstantBuffer;
class IndexBuffer;
class Image;

//--------------------------------------------------------------------------------------------
struct ModelConstants
{
	Mat44 modelMatrix;
	float modelColor[4] ={1.f,1.f,1.f,1.f}; //white by default	
};

constexpr int modelConstantBufferSlot = 3;
//--------------------------------------------------------------------------------------------

//DX3D11 forward declarations
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
struct ID3D11RenderTargetView;
struct ID3D11RasterizerState;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11DeviceChild;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11Texture2D;

//safe DX11 release macro
#define DX_SAFE_RELEASE(dxObject)					\
{													\
	if ((dxObject) != nullptr)						\
	{												\
		(dxObject)->Release();						\
		(dxObject) = nullptr;						\
	}												\
}													\

//--------------------------------------------------------------------------------------------
struct RenderConfig
{
	Window* m_window = nullptr;
};

//--------------------------------------------------------------------------------------------
enum class BlendMode
{
	ALPHA,
	ADDITIVE,
	BLENDMODE_OPAQUE
};

enum class CullMode
{
	NONE,
	FRONT,
	BACK
};

enum class FillMode
{
	SOLID,
	WIREFRAME
};

enum class WindingOrder
{
	CLOCKWISE,
	COUNTERCLOCKWISE
};

enum class DepthTest
{
	ALWAYS,
	NEVER,
	EQUAL,
	NOTEQUAL,
	LESS,
	LESSEQUAL,
	GREATER,
	GREATEREQUAL
};

enum class SamplerMode
{
	POINT_CLAMP,
	POINT_WRAP,
	BILINEAR_CLAMP,
	BILINEAR_WRAP,
};

//--------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer(RenderConfig const& config);
	~Renderer();

	void Startup();
	void BeginFrame();
	void EndFrame();
	void Shutdown();

	ID3D11Device* GetDevice() const;

	void ClearScreen(const Rgba8& clearColor);
	void BeginCamera(const Camera& camera);
	void EndCamera(const Camera& camera);

	void ApplyEffect(Shader* effect);

	void DrawVertexArray( std::vector<Vertex_PCU> const& vertexes );
	void DrawVertexArray(int numvertexes, const Vertex_PCU* vertexes);
	void DrawVertexArray( Vertex_PCU const* verticies, int numVerticies, int vertexOffset = 0 );
	void DrawVertexArray( int numVertexes, Vertex_PNCU const* vertexes );
	void DrawVertexArray( std::vector<Vertex_PNCU> const& vertexes );
	
	void SetSunDirection( Vec3 const& direction );
	void SetSunIntensity( float intensity );
	void SetAmbientIntensity( float intensity );

	Texture*	CreateOrGetTextureFromFile( char const* imageFilePath );
	Texture*	CreateTexture(TextureCreateInfo const& createInfo);
	void	DestroyTexture(Texture* texture);

	BitmapFont* CreateOrGetBitmapFont( char const* bitmapFontFileWithNoExtension );
	Shader*		CreateOrGetShader( const char* shaderName );
	void BindTexture(const Texture* texture, int slot = 0);
	void SetBlendMode( BlendMode blendMode );

	void ClearDepth( float value = 1.0f );
	void SetDepthStencilState( DepthTest depthTest, bool writeDepth );
	void SetRasterizerState( CullMode cullMode, FillMode fillMode, WindingOrder windingOrder );

	void SetModelMatrix( Mat44 const& modelMatrix );
	void SetModelColor( Rgba8 const& color );
	void SetSamplerMode( SamplerMode samplerMode );

	Camera const& GetCurrentCamera() const;

	VertexBuffer*	CreateVertexBuffer( size_t const size );
	VertexBuffer*	CreateVertexBuffer( size_t const size, unsigned int stride );

	IndexBuffer*	CreateIndexBuffer( size_t const size );
	void			DrawIndexedVertexBuffer( VertexBuffer* vbo, IndexBuffer* ibo );
	void			DrawVertexBuffer( VertexBuffer* vbo, int vertexCount, int vertexOffset = 0 );
	void			CopyCPUToGPU( void const* data, size_t size, VertexBuffer* vbo );
	void			CopyCPUToGPU( void const* data, size_t size, IndexBuffer* ibo );

	void		BindShaderByName( const char* shaderName );
	void		BindShader( Shader* shader );

	ConstantBuffer* CreateConstantBuffer( size_t const size );
	void			CopyCPUToGPU( void const* data, size_t size, ConstantBuffer* cbo );
	void			BindConstantBuffer( int slot, ConstantBuffer* cbo );

	void		DrawIMGUIWindows();

private:
	void CreateRenderContext();
	void CreateDX11DeviceAndSwapChain();
	void CreateBackBuffer();
	void SetViewport();
	void SetViewportFromCamera();
	void CreateDepthStencil();

	Texture* GetCurrentColorTarget() const;
	Texture* GetCurrentDepthTarget() const;
	Texture* GetActiveColorTarget() const;
	Texture* GetBackupColorTarget() const;

	void	CopyTextureWithShader(Texture* src, Texture* dst, Shader* effect);
	void	CopyTexture(Texture* dst, Texture* src);

	Texture* GetTextureForFileName( char const* imageFilePath ) const;
	Texture* CreateTextureFromFile( char const* imageFilePath );
	Texture* CreateTextureFromData(char const* name,IntVec2 dimensions,int bytesPerTexel,uint8_t* texelData);
	Texture* CreateTextureFromImage( Image const& image );

	BitmapFont* GetBitmapFontForFileName( char const* bitmapFontFileWithNoExtension );
	BitmapFont* CreateBitmapFont( char const* bitmapFontFileWithNoExtension );

	Shader*		GetShaderForName( const char* shaderName ) const;
	Shader*		CreateShader( const char* shaderName, char const* shaderSource );
	Shader*		CreateShader( char const* shaderName );
	void		CompileShaderToByteCode( std::vector<unsigned char>& outByteCode, char const* name, 
											char const* source, char const* entryPoint, char const* target );
	
	void			AllocateVertexBuffer( size_t size, VertexBuffer* vbo );
	void			BindVertexBuffer( VertexBuffer* vbo );

	void			AllocateIndexBuffer( size_t size, IndexBuffer* ibo );
	void			BindIndexBuffer( IndexBuffer* ibo );

	void			AllocateConstantBuffer( size_t const size, ConstantBuffer* cbo );

	void			BindSamplerState();

	void			SetDebugName( ID3D11DeviceChild* object, char const* name );

protected:
	ID3D11Device*			m_device = nullptr;
	ID3D11DeviceContext*	m_deviceContext = nullptr;
	IDXGISwapChain*			m_swapChain = nullptr;
	ID3D11RasterizerState*	m_rasterizerState = nullptr;

private:
	RenderConfig m_renderConfig;

	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
	std::vector<Shader*>	m_loadedShaders;

	Shader const*			m_currentShader = nullptr;
	Shader const*			m_defaultShader = nullptr;

	VertexBuffer*			m_immediateVBO_PCU = nullptr;
	VertexBuffer*			m_immediateVBO_PNCU = nullptr;

	ConstantBuffer*			m_cameraCBO = nullptr;
	ConstantBuffer*			m_modelCBO = nullptr;
	ConstantBuffer*			m_lightCBO = nullptr;

	Vec3					m_sunDirection = Vec3(0.f, 0.f, -1.f);
	float					m_sunIntensity = 1.f;
	float					m_ambientIntensity = 1.f;

	ModelConstants			m_currentModelConstants;

	ID3D11DepthStencilState*	m_depthStencilState = nullptr;
	Texture*					m_backBuffer = nullptr;
	Texture*					m_depthBuffer = nullptr;
	Texture*					m_colorTargets[2];
	int							m_activeColorIndex = 0;

	ID3D11BlendState*		m_blendState = nullptr;
	Texture*				m_defaultTexture = nullptr;
	ID3D11SamplerState*		m_samplerState = nullptr;
	void*					m_dxgiDebugModule = nullptr;
	void*					m_dxgiDebug = nullptr;
	Camera const*			m_currentCamera = nullptr;

	bool					m_wasImguiRendered = false;
};