#pragma once

// standard library
#include <string>

// external library
#include <enet.h>

class Client
{
public:
	Client();
	~Client();

	void Initialize();
	void Release();

	void Send(const std::string& _data);
	std::string Recv();

private:
	ENetHost* pClient_;
};