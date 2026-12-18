#pragma once

// standard library
#include <deque>
#include <string>
#include <vector>

// external library
#include <enet.h>

// internal library
#include "Network.hpp"

class Client final
{
public:
	Client();
	~Client();

	bool Initialize();

	void Update();
	
	void Flush();

	void Release();

	/// @brief 
	/// @param _hostIp 
	/// @param _port 
	void Connect(const std::string& _hostIp, uint16_t _port);
	
	/// @brief 
	void Reconnect();

	/// @brief 
	/// @param _data 
	/// @param _reliable 
	/// @return 
	bool Send(const Json& _data, bool _reliable);
	
	/// @brief 
	/// @param _fromSlot 
	/// @param _data 
	/// @return 
	bool Recv(int& _fromSlot, Json& _data);

	Network::LinkState GetLink() const
	{
		return linkState_;
	}
	
	int GetSlot() const
	{
		return slot_;
	}

	const std::vector<int>& GetSlots() const
	{
		return slots_;
	}

	/// @brief 
	/// @return 
	uint32_t GetRttMs() const;

private:
	/// @brief 
	/// @param _pData 
	/// @param _size 
	void OnReceive(const void* _pData, size_t _size);

	struct Received
	{
		int32_t from;
		Json    data;
	};

	ENetHost* pClient_;
	ENetPeer* pPeer_;

	Network::LinkState linkState_;
	int32_t slot_;
	std::vector<int32_t> slots_;

	std::string hostIp_;
	uint16_t    port_;

	std::deque<Received> recvQueue_;
};