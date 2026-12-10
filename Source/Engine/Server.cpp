#include "Server.hpp"
#include "Network.hpp"
#include "SafeCleaning.hpp"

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
	address.port = Network::PORTNUM;
	pServer_ = enet_host_create(&address, MAX_CLIENTS, Network::CHANNEL_NUM, 0, 0);

	if (pServer_ == nullptr)
	{
		MessageBox(nullptr, L"enet_host_create in server failed", L"ERROR", MB_OK);
	}
}

void Server::Update()
{
	ENetEvent event;
	while (true)
	{
		if (enet_host_service(pServer_, &event, 16) > 0)
		{
			break;
		}

		switch (event.type)
		{
			case ENET_EVENT_TYPE_NONE:
				break;
			case ENET_EVENT_TYPE_CONNECT:
				// Client接続
				// staticなroster等にpushback?
				break;
			case ENET_EVENT_TYPE_DISCONNECT:
				// Client切断

				break;
			case ENET_EVENT_TYPE_RECEIVE:
				// 受信時
				// send peer 以外に 再send
				event.packet;

				

				break;
			case ENET_EVENT_TYPE_DISCONNECT_TIMEOUT:
				break;
			default:
				break;
		}
	}
}

void Server::Release()
{
	enet_host_destroy(pServer_);
	SafeCleaning::SafeDelete(pServer_);
}

void Server::Send(const Json& _data)
{
}

Json Server::Recv()
{
	return Json();
}

void Server::JoinLocalClient()
{
}

void Server::JoinClient()
{
}

