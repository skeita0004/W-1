// Engine
#include "Input.hpp"
#include "Model.hpp"
#include "Renderer.hpp"
#include "Audio.hpp"

// Game
#include "Bomb.hpp"
#include "UI.hpp"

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
    On_Bomb_{/*false,false,false,false*/ true, true, true, true},  // 各プレイヤーの爆弾所持状況
    Possession_Num_((PLAYER_1 + (rand() % PLAYER_NUM))),
    // 新しく追加↓
    ui(nullptr),
    exploded_(false),
    explosionSoundPlayed_(false)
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

    ui = FindObject<UI>("UI");

    textBomb_.Initialize("Fonts/Rye-Regular.ttf", 28.0f);

    // 初期所持者を生存プレイヤーからランダムに選ぶ
    int alive[PLAYER_NUM];
    int count = 0;
    for (int i = 0; i < PLAYER_NUM; ++i)
        if (On_Bomb_[i]) alive[count++] = i;
    Possession_Num_ = (count > 0) ? alive[rand() % count] : -1;
}

// 更新
void Bomb::Update()
{
    //// 爆弾渡しをする
    //{
    //    // 所持しているプレイヤーの番号でtrue
    //    switch (Possession_Num_)
    //    {
    //        case PLAYER_1: On_Bomb_[PLAYER_1] = true; break;
    //        case PLAYER_2: On_Bomb_[PLAYER_2] = true; break;
    //        case PLAYER_3: On_Bomb_[PLAYER_3] = true; break;
    //        case PLAYER_4: On_Bomb_[PLAYER_4] = true; break;
    //        default: On_Bomb_[PLAYER_1] = true; break;
    //    }

    //    // 番号に割り当てられなかったらfalse
    //    for (int i = 0; i < PLAYER_NUM; i++)
    //    {
    //        if ((Input::IsPadButtonDown(XINPUT_GAMEPAD_B, i) && On_Bomb_[i])|| Input::IsKeyDown(DIK_W))
    //        {
    //            Possession_Num_ = (PLAYER_1 + (rand() % PLAYER_NUM));
    //            On_Bomb_[i] = false;
    //        }
    //    }
    //}

    if (exploded_ || Possession_Num_ < 0 || !IsPlayerAlive(Possession_Num_)) return;
    if (ui == nullptr) ui = FindObject<UI>("UI");
    if (ui == nullptr) return;

    // 爆弾所持者のコントローラー入力だけを受け付ける。
    const int owner = Possession_Num_;
    const int buttons[4] = {XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B,
                            XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y};
    for (int i = 0; i < 4; ++i)
    {
        if (Input::IsPadButtonDown(buttons[i], owner)/*|| Input::IsKeyDown(DIK_W)*/)
        {
            const int target = ui->GetTargetForButton(buttons[i]);
            if (target >= 0 && target != owner && IsPlayerAlive(target))
            {
                SetPossessionPlayer(target);
                ui->RandomizeChoices();
            }
            break;
        }
    }
}

// 描画
void Bomb::Draw()
{
    //if (ui->GetGameTimer() > 0.0f)
    //{
    //    //// 所持しているプレイヤーの番号でtrue
    //    //switch (Possession_Num_)
    //    //{
    //    //    case PLAYER_1:
    //    //    {
    //    //        On_Bomb_[PLAYER_1] = true;
    //    //        transform_.position = position_[PLAYER_1]; // 位置
    //    //        break;
    //    //    }
    //    //    case PLAYER_2:
    //    //    {
    //    //        On_Bomb_[PLAYER_2] = true;
    //    //        transform_.position = position_[PLAYER_2]; // 位置
    //    //        break;
    //    //    }
    //    //    case PLAYER_3:
    //    //    {
    //    //        On_Bomb_[PLAYER_3] = true;
    //    //        transform_.position = position_[PLAYER_3]; // 位置
    //    //        break;
    //    //    }
    //    //    case PLAYER_4:
    //    //    {
    //    //        On_Bomb_[PLAYER_4] = true;
    //    //        transform_.position = position_[PLAYER_4]; // 位置
    //    //        break;
    //    //    }
    //    //    default:
    //    //    {
    //    //        On_Bomb_[PLAYER_1] = true;
    //    //        transform_.position = position_[PLAYER_1]; // 位置
    //    //        break;
    //    //    }
    //    //}

    //    //transform_.rotate = rotate_;        // 回転
    //    //transform_.scale = scale_;          // 拡大率

    //    //Model::SetTransform(hModel_, transform_);
    //    //Renderer::Draw(hModel_);
    //}
    //else if(ui->GetGameTimer() <= 0.0f)
    //{
    //    KillMe();
    //    Audio::Play(hSound_);
    //}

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

    if (ui == nullptr) ui = FindObject<UI>("UI");
    if (exploded_ || ui == nullptr || Possession_Num_ < 0 ||
        !IsPlayerAlive(Possession_Num_)) return;

    transform_.position = position_[Possession_Num_];
    transform_.rotate   = rotate_;
    transform_.scale    = scale_;
    Model::SetTransform(hModel_, transform_);
    Renderer::Draw(hModel_);

    // ImGui (デバック用)
    {
        // ======= プレイヤーの情報 =======
        //ImGui::Begin("Player_PossessionStatus");
        //ImGui::InputInt("Player", &Possession_Num_);
        //ImGui::End();
    }
}

void Bomb::Release()
{
}

bool Bomb::IsPlayerAlive(int player) const
{
    return player >= 0 && player < PLAYER_NUM && On_Bomb_[player];
}

int Bomb::GetAliveCount() const
{
    int count = 0;
    for (int i = 0; i < PLAYER_NUM; ++i) if (On_Bomb_[i]) ++count;
    return count;
}

void Bomb::SetPlayerAlive(int player, bool alive)
{
    if (player < 0 || player >= PLAYER_NUM) return;
    On_Bomb_[player] = alive;
    if (!alive && Possession_Num_ == player) Possession_Num_ = -1;
}

bool Bomb::SetPossessionPlayer(int player)
{
    if (!IsPlayerAlive(player) || exploded_) return false;
    Possession_Num_ = player;
    return true;
}

void Bomb::ResetForRound()
{
    exploded_ = false;
    explosionSoundPlayed_ = false;
    int alive[PLAYER_NUM];
    int count = 0;
    for (int i = 0; i < PLAYER_NUM; ++i)
        if (On_Bomb_[i]) alive[count++] = i;
    Possession_Num_ = (count > 0) ? alive[rand() % count] : -1;
}

void Bomb::Explode()
{
    if (exploded_) return;
    exploded_ = true;
    if (!explosionSoundPlayed_ && hSound_ >= 0)
    {
        Audio::Play(hSound_);
        explosionSoundPlayed_ = true;
    }
}