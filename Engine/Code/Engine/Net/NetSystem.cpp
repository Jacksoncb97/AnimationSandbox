#include "Engine/Net/NetSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"

//#ToDo wincommon.hpp for windows headers for other things
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <WinSock2.h>

#pragma comment(lib, "ws2_32.lib") //winsock libraries

//--------------------------------------------------------------------------------------------
NetSystem::NetSystem(NetConfig const& config)
{
	UNUSED(config);
}

//--------------------------------------------------------------------------------------------
NetSystem::~NetSystem()
{

}

//--------------------------------------------------------------------------------------------
void NetSystem::Startup()
{
	//window specific - linux just enabled by default
	WORD version = MAKEWORD(2,2);
	WSADATA data;

	int error = ::WSAStartup(version, &data);
	GUARANTEE_OR_DIE(error == 0, "Failed to initialize");
}

//--------------------------------------------------------------------------------------------
void NetSystem::Shutdown()
{
	::WSACleanup();
}

//--------------------------------------------------------------------------------------------
void NetSystem::BeginFrame()
{

}

//--------------------------------------------------------------------------------------------
void NetSystem::EndFrame()
{

}

