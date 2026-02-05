#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Net/NetSystem.hpp"
#include "Engine/Renderer/Window.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Animation/AnimResourceManager.hpp"
#include "Engine/Core/JobSystem.hpp"

//--------------------------------------------------------------------------------------------
App*		g_theApp = nullptr;
Game*		g_theGame = nullptr;
Renderer*   g_theRenderer = nullptr;
InputSystem* g_theInputSystem = nullptr;
AudioSystem* g_theAudioSystem = nullptr;
Window*		 g_theWindow = nullptr;
BitmapFont*  g_theFont = nullptr;
JobSystem*	g_theJobSystem = nullptr;
NetSystem*	g_theNetSystem = nullptr;
AnimResourceManager* g_animResources = nullptr;


//--------------------------------------------------------------------------------------------
App::App() {}

App::~App() {}

//--------------------------------------------------------------------------------------------
bool CloseApp( EventArgs& args )
{
	UNUSED(args);
	g_theApp->HandleQuitRequested();
	return true;
}

//--------------------------------------------------------------------------------------------
bool Controls( EventArgs& args )
{
	UNUSED(args);
	g_theConsole->AddLine(DevConsole::INFO_MINOR,"");
	g_theConsole->AddLine( DevConsole::INFO_MAJOR, "-------Controls-------");
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "~ - toggle dev console" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "M - change to free mouse mode" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "V - change to 'view' (locked mouse) mode" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "O - change to Orbit Camera mode" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "R - reset orbit camera" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "F - change to FreeFly Camera mode" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "WASD - move camera Horizontally ('view mode' only)" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "Q/E - move camera Up/down ('view mode' only)" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "Mouse movement - control camera yaw/pitch" );
	g_theConsole->AddLine( DevConsole::INFO_MINOR, "Mouse scroll wheel - zoom in/out (orbit mode)" );
	g_theConsole->AddLine(DevConsole::INFO_MAJOR,"----------------------");
	return true;
}

//--------------------------------------------------------------------------------------------
void App::Startup()
{
	PopulateGameConfigBlackBoard();

	//initialize engine systems
	EventSystemConfig eventConfig;
	g_theEventSystem = new EventSystem( eventConfig );

	InputSystemConfig inputConfig;
	g_theInputSystem = new InputSystem(inputConfig);

	WindowConfig windowConfig;
	windowConfig.m_windowTitle = "Animation Demo";
	windowConfig.m_clientAspect = 2.f;
	windowConfig.m_inputSystem = g_theInputSystem;
	windowConfig.m_clientFraction = 1.f;
	g_theWindow = new Window(windowConfig);

	RenderConfig renderConfig;
	renderConfig.m_window = g_theWindow;
	g_theRenderer = new Renderer(renderConfig);

	NetConfig netConfig;
	g_theNetSystem = new NetSystem(netConfig);

	DevConsoleConfig consoleConfig;
	consoleConfig.m_renderer = g_theRenderer;
	consoleConfig.m_fontAspect = 0.6f;
	g_theConsole = new DevConsole( consoleConfig );

	AudioSystemConfig audioConfig;
	g_theAudioSystem = new AudioSystem(audioConfig);

	JobSystemConfig jobConfig;
	jobConfig.m_numWorkerThreads = std::thread::hardware_concurrency();
	g_theJobSystem = new JobSystem(jobConfig);

	g_theNetSystem->Startup();
	g_theConsole->Startup();
	g_theEventSystem->Startup();
	g_theInputSystem->Startup();
	g_theWindow->Startup();
	g_theRenderer->Startup();
	g_theAudioSystem->Startup();
	g_theJobSystem->Startup();

	std::string fontPath = g_gameConfigBlackBoard.GetValue("defaultFont", "");
	g_theFont = g_theRenderer->CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");

	SubscribeEventCallbackFunction( "closeApp", CloseApp );
	SubscribeEventCallbackFunction( "controls", Controls );

	g_animResources = new AnimResourceManager();

	//initialize game
	g_theGame = new Game();
	g_theGame->Startup();
}

//--------------------------------------------------------------------------------------------
void App::Shutdown()
{
	delete g_theGame;
	g_theGame = nullptr;

	delete g_animResources;
	g_animResources = nullptr;

	g_theJobSystem->Shutdown();
	g_theAudioSystem->Shutdown();
	g_theRenderer->Shutdown();
	g_theWindow->Shutdown();
	g_theInputSystem->Shutdown();
	g_theEventSystem->Shutdown();
	g_theConsole->Shutdown();
	g_theNetSystem->Shutdown();

	delete g_theNetSystem;
	g_theNetSystem = nullptr;

	delete g_theJobSystem;
	g_theJobSystem = nullptr;

	delete g_theAudioSystem;
	g_theAudioSystem = nullptr;

	delete g_theConsole;
	g_theConsole = nullptr;

	delete g_theRenderer;
	g_theRenderer = nullptr;

	delete g_theWindow;
	g_theWindow = nullptr;

	delete g_theInputSystem;
	g_theInputSystem = nullptr;

	delete g_theEventSystem;
	g_theEventSystem = nullptr;
}

//--------------------------------------------------------------------------------------------
void App::Run()
{
	while (!IsQuitting())
	{
		RunFrame();
	}
}

//--------------------------------------------------------------------------------------------
void App::PopulateGameConfigBlackBoard()
{
	tinyxml2::XMLDocument gameConfigDoc;
	gameConfigDoc.LoadFile("Data/GameConfig.xml");
	XmlElement* rootElement = gameConfigDoc.RootElement();

	g_gameConfigBlackBoard.PopulateFromXmlElementAttributes(*rootElement);
}

//--------------------------------------------------------------------------------------------
void App::RunFrame()
{
	double deltaSeconds = Clock::GetSystemClock().GetDeltaTime();

	BeginFrame();
	Update((float)deltaSeconds);
	Render();
	EndFrame();
}

//--------------------------------------------------------------------------------------------
bool App::HandleQuitRequested()
{
	m_isQuitting = true;
	return m_isQuitting;
}

//--------------------------------------------------------------------------------------------
void App::BeginFrame()
{
	Clock::SystemBeginFrame();
	g_theNetSystem->BeginFrame();
	g_theConsole->BeginFrame();
	g_theEventSystem->BeginFrame();
	g_theInputSystem->BeginFrame();
	g_theWindow->BeginFrame();
	g_theRenderer->BeginFrame();
	g_theAudioSystem->BeginFrame();
	g_theJobSystem->BeginFrame();
}

//--------------------------------------------------------------------------------------------
void App::Update(float deltaSeconds)
{
	UpdateFromKeys(deltaSeconds);
	UpdateFromController(deltaSeconds);
	g_theGame->Update(deltaSeconds);
}

//--------------------------------------------------------------------------------------------
void App::Render() const
{
	g_theRenderer->ClearScreen(Rgba8(129, 176, 252, 255));
	g_theGame->Render();
}

//--------------------------------------------------------------------------------------------
void App::EndFrame()
{
	g_theNetSystem->EndFrame();
	g_theConsole->EndFrame();
	g_theEventSystem->EndFrame();
	g_theInputSystem->EndFrame();
	g_theRenderer->EndFrame();
	g_theWindow->EndFrame();
	g_theAudioSystem->EndFrame();
	g_theJobSystem->EndFrame();
}

//--------------------------------------------------------------------------------------------
void App::UpdateFromKeys(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	if (g_theInputSystem->WasKeyJustPressed(KEYCODE_TILDE))
	{
		g_theConsole->ToggleMode( DevConsoleMode::OPEN_FULL );
	}

	if (g_theConsole->IsOpen())
	{
		g_theInputSystem->ClearKeyInput();
	}

	if (g_theInputSystem->WasKeyJustPressed(KEYCODE_ESC))
	{
		HandleQuitRequested();
	}
}

//--------------------------------------------------------------------------------------------
void App::UpdateFromController(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}
