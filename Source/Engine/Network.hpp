#pragma once

#include "NetworkRole.hpp"

namespace Network
{
	constexpr uint32_t CHANNEL_NUM{2};
	
	constexpr uint8_t  CHANNEL_RELIABLE{0};
	constexpr uint8_t  CHANNEL_STATE{1};

	constexpr uint16_t PORTNUM{15423};
	constexpr uint8_t  MAX_CLIENT_NUM{4};
	constexpr size_t   MAX_PACKET_SIZE{1200};

	enum class Link
	{
		
	};

	void Initialize(NetworkRole _role);
	void Update();
	void Release();

	bool IsInitialized();
	NetworkRole GetRole();
}