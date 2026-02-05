#include "Game/Game.hpp"
#include "Game/App.hpp"
#include "Game/BlendSpecification1D.hpp"
#include "Game/BlendSpecification2D.hpp"
#include "Game/ViewerConfig.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Renderer/Window.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Animation/AnimResourceManager.hpp"
#include "Engine/Core/Time.hpp"
#include "ThirdParty/ImGUI/imgui.h"

//--------------------------------------------------------------------------------------------
Game::~Game()
{
}

//--------------------------------------------------------------------------------------------
void Game::Startup()
{
	DebugRenderClear();
	g_theInputSystem->SetMouseMode(true, false, false);

	g_theConsole->AddLine( DevConsole::INFO_MINOR, "Game startup called" );

	float screenSizeX = g_gameConfigBlackBoard.GetValue("screenSizeX", 1600.f);
	float screenAspect = g_gameConfigBlackBoard.GetValue("clientAspect", 2.0f);

	m_screenCamera.SetOrthoView(Vec2::ZERO, Vec2(screenSizeX, screenSizeX / screenAspect ));

	LoadSounds();
	LoadBlendSpecifications();
	ViewerConfig::LoadConfigs("Data/ViewerConfigs/Configs.xml");
	m_animViewer.LoadResources("Data/ViewerConfigs/FilesToLoad.xml");

	std::string intitialConfig = g_gameConfigBlackBoard.GetValue("initialConfig", "");
	m_animViewer.LoadConfig(intitialConfig.c_str());

	g_theRenderer->SetAmbientIntensity(0.5f);
	g_theRenderer->SetSunIntensity(0.5f);
	g_theRenderer->SetSunDirection(Vec3(-1.f, 0.f, -1.f));
}

//-------------------------------------------------------------------------------------------- 
void Game::Update(float deltaSeconds)
{
	UpdateGameState( deltaSeconds );
	UpdateViewMode( deltaSeconds );

	m_animViewer.Update( deltaSeconds );

	SetMouseMode();

	UpdateFromInput();
}

//--------------------------------------------------------------------------------------------
void Game::LoadBlendSpecifications()
{
	BlendSpecification1D::LoadBlendSpecifications("Data/Definitions/BlendSpecifications1D.xml");
	BlendSpecification2D::LoadBlendSpecifications("Data/Definitions/BlendSpecifications2D.xml");
}

//--------------------------------------------------------------------------------------------
void Game::UpdateViewMode(float deltaSeconds)
{
	switch(m_currentGameState)
	{
		case ViewState::VIEWING:
		{
			m_viewCamera.Update(deltaSeconds);
			break;
		}
	}
}

//--------------------------------------------------------------------------------------------
void Game::UpdateGameState(float deltaSeconds)
{
	UNUSED(deltaSeconds);
	if(m_nextGameState != m_currentGameState)
	{
		m_currentGameState = m_nextGameState;
	}
}

//--------------------------------------------------------------------------------------------
void Game::UpdateFromInput()
{
	if (g_theInputSystem->WasKeyJustPressed('M'))
	{
		m_nextGameState = ViewState::MENU;
	}

	if (g_theInputSystem->WasKeyJustPressed('V'))
	{
		m_nextGameState = ViewState::VIEWING;
	}

	if (g_theInputSystem->WasKeyJustPressed('P'))
	{
		m_clock.TogglePause();
	}

	if (g_theInputSystem->WasKeyJustPressed('O'))
	{
		m_clock.StepFrame();
	}

	if (g_theInputSystem->WasKeyJustPressed(KEYCODE_DOWNARROW))
	{
		m_clockTimeDilation -= 0.1f;
	}

	if (g_theInputSystem->WasKeyJustPressed(KEYCODE_UPARROW))
	{
		m_clockTimeDilation += 0.1f;
	}

	m_clock.SetTimeDilation(m_clockTimeDilation);
}

//--------------------------------------------------------------------------------------------
void Game::SetMouseMode()
{
	if (!g_theWindow->HasFocus())
	{
		g_theInputSystem->SetMouseMode(false, false, false);
	}
	else
	{
		if (g_theConsole->IsOpen())
		{
			g_theInputSystem->SetMouseMode(false, false, false);
		}
		else
		{
			switch(m_currentGameState)
			{
				case ViewState::VIEWING:	g_theInputSystem->SetMouseMode(true, false, true); break;
				default:					g_theInputSystem->SetMouseMode(false, false, false); break;
			}
		}
	}
}

//--------------------------------------------------------------------------------------------
void Game::Render() const
{
	RenderWorldElements();
	RenderScreenElements();
}

//--------------------------------------------------------------------------------------------
void Game::RenderWorldElements() const
{
 	g_theRenderer->BeginCamera( m_viewCamera.m_camera );
	g_theRenderer->SetDepthStencilState(DepthTest::LESSEQUAL, true);
	g_theRenderer->SetRasterizerState(CullMode::BACK, FillMode::SOLID, WindingOrder::COUNTERCLOCKWISE);
	g_theRenderer->SetSamplerMode(SamplerMode::BILINEAR_WRAP);

	m_viewCamera.RenderFocusPoint();
	m_grid.Render();
	m_animViewer.Render();

	g_theRenderer->EndCamera( m_viewCamera.m_camera );

	//g_theRenderer->ApplyEffect(g_theRenderer->CreateOrGetShader("Data/Shaders/Toon"));

	DebugRenderWorld(m_viewCamera.m_camera);
}
//--------------------------------------------------------------------------------------------
void Game::RenderScreenElements() const
{
	g_theRenderer->BeginCamera( m_screenCamera );
	g_theRenderer->SetDepthStencilState(DepthTest::ALWAYS,false);
	g_theRenderer->SetRasterizerState(CullMode::NONE, FillMode::SOLID, WindingOrder::COUNTERCLOCKWISE);
	g_theRenderer->SetSamplerMode(SamplerMode::POINT_CLAMP);

	g_theRenderer->DrawIMGUIWindows();
	g_theConsole->Render( AABB2( m_screenCamera.GetOrthoBottomLeft(), m_screenCamera.GetOrthoTopRight() ) );

	g_theRenderer->EndCamera( m_screenCamera );

	DebugRenderScreen(m_screenCamera);
}
