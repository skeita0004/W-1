// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"

// Game
#include "UI.hpp"
#include "Clay.hpp"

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
    const XMFLOAT3 Init_Pos[4] // 位置
        = {{-0.92f,-0.75f,0.0f},{0.63f,-0.75f,0.0f},{-0.6f,0.85f,0.0f},{0.6f,0.85f,0.0f}};
    const XMFLOAT3 Init_Rot[4] // 回転
        = {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}};
    const XMFLOAT3 Init_Sca[4] // 拡大率
        = {{0.3f,0.3f,0.0f},{0.3f,0.3f,0.0f},{0.7f,0.4f,0.0f},{0.7f,0.4f,0.0f}};
}

// コンストラクタ
UI::UI(GameObject* parent)
    : GameObject(parent, "UI"),
    position_  {{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_    {{ 0.0f,0.0f,0.0f }}, // 回転
    scale_     {{ 0.0f,0.0f,0.0f }}, // 拡大率
    hImage_    {(-1)},   // 画像読み込み
    hSound_    {(-1)},   // サウンド読み込み
    Bullet_num {{999},{999}},  // 弾の弾数
    Game_Timer (120.0f),   // 試合時間
    VibrationTimer_ {0.0f,0.0f}
{
}

// デストラクタ
UI::~UI()
{
}

// 初期化
void UI::Initialize()
{
    // UIの画像のロード
    {
        hImage_[Bullet_UI1p]
            = Image::Load("Image/ClayShooting/Bullet.png"); // 弾
        hImage_[Bullet_UI2p]
            = Image::Load("Image/ClayShooting/Bullet.png"); // 弾
        hImage_[Board_1p]
            = Image::Load("Image/ClayShooting/UI_1.png");   // 木材
        hImage_[Board_2p]
            = Image::Load("Image/ClayShooting/UI_1.png");   // 木材

        assert(hImage_[Bullet_UI1p] >= 0);
        assert(hImage_[Bullet_UI2p] >= 0);
        assert(hImage_[Board_1p] >= 0);
        assert(hImage_[Board_2p] >= 0);
    }

    // サウンドデータのロード
    {
        hSound_
            = Audio::Load("Audio/ClayShooting/Wind.wav"); // 風の音
        assert(hSound_ >= 0);
    }

    // 一応あると楽だからここに
    for (int i = 0; i < UI_Max; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_[i] = Init_Rot[i];
        scale_[i] = Init_Sca[i];
    }

    sc = FindObject<Clay>("Clay");

    textB_num_.Initialize("Fonts/Rye-Regular.ttf", 64.0f);
    textScore_.Initialize("Fonts/Rye-Regular.ttf", 64.0f);
    textTimer_.Initialize("Fonts/Rye-Regular.ttf", 86.0f);
}

// 更新
void UI::Update()
{
    // 時間仮置き
    if (Game_Timer >= 0.0f)
    {
        Game_Timer -= 0.02f;

        //敵がもういなかったらクリア画面へ
        if (Game_Timer <= 0.0f) {
            SceneManager* pSceneManager = FindObject<SceneManager>("SceneManager");
            if (pSceneManager)
            {
                pSceneManager->ChangeScene(SceneManager::SceneID::CLAY_RESULT);
            }
        }
    }

    // 発砲ごとに残弾数消費
    {
        bool triggerNow[PLAYER_NUM]
            = { Input::GetPadTrrigerR(PLAYER_1) > TRIGGER_THRESHOLD,
                Input::GetPadTrrigerR(PLAYER_2) > TRIGGER_THRESHOLD};

        // 発砲するごとに弾を消費
        {
            if ((Input::IsMouseButtonDown(PLAYER_1)
                 || Input::IsPadButtonDown(XINPUT_GAMEPAD_B, PLAYER_1)
                 || triggerNow[PLAYER_1] && !triggerOld_[PLAYER_1]))
            {
                Audio::Play(hSound_);
                Bullet_num[PLAYER_1]--;

                // 振動時間をリセット
                VibrationTimer_[PLAYER_1] = VIBRATION_TIME;
            }
            if ((Input::IsMouseButtonDown(PLAYER_2)
                 || Input::IsPadButtonDown(XINPUT_GAMEPAD_B, PLAYER_2)
                 || triggerNow[PLAYER_2] && !triggerOld_[PLAYER_2]))
            {
                Audio::Play(hSound_);
                Bullet_num[PLAYER_2]--;

                // 振動時間をリセット
                VibrationTimer_[PLAYER_2] = VIBRATION_TIME;
            }
        }

        // 仮追加
        // 振動時間の更新
        for (int i = 0; i < PLAYER_NUM; i++)
        {
            if (VibrationTimer_[i] > 0.0f)
            {
                VibrationTimer_[i] -= 0.02f;

                // 振動開始
                ZeroMemory(&vibration, sizeof(XINPUT_VIBRATION));
                vibration.wLeftMotorSpeed  = 65535 / 2;     // 左モーターの強さ
                vibration.wRightMotorSpeed = 65535; // 右モーターの強さ
                XInputSetState(i, &vibration);
            }
            else
            {
                // 振動停止
                VibrationTimer_[i] = 0.0f;
                ZeroMemory(&vibration, sizeof(XINPUT_VIBRATION));
                XInputSetState(i, &vibration);
            }
        }

        triggerOld_[PLAYER_1] = triggerNow[PLAYER_1];
        triggerOld_[PLAYER_2] = triggerNow[PLAYER_2];
    }
}

// 描画
void UI::Draw()
{
    // UI表示（弾）
    {
        // 1P
        {
            transform_.position = {Init_Pos[Bullet_UI1p]};  // 位置
            transform_.scale    = {Init_Sca[Bullet_UI1p]};  // 拡大率
            Image::SetTransform(hImage_[Bullet_UI1p], transform_);
            Image::Draw(hImage_[Bullet_UI1p]);

            transform_.position = {Init_Pos[Board_1p]};  // 位置
            transform_.scale    = {Init_Sca[Board_1p]};  // 拡大率
            Image::SetTransform(hImage_[Board_1p], transform_);
            Image::Draw(hImage_[Board_1p]);

            // 弾の残数
            char str[str_num];
            sprintf_s(str, "x %d", Bullet_num[PLAYER_1]);
            // sprintf_s(str, "x ---");
            textB_num_.Draw(90, 600, str);
        }

        // 2P
        {
            transform_.position = {Init_Pos[Bullet_UI2p]};  // 位置
            transform_.scale = {Init_Sca[Bullet_UI2p]};     // 拡大率
            Image::SetTransform(hImage_[Bullet_UI2p], transform_);
            Image::Draw(hImage_[Bullet_UI2p]);

            transform_.position = {Init_Pos[Board_2p]};  // 位置
            transform_.scale = {Init_Sca[Board_2p]};     // 拡大率
            Image::SetTransform(hImage_[Board_2p], transform_);
            Image::Draw(hImage_[Board_2p]);

            // 弾の残数
            char str[str_num];
            sprintf_s(str, "x %d", Bullet_num[PLAYER_2]);
            // sprintf_s(str, "x ---");
            textB_num_.Draw(1080, 600, str);
        }
    }

    // タイマー表示
    {
        char str[str_num];
        sprintf_s(str, "%.1f", Game_Timer);
        if (Game_Timer > 10.0f) {
            textTimer_.Draw(540, 10, str);
        }
        else {
            textTimer_.Draw(570, 10, str);
        }
        sprintf_s(str, "s");
        textTimer_.Draw(720, 10, str);
    }

    // スコア表示
    {
        char str[str_num];
        const int score1P = (sc != nullptr) ? sc->GetTotalScore_1P() : 0;
        const int score2P = (sc != nullptr) ? sc->GetTotalScore_2P() : 0;

        sprintf_s(str, "1P :%.5d", sc->GetTotalScore_1P());
        textScore_.Draw(120, 20, str);

        //char str[64];
        sprintf_s(str, "2P :%.5d", sc->GetTotalScore_2P());
        textScore_.Draw(880, 20, str);
    }

    // レティクル表示
    //transform_.position_ = { position_[1].x,position_[1].y,position_[1].z };  // 位置
    //transform_.scale_ = { scale_[1].x,scale_[1].y,scale_[1].z };  // 拡大率
    //Image::SetTransform(hImage_[1], transform_);
    //Image::Draw(hImage_[1]);

    // ImGui (デバック用)
    {
        /*
        // ======= UIの位置座標 =======
        ImGui::Begin("UI_position");
        ImGui::InputFloat("pos.X1", &position_[0].x);
        ImGui::InputFloat("pos.Y1", &position_[0].y);
        //ImGui::InputFloat("pos.Z1", &position_[0].z);
        ImGui::InputFloat("pos.X2", &position_[1].x);
        ImGui::InputFloat("pos.Y2", &position_[1].y);
        //ImGui::InputFloat("pos.Z2", &position_[1].z);
        ImGui::End();
        */
    }
}

// 開放
void UI::Release()
{
}
