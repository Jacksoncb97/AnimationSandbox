#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Stopwatch.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Net/RemoteConsole.hpp"
#include "Game/EngineBuildPreferences.hpp"

//--------------------------------------------------------------------------------------------
DevConsole*		g_theConsole = nullptr;

//--------------------------------------------------------------------------------------------
const Rgba8 DevConsole::ERROR		= Rgba8(242, 56, 56,  255);
const Rgba8 DevConsole::WARNING		= Rgba8(247, 149, 62, 255);
const Rgba8 DevConsole::INFO_MAJOR	= Rgba8(44, 222, 124, 255);
const Rgba8 DevConsole::INFO_MINOR	= Rgba8(156, 105, 201,255);
const Rgba8 DevConsole::INPUT_TEXT	= Rgba8(100, 175, 204, 255);
const Rgba8 DevConsole::COMMAND_TINT = Rgba8( 0, 0, 0, 20 );

//--------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig const& config)
	:m_config(config)
{

}

//--------------------------------------------------------------------------------------------
void DevConsole::Startup()
{
	m_caretStopwatch.Start(&m_clock, 1.0);
	//regular console commands
	SubscribeEventCallbackFunction("charInput", Event_CharInput);
	SubscribeEventCallbackFunction("keyPressed",Event_KeyPressed);
	SubscribeEventCallbackFunction("clear", Command_Clear);
	SubscribeEventCallbackFunction("help", Command_Help);

	//remote console commands
#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	RemoteConsoleConfig config;
	config.m_console = this;
	m_remoteConsole = new RemoteConsole(config);
	m_remoteConsole->Startup();

	SubscribeEventCallbackFunction("RCLeave", RC_Leave);
	SubscribeEventCallbackFunction("RCJoin", RC_Join);
	SubscribeEventCallbackFunction("RCHost", RC_Host);
	SubscribeEventCallbackFunction("RC", RC_Command);
	SubscribeEventCallbackFunction("RCA", RC_CommandAll);
	SubscribeEventCallbackFunction("RCEcho", RC_Echo);
	SubscribeEventCallbackFunction("RCKick", RC_Kick);
#endif
	m_numLinesToShow = g_gameConfigBlackBoard.GetValue( "consoleLines", m_numLinesToShow );

	AddLine( INFO_MAJOR, "Type help for a list of commands" );
}

//--------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{
#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	m_remoteConsole->Shutdown();

	delete m_remoteConsole;
	m_remoteConsole = nullptr;
#endif
}

//--------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
	bool toggleVisible = m_caretStopwatch.CheckDurationElapsedAndDecrement();
	if (toggleVisible)
	{
		m_caretVisible = !m_caretVisible;
	}

#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	m_remoteConsole->Update();
#endif
}

//--------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{
	m_frameNumber += 1;
}

//--------------------------------------------------------------------------------------------
void DevConsole::Execute(std::string const& consoleCommandText)
{
	Strings const& commandLines = SplitStringOnDelimiter( consoleCommandText, '\n' );
	for (int stringNum = 0; stringNum < commandLines.size(); stringNum++)
	{
		std::string const& commandLine = commandLines[stringNum];
		Strings const& commandStrings = SplitStringOnDelimiter( commandLine, ' ', true );
		std::string const& command = commandStrings[0];
		EventArgs args;
		for (int i = 1; i < commandStrings.size(); i++)
		{
			Strings eventArgs = SplitStringOnDelimiter(commandStrings[i],'=');
			if ((int)eventArgs.size() != 2)
			{
				break;	
			}
			args.SetValue(eventArgs[0], eventArgs[1]);
		}

		if(m_commandHistory.size() == m_maxCommandHistory)
		{
			m_commandHistory.erase(m_commandHistory.begin());
		}
		m_commandHistory.push_back(consoleCommandText);
		m_historyIndex = (int)m_commandHistory.size();
		AddLine(DevConsole::INFO_MAJOR, consoleCommandText);

		FireEvent(command, args);
	}
}

//--------------------------------------------------------------------------------------------
void DevConsole::AddLine(Rgba8 const& color, std::string const& text)
{
	DevConsoleLine newLine;
	newLine.m_text = text;
	newLine.m_color = color;
	newLine.m_frameNum = m_frameNumber;
	newLine.m_printTime = float( GetCurrentTimeSeconds() ); //is this thread safe??
	m_devConsoleLinesMutex.lock();
	m_lines.push_back( newLine );
	m_devConsoleLinesMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void DevConsole::Render(AABB2 const& bounds, Renderer* rendererOverride /*= nullptr */) const
{
	Renderer* rendererToUse = m_config.m_renderer;
	std::string fontPath = g_gameConfigBlackBoard.GetValue("consoleFont", "Data/Fonts/SquirrelFixedFont");
	BitmapFont* fontToUse = rendererToUse->CreateOrGetBitmapFont( fontPath.c_str() );

	rendererToUse->SetBlendMode( BlendMode::ALPHA );

	if ( rendererOverride )
	{
		rendererToUse = rendererOverride;
	}

	switch(m_mode)
	{
		case DevConsoleMode::HIDDEN: 
		{
			return;
		}
		case DevConsoleMode::OPEN_FULL:
		{
			Render_OpenFull(bounds , *rendererToUse, *fontToUse, m_config.m_fontAspect); 
			break;
		}
		default:
			ERROR_RECOVERABLE("Tried to render dev console in an unsupported Mode");
			break;
	}

#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
	m_remoteConsole->Render(*rendererToUse);
#endif
}

//--------------------------------------------------------------------------------------------
void DevConsole::ExecuteXmlCommandScriptFile(std::string const& commandScriptXmlFilePathName)
{
	XmlDocument commandDoc;
	commandDoc.LoadFile(commandScriptXmlFilePathName.c_str());

	XmlElement const* rootElement = commandDoc.RootElement();
	ExecuteXmlCommandScriptNode(*rootElement);
}

//--------------------------------------------------------------------------------------------
void DevConsole::ExecuteXmlCommandScriptNode(XmlElement const& commandScriptXmlElement)
{
	XmlElement const* childElement = commandScriptXmlElement.FirstChildElement();
	while (childElement)
	{
		std::string consoleCommand = childElement->Name();
		XmlAttribute const* attribute = childElement->FirstAttribute();
		while(attribute)
		{
			consoleCommand += " ";
			consoleCommand += attribute->Name();
			consoleCommand += "=\"";
			consoleCommand += attribute->Value();
			consoleCommand += "\"";
			attribute = attribute->Next();
		}

		Execute(consoleCommand);
		childElement = childElement->NextSiblingElement();
	}
}

//--------------------------------------------------------------------------------------------
DevConsoleMode DevConsole::GetMode() const
{
	return m_mode;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::IsOpen() const
{
	if (m_mode == DevConsoleMode::HIDDEN)
	{
		return false;
	}
	else
	{
		return true;
	}
}

//--------------------------------------------------------------------------------------------
int DevConsole::GetFrameNumber() const
{
	return m_frameNumber;
}

//--------------------------------------------------------------------------------------------
int DevConsole::GetNumLines() const
{
	return (int)m_lines.size();
}

//--------------------------------------------------------------------------------------------
DevConsoleLine const& DevConsole::GetLineAtIndex(int index) const
{
	//#ToDo add error checking
	return m_lines[index];
}

//--------------------------------------------------------------------------------------------
void DevConsole::SetMode(DevConsoleMode mode)
{
	m_mode = mode;
	if (IsOpen())
	{
		ResetCaretBlinkTimer();
	}
}

//--------------------------------------------------------------------------------------------
void DevConsole::ToggleMode(DevConsoleMode mode)
{
	if ( m_mode == mode )
	{
		m_mode = DevConsoleMode::HIDDEN;
	}
	else if ( m_mode == DevConsoleMode::HIDDEN )
	{
		ResetCaretBlinkTimer();
		m_mode = mode;
	}
}

//--------------------------------------------------------------------------------------------
bool DevConsole::Event_KeyPressed(EventArgs& args)
{
	if (g_theConsole->IsOpen())
	{
		int& caretPosition = g_theConsole->m_caretPosition;
		std::string& inputText = g_theConsole->m_inputText;
		int& historyIndex = g_theConsole->m_historyIndex;
		std::vector<std::string> commandHistory = g_theConsole->m_commandHistory;
		unsigned char keyCode = (unsigned char) std::stoi(args.GetValue("keyCode", "-1"));
		if (keyCode == -1)
		{
			return false;
		}

		if (keyCode == KEYCODE_ENTER)
		{
			g_theConsole->Execute(inputText);
			inputText.clear();
			caretPosition = ClampInt(caretPosition, 0, (int)inputText.size());
		}

		if (keyCode == KEYCODE_ESC)
		{
			inputText.clear();
			caretPosition = 0;
			g_theConsole->ResetCaretBlinkTimer();
		}

		if (keyCode == KEYCODE_LEFTARROW)
		{
			caretPosition--;
			caretPosition = ClampInt(caretPosition, 0, (int)inputText.size());
			g_theConsole->ResetCaretBlinkTimer();
		}

		if(keyCode == KEYCODE_RIGHTARROW)
		{
			caretPosition++;
			caretPosition = ClampInt(caretPosition, 0, (int)inputText.size());
			g_theConsole->ResetCaretBlinkTimer();
		}

		if(keyCode == KEYCODE_HOME)
		{
			caretPosition = 0;
			g_theConsole->ResetCaretBlinkTimer();
		}

		if(keyCode == KEYCODE_END)
		{
			caretPosition = (int)inputText.size();
			g_theConsole->ResetCaretBlinkTimer();
		}

		if (keyCode == KEYCODE_DELETE)
		{
			inputText.erase(caretPosition, 1);
			g_theConsole->ResetCaretBlinkTimer();
		}

		if(keyCode == KEYCODE_BACKSPACE)
		{
			if (caretPosition != 0)
			{
				inputText.erase((size_t)caretPosition - (size_t)1, 1);
				caretPosition--;
				caretPosition = ClampInt(caretPosition, 0, (int)inputText.size());
				g_theConsole->ResetCaretBlinkTimer();
			}
		}

		if (keyCode == KEYCODE_UPARROW)
		{
			historyIndex--;
			historyIndex = ClampInt(historyIndex, 0, (int)commandHistory.size() - 1);
			if (historyIndex != -1 && !commandHistory.empty())
			{
				inputText = commandHistory[historyIndex];
				caretPosition = (int)inputText.size();
				g_theConsole->ResetCaretBlinkTimer();
			}
		}

		if(keyCode == KEYCODE_DOWNARROW)
		{
			historyIndex++;
			historyIndex = ClampInt(historyIndex, -1, (int)commandHistory.size());
			if(historyIndex != commandHistory.size() && !commandHistory.empty())
			{
				inputText = commandHistory[historyIndex];
				caretPosition = (int)inputText.size();
				g_theConsole->ResetCaretBlinkTimer();
			}
			else
			{
				inputText.clear();
				caretPosition = 0;
				g_theConsole->ResetCaretBlinkTimer();
			}
		}

	}
	return false;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::Event_CharInput(EventArgs& args)
{
	if (g_theConsole->IsOpen())
	{
		int& caretPosition = g_theConsole->m_caretPosition;
		std::string& inputText = g_theConsole->m_inputText;
		//is there a better way to do this?
		unsigned char inputCharacter = (unsigned char) atoi(args.GetValue("charCode", " ").c_str());
		if (inputCharacter != '\0')
		{
			inputText.insert(g_theConsole->m_caretPosition, 1, (const char)atoi(args.GetValue("charCode"," ").c_str()));
			caretPosition++;
			caretPosition = ClampInt( caretPosition, 0, (int) inputText.size() );
			g_theConsole->ResetCaretBlinkTimer();
		}
	}
	return false;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear(EventArgs& args)
{
	UNUSED(args);
	if (g_theConsole->IsOpen())
	{
		g_theConsole->m_devConsoleLinesMutex.lock();
		g_theConsole->m_lines.clear();
		g_theConsole->m_devConsoleLinesMutex.unlock();
	}

	return false;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::Command_Help(EventArgs& args)
{
	if (g_theConsole->IsOpen())
	{
		std::string const& filterString = args.GetValue("Filter","");
		Strings registeredCommands;
		g_theEventSystem->GetRegisteredEventNames(registeredCommands);
		g_theConsole->AddLine( DevConsole::INFO_MAJOR, Stringf("--- Registered Commands [%i] ---", (int)registeredCommands.size()) );
		for (int commandIdx = 0; commandIdx < (int)registeredCommands.size(); commandIdx++)
		{
			std::string const& commandName = registeredCommands[commandIdx];
			if (filterString == "")
			{
				g_theConsole->AddLine( DevConsole::INFO_MINOR, commandName);
			}
			else if (commandName.find(filterString) != std::string::npos)
			{
				g_theConsole->AddLine( DevConsole::INFO_MINOR, commandName);
			}
		}
	}
	return false; 
}
#if !defined(ENGINE_DISABLE_REMOTE_CONSOLE)
//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Leave(EventArgs& args)
{
	UNUSED(args);
	g_theConsole->m_remoteConsole->LeaveCurrentSession();

	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Join(EventArgs& args)
{
	std::string address = args.GetValue("addr", "");

	NetAddress netAddress = NetAddress::FromString(address);

	g_theConsole->m_remoteConsole->AttemptToJoin(netAddress);
	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Host(EventArgs& args)
{
	uint16_t port = (uint16_t)args.GetValue("port", REMOTE_CONSOLE_PORT);

	g_theConsole->m_remoteConsole->AttemptToHost(port);
	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Command(EventArgs& args)
{
	int index = args.GetValue("idx",0);
	std::string cmd = args.GetValue("cmd","");

	g_theConsole->m_remoteConsole->SendCommand(index, cmd);
	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Echo(EventArgs& args)
{
	int index = args.GetValue("idx", 0);
	std::string msg = args.GetValue("msg","");

	g_theConsole->m_remoteConsole->SendEcho(index, msg);
	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_CommandAll(EventArgs& args)
{
	std::string cmd = args.GetValue("cmd","");

	g_theConsole->m_remoteConsole->SendCommandAll(cmd);
	return true;
}

//--------------------------------------------------------------------------------------------
bool DevConsole::RC_Kick(EventArgs& args)
{
	int index = args.GetValue("idx", 0);

	g_theConsole->m_remoteConsole->RemoveConnection(index);
	return true;
}
#endif
//--------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, Renderer& renderer, BitmapFont& font, float fontAspect /*= 1.f */) const
{
	VertexArray quadVerts;
	AddVertsForAABB2D( quadVerts, bounds, Rgba8::TRANSLUCENT_BLACK );

	renderer.BindTexture(nullptr);
	renderer.BindShader(nullptr);
	renderer.DrawVertexArray( quadVerts );

	float lineHeight = bounds.GetDimensions().y / m_numLinesToShow;

	VertexArray textVerts;
	m_devConsoleLinesMutex.lock();
	int numLines = (int)m_lines.size();
	float textHeight = lineHeight * (float)(numLines + 1); //add one so we have a spot to type at the bottom.
	Vec2 alignment = Vec2::ZERO;
	for (int i = 0; i < (int)m_lines.size(); i++)
	{
		float boxMinY = textHeight - ( 1+i ) * lineHeight;
		float boxMaxY = boxMinY + lineHeight;
		AABB2 textBox(bounds.m_mins.x, boxMinY, bounds.m_maxs.x, boxMaxY);
		DevConsoleLine const& line = m_lines[i];
		font.AddVertsForTextInBox2D( textVerts, textBox, lineHeight, line.m_text, line.m_color, fontAspect, alignment );
	}
	m_devConsoleLinesMutex.unlock();
	renderer.BindTexture( &font.GetTexture() );
	renderer.DrawVertexArray( textVerts );

	//render input box
	VertexArray inputAreaQuad;
	AABB2 inputBounds (bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.x, lineHeight);
	AddVertsForAABB2D( inputAreaQuad, inputBounds, DevConsole::COMMAND_TINT);
	renderer.BindTexture(nullptr);
	renderer.DrawVertexArray(inputAreaQuad);

	//render user input string
	VertexArray textVerts2;
	font.AddVertsForTextInBox2D( textVerts2, inputBounds, lineHeight, m_inputText, DevConsole::INPUT_TEXT, fontAspect, alignment );
	renderer.BindTexture(&font.GetTexture());
	renderer.DrawVertexArray(textVerts2);

	if (m_caretVisible)
	{
		VertexArray caretVerts;
		float caretStartX = bounds.m_mins.x + (m_caretPosition * lineHeight * fontAspect);
		AABB2 caretBounds( caretStartX, bounds.m_mins.y, caretStartX + 5.f, lineHeight );
		AddVertsForAABB2D(caretVerts, caretBounds, Rgba8::WHITE);
		renderer.BindTexture(nullptr);
		renderer.DrawVertexArray(caretVerts);
	}
}

//--------------------------------------------------------------------------------------------
void DevConsole::ResetCaretBlinkTimer()
{
	m_caretStopwatch.Restart();
	m_caretVisible = true;
}
