#include "Engine/Net/NetAddress.hpp"
#include "Engine/Core/StringUtils.hpp"

#include <WS2tcpip.h>

//--------------------------------------------------------------------------------------------
NetAddress NetAddress::GetLoopBack(uint16_t port)
{
	NetAddress addr;
	addr.address = 0x7f000001; //127 0 0 1
	addr.port = port;
	return addr;
}

//--------------------------------------------------------------------------------------------
//we want to print an address other can join
//hosting 0.0.0.0 (INADDR_ANY)
std::vector<NetAddress> NetAddress::GetAllInternal(uint16_t port)
{
	std::vector<NetAddress> results;
	char hostName[256];

	int result = ::gethostname(hostName, sizeof(hostName));
	if (result == SOCKET_ERROR)
	{
		return results;
	}

	addrinfo hints;
	memset(&hints, 0, sizeof(hints)); //zeroes out memory

	hints.ai_family = AF_INET; //only return IPV4 addresses
	hints.ai_socktype = SOCK_STREAM; //only TCP addresses

	//hints.ai_flags = AI_PASSIVE; //only open sockets

	addrinfo* addresses = nullptr;
	int status = ::getaddrinfo(hostName, nullptr, &hints, &addresses);

	if (status != 0)
	{
		//failed
		return results;
	}

	//this is a linked list
	addrinfo* iter = addresses;
	while (iter != nullptr)
	{
		NetAddress addr;
		sockaddr_in* ipv4 = (sockaddr_in*)iter->ai_addr;
		addr.address = ::ntohl(ipv4->sin_addr.S_un.S_addr);
		addr.port = port;

		results.push_back(addr);
		iter = iter->ai_next;
	}

	::freeaddrinfo(addresses);

	return results;
}

//--------------------------------------------------------------------------------------------
std::string NetAddress::ToString() const
{
	   return Stringf( "%u.%u.%u.%u:%u", 
      (address & 0xff000000) >> 24,
      (address & 0x00ff0000) >> 16, 
      (address & 0x0000ff00) >> 8,
      (address & 0x000000ff) >> 0, 
      port
   );
}

//--------------------------------------------------------------------------------------------
NetAddress NetAddress::FromString(std::string const& str)
{
	Strings parts = SplitStringOnDelimiter(str, ':');
	// add and port part (add error checking you feel appropriate)
	if ((int)parts.size() != 2)
	{
		return NetAddress();
	}

	IN_ADDR addr;
	int result = ::inet_pton(AF_INET, parts[0].c_str(), &addr);

	if (result == SOCKET_ERROR)
	{
		return NetAddress();
	}

	int port = (uint16_t) ::atoi(parts[1].c_str());

	NetAddress address;
	address.address = ::ntohl(addr.S_un.S_addr);
	address.port = (uint16_t)port;
	return address;
}
