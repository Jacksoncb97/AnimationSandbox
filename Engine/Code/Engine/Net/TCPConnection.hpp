#pragma once
#include "Engine/Net/TCPSocket.hpp"

//--------------------------------------------------------------------------------------------
class TCPConnection : public TCPSocket
{
public:
	bool Connect(NetAddress const& addr);

	size_t Send(void const* data, size_t dataSize);
	size_t Receive(void* buffer, size_t maxBytesToRead);

	uint8_t m_connectBuffer[1024];
	size_t m_bytesRecvd = 0;
};
