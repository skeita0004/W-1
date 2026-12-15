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

    // 新しく追加↓
    int GetPossessionPlayer() const { return Possession_Num_; }
    bool IsPlayerAlive(int player) const;
    int GetAliveCount() const;
    void SetPlayerAlive(int player, bool alive);
    bool SetPossessionPlayer(int player);
    void ResetForRound();
    void Explode();
    bool IsExploded() const { return exploded_; }

private:
    // 爆弾のサウンドタイプ
    enum BombSE
    {
        Ignition,   // 着火中の音
        Explosion,  // 爆発音
        BombSE_Max  // BombSEの限界値
    };

    //テキスト描画用のオブジェクト
    FontText textBomb_;

    XMFLOAT3 Landmark_position_[Config::PLAYER_NUM]; // 位置 (目印専用)
    XMFLOAT3 Landmark_rotate_;   // 回転   (目印専用)
    XMFLOAT3 Landmark_scale_;    // 拡大率 (目印専用)

    XMFLOAT3 position_[Config::PLAYER_NUM]; // 位置
    XMFLOAT3 rotate_;   // 回転
    XMFLOAT3 scale_;    // 拡大率

    int hModel_;              // モデル番号
    int hLandmark_;           // 目印のモデル番号
    int hSound_[BombSE_Max];  // サウンド読み込み

    // どのプレイヤーが爆弾を持っているのか判断する　※ false 爆弾持ってない / true　爆弾所持中
    bool On_Bomb_[Config::PLAYER_NUM];
    int Possession_Num_;  // 所持しているプレイヤーの番号

    UI* ui = nullptr;

    // バイブ用のオブジェクト
    XINPUT_VIBRATION vibration_;

    // 振動時間管理
    float VibrationTimer_[Config::PLAYER_NUM];

    // 振動させる時間（秒）
    static constexpr float VIBRATION_TIME = 0.2f;

    // 新しく追加↓
    bool exploded_;
    bool explosionSoundPlayed_;

    // 爆弾所持中のバイブ（弱め）
    float PulseInterval_;
    float PulseTimer_;
    float PulseDuration_;
    bool PulseActive_;

    // 爆発時になるバイブ（強め）
    float ExplosionVibrationTimer_;
    int ExplosionVibrationPlayer_;

    void  StopVibration(int player);

    bool OnDown_;  // 下がるか上がるかのフラグ　    ※ true：下がる / false：上がる
};