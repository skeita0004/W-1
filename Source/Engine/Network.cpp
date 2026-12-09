#include "Network.hpp"

#include "Server.hpp"
#include "Client.hpp"

void Network::Initialize(NetworkRole _role)
{
	switch (_role)
	{
		case NetworkRole::SERVER:
			peer<Server> = new Server();
			break;
		case NetworkRole::CLIENT:
			peer<Client> = new Client();
			break;
		case NetworkRole::MAX:
			break;
		default:
			break;
	}
}

void Network::Update()
{
}
