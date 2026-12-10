#include "Client.hpp"

#include "Network.hpp"

#include "SafeCleaning.hpp"

Client::Client() :
    pClient_(nullptr)
{
}

Client::~Client()
{
}

void Client::Initialize()
{
    pClient_ = enet_host_create(nullptr, 1, Network::CHANNEL_NUM, 0, 0);

    if (pClient_ == nullptr)
    {
        MessageBox(nullptr, L"enet_host_create  failed", L"ERROR", MB_OK);
    }
}

void Client::Update()
{
}

void Client::Release()
{
    enet_host_destroy(pClient_);
    SafeCleaning::SafeDelete(pClient_);
}

void Client::Connect()
{
}

void Client::Send(const Json& _data)
{
}

Json Client::Recv()
{
    return Json();
}
