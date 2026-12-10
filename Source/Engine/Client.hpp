#pragma once

// standard library
#include <string>

// external library
#include <enet.h>

#include "IPeer.hpp"

class Client final
{
public:
	Client();
	~Client();

	void Initialize();
	void Update();
	void Release();

	void Connect();
	void Send(const Json& _data);
	Json Recv();

private:
	ENetHost* pClient_;
};