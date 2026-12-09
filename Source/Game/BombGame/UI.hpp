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

    // プレイ画面の表示するUIの種類の最大数
    static constexpr int Image_Max = 8;

private:
    // UIの画像タイプ
    enum UIModel
    {
        Back_Board,         // 選択肢の後ろに表示する木板の画像
        Selection_Board_A,  // 木板の画像(1P or 2P用)
        Selection_Board_B,  // 木板の画像(3P用)
        Selection_Board_C,  // 木板の画像(4P用)
        Button_A,           // X-box ボタン(A)
        Button_B,           // X-box ボタン(B)
        Button_Y,           // X-box ボタン(Y)
        Button_X,           // X-box ボタン(X)
        UI_Max              // UIの限界値
    };

    // 時間の

    //　テキスト描画用のオブジェクト
    FontText textSelection_;
    FontText textTimer_;

    // UIの座標
    XMFLOAT3 position_[Image_Max]; // 位置
    XMFLOAT3 rotate_[Image_Max];   // 回転
    XMFLOAT3 scale_[Image_Max];    // 拡大率

    // 画像読み込み
    int hImage_[Image_Max];

    // サウンド読み込み
    int hSound_;

    // 試合時間
    float Game_Timer;
};