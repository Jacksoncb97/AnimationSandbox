#pragma once
#include <cstdint>
#include "Engine/Net/NetAddress.hpp"

//--------------------------------------------------------------------------------------------
typedef uintptr_t SocketHandle; //SOCKET, trying to hide the winsock2.h from the header

//--------------------------------------------------------------------------------------------
class Socket
{
public:
	Socket();
	~Socket();

	void Close();

	bool IsClosed() const;
	bool CheckForFatalError();

	void SetBlocking( bool isBlocking );

public:
	SocketHandle m_handle;
	NetAddress m_address;
};
