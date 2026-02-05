#pragma once
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <string>
#include <vector>
#include <cstdint>

//should I just include NamedStrings in engine common?
class NamedStrings;
class EventSystem;
class Renderer;
class BitmapFont;
class DevConsole;

struct Rgba8;
struct AABB2;
struct IntVec2;
struct IntVec3;
struct Vec3;
struct Mat44;
struct Vec2;

extern NamedStrings g_gameConfigBlackBoard;
extern EventSystem*	g_theEventSystem;
extern DevConsole*	g_theConsole;

#define UNUSED(x) (void)(x);
#pragma warning( disable : 26812 ) //prefer enum class over enum
#pragma warning(error : 4335 ) //makes overriding variables an error
#pragma warning(error : 4244 ) //makes int to float an error
#pragma warning(error : 4305 ) //makes double to float an error
