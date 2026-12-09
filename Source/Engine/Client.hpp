#pragma once

// standard library
#include <string>

// external library
#include <enet.h>

#include "IPeer.hpp"

class Client : public IPeer
{
public:
	Client();
	~Client();

	void Initialize() override;
	void Update()     override;
	void Release()    override;

	void Send(const Json& _data) override;
	Json Recv()                  override;

private:
	ENetHost* pClient_;
};