#pragma once

#include <enet.h>

#include "NetwokRole.hpp"

#include "IPeer.hpp"

namespace Network
{
	constexpr uint32_t CHANNEL_NUM{2};

	void Initialize(NetworkRole _role);
	void Update();

	IPeer* peer;
}