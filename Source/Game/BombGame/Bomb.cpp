// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"
#include "Audio.hpp"

// Game
#include "Bomb.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"
#include <cmath>
#include <random>
#include <cfloat>

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    // 爆弾の初期値
    const XMFLOAT3 Init_Pos[PLAYER_NUM] // 位置
        = {{ -15.0f,-5.0f,10.0f },{ 15.0f,-5.0f,10.0f},
           { -40.0f,-5.0f,10.0f },{ 40.0f,-5.0f,10.0f}};
    const XMFLOAT3 Init_Rot // 回転
        = { 0.0f,0.0f,0.0f };
    const XMFLOAT3 Init_Sca // 拡大率
        = {0.5f,0.5f,0.5f};
}

// コンストラクタ
Bomb::Bomb(GameObject* parent)
    :GameObject(parent, "Bomb"),
    VibrationTimer_{0.0f,0.0f,0.0f,0.0f},
    position_{{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_{Init_Rot}, // 回転
    scale_ {Init_Sca}, // 拡大率
    hModel_(-1),  // モデル読み込み
    hSound_(-1),  // サウンド読み込み
    On_Bomb_{false,false,false,false},  // 各プレイヤーの爆弾所持状況
    Possession_Num_((PLAYER_1 + (rand() % PLAYER_NUM)))
{
}

// デストラクタ
Bomb::~Bomb()
{
}

// 初期化
void Bomb::Initialize()
{
    //モデルデータのロード
    {
        hModel_
            = Model::Load("Model/BombGame/Dynamite.fbx");

        assert(hModel_ >= 0);
    }
    // サウンドデータのロード
    {
        hSound_
            = Audio::Load("Audio/BombGame/Explosion_Sound.wav"); // 爆発の音
        assert(hSound_ >= 0);
    }

    /*
    for (int i = 0; i < PLAYER_NUM; ++i)
    {
        On_Bomb_[i] = false;
    }

    // 1 ～ 4 プレイヤーランダムに爆弾スタート
    {
        Possession_Num_ = PLAYER_1 + (rand() % PLAYER_NUM);
    }
    */

    // 一応あると楽だからここに
    for (int i = 0; i < PLAYER_NUM; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_      = Init_Rot;
        scale_       = Init_Sca;
    }

    textBomb_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void Bomb::Update()
{
    // 爆弾渡しをする
    {
        // 所持しているプレイヤーの番号でtrue
        switch (Possession_Num_)
        {
            case PLAYER_1: On_Bomb_[PLAYER_1] = true; break;
            case PLAYER_2: On_Bomb_[PLAYER_2] = true; break;
            case PLAYER_3: On_Bomb_[PLAYER_3] = true; break;
            case PLAYER_4: On_Bomb_[PLAYER_4] = true; break;
            default: On_Bomb_[PLAYER_1] = true; break;
        }

        // 番号に割り当てられなかったらfalse
        for (int i = 0; i < PLAYER_NUM; i++)
        {
            if ((Input::IsPadButtonDown(XINPUT_GAMEPAD_B, i) && On_Bomb_[i])|| Input::IsKeyDown(DIK_W))
            {
                Possession_Num_ = (PLAYER_1 + (rand() % PLAYER_NUM));
                On_Bomb_[i] = false;
            }
        }
    }
}

// 描画
void Bomb::Draw()
{
    // 所持しているプレイヤーの番号でtrue
    switch (Possession_Num_)
    {
        case PLAYER_1:
        {
            On_Bomb_[PLAYER_1] = true;
            transform_.position = position_[PLAYER_1]; // 位置
            break;
        }
        case PLAYER_2:
        {
            On_Bomb_[PLAYER_2] = true;
            transform_.position = position_[PLAYER_2]; // 位置
            break;
        }
        case PLAYER_3:
        {
            On_Bomb_[PLAYER_3] = true;
            transform_.position = position_[PLAYER_3]; // 位置
            break;
        }
        case PLAYER_4:
        {
            On_Bomb_[PLAYER_4] = true;
            transform_.position = position_[PLAYER_4]; // 位置
            break;
        }
        default:
        {
            On_Bomb_[PLAYER_1] = true;
            transform_.position = position_[PLAYER_1]; // 位置
            break;
        }
    }

    transform_.rotate = rotate_;        // 回転
    transform_.scale = scale_;          // 拡大率

    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);

    /*
    if (Possession_Num_ == PLAYER_1)
    {
        transform_.position = position_; // 位置
        transform_.rotate = rotate_;     // 回転
        transform_.scale = scale_;       // 拡大率

        Model::SetTransform(hModel_, transform_);
        Renderer::Draw(hModel_);
    }
    */

    // ImGui (デバック用)
    {
        // ======= プレイヤーの情報 =======
        ImGui::Begin("Player_PossessionStatus");
        ImGui::InputInt("Player", &Possession_Num_);
        ImGui::End();
    }
}

void Bomb::Release()
{
}
