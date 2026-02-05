#pragma once
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Net/NetAddress.hpp"
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
class DevConsole;
class TCPConnection;
class TCPServer;

//--------------------------------------------------------------------------------------------
enum class ConsoleState
{
	DISCONNECTED,
	CONNECTING,
	CLIENT,
	ATTEMPT_TO_HOST,
	HOST
};

//--------------------------------------------------------------------------------------------
constexpr uint16_t REMOTE_CONSOLE_PORT = 3121; //0x0C31
//--------------------------------------------------------------------------------------------

struct RemoteConsoleConfig
{
	DevConsole* m_console = nullptr;
};

//--------------------------------------------------------------------------------------------
class RemoteConsole
{
public:
	RemoteConsole( RemoteConsoleConfig const& config);

	void Startup();
	void Shutdown();

	void Update();
	void Render(Renderer& renderer);

	void SendCommand( int connIdx, std::string const& command);
	void SendCommandAll(std::string const& command);
	void SendEcho(int connIdx, std::string const& message);
	void RemoveConnection(int connIdx);
	void LeaveCurrentSession();

	bool AttemptToJoin(NetAddress const& addr);
	void AttemptToHost(uint16_t port);

private:
	void ProcessConnections();
	void ProcessConnection(TCPConnection* connection, int index);

	bool IsBlockedCommand(std::string const& command);

	void UpdateDisconnectedState();
	void UpdateConnectingState();
	void UpdateAttemptToHostState();
	void UpdateHostState();
	void UpdateClientState();

private:
	DevConsole* m_console = nullptr;
	std::vector<TCPConnection*> m_connections;

	TCPServer* m_server = nullptr;
	ConsoleState m_currentState = ConsoleState::DISCONNECTED;

	Strings m_blockedCommands;

	bool m_autoJoin = true;
};
