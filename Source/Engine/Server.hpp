#pragma once

#include <array>
#include <thread>
#include <atomic>

#include "ENetGuard.hpp"

#include "JsonUtility.hpp"
#include "Network.hpp"

class Server final
{
public:
	Server();
	~Server();

	bool Initialize();
	void Release();

	int GetClientNum()
	{
		return clientNum_;
	}

private:
	inline static const std::string LOCAL_CLIENT_IP{"127.0.0.1"};
	inline static const uint8_t MAX_CLIENTS{4};

	/// @brief 別スレッドでのメインループ
	void ThreadMain();

	/// @brief クライアントの参加処理
	/// @param _pPeer peer情報
	void JoinClient(ENetPeer* _pPeer);

	/// @brief クライアントの切断処理
	/// @param _pPeer peer情報
	void Disconnect(ENetPeer* _pPeer);

	/// @brief 送信処理
	/// @param _pFrom peer情報
	/// @param _channel 送信チャネル
	/// @param _pData 送信情報
	/// @param _size  送信情報サイズ
	void Recv(ENetPeer* _pFrom,
			  uint8_t _channel,
			  const void* _pData,
			  size_t _size);

	/// @brief クライアントへのスロット割り当て
	/// @param _pPeer peer情報
	/// @return 割り当てたスロットのインデックス
	int  AssignSlot(ENetPeer* _pPeer);

	/// @brief 参加者全員へのブロードキャスト
	void BroadcastRoster();

	Json GetRosterJson();

	ENetHost* pServer_;

	std::thread thread_;
	std::atomic<bool> isRunning_;
	std::atomic<uint32_t> clientNum_;

	std::array<ENetPeer*, Network::MAX_CLIENT_NUM + 1> slots_;
};