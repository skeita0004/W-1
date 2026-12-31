#include "Client.hpp"

namespace
{
    constexpr uint32_t TIMEOUT_MIN_MS{3000};
    constexpr uint32_t TIMEOUT_MAX_MS{6000};
}

Client::Client() :
    pClient_(nullptr),
    pPeer_(nullptr),
    linkState_(Network::LinkState::OFFLINE),
    slotID_(-1),
    slots_(),
    hostIp_(),
    port_(Network::PORTNUM),
    recvQueue_()
{
}

Client::~Client()
{
    Release();
}

bool Client::Initialize()
{
    pClient_ = enet_host_create(nullptr, 1, Network::CHANNEL_NUM, 0, 0);
    if (not(pClient_))
    {
        MessageBox(nullptr, L"pClient_ is nullptr", L"Error", MB_OK);
        return false;
    }
    return true;
}

void Client::Update()
{
    if (not(pClient_))
    {
        return;
    }

    //if (pPeer_)
    //{
    //    std::string message =
    //        "Peer State: " +
    //        std::to_string(static_cast<int>(pPeer_->state)) +
    //        "\n";

    //    OutputDebugStringA(message.c_str());
    //}
    
    ENetEvent event{};
    while (enet_host_service(pClient_, &event, 0) > 0)
    {
        std::string message =
            "Client Event Type: " +
            std::to_string(static_cast<int>(event.type)) +
            "\n";

        OutputDebugStringA(message.c_str());

        switch (event.type)
        {
            case ENET_EVENT_TYPE_CONNECT:
                linkState_ = Network::LinkState::CONNECTED;
                OutputDebugStringA("Client Connected!\n");
                break;

            case ENET_EVENT_TYPE_RECEIVE:
                OnReceive(event.packet->data, event.packet->dataLength);
                enet_packet_destroy(event.packet);
                break;

            case ENET_EVENT_TYPE_DISCONNECT:
            case ENET_EVENT_TYPE_DISCONNECT_TIMEOUT:
                linkState_ = (linkState_ == Network::LinkState::CONNECTED) ? Network::LinkState::DISCONNECTED :
                                                                             Network::LinkState::FAILED;
                pPeer_ = nullptr;
                slotID_ = 0;
                slots_.clear();
                break;

            default:
                break;
        }
    }
}

void Client::Flush()
{
    if (pClient_)
    {
        enet_host_flush(pClient_);
    }
}

void Client::Release()
{
    if (pClient_)
    {
        enet_peer_disconnect_now(pPeer_, 0);
        enet_host_flush(pClient_);
        pPeer_ = nullptr;
    }

    if (pClient_)
    {
        enet_host_destroy(pClient_);
        pClient_ = nullptr;
    }

    linkState_ = Network::LinkState::OFFLINE;
    slotID_ = 0;
    slots_.clear();
    recvQueue_.clear();
}

void Client::Connect(const std::string& _hostIp, uint16_t _port)
{
    hostIp_ = _hostIp;
    port_   = _port;

    if (pPeer_)
    {
        enet_peer_reset(pPeer_);
        pPeer_ = nullptr;
    }
    slotID_ = 0;
    slots_.clear();
    recvQueue_.clear();

    ENetAddress address{};
    if (enet_address_set_host_ip(&address, _hostIp.c_str()) < 0)
    {
        linkState_ = Network::LinkState::FAILED;
        return;
    }
    address.port = _port;

    char buffer[256]{};

    enet_address_get_host_ip(&address, buffer, sizeof(buffer));

    std::string message =
        "Connecting to " +
        std::string(buffer) +
        ":" +
        std::to_string(address.port) +
        "\n";

    OutputDebugStringA(message.c_str());

    pPeer_ = enet_host_connect(pClient_, &address, Network::CHANNEL_NUM, 0);
    if (pPeer_ == nullptr)
    {
        linkState_ = Network::LinkState::FAILED;
        return;
    }

    enet_peer_timeout(pPeer_, 0, TIMEOUT_MIN_MS, TIMEOUT_MAX_MS);
    linkState_ = Network::LinkState::CONNECTING;
}

void Client::Reconnect()
{
    if (pClient_ and (linkState_ == Network::LinkState::FAILED or
                      linkState_ == Network::LinkState::DISCONNECTED))
    {
        Connect(hostIp_, port_);
    }
}

bool Client::Send(const Json& _data, bool _reliable)
{
    if (linkState_ != Network::LinkState::CONNECTED or pPeer_ == nullptr)
    {
        return false;
    }

    Json wrapped = Json::object();
    wrapped["f"] = slotID_;
    wrapped["d"] = _data;

    const std::string text = wrapped.dump();
    if (text.size() > Network::MAX_PACKET_SIZE)
    {
        return false;
    }

    // ここも三項演算子に
    uint32_t flag{};
    if (_reliable)
    {
        flag = ENET_PACKET_FLAG_RELIABLE;
    }
    else
    {
        flag = 0;
    }
    ENetPacket* pPacket = enet_packet_create(text.data(),
                                             text.size(),
                                             flag);

    const uint8_t channel = _reliable ? Network::CHANNEL_RELIABLE : Network::CHANNEL_STATE;
    if (enet_peer_send(pPeer_, channel, pPacket) < 0)
    {
        enet_packet_destroy(pPacket);
        return false;
    }
    return true;
}

bool Client::Recv(int& _fromSlot, Json& _data)
{
    if (recvQueue_.empty())
    {
        return false;
    }

    _fromSlot = recvQueue_.front().from;
    _data = recvQueue_.front().data;
    recvQueue_.pop_front();

    return true;
}

uint32_t Client::GetRttMs() const
{
    if (pPeer_ and linkState_ == Network::LinkState::CONNECTED)
    {
        return enet_peer_get_rtt(pPeer_);
    }
    return 0;
}

void Client::OnReceive(const void* _pData, size_t _size)
{
    if (_size > Network::MAX_PACKET_SIZE)
    {
        return;
    }

    const char* begin{static_cast<const char*>(_pData)};
    Json j{Json::parse(begin, begin + _size, nullptr, false)};
    if (j.is_discarded() or not(j.is_object()))
    {
        return;
    }

    if (j.contains("n"))
    {
        const std::string name{j.value("n", std::string())};
        if (name == "welcome")
        {
            slotID_ = j.value("slot", 0);
            linkState_ = Network::LinkState::CONNECTED;
        }
        else if (name == "roster")
        {
            slots_ = j.value("slots", std::vector<Roster>{});
        }
    }
    else if (j.contains("f") and j.contains("d"))
    {
        recvQueue_.push_back({j.value("f", 0), j["d"]});
    }
}
