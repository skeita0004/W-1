#pragma once

#include <vector>
#include <string>

#include <enet.h>

#include "IPeer.hpp"

class Server : public IPeer
{
public:
	Server();
	~Server();

	void Initialize() override;
	void Update() override;
	void Release() override;

	void Send(const Json& _data) override;
	Json Recv() override;

private:
	inline static const uint16_t PORTNUM{15423};
	inline static const std::string LOCAL_CLIENT_IP{"127.0.0.1"};
	inline static const uint8_t MAX_CLIENTS{4};

	void JoinLocalClient();
	void JoinClient();

	ENetHost* pServer_;
};