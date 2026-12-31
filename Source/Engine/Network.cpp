#include "Network.hpp"

#include "Server.hpp"
#include "Client.hpp"

#include "SafeCleaning.hpp"

namespace
{
	Server* pServer{nullptr};
	Client* pClient{nullptr};

	NetworkRole role{NetworkRole::NONE};

	bool isInitialized{false};
	bool isEnetReady{false};

	const std::vector<Roster> EMPTY_SLOTS{};

	std::string LoadHostIp()
	{
		char buffer[64]{};
		GetPrivateProfileStringA("NET", "HostIP", "127.0.0.1", buffer, sizeof(buffer), "./setup.ini");
		return buffer;
	}
}

namespace Network
{
	void Initialize(NetworkRole _role)
	{
		if (isInitialized)
		{
			return;
		}

		// 引数チェック
		if (_role != NetworkRole::SERVER and _role != NetworkRole::CLIENT)
		{
			return;
		}

		std::string hostIp{"127.0.0.1"};

		// Create a Server
		if (_role == NetworkRole::SERVER)
		{
			pServer = new Server();
			if (not(pServer->Initialize()))
			{
				Shutdown();
				return;
			}
		}
		else
		{
			hostIp = LoadHostIp();
		}
		
		// Create a Client
		pClient = new Client();
		if (not(pClient->Initialize()))
		{
			Shutdown();
			return;
		}
		pClient->Connect(hostIp, PORTNUM);

		role = _role;
		isInitialized = true;
	}

	void Update()
	{
		if (pClient)
		{
			pClient->Update();
		}
	}

	void Flush()
	{
		if (pClient)
		{
			pClient->Flush();
		}
	}

	void Release()
	{
	}

	void Shutdown()
	{
	}

	bool IsInitialized()
	{
		return isInitialized;
	}

	void Reconnect()
	{
		if (pClient)
		{
			pClient->Reconnect();
		}
	}

	NetworkRole GetRole()
	{
		return role;
	}

	LinkState   GetLink()
	{
		if (pClient)
		{
			return pClient->GetLink();
		}
		else
		{
			return LinkState::OFFLINE;
		}
	}

	int GetLocalSlot()
	{
		if (pClient)
		{
			return pClient->GetSlot();
		}
		else
		{
			return 0;
		}
	}

	std::string GetServerAddress()
	{
		if (pClient)
		{
			return pClient->GetServerAddress();
		}
		return "";
	}

	const std::vector<Roster>& GetSlots()
	{
		if (pClient)
		{
			return pClient->GetSlots();
		}
		else
		{
			return EMPTY_SLOTS;
		}
	}

	uint32_t GetRttMs()
	{
		if (pClient)
		{
			return pClient->GetRttMs();
		}
		else
		{
			return 0u;
		}
	}

	bool Send(const Json& _data, bool _reliable)
	{
		if (pClient)
		{
			return pClient->Send(_data, _reliable);
		}
		else
		{
			return false;
		}
	}

	bool Recv(int& _fromSlot, Json& _data)
	{
		if (pClient)
		{
			return pClient->Recv(_fromSlot, _data);
		}
		else
		{
			return false;
		}
	}
}