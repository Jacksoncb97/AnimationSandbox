#include "Engine/Net/TCPServer.hpp"

//#ToDo wincommon.hpp for windows headers for other things
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <WinSock2.h>

//--------------------------------------------------------------------------------------------
bool TCPServer::Host(uint16_t service, uint32_t backlog /*= 16*/)
{
	NetAddress hostAddress;

	hostAddress.address = INADDR_ANY; //0 - any IP that refers to my machine (all interfaces)
	hostAddress.port = service;

	//create the socket
	SOCKET mySocket = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (mySocket == INVALID_SOCKET)
	{
		//error handling
		return false;
	}

	//bind the socket(this is a good thing to move to Socket::Bind)
	//binds a socket to a port
	sockaddr_in ipv4;
	ipv4.sin_family = AF_INET;
	ipv4.sin_addr.S_un.S_addr = ::htonl(hostAddress.address);
	ipv4.sin_port = ::htons(hostAddress.port);

	int result = ::bind(mySocket, (sockaddr*)&ipv4, (int) sizeof(ipv4));
	if (result == SOCKET_ERROR)
	{
		::closesocket(mySocket);
		return false;
	}

	m_handle = mySocket;
	m_address = hostAddress;

	//now listen
	result = ::listen(m_handle, backlog); //backlog -> how many people and be queued to connect
	if (result == SOCKET_ERROR)
	{
		Close();
	}

	return true;
}

//--------------------------------------------------------------------------------------------
TCPConnection* TCPServer::Accept()
{
	if (IsClosed())
	{
		return nullptr;
	}

	sockaddr_storage addr;
	int addrlen = sizeof(addr);

	SocketHandle handle = ::accept(m_handle, (sockaddr*) &addr /*address to fill*/,
		&addrlen /*in-out, how much space do we have ,and how much did we use*/);

	//for now - all sockets are blocking - this shouldn't happen
	if (handle == INVALID_SOCKET)
	{
		return nullptr;
	}

	//make sure it is the right address family (specific to us - we only support ipv4)
	if (addr.ss_family != AF_INET)
	{
		::closesocket(handle);
		return nullptr;
	}

	//convert to TCPConnection
	sockaddr_in* ipv4 = (sockaddr_in*) &addr;
	NetAddress address;
	address.address = ::ntohl(ipv4->sin_addr.S_un.S_addr);
	address.port = ::ntohs(ipv4->sin_port);

	TCPConnection* conn = new TCPConnection();
	conn->m_handle = handle;
	conn->m_address = address;

	return conn;
}

