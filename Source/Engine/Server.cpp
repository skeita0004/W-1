#include "Server.hpp"
#include "Network.hpp"

Server::Server() :
	pServer_(nullptr)
{
}

Server::~Server()
{
}

void Server::Initialize()
{
	ENetAddress address{};
	address.host = ENET_HOST_ANY;
	address.port = PORTNUM;
	pServer_ = enet_host_create(&address, MAX_CLIENTS, Network::CHANNEL_NUM, 0, 0);

	if (pServer_ == nullptr)
	{
		MessageBox(nullptr, L"enet_host_create in server failed", L"ERROR", MB_OK);
	}
}

void Server::Update()
{

}

void Server::JoinLocalClient()
{
}

void Server::JoinClient()
{
}

void Server::Send(const std::string& _data)
{
}

std::string Server::Recv()
{
}
