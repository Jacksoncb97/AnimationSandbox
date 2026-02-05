#pragma once
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
struct NetAddress
{
public:
	unsigned int address = 0;
	uint16_t port = 0;
	//if we want ipv6, you need an enum and enough stoarge for an ipv6 address

	static NetAddress GetLoopBack(uint16_t port);
	static std::vector<NetAddress> GetAllInternal(uint16_t port);
	std::string ToString() const;

public:
	static NetAddress FromString(std::string const& str); //NetAddress addr = NetAddress::FromString("127.0.0.1:3121");
};
