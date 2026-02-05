#pragma once
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/IntVec2.hpp"

class InputSystem;
struct Vec2;

struct WindowConfig
{
	InputSystem* m_inputSystem = nullptr;
	std::string m_windowTitle = "Untitled";
	float m_clientAspect = 1.0f;
	float m_clientFraction = 0.9f;
};

class Window
{
public:
	Window( WindowConfig const& config );
	~Window();

	void Startup();
	void BeginFrame();
	void EndFrame();
	void Shutdown();

	WindowConfig const& GetWindowConfig() const;
	static Window*		GetWindowContext();
	void*				GetOSWindowHandle() const		{ return m_osWindowHandle; }
	IntVec2				GetClientDimensions() const		{ return m_clientDimensions; }
	Vec2				GetNormalizedCursorPos() const;

	bool				HasFocus() const;

protected:
	void CreateOSWindow();
	void RunMessagePump();

protected:
	void*			m_osWindowHandle = nullptr;
	WindowConfig	m_config;
	static Window*	s_mainWindow; //for now this only works for a single window
	IntVec2			m_clientDimensions;
};