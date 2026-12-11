#include "Network.hpp"

#include "Server.hpp"
#include "Client.hpp"

#include "SafeCleaning.hpp"

namespace
{
	NetworkRole role{NetworkRole::NONE};
	Server* pServer{nullptr};
	Client* pClient{nullptr};
	bool   isInitialized{false};
}

void Network::Initialize(NetworkRole _role)
{
	if (isInitialized or _role == NetworkRole::NONE)
	{
		return;
	}

	role = _role;
	switch (_role)
	{
		case NetworkRole::SERVER:
			pServer = new Server();
			pClient = new Client();

			if (pServer and pClient)
			{
				pServer->Initialize();
				pClient->Initialize();
			}

			//pClient->Connect();

			break;

		case NetworkRole::CLIENT:
			pClient = new Client();

			if (pClient)
			{
				pClient->Initialize();
			}

			break;

		case NetworkRole::MAX:
			break;
		default:
			break;
	}

	isInitialized = true;
}

void Network::Update()
{
	switch (role)
	{
		case NetworkRole::NONE:
			break;
		case NetworkRole::SERVER:
			pServer->Update();
			pClient->Update();
			break;
		case NetworkRole::CLIENT:
			pClient->Update();
			break;
		case NetworkRole::MAX:
			break;
		default:
			break;
	}
}

void Network::Release()
{
	SafeCleaning::SafeReleaseDelete(pServer);
	SafeCleaning::SafeReleaseDelete(pClient);
}

bool Network::IsInitialized()
{
	return isInitialized;
}

NetworkRole Network::GetRole()
{
	return role;
}
