#pragma once

#include "NetworkRole.hpp"

namespace Network
{
	constexpr uint32_t CHANNEL_NUM{2};
	constexpr uint16_t PORTNUM{15423};


	void Initialize(NetworkRole _role);
	void Update();
	void Release();

	bool IsInitialized();
	NetworkRole GetRole();
}