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
        = {{ -40.0f,-5.0f,10.0f },{ -15.0f,-5.0f,10.0f},
           {  15.0f,-5.0f,10.0f },{  40.0f,-5.0f,10.0f}};
    const XMFLOAT3 Init_Rot // 回転
        = { 0.0f,0.0f,0.0f };
    const XMFLOAT3 Init_Sca // 拡大率
        = {0.5f,0.5f,0.5f};

    // 目印の初期値
    const XMFLOAT3 Lk_Init_Pos[PLAYER_NUM] // 位置
        = {{ -40.0f, 22.0f,15.0f },{ -15.0f, 22.0f,15.0f},
           {  15.0f, 22.0f,15.0f },{  40.0f, 22.0f,15.0f}};
    const XMFLOAT3  Lk_Init_Rot // 回転
        = {0.0f,0.0f,0.0f};
    const XMFLOAT3  Lk_Init_Sca // 拡大率
        = {5.0f,5.0f,5.0f};

    // 目印の上下範囲
    const float Field_Up   = 25.0f;    // 上限（ここで下降に切り替え）
    const float Field_Down = 20.0f;   // 下限（ここで上昇に切り替え）
}

// コンストラクタ
Bomb::Bomb(GameObject* parent)
    :GameObject(parent, "Bomb"),
    VibrationTimer_{0.0f,0.0f,0.0f,0.0f},
    position_{{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_{Init_Rot}, // 回転
    scale_ {Init_Sca}, // 拡大率
    Landmark_position_{{ 0.0f,0.0f,0.0f }}, // 位置 (目印専用)
    Landmark_rotate_  {Lk_Init_Rot}, // 回転 (目印専用)
    Landmark_scale_   {Lk_Init_Sca}, // 拡大率 (目印専用)
    hModel_(-1),    // モデル読み込み
    hSound_{(-1)},  // サウンド読み込み
    On_Bomb_{/*false,false,false,false*/ true, true, true, true},  // 各プレイヤーの爆弾所持状況
    Possession_Num_((PLAYER_1 + (rand() % PLAYER_NUM))),
    // 新しく追加↓
    ui(nullptr),
    exploded_(false),
    explosionSoundPlayed_(false),
    PulseInterval_(0.8f),
    PulseTimer_(0.0f),
    PulseDuration_(0.08f),
    PulseActive_(false),
    ExplosionVibrationTimer_(0.0f),
    ExplosionVibrationPlayer_(-1),
    OnDown_(true)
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

        hLandmark_
            = Model::Load("Model/BombGame/Landmark.fbx");

        assert(hModel_ >= 0);
        assert(hLandmark_ >= 0);
    }
    // サウンドデータのロード
    {
        hSound_[Ignition]
            = Audio::Load("Audio/BombGame/Ignition_Sound.wav");  // 導火線の燃える音

        hSound_[Explosion]
            = Audio::Load("Audio/BombGame/Explosion_Sound.wav"); // 爆発の音

        assert(hSound_[Ignition] >= 0);
        assert(hSound_[Explosion] >= 0);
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
    for (int i = 0; i < PLAYER_NUM; i++)
    {
        Landmark_position_[i] = Lk_Init_Pos[i];
        Landmark_rotate_      = Lk_Init_Rot;
        Landmark_scale_       = Lk_Init_Sca;
    }

    ui = FindObject<UI>("UI");

    PulseInterval_ = 0.0f;
    PulseTimer_ = false;
    PulseDuration_ = 0.0f;
    PulseActive_ = -1;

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

    // 爆発時の強い振動の処理（爆弾が消えた後も指定時間だけ継続）
    if (ExplosionVibrationTimer_ > 0.0f)
    {
        ExplosionVibrationTimer_ -= 0.02f;
        if (ExplosionVibrationTimer_ <= 0.0f)
        {
            ExplosionVibrationTimer_ = 0.0f;
            StopVibration(ExplosionVibrationPlayer_);
            explosionSoundPlayed_ = -1;
        }
    }

    if (exploded_ || Possession_Num_ < 0 || !IsPlayerAlive(Possession_Num_))
    {
        if (PulseActive_)
        {
            StopVibration(Possession_Num_);
            PulseActive_ = false;
        }
        return;
    }
    if (ui == nullptr) ui = FindObject<UI>("UI");
    if (ui == nullptr) return;

    // 残り時間が少ないほど、振動が早くなる
    const float Remaining = ui->GetTimer();
    const float Ratio = (Remaining < 0.0f) ? 0.0f : (Remaining / 20.0f);
    PulseInterval_ = 0.15f + 0.75f * Ratio;

    if (PulseActive_)
    {
        PulseTimer_ -= 0.02f;
        if (PulseTimer_ <= 0.0f)
        {
            StopVibration(Possession_Num_);
            PulseActive_ = false;
            PulseTimer_ = PulseInterval_;
        }
    }
    else
    {
        PulseTimer_ -= 0.02f;
        if (PulseTimer_ <= 0.0f)
        {
            Input::SetPadVibration(13000, 13000, Possession_Num_);
            PulseActive_ = true;
            PulseTimer_ = PulseDuration_;
        }
    }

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
                StopVibration(owner);
                PulseActive_ = false;
                PulseTimer_ = 0.0f;
                SetPossessionPlayer(target);
                ui->RandomizeChoices();
            }
            else
            {
                // 選択肢にないボタンを押すとペナルティ(一旦即死)
                ui->AccelerateTimer(30.0f);
            }
            break;
        }
    }

    // 目印の挙動（回転と上下移動）
    for (int i = 0; i < PLAYER_NUM; i++)
    {
        if (Landmark_position_[i].y > Field_Up)
        {
            OnDown_ = true; // 降下中
            Landmark_position_[i].y = Field_Up; // 上から下
        }
        if (Landmark_position_[i].y < Field_Down)
        {
            OnDown_ = false; // 上昇
            Landmark_position_[i].y = Field_Down; // 下から上
        }

        // 目印の回転
        Landmark_rotate_.y -= 0.5f;

        // 目印が下がる
        if (OnDown_)  Landmark_position_[i].y -= 0.05f;
        else  Landmark_position_[i].y += 0.05f;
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

    transform_.position = Landmark_position_[Possession_Num_];
    transform_.rotate   = Landmark_rotate_;
    transform_.scale    = Landmark_scale_;
    Model::SetTransform(hLandmark_, transform_);
    Renderer::Draw(hLandmark_);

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
    for (int i = 0; i < PLAYER_NUM; i++)StopVibration(i);
    PulseActive_ = false;
    PulseTimer_ = 0.0f;
    ExplosionVibrationTimer_ = 0.0f;
    ExplosionVibrationPlayer_ = -1;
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

    // 所持中の軽い震度を停止、その後爆発で大きな振動
    if (Possession_Num_ >= 0 && Possession_Num_ < PLAYER_NUM)
    {
        StopVibration(Possession_Num_);
        PulseActive_ = false;
        ExplosionVibrationPlayer_ = Possession_Num_;
        ExplosionVibrationTimer_ = 0.65f;
        Input::SetPadVibration(52000, 65535, ExplosionVibrationPlayer_);
    }

    if (!explosionSoundPlayed_ && hSound_[Explosion] >= 0)
    {
        Audio::Play(hSound_[Explosion]);
        explosionSoundPlayed_ = true;
    }
}

void Bomb::StopVibration(int player)
{
    if (player < 0 || player >= PLAYER_NUM) return;
    Input::SetPadVibration(0, 0, player);
}