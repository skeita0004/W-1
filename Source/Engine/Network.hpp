#pragma once

#include <vector>

#include <json.hpp>

#include "NetworkRole.hpp"

using Json = nlohmann::json;

namespace Network
{
	constexpr uint32_t CHANNEL_NUM{2};
	
	constexpr uint8_t  CHANNEL_RELIABLE{0};
	constexpr uint8_t  CHANNEL_STATE{1};

	constexpr uint16_t PORTNUM{15423};
	constexpr uint8_t  MAX_CLIENT_NUM{4};
	constexpr size_t   MAX_PACKET_SIZE{1200};

	/// @brief 接続開始時状態
	enum class LinkState
	{
		OFFLINE = 0,
		CONNECTING,
		CONNECTED,
		FAILED,
		DISCONNECTED
	};

	void Initialize(NetworkRole _role);
	void Update();
	void Flush();
	void Release();
	void Shutdown();

	bool IsInitialized();
	void Reconnect();

	NetworkRole GetRole();
	LinkState   GetLink();
	int         GetLocalSlot();
	const std::vector<int>& GetSlots();
	uint32_t GetRttMs();

	bool Send(const Json& _data, bool _reliable = true);
	bool Recv(int& _fromSlot, Json& _data);
}