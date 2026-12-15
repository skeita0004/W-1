// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"
#include "FontText.hpp"

// Game
#include "BombGameScene.hpp"
#include "UI.hpp"
#include "Bomb.hpp"
#include "Ground.hpp"
#include "Player.hpp"
#include "ClearScene.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    const int str_num = 64;

    // UIの初期値(一応あると楽だからここに)
    const XMFLOAT3 Init_Pos // 位置
        = {0.0f,0.0f,0.0f};
    const XMFLOAT3 Init_Rot // 回転
        = {0.0f,0.0f,0.0f};
    const XMFLOAT3 Init_Sca // 拡大率
        = {1.0f,1.0f,1.0f};
}

// コンストラクタ
BombGameScene::BombGameScene(GameObject * parent)
    : GameObject(parent, "BombGameScene"),
    position_{Init_Pos}, // 位置
    rotate_  {Init_Rot}, // 回転
    scale_   {Init_Sca}, // 拡大率
    hSound_  {(-1)},     // サウンド読み込み
    RoundWaitTime_(0),   // 試合終了後の待ち時間
    hBackGround_  (-1),  // 背景画像
    DeadPlayer_   (-1),  // プレイヤーが死亡するごと減る人数 ※ 基本的にここは-1
    RoundResolving_(false)  // ラウンドを対戦中かどうか？ ※ false ラウンド終了 / true 試合中
    //, ENEMY_NUM(5)
{
}

// 初期化
void BombGameScene::Initialize()
{
    // レティクルの画像のロード
    {
        hBackGround_
            = Image::Load("Image/BombGame/BG.jpg");

        assert(hBackGround_ >= 0);

        Image::SetRect(hBackGround_, 0, 0, 1280, 720);
    }

    // サウンドデータのロード
    {
        hSound_[Wind]
            = Audio::Load("Audio/BombGame/Wind.wav"); // 風の音

       // assert(hSound_[Wind] >= 0);
    }

    Instantiate<Player>(this);
    Instantiate<Bomb>(this);
    Instantiate<Ground>(this);
    Instantiate<UI>(this);


    textPlay_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void BombGameScene::Update()
{
    // SEを常時流す
    Audio::Play(hSound_[Wind]);

    bomb = FindObject<Bomb>("Bomb");
    ui = FindObject<UI>("UI");
    player = FindObject<Player>("Player");

    if (bomb == nullptr || ui == nullptr || player == nullptr) return;

    // Bomb側の生存状態とPlayer側の描画状態を同期する。
    for (int i = 0; i < PLAYER_NUM; ++i)
        player->SetPlayerAlive(i, bomb->IsPlayerAlive(i));

    // 爆弾が爆発後待機時間を設ける、待機時間が終わったら次のラウンドへ
    if (RoundResolving_)
    {
        if (RoundWaitTime_ > 0.0f) RoundWaitTime_ -= 0.02f;
        if (RoundWaitTime_ > 0.0f) return;

        const int AliveCount = bomb->GetAliveCount();

        // プレイヤーが最後の一人になったらクリア画面へ
        if (AliveCount <= 1)
        {
            int Winner = -1;
            for (int i = 0; i < PLAYER_NUM; ++i)
            {
                if (bomb->IsPlayerAlive(i))
                {
                    Winner = i;
                    break;
                }
            }
            ClearScene::SetWinnerPlayer(Winner); // 勝ったプレイヤーをセット、その後クリア画面
            SceneManager* pSceneManager = FindObject<SceneManager>("SceneManager");
            if (pSceneManager)  pSceneManager->ChangeScene(SceneManager::SceneID::RESULT);
            return;
        }

        StartRound();
        return;
    }

    // ゲームの時間（爆発時間）が0になった時点で爆弾所持のプレイヤーは死亡
    if (ui->GetTimer() <= 0.0f) PlayerExplosion();

}

// 描画
void BombGameScene::Draw()
{
    // 背景画像の配置
    Image::SetTransform(hBackGround_, transform_);
    Image::Draw(hBackGround_);

    controllerTest_.Draw();
}

// 開放
void BombGameScene::Release()
{
}

// ラウンド開始の処理
void BombGameScene::StartRound()
{
        bomb->ResetForRound();
        ui->ResetTimer();

        bool alive[PLAYER_NUM];
        for (int i = 0; i < PLAYER_NUM; i++)
            alive[i] = bomb->IsPlayerAlive(i);
        ui->SetAlivePlayers(alive);
        ui->RandomizeChoices();

        DeadPlayer_ = -1;
        RoundResolving_ = false; // 試合中
        RoundWaitTime_ = 0.0f;
}

// プレイヤーを爆発させる処理
void BombGameScene::PlayerExplosion()
{
    DeadPlayer_ = bomb->GetPossessionPlayer();
    ui->PauseTimer(true);
    bomb->Explode();

    if (DeadPlayer_ >= 0 && DeadPlayer_ < PLAYER_NUM)
    {
        bomb->SetPlayerAlive(DeadPlayer_, false);
        if (player != nullptr)
            player->SetPlayerAlive(DeadPlayer_, false);
    }

    // 死亡者を選択肢から除外した状態で選択肢再生成
    bool alive[PLAYER_NUM];
    for (int i = 0; i < PLAYER_NUM; i++)
        alive[i] = bomb->IsPlayerAlive(i);
    ui->SetAlivePlayers(alive);

    RoundResolving_ = true; // ラウンド終了
    RoundWaitTime_ = 3.0f;  // 爆発後待機時間
}