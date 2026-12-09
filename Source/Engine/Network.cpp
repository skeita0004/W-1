#include "Network.hpp"

Network::Network()
{
}

Network::~Network()
{
}

void Network::Initialize()
{
	if (enet_initialize() != 0)
	{
		MessageBox(nullptr, L"enet_initialize failed", L"ERROR", MB_OK);
	}
}
