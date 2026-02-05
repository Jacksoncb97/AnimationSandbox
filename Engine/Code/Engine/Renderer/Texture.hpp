#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/EngineCommon.hpp"

class TextureView;
struct TextureViewInfo;
class Renderer;
struct ID3D11Texture2D;
struct ID3D11ShaderResourceView;

//--------------------------------------------------------------------------------------------
enum TextureBindFlagBit
{
	TEXTURE_BIND_NONE = 0,
	TEXTURE_BIND_SHADER_RESOURCE_BIT = (1 << 0),
	TEXTURE_BIND_RENDER_TARGET_BIT = (1 << 1),
	TEXTURE_BIND_DEPTH_STENCIL_BIT = (1 << 2)
};

//--------------------------------------------------------------------------------------------
enum class TextureFormat : int
{
	R8G8B8A8_UNORM,
	D24_UNORM_S8_UINT,
	R24G8_TYPELESS
};

//--------------------------------------------------------------------------------------------
enum class MemoryHint : int
{
	STATIC, //write one, gpu read many
	GPU, //gpu write, gpu read memory (cpu can't see it)
	DYNAMIC, //cpu read/write, gpu read
	//staging, gpu write, cpu read
};

//--------------------------------------------------------------------------------------------
typedef unsigned int TextureBindFlags;

//--------------------------------------------------------------------------------------------
struct TextureCreateInfo
{
	std::string m_name;
	IntVec2 m_dimensions;
	TextureFormat m_format = TextureFormat::R8G8B8A8_UNORM;
	TextureBindFlags m_bindFlags = TEXTURE_BIND_SHADER_RESOURCE_BIT;
	MemoryHint m_memoryHint = MemoryHint::STATIC;

	void const* m_initialData = nullptr;
	size_t m_initialDataByteSize = 0;

	ID3D11Texture2D* m_handle = nullptr;
};


//--------------------------------------------------------------------------------------------
struct TextureViewInfo
{
	TextureBindFlagBit type;

	inline bool operator==(TextureViewInfo const& info)
	{
		return type == info.type;
	}
};

//--------------------------------------------------------------------------------------------
class Texture
{
	friend class Renderer;

private:
	Texture() {};
	Texture( char const* imagefilePath, IntVec2 dimensions );
	Texture ( Texture const& copy ) = delete; //no copying allowed, this represents GPU memory
	//does anything need to be done in the destructor?
	~Texture();

public:
	IntVec2				GetDimensions() const		{ return m_dimensions; }
	std::string	const&	GetImageFilePath() const	{ return m_name; }

	TextureView* GetShaderResourceView();
	TextureView* GetDepthStencilView();
	TextureView* GetRenderTargetView();
	TextureView* FindOrCreateView(TextureViewInfo const& vi);

protected:
	Renderer* m_owner = nullptr;
	std::string			m_name;
	IntVec2				m_dimensions;
	TextureBindFlags	m_bindFlags = TEXTURE_BIND_NONE;
	TextureFormat		m_format = TextureFormat::R8G8B8A8_UNORM;

	ID3D11Texture2D*			m_texture = nullptr;
	std::vector<TextureView*> m_views;
};
