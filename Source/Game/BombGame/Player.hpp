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

private:
    //テキスト描画用のオブジェクト
    FontText textPlayer_;

    XMFLOAT3 position_; // 位置
    XMFLOAT3 rotate_;   // 回転
    XMFLOAT3 scale_;    // 拡大率

    int hModel_;        // モデル番号
};