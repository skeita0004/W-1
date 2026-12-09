#include "Client.hpp"

Client::Client()
{
}

Client::~Client()
{
}

void Client::Initialize()
{
    pClient_ = enet_host_create(nullptr, 1, 2, 0, 0);

    if (pClient_ == nullptr)
    {
        MessageBox(nullptr, L"enet_host_create  failed", L"ERROR", MB_OK);
    }
}

void Client::Release()
{
}

void Client::Send(const std::string& _data)
{
}

std::string Client::Recv()
{
    return std::string();
}
