#pragma once

#include <vector>
#include <string>

#include <enet.h>

class Server
{
public:
	Server();
	~Server();

	void Initialize();
	void Update();

	void JoinLocalClient();
	void JoinClient();

	void        Send(const std::string& _data);
	std::string Recv();

private:
	inline static const uint16_t PORTNUM{15423};
	inline static const std::string LOCAL_CLIENT_IP{"127.0.0.1"};
	inline static const uint8_t MAX_CLIENTS{4};

	ENetHost* pServer_;
};