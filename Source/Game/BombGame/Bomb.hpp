#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"

class UI;

//爆弾を管理するクラス
class Bomb : public GameObject
{
public:
    //コンストラクタ
    Bomb(GameObject* parent);

    //デストラクタ
    ~Bomb();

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
    FontText textBomb_;

    XMFLOAT3 position_[Config::PLAYER_NUM]; // 位置
    XMFLOAT3 rotate_;   // 回転
    XMFLOAT3 scale_;    // 拡大率

    int hModel_;        // モデル番号
    int hSound_;        // サウンド読み込み

    // どのプレイヤーが爆弾を持っているのか判断する　※ false 爆弾持ってない / true　爆弾所持中
    bool On_Bomb_[Config::PLAYER_NUM];
    int Possession_Num_;  // 所持しているプレイヤーの番号

    // バイブ用のオブジェクト
    XINPUT_VIBRATION vibration_;

    // 振動時間管理
    float VibrationTimer_[Config::PLAYER_NUM];

    // 振動させる時間（秒）
    static constexpr float VIBRATION_TIME = 0.2f;
};