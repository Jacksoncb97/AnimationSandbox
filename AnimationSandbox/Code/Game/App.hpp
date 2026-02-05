#pragma once
#include "Game/Game.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/Vec2.hpp"

class App
{
public:
	App();
	~App();
	void Startup();
	void Shutdown();
	void Run();

	bool IsQuitting() const { return m_isQuitting; }
	bool HandleQuitRequested();

private:
	void PopulateGameConfigBlackBoard();
	void RunFrame();
	void BeginFrame();
	void Update(float deltaSeconds);
	void Render() const;
	void EndFrame();

	void UpdateFromKeys( float deltaSeconds );
	void UpdateFromController( float deltaSeconds );

private:
	bool m_isQuitting = false;
};