#pragma once
#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Stopwatch.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/XmlUtils.hpp"
#include <mutex>
#include <atomic>

//--------------------------------------------------------------------------------------------
class RemoteConsole;

//--------------------------------------------------------------------------------------------
enum class DevConsoleMode
{
	HIDDEN,
	OPEN_FULL,

	NUM_MODES
};

//--------------------------------------------------------------------------------------------
struct DevConsoleLine 
{
	std::string m_text;
	Rgba8 m_color;
	int m_frameNum = 0;
	float m_printTime;
};

//--------------------------------------------------------------------------------------------
struct DevConsoleConfig
{
	Renderer*	m_renderer = nullptr;
	float		m_fontAspect = 1.f;
};

//--------------------------------------------------------------------------------------------
class DevConsole
{
public:
	DevConsole( DevConsoleConfig const& config );
	~DevConsole() {};

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void Execute( std::string const& consoleCommandText );
	void AddLine( Rgba8 const& color, std::string const& text );
	void Render( AABB2 const& bounds, Renderer* rendererOverride = nullptr ) const;

	void ExecuteXmlCommandScriptFile(std::string const& commandScriptXmlFilePathName);
	void ExecuteXmlCommandScriptNode(XmlElement const& commandScriptXmlElement);

	DevConsoleMode	GetMode() const;
	bool			IsOpen() const;
	int				GetFrameNumber() const;
	int						GetNumLines() const;
	DevConsoleLine const&	GetLineAtIndex(int index) const;

	void SetMode( DevConsoleMode mode );
	void ToggleMode( DevConsoleMode mode );

	static bool Event_KeyPressed( EventArgs& args );
	static bool Event_CharInput( EventArgs& args );
	static bool Command_Clear( EventArgs& args );
	static bool	Command_Help( EventArgs& args );

#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	static bool RC_Leave(EventArgs& args);
	static bool RC_Join(EventArgs& args);
	static bool RC_Host(EventArgs& args);
	static bool RC_Command(EventArgs& args);
	static bool RC_Echo(EventArgs& args);
	static bool RC_CommandAll(EventArgs& args);
	static bool RC_Kick(EventArgs& args);
#endif

	static const Rgba8 ERROR;
	static const Rgba8 WARNING;
	static const Rgba8 INFO_MAJOR;
	static const Rgba8 INFO_MINOR;
	static const Rgba8 INPUT_TEXT;
	static const Rgba8 COMMAND_TINT;

protected:
	void Render_OpenFull( AABB2 const& bounds, Renderer& renderer, BitmapFont& font, float fontAspect = 1.f ) const;

private:
	void ResetCaretBlinkTimer();

protected:
	DevConsoleConfig			m_config;
	std::atomic<DevConsoleMode>	m_mode = DevConsoleMode::HIDDEN;
	std::vector<DevConsoleLine> m_lines; //#ToDo support limited number of lines
	mutable std::mutex			m_devConsoleLinesMutex;
	int							m_frameNumber = 0;
	Clock						m_clock;
	std::string					m_inputText;
	int							m_caretPosition = 0;
	bool						m_caretVisible = true;
	Stopwatch					m_caretStopwatch;
	int							m_maxCommandHistory = 128;
	std::vector< std::string >	m_commandHistory;
	int							m_historyIndex = -1;

	float						m_numLinesToShow = 20.5f;

#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	RemoteConsole* m_remoteConsole = nullptr;
#endif
};
