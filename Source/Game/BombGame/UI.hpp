#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"

//class Clay;

// UIを管理するクラス
class UI : public GameObject
{
public:
    // コンストラクタ
    UI(GameObject* parent);

    // デストラクタ
    ~UI();

    // 初期化
    void Initialize() override;

    // 更新
    void Update() override;

    // 描画
    void Draw() override;

    // 開放
    void Release() override;

private:
    // UIの画像タイプ
    enum UIModel
    {
        Board_1or2p,  // 木板の画像(1P or 2P用)
        Board_3p,     // 木板の画像(3P用)
        Board_4p,     // 木板の画像(4P用)
        UI_Max        // UIの限界値
    };

    //　テキスト描画用のオブジェクト
    FontText textSelection_;
    FontText textTimer_;

    // UIの座標
    XMFLOAT3 position_[UI_Max]; // 位置
    XMFLOAT3 rotate_[UI_Max];   // 回転
    XMFLOAT3 scale_[UI_Max];    // 拡大率

    // 画像読み込み
    int hImage_[UI_Max];

    // サウンド読み込み
    int hSound_;

    // 試合時間
    float Game_Timer;
};