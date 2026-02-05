#pragma once
#include "Game/GameCommon.hpp"
#include "Game/ViewCamera.hpp"
#include "Game/AnimViewer.hpp"
#include "Game/Grid.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Clock.hpp"

//--------------------------------------------------------------------------------------------
enum class ViewState
{
	UNKNOWN = -1,
	VIEWING,
	MENU
};

//--------------------------------------------------------------------------------------------
class Game
{
public:
	~Game();
	void Startup();
	void Update(float deltaSeconds);
	void Render() const;

private:
	void LoadBlendSpecifications();

	//game update functions
	void UpdateViewMode(float deltaSeconds);
	void UpdateGameState( float deltaSeconds );
	void UpdateFromInput();

	void SetMouseMode();

	//game rendering functions
	void RenderWorldElements() const;
	void RenderScreenElements() const;

public:
	Clock m_clock;
	Camera		m_screenCamera;

private:
	double		m_clockTimeDilation = 1.0;
	ViewCamera	m_viewCamera;

	Grid m_grid;
	AnimViewer m_animViewer;

	ViewState	m_currentGameState = ViewState::VIEWING;
	ViewState	m_nextGameState = ViewState::VIEWING;
};
