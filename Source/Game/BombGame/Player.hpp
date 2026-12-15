#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"

//プレイヤーを管理するクラス
class Player : public GameObject
{
public:
    //コンストラクタ
    Player(GameObject* parent);

    //デストラクタ
    ~Player();

    //初期化
    void Initialize() override;

    //更新
    void Update() override;

    //描画
    void Draw() override;

    //開放
    void Release() override;

    // 死亡したプレイヤーを描画しないようにする
    void SetPlayerAlive(int player, bool alive);
    bool IsPlayerAlive(int player) const;

private:
    //テキスト描画用のオブジェクト
    FontText textPlayer_;

    XMFLOAT3 position_[Config::PLAYER_NUM]; // 位置
    XMFLOAT3 rotate_[Config::PLAYER_NUM];   // 回転
    XMFLOAT3 scale_[Config::PLAYER_NUM];    // 拡大率

    int hModel_[Config::PLAYER_NUM];        // モデル番号
    bool Alive_[Config::PLAYER_NUM];        // 生存状況
};