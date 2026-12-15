// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"

// Game
#include "Player.hpp"

// その他
#include <DirectXMath.h>
#include "imgui.h"

using namespace DirectX;
using namespace Config;
using namespace std;

namespace
{
    // プレイヤーの初期値
    const XMFLOAT3 Init_Pos[PLAYER_NUM] // 位置
        = {{ -40.0f,-10.0f,15.0f },{ -15.0f,-10.0f,15.0f },
           {  15.0f,-10.0f,15.0f },{  40.0f,-10.0f,15.0f}};
    const XMFLOAT3 Init_Rot[PLAYER_NUM] // 回転
        = {{ 0.0f,180.0f,0.0f },{ 0.0f,180.0f,0.0f },
           { 0.0f,180.0f,0.0f },{ 0.0f,180.0f,0.0f }};
    const XMFLOAT3 Init_Sca[PLAYER_NUM] // 拡大率
        = {{ 0.15f,0.15f,0.15f },{ 0.15f,0.15f,0.15f },
           { 0.15f,0.15f,0.15f },{ 0.15f,0.15f,0.15f }};
}

// コンストラクタ
Player::Player(GameObject* parent)
    :GameObject(parent, "Player"),
    position_{{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_  {{ 0.0f,0.0f,0.0f }}, // 回転
    scale_   {{ 0.0f,0.0f,0.0f }}, // 拡大率
    hModel_  (-1),  // モデル読み込み
    Alive_{ true,true,true,true }
{
}

// デストラクタ
Player::~Player()
{
}

// 初期化
void Player::Initialize()
{
    //モデルデータのロード
    {
        hModel_[PLAYER_1]
            = Model::Load("Model/BombGame/Cowboy02.fbx");
        hModel_[PLAYER_2]
            = Model::Load("Model/BombGame/Cowboy01.fbx");
        hModel_[PLAYER_3]
            = Model::Load("Model/BombGame/Cowboy03.fbx");
        hModel_[PLAYER_4]
            = Model::Load("Model/BombGame/Cowboy04.fbx");

        assert(hModel_[PLAYER_1] >= 0);
        assert(hModel_[PLAYER_2] >= 0);
        assert(hModel_[PLAYER_3] >= 0);
        assert(hModel_[PLAYER_4] >= 0);
    }

    // 一応あると楽だからここに
    for (int i = 0; i < PLAYER_NUM; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_[i]   = Init_Rot[i];
        scale_[i]    = Init_Sca[i];
    }

    textPlayer_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);
}

// 更新
void Player::Update()
{
}

// 描画
void Player::Draw()
{
    for (int i = 0; i < PLAYER_NUM; i++)
    {
        // 各プレイヤーが生存中は描画
        if (!Alive_[i]) continue;

        transform_.position = position_[i]; // 位置
        transform_.rotate   = rotate_[i];   // 回転
        transform_.scale    = scale_[i];    // 拡大率

        Model::SetTransform(hModel_[i], transform_);
        Renderer::Draw(hModel_[i]);
    }
}

void Player::Release()
{
}

// 新しく追加↓
void Player::SetPlayerAlive(int player, bool alive)
{
    if (player < 0 || player >= PLAYER_NUM) return;
    Alive_[player] = alive;
}

// 新しく追加↓
bool Player::IsPlayerAlive(int player) const
{
    return player >= 0 && player < PLAYER_NUM && Alive_[player];
}