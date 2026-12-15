#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"

//class Clay;
class Bomb;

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
    static constexpr int Image_Max = 14;

    // ゲーム時間取得
    static float GetGameTimer()
    {
        return Reference_Timer_;
    }
    // 時間をリセット
    void ResetTimer();
    void AccelerateTimer(float seconds);

    // 新しく追加↓
    float GetTimer() const { return Game_Timer_; }
    void PauseTimer(bool pause) { timerPaused_ = pause; }
    int GetTargetForButton(int buttonCode) const;
    void RandomizeChoices();
    void SetAlivePlayers(const bool alive[Config::PLAYER_NUM]);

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
        Preparation_Board,  // プレイヤーの爆弾を隠す為の木板の画像 ※Pos専用
        Preparation_1P,     // プレイヤー1用 ボタン(B)表示 ※Pos専用
        Preparation_2P,     // プレイヤー2用 ボタン(B)表示 ※Pos専用
        Preparation_3P,     // プレイヤー3用 ボタン(B)表示 ※Pos専用
        Preparation_4P,     // プレイヤー4用 ボタン(B)表示 ※Pos専用
        UI_Max              // UIの限界値
    };

    //　テキスト描画用のオブジェクト
    FontText textSelection_;
    FontText textTimer_;
    FontText textPreparation_;
    FontText textOK_;

    // UIの座標
    XMFLOAT3 position_[Image_Max]; // 位置
    XMFLOAT3 rotate_[Image_Max];   // 回転
    XMFLOAT3 scale_[Image_Max];    // 拡大率

    // 画像読み込み
    int hImage_[Image_Max];

    // サウンド読み込み
    int hSound_;

    // 試合時間
    float Game_Timer_;
    static float Reference_Timer_;

    // 爆弾のポインタ
    Bomb* bomb = nullptr;
    bool alive_[Config::PLAYER_NUM]; // プレイヤーの生存状況

    // 新しく追加↓
    int choicePlayer_[3];
    int choiceButton_[3];
    int choiceCount_;
    bool timerPaused_;
    int GetButtonImage(int buttonCode) const;
    const char* GetButtonName(int buttonCode) const;

    bool RoundInterval_;   // ラウンドのインターバルに入っているかどうか？ ※ false インターバル無し / true インターバル中

    // 各プレイヤーの準備OKか？ ※ false 準備OK / true 準備中
    bool GamePreparation_[Config::PLAYER_NUM];
};