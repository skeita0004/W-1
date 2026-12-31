#include "Server.hpp"
#include "Network.hpp"
#include "SafeCleaning.hpp"
#include "Roster.hpp"

namespace
{
	constexpr uint32_t TIMEOUT_MIN_MS{3000};
	constexpr uint32_t TIMEOUT_MAX_MS{6000};

	bool IsLoopback(const ENetPeer* _pPeer)
	{
		return enet_host_equal(_pPeer->address.host, enet_v4_localhost);
	}

	int SlotOf(const ENetPeer* _pPeer)
	{
		return static_cast<int>(reinterpret_cast<intptr_t>(_pPeer->data));
	}

	void SendJson(ENetPeer* _pPeer, const Json& _json)
	{
		const std::string text{_json.dump()};
		ENetPacket* pPacket{enet_packet_create(text.data(),
											   text.size(),
											   ENET_PACKET_FLAG_RELIABLE)};
		if (enet_peer_send(_pPeer, Network::CHANNEL_RELIABLE, pPacket) < 0)
		{
			enet_packet_destroy(pPacket);
		}
	}
}

Server::Server() :
	pServer_(nullptr),
	isRunning_(false),
	clientNum_(0),
	slots_()
{
	slots_.fill(nullptr);
}

Server::~Server()
{
	Release();
}

bool Server::Initialize()
{
	ENetAddress address{};
	address.host = ENET_HOST_ANY;
	address.port = Network::PORTNUM;
	pServer_ = enet_host_create(&address, MAX_CLIENTS, Network::CHANNEL_NUM, 0, 0);

	if (pServer_ == nullptr)
	{
		MessageBox(nullptr, L"enet_host_create in server failed", L"ERROR", MB_OK);
		return false;
	}

	char ip[64]{};
	enet_address_get_host_ip(
		&pServer_->address,
		ip,
		sizeof(ip)
	);

	std::string message =
		"Server Address: " +
		std::string(ip) +
		":" +
		std::to_string(pServer_->address.port) +
		"\n";

	OutputDebugStringA(message.c_str());

	isRunning_ = true;
	thread_ = std::thread(&Server::ThreadMain, this);
	return true;
}

void Server::Release()
{
	isRunning_ = false;
	if (thread_.joinable())
	{
		thread_.join();
	}

	if (pServer_)
	{
		for (auto pPeer : slots_)
		{
			if (pPeer)
			{
				enet_peer_disconnect_now(pPeer, 0);
			}
		}
		enet_host_flush(pServer_);
		enet_host_destroy(pServer_);
		SafeCleaning::SafeDelete(pServer_);
	}
	slots_.fill(nullptr);
	clientNum_ = 0;
}

void Server::ThreadMain()
{
	ENetEvent event{};

	while (isRunning_)
	{
		//if (enet_host_service(pServer_, &event, 8) <= 0)
		//{
		//	continue;
		//}

		int result = enet_host_service(pServer_, &event, 8);

		if (result > 0)
		{
			std::string message =
				"Server Event Type: " +
				std::to_string(static_cast<int>(event.type)) +
				"\n";

			OutputDebugStringA(message.c_str());
		}

		if (result == 0)
		{
			continue;
		}

		OutputDebugStringA("Server: Event received\n");

		switch (event.type)
		{
			case ENET_EVENT_TYPE_NONE:
				break;
			case ENET_EVENT_TYPE_CONNECT:

				JoinClient(event.peer);
				break;
			case ENET_EVENT_TYPE_RECEIVE:
				// 受信時
				Recv(event.peer,
					 event.channelID,
					 event.packet->data,
					 event.packet->dataLength);
				enet_packet_destroy(event.packet);
				break;
			case ENET_EVENT_TYPE_DISCONNECT:
			case ENET_EVENT_TYPE_DISCONNECT_TIMEOUT:
				Disconnect(event.peer);
				break;
			default:
				break;
		}
	}
}

void Server::JoinClient(ENetPeer* _pPeer)
{
	const int slot{AssignSlot(_pPeer)};
	if (slot == 0)
	{
		enet_peer_disconnect_now(_pPeer, 0);
		return;
	}

	enet_peer_timeout(_pPeer, 0, TIMEOUT_MIN_MS, TIMEOUT_MAX_MS);

	SendJson(_pPeer, Json{{"n", "welcome"}, {"slot", slot}});
	BroadcastRoster();
}

void Server::Disconnect(ENetPeer* _pPeer)
{
	const int slot{SlotOf(_pPeer)};
	if (slot <= 0 or slot > Network::MAX_CLIENT_NUM)
	{
		return;
	}

	slots_[slot] = nullptr;
	_pPeer->data = nullptr;

	int count{0};
	for (int i = 1; i <= Network::MAX_CLIENT_NUM; i++)
	{
		if (slots_[1])
		{
			count++;
		}
		clientNum_ = count;

		BroadcastRoster();
	}
}

void Server::Recv(ENetPeer* _pFrom,
				  uint8_t _channel,
				  const void* _pData,
				  size_t _size)
{
	if (SlotOf(_pFrom) == 0 or _size > Network::MAX_PACKET_SIZE)
	{
		return;
	}

	const uint32_t flags{(_channel == Network::CHANNEL_STATE) ? 0U : ENET_PACKET_FLAG_RELIABLE};

	for (int i = 1; i <= Network::MAX_CLIENT_NUM; i++)
	{
		ENetPeer* pTo{slots_[i]};
	
		// 送信主のクライアント以外へ、マルチキャスト
		if (pTo == nullptr or pTo == _pFrom)
		{
			continue;
		}

		ENetPacket* pPacket{enet_packet_create(_pData, _size, flags)};
		if (enet_peer_send(pTo, _channel, pPacket) < 0)
		{
			enet_packet_destroy(pPacket);
		}
	}
}

int Server::AssignSlot(ENetPeer* _pPeer)
{
	constexpr int LOCALCLIENT_SLOT{1};
	int slot{0};

	if (IsLoopback(_pPeer) and slots_[LOCALCLIENT_SLOT] == nullptr)
	{
		slot = LOCALCLIENT_SLOT;
	}
	else
	{
		// 空のスロットを探す
		for (int i = 2; i <= Network::MAX_CLIENT_NUM; i++)
		{
			if (slots_[i] == nullptr)
			{
				slot = i;
				break;
			}
		}
	}

	if (slot == 0)
	{
		return 0;
	}

	slots_[slot] = _pPeer;
	_pPeer->data = reinterpret_cast<void*>(static_cast<intptr_t>(slot));

	// 接続済みのクライアント数を返す
	int clientNum{0};
	for (int i = 1; i <= Network::MAX_CLIENT_NUM; i++)
	{
		if (slots_[i])
		{
			clientNum++;
		}
	}
	clientNum_ = clientNum;

	return slot;
}

void Server::BroadcastRoster()
{
	for (int i = 1; i <= Network::MAX_CLIENT_NUM; i++)
	{
		if (slots_[i] == nullptr)
		{
			continue;
		}
		SendJson(slots_[i], GetRosterJson());
	}
}

Json Server::GetRosterJson()
{
	std::vector<Roster> list;
	for (int i = 1; i <= Network::MAX_CLIENT_NUM; i++)
	{
		if (slots_[i])
		{
			list.push_back({i, slots_[i]->address.host.S_un.S_addr});
		}
	}
	const Json roster{{"n", "roster"}, {"slots", list}};
	return roster;
}
