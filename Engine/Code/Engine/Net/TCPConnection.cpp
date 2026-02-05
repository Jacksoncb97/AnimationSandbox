#include "Engine/Net/TCPConnection.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <cstdint>

//#ToDo wincommon.hpp for windows headers for other things
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <WinSock2.h>


//--------------------------------------------------------------------------------------------
bool TCPConnection::Connect(NetAddress const& addr)
{
	//socket address
	sockaddr_in ipv4; //sockaddr, sockaddr_in -> ipv4, in6 -> ipv6, storage->large enough to store anything yadada
	//127.0.0.1:short

	unsigned int uintAddr = addr.address; //127.0.0.1 -> 0x7f000001
	uint16_t port = addr.port;

	ipv4.sin_family = AF_INET; //identified as sockaddr_in
	ipv4.sin_addr.S_un.S_addr = ::htonl(uintAddr);
	ipv4.sin_port = ::htons(port);

	//create our socket
	SOCKET mySocket = ::socket( AF_INET, SOCK_STREAM, IPPROTO_TCP); //creating TCP over IPv4
	if (mySocket == INVALID_SOCKET)
	{
		return false; //ERROR_AND_DIE
	}

	//this will block until failure or success
	int result = ::connect(mySocket, (sockaddr*) &ipv4, (int)sizeof(ipv4));

	if (result == SOCKET_ERROR)
	{
		::closesocket(mySocket);
		return false;
	}

	m_handle = mySocket;
	m_address = addr;

	return true;
}

//--------------------------------------------------------------------------------------------
size_t TCPConnection::Send(void const* data, size_t dataSize)
{
	//don't wanna send 0 bytes either
	if (IsClosed())
	{
		return 0;
	}

	int bytesSent = ::send(m_handle, (char const*) data, (int)dataSize, 0);
	if (bytesSent > 0)
	{
		//success, we sent stuff
		GUARANTEE_OR_DIE(bytesSent == dataSize, "Bytes not equal to bytes sent");
		return bytesSent;
	}
	else if (bytesSent == 0)
	{
		//special case - socket was closed cleanly
		Close();
		return 0;
	}
	else
	{
		CheckForFatalError();
		return 0;
	}
}

//--------------------------------------------------------------------------------------------
size_t TCPConnection::Receive(void* buffer,size_t maxBytesToRead)
{
	int bytesRead = ::recv(m_handle, (char*)buffer, (int)maxBytesToRead, 0);
	if (bytesRead == 0)
	{
		Close(); //clean close
		return 0;
	}
	else if (bytesRead > 0)
	{
		return (size_t) bytesRead;
	}
	else
	{
		CheckForFatalError();
		return 0;
	}
}

