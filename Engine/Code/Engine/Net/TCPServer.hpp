#pragma once
#include "Engine/Net/TCPConnection.hpp"

//commonly referred to as a "listen socket"
//--------------------------------------------------------------------------------------------
class TCPServer : public TCPSocket
{
public:
	bool Host(uint16_t service, uint32_t backlog = 16); //listen on a socket for a new connection
	TCPConnection* Accept(); //which creates new connections as they come in
};
