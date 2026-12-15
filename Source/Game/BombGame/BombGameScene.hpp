#pragma once
// Engine
#include "GameObject.hpp"
#include "FontText.hpp"

// Game
#include "Config.hpp"
#include "ControllerTest.hpp"

// 爆弾ゲームで使うクラス
class Bomb;
class UI;
class Player;

//プレイシーンを管理するクラス
class BombGameScene : public GameObject
{
public:
    //コンストラクタ
    //引数：parent  親オブジェクト（SceneManager）
    BombGameScene(GameObject* parent);

    //初期化
    void Initialize() override;

    //更新
    void Update() override;

    //描画
    void Draw() override;

    //開放
    void Release() override;

private:
    // サウンドの種類
    enum SoundType
    {
        Wind,      // 風
        Sound_Max  // サウンドの限界値
    };

    // テキスト描画用のオブジェクト
    FontText textPlay_;

    // 背景モデルの座標
    XMFLOAT3 position_; // 位置
    XMFLOAT3 rotate_;   // 回転
    XMFLOAT3 scale_;    // 拡大率

    // サウンド読み込み
    int hSound_[Sound_Max];
    // 背景の画像読み込み
    int hBackGround_;

    // 新しく追加↓
    // ラウンド制にするため、ラウンド進行管理の処理
    UI* ui = nullptr;
    Bomb* bomb = nullptr;
    Player* player = nullptr;
    bool  RoundResolving_;  // ラウンドを対戦中かどうか？ ※ false 試合中 / true ラウンド終了
    float RoundWaitTime_;   // 試合終了後の待ち時間
    int   DeadPlayer_;      // プレイヤーが死亡するごと減る人数 ※ 基本的にここは-1

    void StartRound();      // ラウンド開始の処理
    void PlayerExplosion(); // プレイヤーを爆発させる処理

    // コントローラテスト用
    ControllerTest controllerTest_;
};