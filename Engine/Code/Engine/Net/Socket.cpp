#include "Engine/Net/Socket.hpp"

#define WIN32_LEAN_AND_MEAN //do these need to be here
#include <windows.h> //do these need to be here
#include <WinSock2.h>

//--------------------------------------------------------------------------------------------
Socket::Socket()
	:m_handle(INVALID_SOCKET)
{

}

//--------------------------------------------------------------------------------------------
Socket::~Socket()
{
	Close();
}

//--------------------------------------------------------------------------------------------
void Socket::Close()
{
	if (!IsClosed())
	{
		::closesocket(m_handle);
		m_handle = INVALID_SOCKET;
	}
}

//--------------------------------------------------------------------------------------------
bool Socket::IsClosed() const
{
	return m_handle == INVALID_SOCKET;
}

//-------------------------------------------------------------------------------------------
bool Socket::CheckForFatalError()
{
	int err = WSAGetLastError();
	switch(err)
	{
		case 0: //no error
			return false;
		case WSAEWOULDBLOCK:
			return false;
		default:
			//Log error here
			Close();
			return true;
	}
}

//--------------------------------------------------------------------------------------------
void Socket::SetBlocking(bool isBlocking)
{
	u_long non_blocking = isBlocking ? 0 : 1;
	::ioctlsocket(m_handle, FIONBIO, &non_blocking);
}

