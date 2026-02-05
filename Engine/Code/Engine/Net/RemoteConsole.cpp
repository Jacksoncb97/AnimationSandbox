#include "Engine/Net/RemoteConsole.hpp"
#include "Engine/Net/TCPConnection.hpp"
#include "Engine/Net/TCPServer.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

#include <WinSock2.h>

//--------------------------------------------------------------------------------------------
RemoteConsole::RemoteConsole(RemoteConsoleConfig const& config)
{
	m_console = config.m_console;
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::Startup()
{
	m_currentState = ConsoleState::DISCONNECTED;

	//hard-coded blacklisted commands for now
	m_blockedCommands.push_back("RCKick");
	m_blockedCommands.push_back("RCEcho");
	m_blockedCommands.push_back("RCA");
	m_blockedCommands.push_back("RC");
	m_blockedCommands.push_back("RCHost");
	m_blockedCommands.push_back("RCLeave");
	m_blockedCommands.push_back("RCJoin");
	m_blockedCommands.push_back("closeApp");
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::Shutdown()
{
	LeaveCurrentSession();
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::Update()
{
	switch(m_currentState)
	{
		case ConsoleState::DISCONNECTED:	UpdateDisconnectedState();	break;
		case ConsoleState::CONNECTING:		UpdateConnectingState();	break;
		case ConsoleState::CLIENT:			UpdateClientState();		break;
		case ConsoleState::ATTEMPT_TO_HOST:	UpdateAttemptToHostState(); break;
		case ConsoleState::HOST:			UpdateHostState();			break;
		default:	break;
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::Render(Renderer& renderer)
{
	constexpr float cellHeight = 20.f;
	constexpr float cellAspect = 0.7f;

	VertexArray textVerts;
	VertexArray overlayVerts;

	AABB2 widgetBox = renderer.GetCurrentCamera().GetOrthoBounds().GetBoxWithin(Vec2(.6f, .6f), Vec2(1.f, 1.f));
	AddVertsForAABB2D(overlayVerts, widgetBox, Rgba8::DARK_RED);

	renderer.SetModelMatrix(Mat44());
	renderer.SetModelColor(Rgba8::WHITE);
	renderer.BindShader(nullptr);

	renderer.BindTexture(nullptr);
	renderer.DrawVertexArray(overlayVerts);

	std::string consoleText;
	switch(m_currentState)
	{
		case ConsoleState::DISCONNECTED:
		{
			consoleText = "Disconnected";
			break;
		}
		case ConsoleState::CONNECTING:
		{
			consoleText = "Connecting";
			break;
		}
		case ConsoleState::CLIENT:
		{
			consoleText = "Client";
			break;
		}
		case ConsoleState::ATTEMPT_TO_HOST:
		{
			consoleText = "Attempting to host";
			break;
		}
		case ConsoleState::HOST:
		{
			std::vector<NetAddress> addrs = NetAddress::GetAllInternal(m_server->m_address.port);
			consoleText = "Hosting: " + addrs[0].ToString();
			break;
		}
	}

	consoleText += "\n";

	for (int i = 0; i < (int)m_connections.size(); i++)
	{
		consoleText +=	Stringf("[%i]: %s\n", i, m_connections[i]->m_address.ToString().c_str());	
	}

	BitmapFont* font = renderer.CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");
	font->AddVertsForTextInBox2D(textVerts, widgetBox, cellHeight, consoleText, Rgba8::WHITE, cellAspect, Vec2(0.f, 1.f));

	renderer.BindTexture(&font->GetTexture());
	renderer.DrawVertexArray(textVerts);
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::SendCommand(int connIdx, std::string const& command)
{
	if (connIdx < 0 || connIdx >= (int)m_connections.size())
	{
		return;
	}

	TCPConnection* cp = m_connections[connIdx]; // add error checking

	// manual
	byte buffer[512]; 
	size_t payloadSize = 1 // isEcho
		+ 2 // command size with null
		+ command.size() + 1; // command

	size_t packetSize = 2  // size of payload
		+ payloadSize; // actual payload

	byte* iter = buffer; 

	*((uint16_t*)iter) = ::htons((u_short)payloadSize); 
	iter += sizeof(uint16_t); 

	*iter = 0; 
	++iter; 

	*((uint16_t*)iter) = ::htons( (uint16_t)(command.size() + 1) );
	iter += sizeof(uint16_t); 

	::memcpy( iter, command.c_str(), command.size() + 1 ); 

	cp->Send( buffer, packetSize ); 
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::SendCommandAll(std::string const& command)
{
	for (int i = 0; i < (int)m_connections.size(); i++)
	{
		SendCommand(i, command);
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::SendEcho(int connIdx,std::string const& message)
{
	TCPConnection* cp = m_connections[connIdx]; // add error checking
	if (connIdx < 0 || connIdx >= (int)m_connections.size())
	{
		return;
	}
	// manual
	byte buffer[512]; 
	size_t payloadSize = 1 // isEcho
		+ 2 // message size with null
		+ message.size() + 1; // message

	size_t packetSize = 2  // size of payload
		+ payloadSize; // actual payload

	byte* iter = buffer; 

	*((uint16_t*)iter) = ::htons((u_short)payloadSize); 
	iter += sizeof(uint16_t); 

	*iter = 1; 
	++iter; 

	*((uint16_t*)iter) = ::htons( (uint16_t)(message.size() + 1) );
	iter += sizeof(uint16_t); 

	::memcpy( iter, message.c_str(), message.size() + 1 ); 

	cp->Send( buffer, packetSize ); 
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::RemoveConnection(int connIdx)
{
	if (connIdx < 0 || connIdx >= (int)m_connections.size())
	{
		return;
	}

	TCPConnection* conn = m_connections[connIdx];
	delete conn;
	m_connections.erase(m_connections.begin() + connIdx);
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::LeaveCurrentSession()
{
	if (m_server)
	{
		delete m_server;
		m_server = nullptr;
	}

	for (int i = 0; i < (int)m_connections.size(); i++)
	{
		delete m_connections[i];
		m_connections[i] = nullptr;
	}
	m_connections.clear();

	m_autoJoin = false;
	m_currentState = ConsoleState::DISCONNECTED;
}

//--------------------------------------------------------------------------------------------
bool RemoteConsole::AttemptToJoin(NetAddress const& addr)
{
	LeaveCurrentSession();
	TCPConnection* conn = new TCPConnection();

	if (conn->Connect(addr))
	{
		conn->SetBlocking(false);
		m_connections.push_back(conn);
		m_currentState = ConsoleState::CLIENT;
		m_console->AddLine(DevConsole::INFO_MINOR, "Joined session: " + addr.ToString());
		return true;
	}
	else
	{
		m_console->AddLine(DevConsole::INFO_MINOR, "Failed to Join session: " + addr.ToString());
		delete conn;
		return false;
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::ProcessConnections()
{
	//process connections
	for (int i = 0; i < (int)m_connections.size(); i++)
	{
		TCPConnection* cp = m_connections[i];

		if (cp->m_bytesRecvd < 2)
		{
			cp->m_bytesRecvd += cp->Receive( cp->m_connectBuffer + cp->m_bytesRecvd, 2 - cp->m_bytesRecvd );
		}

		if (cp->m_bytesRecvd >= 2)
		{
			uint16_t payloadSize = ::ntohs( *(uint16_t*) cp->m_connectBuffer);

			size_t recvSize = payloadSize - (cp->m_bytesRecvd - 2);
			cp->m_bytesRecvd += cp->Receive( cp->m_connectBuffer + cp->m_bytesRecvd, recvSize);
			if (cp->m_bytesRecvd >= payloadSize + 2 )
			{
				ProcessConnection(cp, i);
				cp->m_bytesRecvd = 0;
			}
		}

		if (cp->IsClosed())
		{
			m_connections.erase(m_connections.begin() + i);
			delete cp;
			i--;
		}
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::ProcessConnection(TCPConnection* connection, int index)
{
	char* iter = (char*)connection->m_connectBuffer;
	iter += 2; //first two bytes = payload size
	bool isEcho = *(bool*)iter; //thrid byte is echo
	iter += 3; //next two bytes are message size

	char const* text = iter;
	std::string message(text, connection->m_bytesRecvd - 6); //don't include null character in string
	if (isEcho)
	{
		m_console->AddLine(DevConsole::INFO_MINOR, Stringf("[echo %s] ", connection->m_address.ToString().c_str()) + message);
	}
	else
	{
		Strings receivedStrings = SplitStringOnDelimiter(message, ' ', true);
		if (!receivedStrings.empty() && IsBlockedCommand(receivedStrings[0]))
		{
			SendEcho(index, "Command is blocked!");
			return;
		}

		int startEchoIndex = m_console->GetNumLines();
		m_console->AddLine(DevConsole::INFO_MINOR, Stringf("[%s cmd:] ", connection->m_address.ToString().c_str()) + message);
		m_console->Execute(message);
		int endEchoIndex = m_console->GetNumLines();

		for (int i = startEchoIndex; i < endEchoIndex; i++)
		{
			DevConsoleLine echoLine = m_console->GetLineAtIndex(i);

			SendEcho(index, echoLine.m_text);
		}
	}
}

//--------------------------------------------------------------------------------------------
bool RemoteConsole::IsBlockedCommand(std::string const& command)
{
	for (int i = 0; i < (int)m_blockedCommands.size(); i++)
	{
		if (m_blockedCommands[i] == command)
		{
			return true;
		}
	}

	return false;
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::AttemptToHost(uint16_t port)
{
	LeaveCurrentSession();
	TCPServer* server = new TCPServer();
	if (server->Host(port))
	{
		server->SetBlocking(false);
		m_server = server;
		m_currentState = ConsoleState::HOST;
		std::vector<NetAddress> addrs = NetAddress::GetAllInternal(port);
		m_console->AddLine(DevConsole::INFO_MAJOR, Stringf("Hosting on address: %s", addrs[0].ToString().c_str()));
	}
	else
	{
		//log failure
		m_currentState = ConsoleState::DISCONNECTED;
		m_console->AddLine(DevConsole::WARNING, Stringf("Failed to host on port: %i", port));
		delete server;
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::UpdateDisconnectedState()
{
	//for now just try connect
	if (m_autoJoin)
	{
		m_currentState = ConsoleState::CONNECTING;
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::UpdateConnectingState()
{
	//for now just try to join local
	NetAddress loopback = NetAddress::GetLoopBack(REMOTE_CONSOLE_PORT);
	if (!AttemptToJoin(loopback))
	{
		m_currentState = ConsoleState::ATTEMPT_TO_HOST;
	}
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::UpdateAttemptToHostState()
{
	AttemptToHost(REMOTE_CONSOLE_PORT);
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::UpdateHostState()
{
	if (m_server != nullptr)
	{
		TCPConnection* cp = m_server->Accept();
		if (cp != nullptr)
		{
			m_connections.push_back(cp);
		}
	}

	ProcessConnections();
}

//--------------------------------------------------------------------------------------------
void RemoteConsole::UpdateClientState()
{
	ProcessConnections();
	if (m_connections.size() == 0)
	{
		m_currentState = ConsoleState::DISCONNECTED;
	}
}

/*
void RemoteDevConsole::SendCommand( int connIdx, std::string const& cmd )
{
   TCPConnection* cp = m_connections[connIdx]; // add error checking

   // manual
   byte buffer[512]; 
   size_t payloadSize = 1 // isEcho
      + 2 // cmd size with null
      + cmd.size() + 1; // cmd

   size_t packetSize = 2  // size of payload
      + payloadSize; // actual payload

   byte* iter = buffer; 

   *((uint16_t*)iter) = ::htons(payloadSize); 
   iter += sizeof(uint16_t); 

   *iter = 0; 
   ++iter; 

   *((uint16_t)iter) = ::htons( (uint16_t)(cmd.size() + 1) );
   iter += sizeof(uint16_t); 

   ::memcpy( iter, cmd.c_str(), cmd.size() + 1 ); 

   cp->Send( buffer, packetSize ); 
}

  // struct helper
   rdc_header_t header; 
   header.payload_size = ::htons(payloadSize); 

   rdc_payload_t payload; 
   payload.is_echo = false; 
   payload.message_size = ::htons((uint16_t)(cmd.size() + 1));

   cp->Send( &header, sizeof(header) ); 
   cp->Send( &payload, sizeof(payload) ); 
   cp->Send( msg.c_str(), msg.size() + 1 ); 

   //---------------------------------------------------------
   // stream class helper
   MemoryWriter writer( buffer, sizeof(buffer) ); 
   writer.SetEndianness( BIG_ENDIAN ); 

   writer.Write<uint16_t>( packetSize ); 
   writer.Write<byte>( 0 ); 
   writer.Write<uint16_t>( (uint16_t)(msg.size() + 1) ); 
   writer.WriteBytes( msg.c_str(), msg.size() + 1 ); 

   cp->Send( writer.get_buffer(), writer.get_size() ); 




   ///Other NoTES!!

   //default state
	//try to joint
	//try to host
	//in a disconnected state

	//client state
	//process messages
	//go back to default (disconnected) if all connections go away

	//host state (stays here indefinitely)
	//check for connections
	//process connections

	//buffering input (messages my come in partial

	//to test
	Start progam - should host
	start second program - should join if host is running

	can send commands from host to client
	can send commands from client to hsot

	if client closes, host sees and removes connection
	if host closes, client sees it and reverts to default
	---goes to host state

	//if new app starts, joins new host

	as client -- should be able to call 'RCHost port=<port>,
		- should leave host session and host a new session on a new port
		- host should see them leave
		- new instance should join the natural host, not the custom host

		Make sure you can connect to the demo app, send commands, receive commands, etc...

	make sure echoes work
*/
