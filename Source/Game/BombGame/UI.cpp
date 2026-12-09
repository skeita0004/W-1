// Engine
#include "Input.hpp"
#include "Image.hpp"
#include "Audio.hpp"
#include "SceneManager.hpp"
#include "CameraSet.hpp"

// Game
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
    const int str_num = 64;

    // UIの初期値(一応あると楽だからここに)
    const XMFLOAT3 Init_Pos[UI::Image_Max] = { // 位置
        {0.0f,-0.6f,0.0f},
        {-0.45f,-0.6f,0.0f},
        {  0.0f,-0.6f,0.0f},
        { 0.45f,-0.6f,0.0f},
        {-0.45f,-0.35f,0.0f},
        {  0.0f,-0.35f,0.0f},
        { 0.45f,-0.35f,0.0f},
        { 0.45f,-0.35f,0.0f}
    };
    const XMFLOAT3 Init_Rot[UI::Image_Max] = { // 回転
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f},
        {0.0f,0.0f,0.0f}
    };
    const XMFLOAT3 Init_Sca[UI::Image_Max] = { // 拡大率
        {1.6f,1.0f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.285f,0.225f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f},
        {0.5f,0.5f,0.0f}
    };
}

// コンストラクタ
UI::UI(GameObject* parent)
    : GameObject(parent, "UI"),
    position_  {{ 0.0f,0.0f,0.0f }}, // 位置
    rotate_    {{ 0.0f,0.0f,0.0f }}, // 回転
    scale_     {{ 0.0f,0.0f,0.0f }}, // 拡大率
    hImage_    {(-1)},   // 画像読み込み
    hSound_    {(-1)},   // サウンド読み込み
    Game_Timer ((float)20 - (rand() % 10))  // 試合時間(10～20)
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
        hImage_[Back_Board]
            = Image::Load("Image/BombGame/UI_1.png");    // 木材
        hImage_[Selection_Board_A]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Selection_Board_B]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Selection_Board_C]
            = Image::Load("Image/BombGame/Paper.png");   // 羊皮紙
        hImage_[Button_A]
            = Image::Load("Image/BombGame/Button_A.png");   // X-box ボタン(A)
        hImage_[Button_B]
            = Image::Load("Image/BombGame/Button_B.png");   // X-box ボタン(B)
        hImage_[Button_Y]
            = Image::Load("Image/BombGame/Button_Y.png");   // X-box ボタン(Y)
        hImage_[Button_X]
            = Image::Load("Image/BombGame/Button_X.png");   // X-box ボタン(X)

        assert(hImage_[Back_Board] >= 0);
        assert(hImage_[Selection_Board_A] >= 0);
        assert(hImage_[Selection_Board_B] >= 0);
        assert(hImage_[Selection_Board_C] >= 0);
        assert(hImage_[Button_A] >= 0);
        assert(hImage_[Button_B] >= 0);
        assert(hImage_[Button_Y] >= 0);
        assert(hImage_[Button_X] >= 0);
    }

    // サウンドデータのロード
    {
        hSound_
            = Audio::Load("Audio/BombGame/Wind.wav"); // 風の音
        assert(hSound_ >= 0);
    }

    // 一応あると楽だからここに
    for (int i = 0; i < UI_Max; i++)
    {
        position_[i] = Init_Pos[i];
        rotate_[i]   = Init_Rot[i];
        scale_[i]    = Init_Sca[i];
    }

    //sc = FindObject<Clay>("Clay");

    textSelection_.Initialize("Fonts/Rye-Regular.ttf", 52.0f);
    textTimer_.Initialize("Fonts/Rye-Regular.ttf", 86.0f);
}

// 更新
void UI::Update()
{
    // 時間仮置き
    if (Game_Timer >= 0.0f)
    {
        Game_Timer -= 0.02f;

        if (Game_Timer <= 0.0f) {

            Game_Timer = 0.0f;

            /*
            // 敵がもういなかったらクリア画面へ
            SceneManager* pSceneManager = FindObject<SceneManager>("SceneManager");
            if (pSceneManager)
            {
                pSceneManager->ChangeScene(SceneManager::SceneID::RESULT);
            }
            */
        }
    }

    // 発砲ごとに残弾数消費
    {
        /*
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
        */
    }
}

// 描画
void UI::Draw()
{
    for (int i = 0; i < Image_Max; i++)
    {
        transform_.position = {Init_Pos[i]};  // 位置
        transform_.scale    = {Init_Sca[i]};  // 拡大率

        Image::SetTransform(hImage_[i], transform_);
        Image::Draw(hImage_[i]);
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
        //const int score1P = (sc != nullptr) ? sc->GetTotalScore_1P() : 0;
        //const int score2P = (sc != nullptr) ? sc->GetTotalScore_2P() : 0;

        //sprintf_s(str, "1P :%.5d", sc->GetTotalScore_1P());
        //textSelection_.Draw(120, 20, str);

        //sprintf_s(str, "2P :%.5d", sc->GetTotalScore_2P());
        //textSelection_.Draw(880, 20, str);

        // とりあえず仮にプレイヤーの選択肢を表示
        {
            sprintf_s(str, "Player2");
            textSelection_.Draw(265, 550, str);

            sprintf_s(str, "Player3");
            textSelection_.Draw(555, 550, str);

            sprintf_s(str, "Player4");
            textSelection_.Draw(845, 550, str);
        }
    }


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
