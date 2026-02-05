#pragma once
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include <string>

//--------------------------------------------------------------------------------------------
typedef size_t SoundPlayBackID;

//--------------------------------------------------------------------------------------------
class App;
class Game;
class Renderer;
class InputSystem;
class AudioSystem;
class Window;
class BitmapFont;
class JobSystem;
class NetSystem;
class AnimResourceManager;

//--------------------------------------------------------------------------------------------
extern App*			g_theApp;
extern Game*		g_theGame;
extern Renderer*	g_theRenderer;
extern InputSystem* g_theInputSystem;
extern AudioSystem* g_theAudioSystem;
extern Window*		g_theWindow;
extern BitmapFont*	g_theFont;
extern JobSystem*	g_theJobSystem;
extern NetSystem*	g_theNetSystem;
extern AnimResourceManager* g_animResources;

//--------------------------------------------------------------------------------------------
constexpr int MAX_NUM_BONES = 100;
constexpr int SKINNED_CONSTANTS_SLOT = 8;

//--------------------------------------------------------------------------------------------
struct SkinConstants
{
	Mat44 m_matrixPallette[MAX_NUM_BONES];
};

//--------------------------------------------------------------------------------------------
enum SOUND
{
	TEST_SOUND,
	RELOAD_SOUND,
	NUM_SOUNDS
};

void LoadSounds();
SoundPlayBackID PlaySound(SOUND sound);

void AddVertsForPosedSkeleton(VertexArray& verts, Skeleton const& skeleton, std::vector<Mat44>& modelJointTransforms);
std::string GetSimplifiedAnimName(std::string const& animName);
