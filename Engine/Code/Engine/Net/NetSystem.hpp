#pragma once

struct NetConfig
{

};

class NetSystem
{
public:
	NetSystem(NetConfig const& config);
	~NetSystem();

	void Startup();
	void Shutdown();

	void BeginFrame();
	void EndFrame();

};
