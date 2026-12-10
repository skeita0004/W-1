#pragma once

#include <vector>
#include <string>

#include <enet.h>

#include "JsonUtility.hpp"

class Server final
{
public:
	Server();
	~Server();

	void Initialize();
	void Update();
	void Release();

	void Send(const Json& _data);
	Json Recv();

private:
	inline static const std::string LOCAL_CLIENT_IP{"127.0.0.1"};
	inline static const uint8_t MAX_CLIENTS{4};

	void JoinLocalClient();
	void JoinClient();

	ENetHost* pServer_;
};