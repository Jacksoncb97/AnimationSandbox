#pragma once
#include <string>

//--------------------------------------------------------------------------------------------
//Forward Declarations
//--------------------------------------------------------------------------------------------
class Renderer;
class Clock;
class Camera;
struct Vec3;
struct Rgba8;
struct AABB3;
struct Mat44;
struct Vec2;

//--------------------------------------------------------------------------------------------
enum class DebugRenderMode
{
	ALWAYS,
	USEDEPTH,
	XRAY
};

//--------------------------------------------------------------------------------------------
struct DebugRenderConfig
{
	Renderer*	m_renderer = nullptr;
	bool		m_startHidden = false;
};

//--------------------------------------------------------------------------------------------
//Setup
void DebugRenderSystemStartup( DebugRenderConfig const& config );
void DebugRenderSystemShutDown();

//Control
void DebugRenderSetVisible();
void DebugRenderSetHidden();
void DebugRenderClear();
void DebugRenderSetParentClock( Clock& parent );
//Butler Said I could do this
void DebugRenderSetClockDilation( double dilation );
Clock const& DebugRenderGetClock();

//Output
void DebugRenderBeginFrame();
void DebugRenderWorld( Camera const& camera );
void DebugRenderScreen( Camera const& camera );
void DebugRenderEndFrame();

//Geometry
void DebugAddWorldPoint( Vec3 const& pos, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldLine( Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldWireCylinder( Vec3 const& base, Vec3 const& top, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldWireSphere( Vec3 const& center, float radius, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldArrow( Vec3 const& start, Vec3 const& end, float radius, float duration, Rgba8 const& baseColor, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldBox( AABB3 const& bounds, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldBasis( Mat44 const& basis, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode, float size = 1.f );
void DebugAddWorldText( std::string const& text, Mat44 const& transform, float textHeight, 
						Vec2 const& alignment, float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddWorldBillboardText( std::string const& text, Vec3 const& origin, float textHeight, Vec2 const& alignment,
								float duration, Rgba8 const& startColor, Rgba8 const& endColor, DebugRenderMode mode );
void DebugAddScreenText( std::string const& text, Vec2 const& position, float duration, Vec2 const& alignment,
						float size, Rgba8 const& startColor, Rgba8 const& endColor );
void DebugAddMessage( std::string const& text, float duration, Rgba8 const& startColor, Rgba8 const& endColor );
